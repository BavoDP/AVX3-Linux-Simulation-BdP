/// Definitions of the Transitions between the different Hybrid Modes
///

#include "HybridModeTransitions.h"
#include "PropulsionControlParameters.h"
#include "PropulsionOutputController.h"
#include "EngineStateManager.h"
#include "Utilities.h"
#include "HamRTime/Timing/SoftwareTick.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Math/Math.h"


using namespace AVX3;
using namespace AVX3::PropulsionControl;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Timing;
using namespace HamJet::RTE::Math;

static_assert( TimeInterval::Scale == 1000, "Multiple instances of ExpiryTimer::Start in this file assume base type scale of 1ms for TimeInterval" );

namespace
{
    // Transition Helper functions:
    enum class EngineStart
    {
        NoNeedToStartEngine,
        CannotStartEngine,
        WaitForStaggerDelay,
        OKToStartEngine
    };

    EngineStart CheckEngineStart( ParallelHybridPowertrain& powertrain, ExpiryTimer& engineStartStaggerDelayTimer, bool debug )
    {
        bool canStartEngine = powertrain.EngineStartIsAllowed();

        // Only attempt to start the engine if we need to: either the ECU indicates it's not running OR
        // the ignition relay was inactive (indicating we were in the process of stopping it before)
        bool needToStartEngine = ( EngineStateManager::ECUBasedEngineState() != EngineStateManager::EngineState::IsRunning );
        if ( !EngineStateManager::EngineIgnitionRelayIsActive() )
        {
            EngineStateManager::RestoreNormalIgnition();
            needToStartEngine = true;
        }

        bool willStartEngine = needToStartEngine && canStartEngine;

        Trace::WriteLineIf( debug, "TryToStartEngine: Can start engine? %d Need to start engine? %d Will start engine? %d",
                            (uint32_t)canStartEngine, (uint32_t)needToStartEngine, (uint32_t)willStartEngine );

        if ( !willStartEngine )
        {
            // Don't automatically start the Engine, instead, just make sure that it's already running if we're AtSpeed.
            // If we're not AtSpeed we can just transition to Diesel and no harm done
            if ( powertrain.IsAtSpeed() && needToStartEngine )
            {
                // We need to, but we can't, and we're at speed
                return EngineStart::CannotStartEngine;
            }
            else
            {
                // The engine is already running, or we're not at speed anyway
                powertrain.ForceHandoverDieselThrottle( PropulsionControlParameters::IdleRPM() );
                return EngineStart::NoNeedToStartEngine;

            }
        }
        // PENDING - IPA - Should check the Engine Stagger Delay parameter is in-range or NotFitted
        // as part of valid parameter checks
        else if ( engineStartStaggerDelayTimer.IsExpired() || !IsInRange( PropulsionControlParameters::AutomaticEngineStartStaggerDelay() ) )
        {
            // We've waited out the engine stagger delay (or it was set to
            // NotFitted), so move to the starting engine step
            engineStartStaggerDelayTimer.Stop();
            return EngineStart::OKToStartEngine;
        }
        else
        {
            if ( !engineStartStaggerDelayTimer.IsRunning() )
            {
                // Apply a delay before starting (to stagger startups on port/starboard)
                engineStartStaggerDelayTimer.Start( Convert::ToInteger( PropulsionControlParameters::AutomaticEngineStartStaggerDelay(), 1000 ) );
            }
            // else we need to wait for the stagger timer to expire
        }
        // Every branch above except the last should have an early return, this is outside just in case.
        return EngineStart::WaitForStaggerDelay;
    }

    bool TryToStartEngine()
    {
        return ( ( EngineStateManager::TryToStartEngine() ) &&
                 ( EngineStateManager::ECUBasedEngineState() == EngineStateManager::EngineState::IsRunning ) );
    }

    bool WaitForEngineRampDelayToComplete( ParallelHybridPowertrain& powertrain, ExpiryTimer& engineRampDelayTimer )
    {
        // PENDING - IPA - Should check the Engine Ramp Delay parameter is in-range or NotFitted
        // as part of valid parameter checks
        if ( engineRampDelayTimer.IsExpired() || !IsInRange( PropulsionControlParameters::AutomaticEngineStartThrottleRampDelay() ) )
        {
            engineRampDelayTimer.Stop();

            powertrain.ForceHandoverDieselThrottle( PropulsionControlParameters::IdleRPM() );

            return true;

        }
        else if ( !engineRampDelayTimer.IsRunning() )
        {
            engineRampDelayTimer.Start( Convert::ToInteger( PropulsionControlParameters::AutomaticEngineStartThrottleRampDelay(), 1000 ) );
        }
        else
        {
            // wait for the ramp delay to expire
        }
        return false;
    }
}


Transition::Result ToFailsafeTransition::Update( ParallelHybridPowertrain& powertrain,
                                                 const ParallelHybridOutput& output )
{
    // This function completely ignores the powertrain output
    (void)output;
    // Note that while this transition is active the Propulsion-Line Mode will be in Throttle Shutdown
    switch ( _step )
    {
    case Step::Initial:
    {
        const TimeInterval timeout = Convert::ConstantTo<TimeInterval>( 10 ) + AuxiliaryClutchChangeWaitTime();
        _doItAnywayTimer.Start( timeout );
        _step = Step::AwaitingDisengage;
        return Result::CallAgain;
    }
    case Step::AwaitingDisengage:
        // Wait for transmissions to disengage
        if ( powertrain.DisengageAllTransmissions() )
        {
            _doItAnywayTimer.Stop();
            return Result::Complete;
        }
        else if ( _doItAnywayTimer.IsExpired() )
        {
            _doItAnywayTimer.Stop();
            // We didn't disengage in a reasonable time
            // Force neutral so that the gearbox won't unexpectedly engage later on
            powertrain.ForceNeutral();
            return Result::Complete;
        }
        return Result::Continue;
    case Step::Inactive:
    default:
        _DEBUG_ASSERT_( false );
        return Result::CriticalFailure;
    }
}

Transition::Result DirectTransition::Update( ParallelHybridPowertrain& powertrain,
                                             const ParallelHybridOutput& output )
{
    static PowertrainStatus lastPowertrainStatus = PowertrainStatus::Invalid;
    switch ( _step )
    {
    case Step::Initial:
        if ( _pupdateOutputs != nullptr )
        {
            // Update once to start just to prime it with the initial value.
            // WaitForCompletion will freeze at this value (if configured to do so).
            lastPowertrainStatus = ( *_pupdateOutputs )( output );
            StartTransitionFailedTimer( _transitionFailedTimer, lastPowertrainStatus );
        }
        else
        {
            _transitionFailedTimer.Start( PropulsionControlParameters::HybridTransitionUpdateOutputsGiveUpTime() );
        }
        _step = Step::WaitForCompletion;
        return Result::CallAgain;
    case Step::WaitForCompletion:
    {
        Result result = Result::CriticalFailure;
        if ( ( _pisComplete != nullptr ) &&
             ( *_pisComplete )( output.ShaftEngagement ) )
        {
            _transitionFailedTimer.Stop();
            result = Result::Complete;
        }
        else if ( _transitionFailedTimer.IsExpired() )
        {
            _transitionFailedTimer.Stop();
            HandleTransitionFailed( lastPowertrainStatus );
            result = Result::GracefulFailure;
        }
        else
        {
            if ( _pupdateOutputs != nullptr )
            {
                PowertrainStatus status = ( *_pupdateOutputs )( output );
                if ( lastPowertrainStatus != status )
                {
                    StartTransitionFailedTimer( _transitionFailedTimer, status );
                }
                lastPowertrainStatus = status;
            }
            result = Result::Continue;
        }
        return result;
    }
    case Step::Inactive:
    default:
        _DEBUG_ASSERT_( false );
        return Result::CriticalFailure;
    }
}

Transition::Result FailsafeToDieselTransition::Update( ParallelHybridPowertrain& powertrain, const ParallelHybridOutput& output )
{
    switch ( _step )
    {
    case Step::Initial:
    {
        const auto engineStart = CheckEngineStart( powertrain, _engineStartStaggerDelayTimer, _Debug );
        switch ( engineStart )
        {
        case EngineStart::CannotStartEngine:
        case EngineStart::NoNeedToStartEngine:
        {
            _step = Step::PrepareHandover;
            return Result::CallAgain;
        }
        case EngineStart::WaitForStaggerDelay:
        {
            return Result::Continue;
        }
        case EngineStart::OKToStartEngine:
        {
            // We rely on TryToStartEngine only telling us we're OK if the Parameter is InRange:
            _doItAnywayTimer.Start( Convert::ToInteger( PropulsionControlParameters::AutomaticEngineStartGiveUpTime(), 1000 ) );
            _step = Step::StartingEngine;
            return Result::CallAgain;
        }
        default:
        {
            // Error
            _DEBUG_ASSERT_( false );
            return Result::CriticalFailure;
        }
        }
    }
    case Step::StartingEngine:
    {
        if ( _doItAnywayTimer.IsExpired() )
        {
            // Failed to start the engine, we'll have to leave it to the operator
            EngineStateManager::RestoreNormalIgnition();
            _step = Step::PrepareHandover;
            return Result::CallAgain;
        }
        else if ( TryToStartEngine() )
        {
            // The engine is running but we may need to apply a delay before ramping
            _doItAnywayTimer.Stop();

            if ( WaitForEngineRampDelayToComplete( powertrain, _engineRampDelayTimer ) )
            {
                _step = Step::PrepareHandover;
                return Result::CallAgain;
            }
            else
            {
                // Wait for the ramp delay to complete
                return Result::Continue;
            }
        }
        else
        {
            // Wait for the engine to start
            return Result::Continue;
        }
    }
    case Step::PrepareHandover:
    {
        const bool attemptToEngageGearbox = ( output.ShaftEngagement == GearboxState::Drive ) &&
            !GearboxManager::ShiftInhibited( GearboxState::Drive ) &&
            !PropulsionOutputController::ForcedNeutral() &&
            EngineStateManager::EngineIsRunning();

        Trace::WriteLineIf( _Trace, "%s: Will%s attempt to engage gearbox", __FUNCTION__,
            attemptToEngageGearbox ? "" : " NOT" );

        if ( !attemptToEngageGearbox )
        {
            // Go straight to Diesel
            powertrain.ForceNeutral();
            return Result::Complete;
        }
        else
        {
            _doItAnywayTimer.Start( GearChangeWaitTime() );
            _step = Step::Handover;
            return Result::CallAgain;
        }
    }
    case Step::Handover:
    {
        if ( _doItAnywayTimer.IsExpired() )
        {
            // Failed to engage the gearbox
            // Go to Diesel in Neutral, and force neutral
            powertrain.ForceNeutral();
            return Result::Complete;
        }
        if ( powertrain.HandoverFailsafeToDiesel( output.ShaftEngagement )  == PowertrainStatus::Ready )
        {
            return Result::Complete;
        }
        else
        {
            // Wait for the handover to complete
            return Result::Continue;
        }
    }
    case Step::Inactive:
    default:
        _DEBUG_ASSERT_( false );
        return Result::CriticalFailure;
    }
}

Transition::Result ElectricToDieselGenerationOrBoostTransition::Update( ParallelHybridPowertrain& powertrain,
                                                                        const ParallelHybridOutput& output )
{
    static PowertrainStatus lastPowertrainStatus = PowertrainStatus::Invalid;
    switch ( _step )
    {
    case Step::Initial:
    {
        lastPowertrainStatus = PowertrainStatus::Invalid;
        const auto engineStart = CheckEngineStart( powertrain, _engineStartStaggerDelayTimer, _Trace );
        switch ( engineStart )
        {
        case EngineStart::NoNeedToStartEngine:
        {
            _step = Step::Handover;
            return Result::CallAgain;
        }
        case EngineStart::CannotStartEngine:
        {
            // Just fail back to Electric
            return Result::GracefulFailure;
        }
        case EngineStart::WaitForStaggerDelay:
        {
            return Result::Continue;
        }
        case EngineStart::OKToStartEngine:
        {
            // We rely on TryToStartEngine only telling us we're OK if the Parameter is InRange:
            _transitionFailedTimer.Start( Convert::ToInteger( PropulsionControlParameters::AutomaticEngineStartGiveUpTime(), 1000 ) );
            _step = Step::StartingEngine;
            return Result::CallAgain;
        }
        default:
        {
            // Error
            _DEBUG_ASSERT_( false );
            return Result::CriticalFailure;
        }
        }
    }
    case Step::StartingEngine:
    {
        if ( _transitionFailedTimer.IsExpired() )
        {
            _engineRampDelayTimer.Stop();
            EngineStateManager::RestoreNormalIgnition();
            if ( ( output.ShaftEngagement == GearboxState::Drive ) ||
                 ( output.ShaftEngagement == GearboxState::Backflush ) )
            {
                // The Engine didn't start, and we want the Gearbox to engage, which won't happen without the engine running.
                // So rather than waiting for a timeout, just return to Electric as all we've done so far is get ready.
                return Result::GracefulFailure;
            }
            else
            {
                // The shaft engagement is neutral so we're not at speed, so if the Engine couldn't
                // be started that's OK. We can just transition to Diesel and no harm done
                _step = Step::Handover;
                powertrain.ForceHandoverDieselThrottle( PropulsionControlParameters::IdleRPM() );
                _transitionFailedTimer.Start( GearChangeWaitTime() );
                return Result::CallAgain;
            }
        }
        else
        {
            // Still drive the Electric Machine as normal during this step
            powertrain.UpdateElectric( output.ElectricModeShaftRPM().Limited(),
                                       output.ShaftEngagement, PropulsionControlParameters::JetShaftSpeedThreshold(),
                                       // No Zero Thrust Electric Stop during a transition
                                       false );

            if ( TryToStartEngine() )
            {
                // The engine is running but we may need to apply a delay before ramping
                _transitionFailedTimer.Stop();

                if ( WaitForEngineRampDelayToComplete( powertrain, _engineRampDelayTimer ) )
                {
                    _transitionFailedTimer.Start( GearChangeWaitTime() );
                    _step = Step::Handover;
                    return Result::CallAgain;
                }
            }
        }
        // else wait for the engine to start or the ramp delay to complete
        return Result::Continue;
    }
    case Step::Handover:
    {
        if ( _transitionFailedTimer.IsExpired() )
        {
            HandleTransitionFailed( lastPowertrainStatus );
            if ( ( lastPowertrainStatus == PowertrainStatus::WaitingForAuxiliaryClutchDisengagement ) ||
                 ( lastPowertrainStatus == PowertrainStatus::WaitingForElectricMachine ) )
            {
                // Couldn't disengage the Electric Machine or Auxiliary Clutch, fail back to Electric so that
                // we can maintain some propulsion.
                return Result::GracefulFailure;
            }
            else
            {
                // Couldn't engage the Gearbox, after disengaging the Electric Machine (or a totally unexpected Status).
                // Rather than re-engaging Electric, go to failsafe: This will end us up in Diesel Neutral as soon as it is safe,
                // which may very well be immediately.

                // We don't wait for a throttle ramp for this transition, so this is unexpected - go to failsafe to be safe
                _DEBUG_ASSERT_( lastPowertrainStatus != PowertrainStatus::WaitingForThrottleRamp );

                return Result::CriticalFailure;
            }
        }
        PowertrainStatus handoverToDieselStatus = PowertrainStatus::Invalid;
        switch ( _strategy )
        {
        case ShaftEngagementStrategy::TorqueMatch:
        {
            // If the Maximum Electric RPM is Out of Range just use the normal one,
            // it may be a full electric or a hybrid with electric-diesel parity.
            const auto maximumElectricRPM = Utilities::InRangeValueOrFallback( PropulsionControlParameters::MaximumElectricOnlyRPM(),
                                                                               PropulsionControlParameters::MaximumRPM() );

            // Use the Diesel Shaft RPM now so we'll bump the Electric RPM up if required. Limit to Diesel Only RPM as even if we're going
            // to Boost, we won't be Boosting yet (even though we usually won't be near the limit here anyway...)
            handoverToDieselStatus = powertrain.HandoverElectricToDiesel( output.DieselOnlyModeShaftRPM(),
                                                                          output.ShaftEngagement,
                                                                          PropulsionControlParameters::JetShaftSpeedThreshold(),
                                                                          maximumElectricRPM,
                                                                          PropulsionControlParameters::MatchedTorqueTolerance() );
            break;
        }
        case ShaftEngagementStrategy::Unmatched:
        {
            // Use the Diesel Shaft RPM now as the first thing the Unmatched handover does is turn off the Electric Machine.
            // Limit to Diesel Only RPM as even if we're going to Boost, we won't be Boosting yet
            // (even though we usually won't be near the limit here anyway...)
            handoverToDieselStatus = powertrain.HandoverElectricToDieselUnmatched( output.DieselOnlyModeShaftRPM(),
                                                                                   output.ShaftEngagement,
                                                                                   MaximumUnmatchedHandoverRPM() );
            break;
        }
        case ShaftEngagementStrategy::ForceNeutral:
        default:
        {
            powertrain.ForceNeutral();
            // Use the Diesel Shaft RPM now as the first thing the Unmatched handover does is turn off the Electric Machine.
            // Limit to Diesel Only RPM as even if we're going to Boost, we won't be Boosting yet
            // (even though we usually won't be near the limit here anyway...)
            handoverToDieselStatus = powertrain.HandoverElectricToDieselUnmatched( output.DieselOnlyModeShaftRPM(),
                                                                                   GearboxState::Neutral,
                                                                                   MaximumUnmatchedHandoverRPM() );
            break;
        }
        }

        if ( handoverToDieselStatus != lastPowertrainStatus )
        {
            // Change of handover status - start the timer with an appropriate time
            StartTransitionFailedTimer( _transitionFailedTimer, handoverToDieselStatus );
            lastPowertrainStatus = handoverToDieselStatus;
        }
        if ( ( handoverToDieselStatus == PowertrainStatus::Ready ) && _pupdateOutputs != nullptr )
        {
            _step = Step::UpdateOutputs;
            _transitionFailedTimer.Start( PropulsionControlParameters::HybridTransitionUpdateOutputsGiveUpTime() );
            return Result::CallAgain;
        }
        return AwaitCompletion( handoverToDieselStatus );
    }
    case Step::UpdateOutputs:
    {
        Result result = Result::CriticalFailure;
        if ( ( _pisComplete != nullptr ) &&
             ( *_pisComplete )( output.ShaftEngagement ) )
        {
            _transitionFailedTimer.Stop();
            result = Result::Complete;
        }
        else if ( _transitionFailedTimer.IsExpired() )
        {
            _transitionFailedTimer.Stop();
            // PENDING: Figure out a way to just stay in Diesel rather than going back to Electric!
            // For now: go to Failsafe
            result = Result::CriticalFailure;
        }
        else
        {
            // Should never be nullptr if we're in this step, but better to time out and go to CriticalFailure than crash the whole application.
            _DEBUG_ASSERT_( _pupdateOutputs != nullptr );
            if ( _pupdateOutputs != nullptr )
            {
                ( *_pupdateOutputs )( output );
            }
            result = Result::Continue;
        }
        return result;
    }
    case Step::Inactive:
    default:
        _DEBUG_ASSERT_( false );
        return Result::CriticalFailure;
    }
}

Transition::Result ToElectricTransition::Update( ParallelHybridPowertrain& powertrain,
                                                 const ParallelHybridOutput& output )
{
    switch ( _step )
    {
    case Step::Initial:
    {
        _lastPowertrainStatus = PowertrainStatus::Invalid;
        _step = Step::Handover;
        // Prime the handover ramp

        (void)_handoverRPM.UpdateAndGetRampedValue( powertrain.BoostIsEngaged() ? output.BoostModeShaftRPM() : output.DieselOnlyModeShaftRPM(),
                                                    false );
        return Result::CallAgain;
    }
    case Step::Handover:
    {

        if ( _transitionFailedTimer.IsExpired() )
        {
            HandleTransitionFailed( _lastPowertrainStatus );

            // We can safely return to Diesel as long as we turn off the Electric Machine.
            return Result::GracefulFailure;
        }

        PowertrainStatus handoverToElectricStatus = PowertrainStatus::Invalid;

        if ( _isMatched )
        {
            // If the Maximum Electric RPM is Out of Range just use the normal one,
            // it may be a full electric or a hybrid with electric-diesel parity.
            const auto maximumElectricRPM = Utilities::InRangeValueOrFallback( PropulsionControlParameters::MaximumElectricOnlyRPM(),
                                                                               PropulsionControlParameters::MaximumRPM() );

            // The maximumElectricRPM deliberately isn't applied using ApplyLimit, because we want to ramp down to it.
            // maximumElectricRPM isn't a safety limit that needs to be immediately obeyed, it is a discrete step change
            // that the user has asked for by demanding the transition. We still need to obey any throttle ramps.
            auto rpmOutput = powertrain.BoostIsEngaged() ? output.BoostModeShaftRPM() : output.DieselOnlyModeShaftRPM();
            rpmOutput.Ideal = Min( rpmOutput.Ideal, maximumElectricRPM );

            // Hard-coded to startRamp=true here, which in combination with RampedOutput's rising edge start detection
            // and the fact we primed it in the Initial stage means that a ramp will be started on the first call,
            // and subsequent calls will just continue the ramp.
            // If the output changed due to the user moving the lever, and this is lower than the maximum Electric RPM,
            // the change in rpmOutput.Ideal will cancel the ramp and jump to the output.
            JetShaftRPM rampedRPM = _handoverRPM.UpdateAndGetRampedValue( rpmOutput, true );

            // Use the Diesel Mode Shaft RPM now so we'll start up the Electric Machine to match the torque the Diesel is currently providing,
            // with no change in RPM. Once the handover is complete then the post-transition ramp will smoothly move to the Electric Mode RPM.
            handoverToElectricStatus = powertrain.HandoverDieselToElectric( rampedRPM,
                                                                            maximumElectricRPM,
                                                                            output.ShaftEngagement,
                                                                            PropulsionControlParameters::JetShaftSpeedThreshold(),
                                                                            PropulsionControlParameters::MatchedTorqueTolerance() );
        }
        else
        {
            // PENDING - Add ramping here?
            // This is less important as generally unmatched transitions aren't available when the RPM is much higher than the threshold.

            // Use the Electric Mode Shaft RPM now, we aren't trying to match the Diesel Mode Torque at the current RPM, the shaft will be disengaged
            // before the handover so there is no need to spin the Electric Machine up to Diesel RPM just to lower it again after the Transition.
            // Note that before the shaft is disengaged this will attempt to drive the Diesel at the Electric Mode Shaft RPM, which may be
            // lower than achievable by the Diesel. The InternalCombustionPowertrain must handle this gracefully.
            handoverToElectricStatus = powertrain.HandoverDieselToElectricUnmatched( output.ElectricModeShaftRPM(),
                                                                                     output.ShaftEngagement,
                                                                                     PropulsionControlParameters::JetShaftSpeedThreshold(),
                                                                                     MaximumUnmatchedHandoverRPM() );
        }

        if ( handoverToElectricStatus != _lastPowertrainStatus )
        {
            // Change of handover status - start the timer with an appropriate time
            StartTransitionFailedTimer( _transitionFailedTimer, handoverToElectricStatus );
            _lastPowertrainStatus = handoverToElectricStatus;
        }
        return AwaitCompletion( handoverToElectricStatus );
    }
    case Step::Inactive:
    default:
        _handoverRPM.CancelRamp();
        _DEBUG_ASSERT_( false );
        return Result::CriticalFailure;
    }
}

void Transition::HandleTransitionFailed( PropulsionControl::PowertrainStatus statusWhenFailed )
{
    switch ( statusWhenFailed )
    {
    case PowertrainStatus::WaitingForGearboxEngagement:
        FailedToEngageGearbox();
        break;
    case PowertrainStatus::WaitingForGearboxDisengagement:
        FailedToDisengageGearbox();
        break;
    case PowertrainStatus::WaitingForAuxiliaryClutchEngagement:
        FailedToEngageAuxiliaryClutch();
        break;
    case PowertrainStatus::WaitingForAuxiliaryClutchDisengagement:
        FailedToDisengageAuxiliaryClutch();
        break;
    case PowertrainStatus::WaitingForElectricMachine:
        // Failed due to an Electric Machine control fault, which the ESIU will raise an errors about
        break;
    case PowertrainStatus::WaitingForThrottleRamp:
    case PowertrainStatus::Invalid:
    case PowertrainStatus::Ready:
        // Should never happen..
        _DEBUG_ASSERT_( false );
        break;
    }
}

void Transition::StartTransitionFailedTimer( HamJet::RTE::Timing::ExpiryTimer& timer, PowertrainStatus handoverStatus )
{
    static_assert( decltype( GearChangeWaitTime() )::Scale == 1000, "Invalid assumption about GearChangeWaitTime type" );
    static_assert( decltype( AuxiliaryClutchChangeWaitTime() )::Scale == 1000, "Invalid assumption about GearChangeWaitTime type" );
    static_assert( decltype( PropulsionControlParameters::HybridTransitionUpdateOutputsGiveUpTime() )::Scale == 1000, "Invalid assumption about HybridTransitionUpdateOutputsGiveUpTime type" );
    static_assert( decltype( PropulsionControlParameters::ThrottleRampTime() )::Scale == 1000, "Invalid assumption about ThrottleRampTime type" );

    static const uint32_t rampTimeGrace = 1'000;

    switch ( handoverStatus )
    {
    case PowertrainStatus::WaitingForGearboxDisengagement:
    case PowertrainStatus::WaitingForGearboxEngagement:
        timer.Start( GearChangeWaitTime() );
        break;
    case PowertrainStatus::WaitingForAuxiliaryClutchDisengagement:
    case PowertrainStatus::WaitingForAuxiliaryClutchEngagement:
        timer.Start( AuxiliaryClutchChangeWaitTime() );
        break;
    case PowertrainStatus::WaitingForElectricMachine:
        timer.Start( PropulsionControlParameters::HybridTransitionUpdateOutputsGiveUpTime() );
        break;
    case PowertrainStatus::WaitingForThrottleRamp:
        // ThrottleRampTime is the time to ramp from idle to max, so we should never take longer than that to ramp up/down,
        // but add a little grace just in case.
        timer.Start( PropulsionControlParameters::ThrottleRampTime() + rampTimeGrace );
        break;
    case PowertrainStatus::Ready:
        // We shouldn't need a Give up time here, but set one anyway to prevent a mismatch in logic
        // between UpdateOutputs and IsComplete methods from leading to a transition getting stuck indefinitely
        timer.Start( PropulsionControlParameters::HybridTransitionUpdateOutputsGiveUpTime() );
        break;
    case PowertrainStatus::Invalid:
    default:
        // Something is wrong. Expire the timer NOW to cancel any ongoing transition
        timer.Start( 0 );
        _DEBUG_ASSERT_( false );
        break;
    }
}

TimeInterval Transition::GearChangeWaitTime()
{
    // The default should never be used as we have a parameter check that this is InRange for hybrids
    constexpr auto defaultGearChangeWaitTime = Convert::ConstantTo<HJTypes::TimeInterval>( 3 );
    auto gearChangeWaitTime = Utilities::InRangeValueOrFallback( PropulsionControlParameters::HybridTransitionGearChangeWaitTime(),
                                                                 defaultGearChangeWaitTime );
    return gearChangeWaitTime + _GearChangeGraceTime;
}

TimeInterval Transition::AuxiliaryClutchChangeWaitTime()
{
    // We rely on the parameter check to ensure that the parameter is set if the auxiliary clutch is fitted
    // If the parameter is out of range, we assume no auxiliary clutch and return 0
    constexpr auto defaultAuxiliaryClutchChangeWaitTime = Zero<HJTypes::TimeInterval>;
    auto gearChangeWaitTime = Utilities::InRangeValueOrFallback( PropulsionControlParameters::HybridTransitionAuxiliaryClutchChangeWaitTime(),
                                                                 defaultAuxiliaryClutchChangeWaitTime );
    return gearChangeWaitTime + _GearChangeGraceTime;
}

JetShaftRPM Transition::MaximumUnmatchedHandoverRPM()
{
    // Limit the transition RPM to the At-Speed threshold
    JetShaftRPM atSpeedThrottleThresholdRPM{ RPM::Maximum };
    if ( IsInRange( PropulsionControlParameters::AtSpeedThrottleThreshold() ) )
    {
        atSpeedThrottleThresholdRPM = JetMechanics::ThrottleOutputToShaftRPMLinear( PropulsionControlParameters::AtSpeedThrottleThreshold() );
    }

    return atSpeedThrottleThresholdRPM;
}

