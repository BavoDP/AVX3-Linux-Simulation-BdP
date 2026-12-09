/// Interface to the Output Controller implementation for Parallel Hybrids.
/// Spawned from the original 'HybridOutputController' implementation.
///

#include "ParallelHybridOutputController.h"

#include "EngineStateManager.h"
#include "FeedbackManager.h"
#include "OperatingConditionManager.h"
#include "PropulsionControlAdjustments.h"
#include "PropulsionControlMeasurements.h"

#include "HamRTime/Utilities/LinearInterpolater1D.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/Convert.h"

#include "Context.h"
#include "LeadershipManager.h"
#include "MuxManager.h"
#include "Utilities.h"

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::RTE::Math;
using namespace HamJet::Models::SystemModels::AVX3;

using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;
using HamJet::Protocols::AVX3Protocol::PROVISIONALThrottleControllerDetails;

// The available Transitions.
// NOTE that these are all static so we can return non-const pointers to them from const functions (which need to be const because
// of reasons). The original implementation of the class (nee HybridOutputController) had them all as static anyway...
NullTransition ParallelHybridOutputController::_nullTransition;
// The Transitions just need versions of the UpdateOutputs family of functions, without the ability to start a ramp.
// Doing this means a bit more typing, however it makes it far easier to audit where ramps are being started and why, via FindAllReferences/grep.
DirectTransition ParallelHybridOutputController::_dieselToGeneration
{
    []( PropulsionControl::ParallelHybridOutput output )
    {
        return Instance().UpdateOutputsGeneration( output, false );
    },
    []( GearboxState shaftEngagement )
    {
        // We allow instant transition to Generation in Neutral... but only if we're actually allowed
        // to be in Generation in Neutral
        return Instance()._powertrain.GenerationIsEngaged() ||
            ( ( shaftEngagement == GearboxState::Neutral ) && PropulsionControlParameters::AllowShaftEngagementControlInGeneration() );
    },
    []()
    {
        // We must already be in Drive or have Shaft Engagement control, but if we are in Gear we need
        // to make sure that if we are using a PTO Clutch for Generation that the engagement isn't inhibited.
        // We also need to check that the Jet Shaft RPM is within the given bounds to engage Generation.
        return ( Instance().PhysicalGearboxInDriveOrGenerationAllowedToEngageDrive() &&
                 Instance().ElectricMachineClutchAbleToEngageIfNeeded() &&
                 Instance().WithinEngageGenerationRPMBounds() );
    },
    Transition::GenerationRequirements
};

DirectTransition ParallelHybridOutputController::_dieselToBoost
{
    []( PropulsionControl::ParallelHybridOutput output )
    {
        return Instance().UpdateOutputsBoost( output, false );
    },
    []( GearboxState shaftEngagement )
    {
        return Instance()._powertrain.BoostIsEngaged() || ( shaftEngagement == GearboxState::Neutral );
    },
    []()
    {
        // PENDING: In future I would expect this to look something more like _dieselToGeneration, however we don't have a customer
        // with Boost with these requirements yet, so the Parameters to enable those checks don't yet exist.
        // For now, just make sure we do the right thing regarding Inhibits:
        return Instance().ElectricMachineClutchAbleToEngageIfNeeded();
    },
    Transition::BoostRequirements
};

DirectTransition ParallelHybridOutputController::_generationToDiesel
{
    []( PropulsionControl::ParallelHybridOutput output )
    {
        return Instance().UpdateOutputsDiesel( output, false );
    },
    []( GearboxState shaftEngagement )
    {
        return Instance()._powertrain.InDieselOnly();
    },
    []()
    {
        // Need to make sure our RPM is in-bounds for Transitions out of Generation:
        // The OR clause is a little defensive - we should never be in generation with an auxiliary clutch
        // and the auxiliary clutch be disengaged. But this has been seen to happen due to obscure bugs.
        // Hopefully all the obscure bugs have been fixed, but just in case, this provides an escape hatch
        // for that case (note that if an auxiliary clutch is NotFitted, the Feedback will always be NotFitted)
        return ( Instance().WithinDisengageGenerationRPMBounds() ||
                ( Instance()._powertrain.ElectricMachineAuxiliaryClutchFeedback() == Discrete::Off ) );
    },
    Transition::NoRequirements
};

DirectTransition ParallelHybridOutputController::_generationToBoost
{
    []( PropulsionControl::ParallelHybridOutput output )
    {
        return Instance().UpdateOutputsBoost( output, false );
    },
    []( GearboxState shaftEngagement )
    {
        return Instance()._powertrain.BoostIsEngaged() || ( shaftEngagement == GearboxState::Neutral );
    },
    []()
    {
        // Need to make sure our RPM is in-bounds for Transitions out of Generation:
        // The OR clause is a little defensive - we should never be in generation with an auxiliary clutch
        // and the auxiliary clutch be disengaged. But this has been seen to happen due to obscure bugs.
        // Hopefully all the obscure bugs have been fixed, but just in case, this provides an escape hatch
        // for that case (note that if an auxiliary clutch is NotFitted, the Feedback will always be NotFitted)
        return ( Instance().WithinDisengageGenerationRPMBounds() ||
                ( Instance()._powertrain.ElectricMachineAuxiliaryClutchFeedback() == Discrete::Off ) );
    },
    Transition::GenerationAndBoostRequirements
};

DirectTransition ParallelHybridOutputController::_boostToDiesel
{
    []( PropulsionControl::ParallelHybridOutput output )
    {
        return Instance().UpdateOutputsDiesel( output, false );
    },
    []( GearboxState shaftEngagement )
    {
        return Instance()._powertrain.InDieselOnly();
    },
    nullptr,
    Transition::NoRequirements
};

DirectTransition ParallelHybridOutputController::_boostToGeneration
{
    []( PropulsionControl::ParallelHybridOutput output )
    {
        return Instance().UpdateOutputsGeneration( output, false );
    },
    []( GearboxState shaftEngagement )
    {
        return Instance()._powertrain.GenerationIsEngaged() || ( shaftEngagement == GearboxState::Neutral );
    },
    []()
    {
        // We must already be in Drive or have Shaft Engagement control, if we have an Aux Clutch it should already be engaged,
        // so we don't need to check the Inhibit the same as we do when coming from Diesel.
        // We also need to check that the Jet Shaft RPM is within the given bounds to engage Generation.
        return ( Instance().PhysicalGearboxInDriveOrGenerationAllowedToEngageDrive() &&
                 Instance().WithinEngageGenerationRPMBounds() );
    },
    Transition::GenerationAndBoostRequirements
};

FailsafeToDieselTransition ParallelHybridOutputController::_failsafeToDiesel
{
    []()
    {
        // All transmissions and clutches must be disengaged
        const auto& powertrain = Instance()._powertrain;
        return ( !powertrain.ElectricTransmissionIsEngaged() && !powertrain.GenerationIsEngaged() && !powertrain.BoostIsEngaged() );
    }
};

ToFailsafeTransition ParallelHybridOutputController::_directlyToFailsafe;
ElectricToDieselGenerationOrBoostTransition ParallelHybridOutputController::_electricToDiesel(
    ElectricToDieselGenerationOrBoostTransition::ShaftEngagementStrategy::TorqueMatch,
    nullptr, nullptr, nullptr,
    Transition::ElectricToDieselRequirements );
ElectricToDieselGenerationOrBoostTransition ParallelHybridOutputController::_electricToDieselUnmatched(
    ElectricToDieselGenerationOrBoostTransition::ShaftEngagementStrategy::Unmatched,
    nullptr, nullptr, nullptr,
    Transition::ElectricToDieselUnmatchedRequirements );
ElectricToDieselGenerationOrBoostTransition ParallelHybridOutputController::_electricToDieselForceNeutral(
    ElectricToDieselGenerationOrBoostTransition::ShaftEngagementStrategy::ForceNeutral,
    nullptr, nullptr, nullptr,
    Transition::ElectricToDieselUnmatchedRequirements );

ElectricToDieselGenerationOrBoostTransition ParallelHybridOutputController::_electricToGeneration
{
    ElectricToDieselGenerationOrBoostTransition::ShaftEngagementStrategy::TorqueMatch,
    []( PropulsionControl::ParallelHybridOutput output )
    {
        return Instance().UpdateOutputsGeneration( output, false );
    },
    []( GearboxState shaftEngagement )
    {
        return Instance()._powertrain.GenerationIsEngaged() || ( shaftEngagement == GearboxState::Neutral );
    },
    []()
    {
        return Instance().ElectricToGenerationSpecialRequirementsAreMet();
    },
    Transition::ElectricToGenerationRequirements
};

ElectricToDieselGenerationOrBoostTransition ParallelHybridOutputController::_electricToGenerationUnmatched
{
    ElectricToDieselGenerationOrBoostTransition::ShaftEngagementStrategy::Unmatched,
    []( PropulsionControl::ParallelHybridOutput output )
    {
        return Instance().UpdateOutputsGeneration( output, false );
    },
    []( GearboxState shaftEngagement )
    {
        return Instance()._powertrain.GenerationIsEngaged() || ( shaftEngagement == GearboxState::Neutral );
    },
    []()
    {
        return Instance().ElectricToGenerationSpecialRequirementsAreMet();
    },
    Transition::ElectricToGenerationUnmatchedRequirements
};

ElectricToDieselGenerationOrBoostTransition ParallelHybridOutputController::_electricToBoost
{
    ElectricToDieselGenerationOrBoostTransition::ShaftEngagementStrategy::TorqueMatch,
    []( PropulsionControl::ParallelHybridOutput output )
    {
        return Instance().UpdateOutputsBoost( output, false );
    },
    []( GearboxState shaftEngagement )
    {
        return Instance()._powertrain.BoostIsEngaged() || ( shaftEngagement == GearboxState::Neutral );
    },
    // PENDING: In future I would expect this to look something more like _electricToGeneration, however we don't have a customer
    // with Boost with these requirements yet, so the Parameters to enable those checks don't yet exist.
    nullptr,
    Transition::ElectricToBoostRequirements
};

DieselToElectricTransition ParallelHybridOutputController::_dieselToElectric( true );
DieselToElectricTransition ParallelHybridOutputController::_dieselToElectricUnmatched( false );
BoostToElectricTransition ParallelHybridOutputController::_boostToElectric;

GenerationToElectricTransition ParallelHybridOutputController::_generationToElectric
{
    true,
    []()
    {
        return Instance().GenerationToElectricTransitionSpecialRequirementsAreMet();
    }
};

GenerationToElectricTransition ParallelHybridOutputController::_generationToElectricUnmatched
{
    false,
    []()
    {
        return Instance().GenerationToElectricTransitionSpecialRequirementsAreMet();
    }
};

ParallelHybridOutputController::ParallelHybridOutputController() :
    _powerModeSTM( *this ),
    _mode( PropulsionLineMode::Unknown ),
    _startOutputThrottleRampNextUpdate( false ),
    _pactiveTransition( nullptr ),
    _powertrain{ PropulsionControlParameters::ElectricMachineCoupling() },
    // Automatic engine Stop should be primed on start-up:
    _automaticEngineStopIsPending( true ),
    _maximumGenerationPowerRPM( HJTypes::RPM::NotFitted ),
    _pelectricMachineInterface( nullptr ),
    _electricMachineGearboxInterlock( false ),
    _electricMachineIsInLocal( false ),
    _shaftEngagementOutput( GearboxState::Unknown ),
    _haveBeenInElectricSinceLeftStopped( false )
{
    {
        auto rampTime = PropulsionControlParameters::ThrottleRampTime();
        _outputThrottle.SetMaxRampTime( rampTime, ExpectedUpdatePeriod );
    }
    bool parametersValid = InitialisePowerCurve( _generationPowerCurve, PropulsionControlParameters::GenerationPowerCurve );
    parametersValid = InitialisePowerCurve( _highSpeedBoostPowerCurve, PropulsionControlParameters::HighSpeedBoostPowerCurve ) && parametersValid;
    parametersValid = InitialisePowerCurve( _allSpeedBoostPowerCurve, PropulsionControlParameters::AllSpeedBoostPowerCurve ) && parametersValid;

    {
        Point2D maxGenerationPoint;
        if ( _generationPowerCurve.FindMaximumYPoint( maxGenerationPoint ) == ErrorOK )
        {
            _maximumGenerationPowerRPM = HJTypes::RPM::FromConstant( maxGenerationPoint.X );
        }
    }

    // No need to check parameters here - passing an out-of range value will result in ramping being disabled
    _powertrain.UpdateEngineStartThrottleRampTime( PropulsionControlParameters::AutomaticEngineStartThrottleRampTime(),
                                                   ExpectedUpdatePeriod,
                                                   PropulsionControlParameters::IdleRPM(),
                                                   PropulsionControlParameters::MaximumElectricOnlyRPM() );

    _dieselToElectric.UpdateHandoverThrottleRampTime( PropulsionControlParameters::ThrottleRampTime(),
                                                      ExpectedUpdatePeriod,
                                                      PropulsionControlParameters::IdleRPM(),
                                                      PropulsionControlParameters::MaximumRPM() );

    _boostToElectric.UpdateHandoverThrottleRampTime( PropulsionControlParameters::ThrottleRampTime(),
                                                     ExpectedUpdatePeriod,
                                                     PropulsionControlParameters::IdleRPM(),
                                                     PropulsionControlParameters::MaximumRPM() );

    _generationToElectric.UpdateHandoverThrottleRampTime( PropulsionControlParameters::ThrottleRampTime(),
                                                          ExpectedUpdatePeriod,
                                                          PropulsionControlParameters::IdleRPM(),
                                                          PropulsionControlParameters::MaximumRPM() );


    Debug::WriteLineIf( _Trace, "%s: Status = %d", __FUNCTION__, parametersValid ? "ErrorOK" : "ErrorInvalid" );

    // This will call the HandlePowerModeSTMStateChanged and kick off the first Transition.
    // This is technically going to be accessing the this pointer before the constructor has finished,
    // which means HandlePowerModeSTMStateChanged cannot call-out to PowertrainOutput::Controller().
    // As we have nothing else to initialise (or any destructors that need calling) after this point,
    // this is "as good as" coming back and calling this immediately post-construction.
    _powerModeSTM.Start();
}

void ParallelHybridOutputController::Start()
{
    _powerModeSTM.Start();
}

void ParallelHybridOutputController::HandleMeasurementsUpdated() /*override*/
{
    _powertrain.ConfigureInternalCombustionThrottleControl( PropulsionControlMeasurements::ThrottleControllerMaximumTotalContribution(),
                                                            ExpectedUpdatePeriod,
                                                            PropulsionControlMeasurements::ThrottleControllerProportionalGain(),
                                                            PropulsionControlMeasurements::ThrottleControllerIntegralGain(),
                                                            PropulsionControlMeasurements::ThrottleControllerAntiWindup() );
}

void ParallelHybridOutputController::Update( Protected<LinearThrottle> throttleOutput,
                                             Protected<JetShaftRPM> shaftSpeedOutput,
                                             PropulsionLineMode mode,
                                             GearboxState shaftEngagementOutput,
                                             ZeroThrustElectricStop::AtZeroThrust atZeroThrust,
                                             bool isExpectedUpdate ) /*override*/
{
    if ( !isExpectedUpdate )
    {
        // Due to the ramps and controllers in the Powertrain, we can only Update our Outputs at the constant `ExpectedUpdatePeriod`.
        // Discarding all other Updates can result in a little bit of lag, but the alternative is a little bit more involved.
        // This is expected to be a temporary mitigation (20/7/2023 - TS).
        // http://hamctl/trac/ticket/8692
        return;
    }

    const PropulsionControl::ParallelHybridOutput output
    {
        throttleOutput, shaftSpeedOutput, shaftEngagementOutput
    };

    _zeroThrustElectricStop.Update( atZeroThrust,
                                    PropulsionControlParameters::ZeroThrustElectricStopDelay(),
                                    PropulsionControlParameters::CheckEngineStateDelay() );

    _mode = mode;

    const auto vesselPowerMode = VesselPowerMode();

    if ( vesselPowerMode == VesselPowerMode::Electric ||
         vesselPowerMode == VesselPowerMode::ElectricOrDieselOrBoost ||
         vesselPowerMode == VesselPowerMode::ElectricOrGenerationOrBoost )
    {
        _haveBeenInElectricSinceLeftStopped = true;
    }

    // Update the mode STM. This may trigger a transition to start
    _powerModeSTM.Update( throttleOutput.Ideal, vesselPowerMode, VesselPowerModeSequence(), _mode,
                          ( _pactiveTransition != nullptr ), PowerModeIsLocked(), InHybridAutomatic() );

    // Do this first so the Powertrain has this available if it needs it.
    // It's perfectly safe to pass out of range values here (it will just not use closed loop control).
    // So no need to check here.
    _powertrain.UpdateInternalCombustionFeedback( EngineRPM{ EngineStateManager::ECUBasedEngineRPM() } );
    _powertrain.UpdateJetShaftFeedback( FeedbackManager::IndicationJetShaftSpeed() );


    {
        // We enforce the requirement that the first engine start is done by the Operator by making sure that the first
        // engine stop is done by us (on going to Electric). This means that if the Operator starts and then stops the Engines
        // by themselves, we won't automatically re-start them on going from E->D.
        // This means that if done at speed and we can't auto-start, we will fail immediately instead.
        // We also don't allow engine start under any circumstance until we've seen a Vessel Power Mode of Electric or Automatic.
        // This is to prevent unexpectedly starting the engine on AVX power-up or leaving Stopped.
        // See http://hamctl/trac/ticket/8661
        bool canStartEngine = _haveBeenInElectricSinceLeftStopped &&
                              ( IsInRange( PropulsionControlParameters::AutomaticEngineStartGiveUpTime() ) &&
                              ( EngineStateManager::AttemptedEngineStopAtLeastOnce() ||
                                !PropulsionControlParameters::RequireFirstEngineStartByOperator() ) );
        _powertrain.SetEngineStartAllowed( canStartEngine );
    }


    // Now step the transition if one is active (it may have just started).
    StepTransitionIfActive( output );

    _shaftEngagementOutput = output.ShaftEngagement;

    // Update the outputs if a transition is not active
    // We check this after calling StepTransitionIfActive as a transition may just have completed
    if ( _pactiveTransition == nullptr )
    {
        if ( ElectricMachineDroppedOutOfElectric() )
        {
            // If we're in Electric mode, but the EM is no longer in RPM mode, we need to get out of the mode now to restore propulsion!
            // For all other modes, we remain in the current mode even if the EM unexpectedly changes to a different mode -
            // an Alarm will be triggered by the ESIU, and we'll and let the user decide what to do
            // Reset the STM and let it sort itself out.
            // Note that from here a Graceful Failure to get back into Diesel will be escalated into a transition to Failsafe.
            _powerModeSTM.ResetToDiesel();
        }
        else
        {
            UpdateOutputs( output );
        }
    }
}

void ParallelHybridOutputController::HandlePowerModeSTMStateChanged( PropulsionLinePowerMode previous, PropulsionLinePowerMode current )
{
    Trace::WriteLineIf( _Trace, "%s: %s -> %s", __FUNCTION__, ToString( previous ), ToString( current ) );

    if ( _powerModeSTM.InTransitioning() )
    {
        Transition* ptransition = GetTransition( previous, current );
        if ( ptransition != nullptr )
        {
            EndActiveTransition();
            // Make sure that if we were already ramping that we start a new ramp on ending this transition:
            _startOutputThrottleRampNextUpdate = false;
            _outputThrottle.CancelRamp();
            _pactiveTransition = ptransition;
            Trace::WriteLineIf( _Trace, "%s: Start transition (%s -> %s)", __FUNCTION__, ToString( previous ), ToString( current ) );
            _pactiveTransition->Start();
        }
        else
        {
            _DEBUG_ASSERT_INFO_( false, "Attempted an unimplemented transition" );
            _powerModeSTM.ForceFailsafe();
        }
    }
}

void ParallelHybridOutputController::HandlePropulsionLineModeUpdated( PropulsionLine& propulsionLine, const SourceEvents& eventFlags )
{
    // Synchronise the Power Mode with the Node that's Leading OR that actually has the Mux! (Mux should follow P-Line Leadership)
    // This way if we're in an unresolvable Active-Standdown situation the PCU/CCU without the mux (and therefore without actual P-Line control)
    // will Synchronise itself.
    // Ignore anything not for THIS Propulsion-Line...
    if ( ( Context::PropulsionLineCount() > 1 ) &&
         ( propulsionLine.BoundLocation() != Context::PropulsionLineLocation() ) )
    {
        return;
    }
    // Only interested in Updates (ignore Expiries)
    if ( const auto peerMode = propulsionLine.PowerMode().Latched();
        peerMode.has_value() && eventFlags.LatchedSourceUpdated &&
        ( !LeadershipManager::IsLeading( AVX3Types::Group::PropulsionLine ) || !MuxManager::HaveMux() ) )
    {
        if ( peerMode.value() == _powerModeSTM.Mode() )
        {
            // I agree with the Active node, everything is awesome
        }
        else
        {
            switch ( peerMode.value() )
            {
            case PropulsionLinePowerMode::Diesel:
                _powerModeSTM.ForceDiesel();
                break;
            case PropulsionLinePowerMode::Electric:
                _powerModeSTM.ForceElectric();
                break;
            case PropulsionLinePowerMode::Generation:
                _powerModeSTM.ForceGeneration();
                break;
            case PropulsionLinePowerMode::Boost:
                _powerModeSTM.ForceBoost();
                break;
            // Transitions involve a lot of internal state - we can't just force the mode and expect it to do the right thing
            // If we're here then we just woke up or were otherwise out of sync with our peer, so we don't know what mode to start the transition from.
            // Go to failsafe. In most cases, once the transition is complete we'll sync to the peer stay in sync after that
            case PropulsionLinePowerMode::EngagingDiesel:
            case PropulsionLinePowerMode::EngagingElectric:
            case PropulsionLinePowerMode::EngagingGeneration:
            case PropulsionLinePowerMode::EngagingBoost:
            case PropulsionLinePowerMode::EngagingFailsafe:
            case PropulsionLinePowerMode::Invalid:
            case PropulsionLinePowerMode::Failsafe:
            default:
                _powerModeSTM.ForceFailsafe();
                break;
            }
            // Cancel any active transition - we're in a definite state now
            EndActiveTransition();
        }
    }

}

void ParallelHybridOutputController::HandleElectricMachineFeedbackUpdated( ElectricMachineInterface& owner, const SourceEvents& eventFlags )
{
    // Only interested in Updates (ignore Expiries) - LATCH to the first 'Updated' one we see
    // PENDING - There's no latching happening here! We *always* take the last updated one. This is ok
    // currently as there is only one, but that might not always be the case!
    if ( eventFlags.LatchedSourceUpdated )
    {
        // The Source Manager does update this when not Operational: "so that we can command ShaftEngagement for JetSetup".
        // So no DEBUG_ASSERT here.
        _pelectricMachineInterface = &owner;
    }
    // PENDING - This is called whatever the Operating Condition. Should we be checking for Operational here?

    // Handle updates and expiries from the latched interface:
    const bool electricMachineWasInLocal = _electricMachineIsInLocal;
    if ( _pelectricMachineInterface != nullptr )
    {
        _powertrain.UpdateElectricMachineFeedback( _pelectricMachineInterface->ModeFeedback().Value( ElectricMachineMode::Unknown ),
                                                   _pelectricMachineInterface->RPMFeedback().Value( RPMBipolar::Error ),
                                                   _pelectricMachineInterface->TorqueFeedback().Value( TorqueBipolar::Error ),
                                                   _pelectricMachineInterface->PowerFeedback().Value( PowerUltraHighBipolar::Error ) );
        _electricMachineGearboxInterlock = _pelectricMachineInterface->GearboxInterlock().Value( false );
        _electricMachineIsInLocal = _pelectricMachineInterface->InLocal().Value( false );
    }
    else
    {
        _powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::Unknown,
                                                   RPMBipolar::Error,
                                                   TorqueBipolar::Error,
                                                   PowerUltraHighBipolar::Error );
        _electricMachineGearboxInterlock = false;
        _electricMachineIsInLocal = false;
    }

    if ( electricMachineWasInLocal != _electricMachineIsInLocal )
    {
        ElectricMachineIsInLocalChanged();
    }
}

void ParallelHybridOutputController::HandleStoppedActive()
{
    _haveBeenInElectricSinceLeftStopped = false;
}

UpcomingEvent ParallelHybridOutputController::UpcomingEvent() const /*override*/
{
    auto ConvertMillisecondsToTimeIntervalCoarse = []( uint32_t milliseconds ) -> TimeIntervalShorter
    {
        static_assert( TimeIntervalShorter::Minimum == TimeIntervalShorter::FromConstant( 0 ),
                       "The below code assumes an unsigned type" );
        // If it fails to convert then it must be OutOfRangeHigh, as there is no possibility of OutOfRangeLow, and no other
        // special values encoded in a uint32_t. This depends on it not being clamped to range.
        const auto result = Convert::FractionTo<TimeIntervalShorter>( milliseconds, 1000, false );
        if ( !IsInRange( result ) )
        {
            return TimeIntervalShorter::OutOfRangeHigh;
        }
        else
        {
            return result;
        }
    };

    // Cases where one event is shadowed by another will hopefully be rare, but order these by priority.
    // PENDING: What should be the priority?
    if ( _automaticEngineStopTimer.IsActive() )
    {
        // Waiting to Stop Engine
        return { PropulsionLineEvent::EngineStop, ConvertMillisecondsToTimeIntervalCoarse( _automaticEngineStopTimer.Remaining() ) };
    }
    else if ( !EngineStateManager::EngineIgnitionRelayIsActive() )
    {
        // Actually in the process of Stopping the Engine
        return { PropulsionLineEvent::EngineStop, TimeIntervalShorter::FromConstant( 0 ) };
    }
    // PENDING: I thought using the Engine Stagger Delay as a timer for Engine Start event would be nice but have realised that
    // it's hard due to it sitting as private state in two Transitions. It will be possible if we want it, but given that most vessels won't have a
    // stagger delay, is it worth doing? We can try the first cut with just the Event (no countdown) by inspecting the pin itself.
    else if ( EngineStateManager::EngineStartRelayIsActive() )
    {
        // Actually in the process of Starting the Engine
        return { PropulsionLineEvent::EngineStart, TimeIntervalShorter::FromConstant( 0 ) };
    }
    else if ( const auto timeRemaining = _zeroThrustElectricStop.TimeRemaining();
              timeRemaining.has_value() )
    {
        // Waiting for ZTES
        return { PropulsionLineEvent::ZeroThrustElectricStop, ConvertMillisecondsToTimeIntervalCoarse( timeRemaining.value() ) };
    }
    // PENDING: Some sensible RPM constant:
    else if ( _zeroThrustElectricStop.IsActive() &&
              ( _powertrain.JetShaftEquivalentElectricMachineRPMFeedback().Value > RPMBipolar::FromConstant( 10 ) ) )
    {
        // Actually spinning down
        return { PropulsionLineEvent::ZeroThrustElectricStop, TimeIntervalShorter::FromConstant( 0 ) };
    }
    else
    {
        // No Event
        return {};
    }
}

JetShaftRPM ParallelHybridOutputController::ThrottleOutputToShaftRPM( LinearThrottle throttle ) const
{
    // PENDING: Ticket:8699
    //          This was moved from PropulsionOutputController and kept functionally identical in order to avoid regression.
    //          It is very likley this could be rewritten specific to the ParallelHybridOutputController.

    // Use parallel hybrid electric-specific RPM ranges if available.
    return ( IsInElectric() &&
             IsInRange( PropulsionControlParameters::IdleElectricRPM() ) &&
             IsInRange( PropulsionControlParameters::MaximumElectricOnlyRPM() ) )
               ? JetMechanics::ThrottleOutputToElectricModeShaftRPM( throttle )
               : JetMechanics::ThrottleOutputToShaftRPMLinear( throttle );
}

// PENDING: Ticket:9907
//LinearThrottle ParallelHybridOutputController::ShaftRPMToThrottleOutput( JetShaftRPM shaftSpeed ) const

bool ParallelHybridOutputController::DieselIsAvailable() const /*override*/
{
    return TransitionIsAvailable( PropulsionLinePowerMode::Diesel );
}

bool ParallelHybridOutputController::ElectricIsAvailable() const /*override*/
{
    return !ElectricMachineDroppedOutOfElectric() &&
           TransitionIsAvailable( PropulsionLinePowerMode::Electric );
}

bool ParallelHybridOutputController::GenerationIsAvailable() const /*override*/
{
    // For generation to be available, the power curve must be initialised OR
    // we don't control the power in generation mode
    return ( ( _generationPowerCurve.IsInitialised() || !PropulsionControlParameters::GenerationPowerControlIsFitted() ) &&
             TransitionIsAvailable( PropulsionLinePowerMode::Generation ) );
}

bool ParallelHybridOutputController::BoostIsAvailable() const /*override*/
{
    // Only the All Speed Boost curve must be set.
    // If the High Speed Boost curve is not set, the All Speed Boost curve will be used as a fall-back in Automatic.
    return ( _allSpeedBoostPowerCurve.IsInitialised() &&
             TransitionIsAvailable( PropulsionLinePowerMode::Boost ) );
}

bool ParallelHybridOutputController::AllowGearShiftAtSpeed() const /*override*/
{
    return ( ( _pactiveTransition != nullptr ) &&
             ( _pactiveTransition->Requirements.Control.IgnoreShiftInhibitsAtSpeed == Transition::IgnoreShiftInhibitsIfAtSpeed::Yes ) &&
             PropulsionControlParameters::AllowHybridModeTransitionsAtSpeed() );
}

bool ParallelHybridOutputController::ThrottleIsUnderElectricControl() const /*override*/
{
    // Can't just check the Electric Transmission as we also want to be "under electric control" when torque matching with the gearbox disengaged.
    // So deduce this from the actual feedback directly.
    return ( ( GearboxManager::Gear() == GearboxState::Neutral ) &&
             ( ( _powertrain.ElectricMachineModeFeedback() == ElectricMachineMode::RPM ||
                 ( _powertrain.ElectricMachineModeFeedback() == ElectricMachineMode::Torque ) ) ) );
}

bool ParallelHybridOutputController::ForceEngineIdleOnEntryToBackupOrLocal() const
{
    // Even if the "Force Engine Idle On Entry To Backup Or Local" Parameter is false, a Parallel Hybrid will always need to
    // force idle when entering backup in Electric: It will automatically transition to Diesel, so this means we don't rev the engine,
    // even if we were at a high RPM in Electric.
    // Because this will be checked in HandlePropulsionLineModeSTMChanged, which occurrs before our next Update which will force the Hybrid Mode
    // to Diesel/Failsafe, there's no race condition that needs taking care of here.
    return ThrottleIsUnderElectricControl();
}

bool ParallelHybridOutputController::InternalCombustionAndElectricMachineRPMControlConflictIsPresent() const
{
    // Just what it says on the tin, there's a conflict if both are attempting to control Shaft RPM at the same time:
    return ( _powertrain.InternalCombustionIsControllingShaftRPM() &&
             _powertrain.ElectricMachineIsControllingShaftRPM() );
}

Signal ParallelHybridOutputController::ThrottleFeedback() const /*override*/
{
    Signal throttleFeedback = HJTypes::Signal::Error;

    if ( ThrottleIsUnderElectricControl() )
    {
        // Use electric RPM
        JetShaftRPM electricMachineRPMAtJetShaft{ _powertrain.JetShaftEquivalentElectricMachineRPMFeedback().AbsoluteValue() };
        throttleFeedback = JetMechanics::ShaftRPMToElectricOnlyFeedback( electricMachineRPMAtJetShaft );
    }
    else
    {
        // Use actual Diesel RPM if available, otherwise fall back to the
        // expected RPM based on the throttle feedback
        EngineRPM engineRPM{ EngineStateManager::ECUBasedEngineRPM() };
        JetShaftRPM jetShaftRPM = IsInRange( engineRPM.Value ) ? GearboxMechanics::JetShaftFromInputShaftRPM( engineRPM, GearboxManager::Gear() )
            : FeedbackManager::ExpectedDieselJetShaftRPM();
        throttleFeedback = JetMechanics::ShaftRPMToFeedbackLinear( jetShaftRPM );
    }
    return throttleFeedback;
}


std::optional<PROVISIONALThrottleControllerDetails> ParallelHybridOutputController::ThrottleControllerDetails() const /*override*/
{
    PROVISIONALThrottleControllerDetails result{ _powertrain.InternalCombustion().TotalContribution(),
                                                 _powertrain.InternalCombustion().RPMDemand(),
                                                 _powertrain.InternalCombustion().RPMError(),
                                                 _powertrain.InternalCombustion().ProportionalTerm(),
                                                 _powertrain.InternalCombustion().IntegralTerm() };
    return result;
}

bool ParallelHybridOutputController::GearboxShiftInhibit( GearboxState toState ) const /*override*/
{
    if ( !IsValid( toState ) )
    {
        return false;
    }
    bool shiftInhibited = false;

    if ( ( toState != GearboxState::Neutral ) && _electricMachineGearboxInterlock )
    {
        // Inhibited by the electric machine interlock
        // Note that when this method is called with GearboxState::Unknown (i.e. to populate the
        // "Shift Is Inhibited" field of the PropulsionLineStatus message) this will return
        // true even if we're in Drive or Backflush, in which case a shift to Neutral isn't actually
        // inhibited. However the system is going to get us out of gear ASAP, and once that happens
        // further shifts will be inhibited, so it's not too much of a lie to report shift inhibited in that case.
        shiftInhibited = true;
    }
    else if ( ( ( toState == GearboxState::Drive ) || ( toState == GearboxState::Backflush ) ) &&
              _powertrain.GearboxEngageInhibit() )
    {
        // Engage Inhibited by the Powertrain (due to the Electric Machine/Jet Shaft state)
        // This never makes it into the "Shift Is Inhibited" field of the PropulsionLineStatus message,
        // it is just to protect against an edge case where we need to prevent gearbox engagement due to a fault in the
        // electrical system.
        shiftInhibited = true;
    }
    else if ( ( ( PowerMode() == PropulsionLinePowerMode::Generation ) ||
                ( PowerMode() == PropulsionLinePowerMode::EngagingGeneration ) ) &&
              !PropulsionControlParameters::AllowShaftEngagementControlInGeneration() )
    {
        // In Generation, and gear shifts in Generation are not allowed
        shiftInhibited = true;
    }
    return shiftInhibited;
}

HJTypes::RPM ParallelHybridOutputController::PropulsionRPMFeedback() const
{
    return EngineStateManager::ECUBasedEngineRPM();
}

GearboxState ParallelHybridOutputController::ShaftEngagementFeedback() const /*override*/
{
    // Note: the Demand Controllers follow this Feedback when inactive, which means that when the Propulsion-Line switches Mode
    // (eg to Backup) then the Demand will be set up such that the Physical Gearbox will always remain in the same state,
    // which is in general what we want to happen.
    // However, when we switch to Backup or Local from Remote, we force a transition to Diesel.
    // If we are in Electric when that happens, the Gearbox will be in Neutral but this ShaftEngagementFeedback will be in Drive!
    // So to maintain the requirement of not causing any change to the Physical Gearbox state, we will Force Neutral in this case.

    // Our internal feedback is only Unknown before Update has been called - in
    // this case we're not driving the machine so just report the physical gearbox
    auto feedback = _powertrain.ShaftEngagementFeedback();
    return ( feedback == GearboxState::Unknown ) ? GearboxManager::Gear() : feedback;
}

bool ParallelHybridOutputController::IsForcingNeutral() /*override*/
{
    const bool forcingNeutral = _powertrain.IsForcingNeutral();
    Trace::WriteLineIf( _Trace && forcingNeutral, "%s: Forcing Neutral", __FUNCTION__ );
    return forcingNeutral;
}

bool AVX3::ParallelHybridOutputController::IsRequestingThrottleShutdown()
{
    const auto mode = _powerModeSTM.Mode();
    // PENDING - This is equivalent to the behaviour when PropulsionOutputController checked PowerMode() directly.
    //           Do we need to set a flag whenever the STM transitions passes failsafe to avoid missing throttle shutdown
    //           like in the ElectricOnlyOutputController? If all Output Controllers require this behaviour,
    //           the mechanism could be built in to the base class.
    return ( mode == PropulsionLinePowerMode::Failsafe ) ||
           ( mode == PropulsionLinePowerMode::EngagingFailsafe );
}

bool ParallelHybridOutputController::ExpectJetShaftRotation() const /*override*/
{
    auto shaftEngagement = ShaftEngagementFeedback();
    bool shaftIsEngaged = ( shaftEngagement == GearboxState::Drive ) ||
        ( shaftEngagement == GearboxState::Backflush );
    bool unmatchedTransferInProgress = ( ( _pactiveTransition != nullptr ) &&
                                         ( _pactiveTransition->Requirements.Control.TorqueControl == Transition::TorqueControl::No ) );
    // In most cases, the shaft-engagement feedback will be Neutral when the aux clutch is disengaged,
    // however while disengaging it is possible for the Shaft Engagement to still be Drive but the RPM have already dropped
    // as the clutch disengages.
    // If no aux clutch is fitted this will always be false.
    bool disengagingAuxClutch = shaftIsEngaged &&
                                ( PowerMode() == PropulsionLinePowerMode::Electric ) &&
                                ( _powertrain.ElectricMachineAuxiliaryClutchOutput() == Discrete::Off );

    // Note we don't check _zeroThrustElectricStop.HasBeenActiveRecently here,
    // the same as we don't apply a timer on the shaft engagement changing to Drive -
    // we expect that callers will apply their own timer based on the appropriate parameter
    return shaftIsEngaged && !_zeroThrustElectricStop.IsActive() && !unmatchedTransferInProgress && !disengagingAuxClutch;
}

bool ParallelHybridOutputController::ExpectForwardJetShaftRotation() const /*override*/
{
    auto shaftEngagement = ShaftEngagementFeedback();
    bool shaftIsEngaged = ( shaftEngagement == GearboxState::Drive );
    bool unmatchedTransferInProgress = ( ( _pactiveTransition != nullptr ) &&
                                         ( _pactiveTransition->Requirements.Control.TorqueControl == Transition::TorqueControl::No ) );
    // In most cases, the shaft-engagement feedback will be Neutral when the aux clutch is disengaged,
    // however while disengaging it is possible for the Shaft Engagement to still be Drive but the RPM have already dropped
    // as the clutch disengages.
    // If no aux clutch is fitted this will always be false.
    bool disengagingAuxClutch = shaftIsEngaged &&
        ( PowerMode() == PropulsionLinePowerMode::Electric ) &&
        ( _powertrain.ElectricMachineAuxiliaryClutchOutput() == Discrete::Off );

    // Note we don't check _zeroThrustElectricStop.HasBeenActiveRecently here,
    // the same as we don't apply a timer on the shaft engagement changing to Drive -
    // we expect that callers will apply their own timer based on the appropriate parameter
    return shaftIsEngaged && !_zeroThrustElectricStop.IsActive() && !unmatchedTransferInProgress && !disengagingAuxClutch;
}

GearboxControlStatus ParallelHybridOutputController::ShaftEngagementControlStatus( HamJet::Types::AVX3Types::PropulsionLineMode mode ) const /*override*/
{
    const bool electricMachineInLocalOK = [this]()
    {
        // Deal with the easy case first:
        if ( !ElectricMachineIsInLocal() )
        {
            return true;
        }
        else if ( _powertrain.HasElectricMachineAuxiliaryClutch() )
        {
            // We are always OK, even when the Electric Machine is in Local, as long as the Aux Clutch is disengaged and we are in Diesel.
            // We can use our Shaft Engagement Demand to control the Main Clutch just like normal.
            // PENDING: If the Aux Clutch *isn't* disengaged, and/or we are in Electric, we may want to allow control based on PropulsionLineMode
            // and some Parameters, so that an operator could use EM Local to engage Electric?
            // http://hamctl/trac/ticket/9018
            return ( ( PowerMode() == PropulsionLinePowerMode::Diesel ) &&
                     ( _powertrain.ElectricMachineAuxiliaryClutchFeedback() == Discrete::Off ) );
        }
        else
        {
            // We have no Auxiliary Clutch, so we can't isolate the powertrain from the Electric Machine.
            // PENDING: We may want to allow control based on PropulsionLineMode and some Parameters, so that an operator could use EM
            // Local to engage Electric? http://hamctl/trac/ticket/9018
            return false;
        }
    }( );

    // No other criteria:
    return electricMachineInLocalOK ? GearboxControlStatus::Available : GearboxControlStatus::ElectricMachineInLocal;
}

void ParallelHybridOutputController::UpdateOutputs( PropulsionControl::ParallelHybridOutput output )
{
    const auto mode = _powerModeSTM.Mode();

    // In failsafe we always want to drive the auxiliary clutch continuously to avoid
    // cases where we get in failsafe due to the aux clutch failing to disengage, then there
    // being no way to try again.
    // It would be nice if we could communicate this via a message in the way we communicate
    // the gearbox and aux clutch Outputs, but the message is full. Another option which would
    // make use of the protocol would be to have GearboxManager set the relevant flag in
    // HandlePowertrainOutputUpdated based off the PropulsionOutputController's PowerMode.
    // However, this would mean making GearboxManager aware of power modes which we'd like to avoid.
    // PENDING: ***NOTE: The message is not full anymore!!! There's a new 'Powertrain Control Output' slow-rate-and-on-change message! ***
    GearboxManager::ForceAuxiliaryClutchContinuousOutput( ( mode == PropulsionLinePowerMode::Failsafe ) ||
                                                          ( mode == PropulsionLinePowerMode::EngagingFailsafe ) );

    switch ( mode )
    {
    case PropulsionLinePowerMode::Electric:
        UpdateOutputsElectric( output, _startOutputThrottleRampNextUpdate );
        break;
    case PropulsionLinePowerMode::Diesel:
        UpdateOutputsDiesel( output, _startOutputThrottleRampNextUpdate );
        break;
    case PropulsionLinePowerMode::Generation:
        UpdateOutputsGeneration( output, _startOutputThrottleRampNextUpdate );
        break;
    case PropulsionLinePowerMode::Boost:
        UpdateOutputsBoost( output, _startOutputThrottleRampNextUpdate );
        break;
    case PropulsionLinePowerMode::Failsafe:
        // Stay disengaged while in Failsafe
        (void)_powertrain.DisengageAllTransmissions();
        break;
    default:
        // Shouldn't happen! Drop to Diesel only
        _DEBUG_ASSERT_( false );
        _powerModeSTM.ForceFailsafe();
        break;
    }

    // The OutputThrottle ramping has a rising edge filter, so if this is true now that we have Updated the ramp will have been started.
    // The ramp will take care of itself until the next time. If we're in Failsafe or otherwise we don't have any ramps to worry about.
    _startOutputThrottleRampNextUpdate = false;
}

PropulsionControl::PowertrainStatus ParallelHybridOutputController::UpdateOutputsElectric( PropulsionControl::ParallelHybridOutput output, bool startRamp )
{
    // Automatic Engine Stop
    {
        // Automatically stop the Engine after the Delay when in Electric, but only once and only if the operator
        // doesn't stop the engine manually first.
        // The Delay can be 0 for no cool-down, and NotFitted for no Automatic Engine Stop.
        const auto delayInSeconds = PropulsionControlParameters::AutomaticEngineStopDelay();
        if ( ( EngineStateManager::EngineIgnitionRelayIsActive() &&
               ( EngineStateManager::ECUBasedEngineState() != EngineStateManager::EngineState::IsRunning ) ) ||
             !IsInRange( delayInSeconds ) )
        {
            _automaticEngineStopIsPending = false;
        }

        if ( _automaticEngineStopIsPending )
        {
            if ( !_automaticEngineStopTimer.IsRunning() )
            {
                _automaticEngineStopTimer.Start( Convert::ToInteger( delayInSeconds, 1000 ) );
            }

            if ( _automaticEngineStopTimer.IsExpired() )
            {
                if ( EngineStateManager::TryToStopEngine() )
                {
                    _automaticEngineStopIsPending = false;
                }
            }
        }
        else
        {
            EngineStateManager::RestoreNormalIgnition();
        }
    }

    const auto throttle = _outputThrottle.UpdateAndGetRampedValue( output.Throttle, startRamp );

    auto electricMachineRPM = JetShaftRPM{ Zero<RPM> };
    // Leave the Electric Machine output at zero when we're told the output is at zero thrust (Zero Speed, Dead Ahead, Idle) to save power.
    // We don't need to check for Neutral here - that is handled by the Electric Transmission
    if ( !_zeroThrustElectricStop.IsActive() )
    {
        electricMachineRPM = output.ElectricModeShaftRPM( throttle );
    }

    const auto inGearRPM = PropulsionControlParameters::JetShaftSpeedThreshold();

    // If we are in Zero Speed Electric Stop, or have recently re-started, tell the powertrain to
    // report Drive if that's what we're demanding, with no check on RPM.
    // We need to do this because if we report the Shaft Engagement feedback as Neutral we will drop out of ZTES,
    // and also incorrectly flash D->N indicators.
    return _powertrain.UpdateElectric( electricMachineRPM, output.ShaftEngagement, inGearRPM, _zeroThrustElectricStop.HasBeenActiveRecently() );
}

PropulsionControl::PowertrainStatus ParallelHybridOutputController::UpdateOutputsDiesel( PropulsionControl::ParallelHybridOutput output, bool startRamp )
{
    ResetAutomaticStopTimers();

    const JetShaftRPM dieselRPM = output.DieselModeShaftRPM( _outputThrottle.UpdateAndGetRampedValue( output.Throttle, startRamp ), true );

    return _powertrain.UpdateDiesel( dieselRPM, output.ShaftEngagement );
}

PropulsionControl::PowertrainStatus ParallelHybridOutputController::UpdateOutputsBoost( PropulsionControl::ParallelHybridOutput output, bool startRamp )
{
    ResetAutomaticStopTimers();

    // Limit to Diesel Only RPM until Boost is actually Engaged, to avoid bringing the throttle up too early when entering Boost.
    const JetShaftRPM boostRPM = output.DieselModeShaftRPM( _outputThrottle.UpdateAndGetRampedValue( output.Throttle, startRamp ),
                                                            !_powertrain.BoostIsEngaged() );

    // PENDING: Ramp the amount of Boost separately too?
    // Use the "All Speed Boost" curve unless we have a High Speed Boost curve and we're in one of the applicable Auto Modes,
    // in which case we must be boosting because we're at a high speed as per the PowerModeSTM.
    bool useHighSpeedBoost = ( _highSpeedBoostPowerCurve.IsInitialised() &&
                               ( ( VesselPowerMode() == VesselPowerMode::ElectricOrDieselOrBoost ) ||
                                 ( VesselPowerMode() == VesselPowerMode::ElectricOrGenerationOrBoost ) ) );

    const PropulsionControl::PowerCurve& powerCurve = useHighSpeedBoost ? _highSpeedBoostPowerCurve : _allSpeedBoostPowerCurve;

    return _powertrain.UpdateBoost( boostRPM, output.ShaftEngagement, powerCurve );
}

PropulsionControl::PowertrainStatus ParallelHybridOutputController::UpdateOutputsGeneration( PropulsionControl::ParallelHybridOutput output, bool startRamp )
{
    ResetAutomaticStopTimers();

    const JetShaftRPM generationRPM = [&]()
    {
        const auto throttle = _outputThrottle.UpdateAndGetRampedValue( output.Throttle, startRamp );
        // Limit to Diesel Only:
        const auto dieselModeShaftRPM = output.DieselModeShaftRPM( throttle, true );
        // Apply the optional Engage Generation RPM Bounds. Checking whether the Generation Clutch is Engaged means this applies during
        // Transitions to Generation as well as (if allowed) going N to D Shaft Engagement while in Generation.
        // Doing it here means that the RPM is bounded before attempting to determine the Generation Power.
        const auto bounds = ( !_powertrain.GenerationIsEngaged() ) ? _powertrain.EngageGenerationJetShaftRPMBounds() :
            PropulsionControl::Bounds<RPM>{};
        const auto boundedShaftRPM = bounds.Apply( dieselModeShaftRPM.Value );
        return JetShaftRPM{ boundedShaftRPM };
    }( );

    PowerUltraHighBipolar generationPower = PowerUltraHighBipolar::Error;
    if ( PropulsionControlParameters::GenerationPowerControlIsFitted() )
    {
        // Only ever take up to the available power at the actual RPM we're at.
        // Taking more power than is available will lead to overloading the engine, especially when changing RPM.
        const auto availablePower = PowerAtRPM( Convert::ToFloat( _powertrain.SelectedJetShaftRPMFeedback().Value ),
                                                _generationPowerCurve );
        const auto idealPower = PowerAtRPM( Convert::ToFloat( generationRPM.Value ), _generationPowerCurve );
        if ( IsInRange( availablePower ) && IsInRange( idealPower ) )
        {
            generationPower = AdditiveInverse( Min( idealPower, availablePower ) );
        }
    }
    else
    {
        // We aren't configured to control the power in generation mode - it's up to someone else!
        generationPower = PowerUltraHighBipolar::NotFitted;
    }

    // Just to make sure it sticks in Drive, this should already be handled by the shift inhibit:
    if ( !PropulsionControlParameters::AllowShaftEngagementControlInGeneration() )
    {
        output.ShaftEngagement = GearboxState::Drive;
        _shaftEngagementOutput = output.ShaftEngagement;
    }
    return _powertrain.UpdateGeneration( generationRPM, output.ShaftEngagement, generationPower );
}

ElectricMachineMode ParallelHybridOutputController::ElectricMachineModeFeedback()
{
    return _powertrain.ElectricMachineModeFeedback();
}

void ParallelHybridOutputController::StepTransitionIfActive( const PropulsionControl::ParallelHybridOutput& output )
{
    if ( _pactiveTransition != nullptr )
    {
        bool moreToDo = true;
        while ( moreToDo )
        {
            moreToDo = false;
            // Note that Transitions will update the _outputThrottle via the UpdateOutputs function, with no ramping.
            // So when we start a ramp at the end of a Transition below, it should start from the last output during the Transition,
            // and ramp to the non-Transition output, if configured so here.
            // We must NOT start ramps on transitioning to Diesel due to being in Backup or Local.
            // Otherwise we will undo whatever is done in the PropulsionOutputController to enforce that the demand is idle.
            // Therefore, only start the ramp if in Remote (i.e., this is a "normal" Hybrid Mode button or Auto Transition).
            const bool startRampOnCompletionOfTransition = ( _mode == PropulsionLineMode::Remote );
            Transition::Result result = _pactiveTransition->Update( _powertrain, output );
            switch ( result )
            {
            case Transition::Result::CallAgain:
                moreToDo = true;
                break;
            case Transition::Result::Continue:
                // Do nothing
                break;
            case Transition::Result::Complete:
                Trace::WriteLineIf( _Trace, "Transition: Complete" );
                EndActiveTransition();
                _startOutputThrottleRampNextUpdate = startRampOnCompletionOfTransition;
                _powerModeSTM.EngagementComplete();
                break;
            case Transition::Result::GracefulFailure:
                Trace::WriteLineIf( _Trace, "Transition: Graceful failure" );
                EndActiveTransition();
                _startOutputThrottleRampNextUpdate = startRampOnCompletionOfTransition;
                _powerModeSTM.EngagementFailed();
                break;
            case Transition::Result::CriticalFailure:
            default:
                Trace::WriteLineIf( _Trace, "Transition: Critical failure" );
                EndActiveTransition();
                if ( GearboxManager::Gear() != GearboxState::Drive )
                {
                    // Force Neutral, unless we're already in Drive, to prevent trying to engage
                    // the gearbox or auxiliary clutch again
                    _powertrain.ForceNeutral();
                }
                _powerModeSTM.ForceFailsafe();
                break;
            }
        }
    }
}

void ParallelHybridOutputController::EndActiveTransition()
{
    if ( _pactiveTransition != nullptr )
    {
        _pactiveTransition->End();
        _pactiveTransition = nullptr;
    }
}

bool ParallelHybridOutputController::ElectricMachineDroppedOutOfElectric() const
{
    return ( ( PowerMode() == PropulsionLinePowerMode::Electric ) &&
             ( _powertrain.ElectricMachineModeFeedback() != HJTypes::ElectricMachineMode::RPM ) );
}

bool ParallelHybridOutputController::TransitionIsAvailable( PropulsionLinePowerMode powerMode ) const
{
    const auto electricMachineRPMIsAvailable = ElectricMachineRPMIsAvailable();
    const auto electricMachinePowerIsAvailable = ElectricMachinePowerIsAvailable();
    const auto electricMachineTorqueIsAvailable = ElectricMachineTorqueIsAvailable();

    // Check the transition we *would* end up using. This may validly be a NullTransition (no special action required,
    // so it will always be available), or a nullptr, meaning there is no Transition available (so obviously, it will not be available).
    // For example, if the powerMode under question is the same as the current PowerMode, it will result in a NullTransition,
    // As there is no Transition between Engaging states (there is already a Transition under action), we consider the PowerMode
    // that it will end up in after the engagement is complete. The alternative is to broadcast that no Modes are available during a
    // Transition, which is true in a sense but may not interact well with consumers of that information.
    bool transitionIsAvailable = false;
    const Transition* ptransition = GetTransition( PowerModeAfterEngagement( PowerMode() ), PowerModeToEngage( powerMode ) );
    if ( ptransition != nullptr )
    {
        const auto& controlRequirements = ptransition->Requirements.Control;

        const bool rpmControlIsSatisfied = ( ( electricMachineRPMIsAvailable == Transition::RPMControl::Yes ) ||
                                             ( controlRequirements.RPMControl == Transition::RPMControl::No ) ||
                                             ( ( electricMachineRPMIsAvailable == Transition::RPMControl::ToDisengageOnly ) &&
                                               ( controlRequirements.RPMControl == Transition::RPMControl::ToDisengageOnly ) ) );
        const bool powerControlIsSatisfied = ( ( electricMachinePowerIsAvailable == Transition::PowerControl::Yes ) ||
                                               ( controlRequirements.PowerControl == Transition::PowerControl::No ) );
        const bool torqueControlIsSatisfied = ( ( electricMachineTorqueIsAvailable == Transition::TorqueControl::Yes ) ||
                                                ( controlRequirements.TorqueControl == Transition::TorqueControl::No ) );
        transitionIsAvailable = ( rpmControlIsSatisfied && powerControlIsSatisfied && torqueControlIsSatisfied );
    }

    return ( transitionIsAvailable );
}


Transition::TorqueControl ParallelHybridOutputController::ElectricMachineTorqueIsAvailable() const
{
    // Do not allow control (other than turning off) of the Electric Machine when not in Remote
    if ( ( _mode == PropulsionLineMode::Remote ) &&
         ( _pelectricMachineInterface != nullptr ) )
    {
        return _pelectricMachineInterface->TorqueModeIsAvailable().Value( false ) ?
            Transition::TorqueControl::Yes : Transition::TorqueControl::No;
    }
    return Transition::TorqueControl::No;
}

Transition::PowerControl ParallelHybridOutputController::ElectricMachinePowerIsAvailable() const
{
    // Do not allow control (other than turning off) of the Electric Machine when not in Remote
    if ( ( _mode == PropulsionLineMode::Remote ) &&
         ( _pelectricMachineInterface != nullptr ) )
    {
        return _pelectricMachineInterface->PowerModeIsAvailable().Value( false ) ?
            Transition::PowerControl::Yes : Transition::PowerControl::No;
    }
    return Transition::PowerControl::No;
}

Transition::RPMControl ParallelHybridOutputController::ElectricMachineRPMIsAvailable() const
{
    // Do not allow control (other than turning off) of the Electric Machine when not in Remote
    if ( _pelectricMachineInterface != nullptr )
    {
        if ( _pelectricMachineInterface->RPMModeIsAvailable().Value( false ) )
        {
            // We are OK to use RPM Control to Disengage an Auxiliary Clutch at the right RPM, when not in Remote.
            // We are not OK to use it to engage the Electric Machine (Backup and Local are Diesel Only).
            // This is so the `_electricToDieselForceNeutral` Transition triggered by entry into Backup/Local is actually allowed to be used.
            return ( _mode == PropulsionLineMode::Remote ) ? Transition::RPMControl::Yes : Transition::RPMControl::ToDisengageOnly;
        }
        else
        {
            return Transition::RPMControl::No;
        }
    }
    return Transition::RPMControl::No;
}

PropulsionLinePowerMode ParallelHybridOutputController::PowerModeToEngage( PropulsionLinePowerMode powerMode ) const
{
    switch ( powerMode )
    {
    case PropulsionLinePowerMode::Diesel:
        return PropulsionLinePowerMode::EngagingDiesel;
    case PropulsionLinePowerMode::Electric:
        return PropulsionLinePowerMode::EngagingElectric;
    case PropulsionLinePowerMode::Generation:
        return PropulsionLinePowerMode::EngagingGeneration;
    case PropulsionLinePowerMode::Boost:
        return PropulsionLinePowerMode::EngagingBoost;
    case PropulsionLinePowerMode::Failsafe:
        return PropulsionLinePowerMode::EngagingFailsafe;
    case PropulsionLinePowerMode::Invalid:
    default:
        return powerMode;
    }
}

PropulsionLinePowerMode AVX3::ParallelHybridOutputController::PowerModeAfterEngagement( PropulsionLinePowerMode powerMode ) const
{
    switch ( powerMode )
    {
    case PropulsionLinePowerMode::EngagingDiesel:
        return PropulsionLinePowerMode::Diesel;
    case PropulsionLinePowerMode::EngagingElectric:
        return PropulsionLinePowerMode::Electric;
    case PropulsionLinePowerMode::EngagingGeneration:
        return PropulsionLinePowerMode::Generation;
    case PropulsionLinePowerMode::EngagingBoost:
        return PropulsionLinePowerMode::Boost;
    case PropulsionLinePowerMode::EngagingFailsafe:
        return PropulsionLinePowerMode::Failsafe;
    case PropulsionLinePowerMode::Invalid:
    default:
        return powerMode;
    }
}


Transition* ParallelHybridOutputController::GetTransition( PropulsionLinePowerMode from, PropulsionLinePowerMode to ) const
{
    // Note: nullptr means there is no transition implemented (and there might have to be one, so this *may* be an error),
    // NullTransition means there IS a valid transition, but nothing has to be done (except to call EngagementComplete).
    if ( PowerModeAfterEngagement( to ) == from )
    {
        // If we're already in a mode then of course there's nothing to do to remain in that mode.
        // So returning the NullTransition here will give the correct behaviour in ModeIsAvailable.
        // This could result in an unnecessary call to EngagementComplete if we were to actually run this transition,
        // however transitions are only actually started on STM state changes.
        // So we should never get here from HandlePropulsionLinePowerModeSTMStateChanged.
        return &_nullTransition;
    }

    if ( GearboxManager::Gear() == GearboxState::Backflush )
    {
        // Disallow all Transitions while in Backflush
        return nullptr;
    }

    if ( IsLockedInPowerMode( from ) )
    {
        // Disallow all Transitions while locked in the current Power Mode
        return nullptr;
    }

    Transition* ptransition = nullptr;
    switch ( to )
    {
    case PropulsionLinePowerMode::EngagingDiesel:
        ptransition = GetTransitionToDiesel( from );
        break;
    case PropulsionLinePowerMode::EngagingElectric:
        ptransition = GetTransitionToElectric( from );
        break;
    case PropulsionLinePowerMode::EngagingBoost:
        ptransition = GetTransitionToBoost( from );
        break;
    case PropulsionLinePowerMode::EngagingGeneration:
        ptransition = GetTransitionToGeneration( from );
        break;
    case PropulsionLinePowerMode::EngagingFailsafe:
        // No specialisation based on which state it's coming from
        ptransition = &_directlyToFailsafe;
        break;
    case PropulsionLinePowerMode::Electric:
    case PropulsionLinePowerMode::Generation:
    case PropulsionLinePowerMode::Boost:
    case PropulsionLinePowerMode::Diesel:
    case PropulsionLinePowerMode::Failsafe:
    case PropulsionLinePowerMode::Invalid:
    default:
        // Should never happen - leave transition as nullptr
        _DEBUG_ASSERT_( false );
        break;
    }

    // Transitions that don't require Fine Engine control at speed are all OK at speed regardless of the parameter.
    // PENDING: Add a check for actually being able to do EngineControlIfAtSpeed based on Start/Stop and Engine RPM fitted/status
    // (i.e. if the engine is already running we shouldn't care about Start/Stop, if we don't have engine RPM sensor fitted
    // then we should only allow not-at-speed transitions, etc.)
    bool transitionHasRequirementsIfAtSpeed = false;
    bool transitionIsPossibleAtSpeed = false;
    if ( ptransition != nullptr )
    {
        transitionHasRequirementsIfAtSpeed = (
            ( ptransition->Requirements.Control.EngineControlIfAtSpeed == Transition::EngineControlIfAtSpeed::Yes ) ||
            ( ptransition->Requirements.Control.IgnoreShiftInhibitsAtSpeed == Transition::IgnoreShiftInhibitsIfAtSpeed::Yes ) );
        transitionIsPossibleAtSpeed = ( ptransition->Requirements.Control.AtIdle == Transition::AtIdle::No );
    }

    // If we're at speed, or if we would be at speed in Diesel with the same throttle output (which can occur
    // because of the different scales due to lower electric idle), block the transition unless it's an
    // At-Speed one and we're allowed to do at-speed transitions.
    // We technically only need to check WouldBeAtSpeed on transitions *to* a mode involving Diesel.
    // But in transitions *from* a mode involving Diesel it will return the same as IsAtSpeed,
    // so no harm calling it and it makes the code simpler.
    // Note: Checking the Ideal value here. If the throttle levers are high but the throttle itself is temporarily at idle,
    // then we are "at speed" as far as this check is concerned.
    if ( ( _powertrain.IsAtSpeed() || _powertrain.WouldBeAtSpeed( _outputThrottle.Value().Ideal ) ) &&
         ( ( transitionHasRequirementsIfAtSpeed &&
             !PropulsionControlParameters::AllowHybridModeTransitionsAtSpeed() ) ||
           !transitionIsPossibleAtSpeed ) )
    {
        ptransition = nullptr;
    }

    // Finally, check any special requirements:
    if ( ( ptransition != nullptr ) && !ptransition->Requirements.SpecialRequirementsAreMet() )
    {
        ptransition = nullptr;
    }

    return ptransition;
}

Transition* ParallelHybridOutputController::GetTransitionToDiesel( PropulsionLinePowerMode from ) const
{
    switch ( from )
    {
    case PropulsionLinePowerMode::Electric:
        // When in Electric we know that the Physical Gearbox Output is going to be Neutral.
        // However we also know that if we have reported Shaft Engagement Feedback of Drive or Backflush,
        // the Backup/Local Demand Controllers will attempt to engage the Gearbox.
        // So to prevent this, use the ForceNeutral variant of the Transition.
        if ( ( _mode == PropulsionLineMode::Backup ) ||
             ( _mode == PropulsionLineMode::Local ) )
        {
            return &_electricToDieselForceNeutral;
        }
        else if ( ElectricMachineTorqueIsAvailable() == Transition::TorqueControl::Yes )
        {
            return &_electricToDiesel;
        }
        else
        {
            return &_electricToDieselUnmatched;
        }
    case PropulsionLinePowerMode::Diesel:
        return &_nullTransition;
    case PropulsionLinePowerMode::Generation:
        return &_generationToDiesel;
    case PropulsionLinePowerMode::Boost:
        return &_boostToDiesel;
    case PropulsionLinePowerMode::Failsafe:
        // Note that this transition here is the only transition out of Failsafe.
        // Easy cases - all we have to do is adjust the EM RPM and Diesel throttle
        // this will happen next Update.
        return &_failsafeToDiesel;
    default:
        return nullptr;
    }
}

Transition* ParallelHybridOutputController::GetTransitionToElectric( PropulsionLinePowerMode from ) const
{
    // Even though we could get away with the unmatched transitions when not AtSpeed, we still prefer the matched transition if possible,
    // because otherwise the jet shaft will briefly stop, and we'd like to avoid that if at all possible.
    switch ( from )
    {
    case PropulsionLinePowerMode::Electric:
        return &_nullTransition;
    case PropulsionLinePowerMode::Diesel:
        return ( ElectricMachineTorqueIsAvailable() == Transition::TorqueControl::Yes ) ? &_dieselToElectric : &_dieselToElectricUnmatched;
    case PropulsionLinePowerMode::Generation:
        return ( ElectricMachineTorqueIsAvailable() == Transition::TorqueControl::Yes ) ? &_generationToElectric : &_generationToElectricUnmatched;
    case PropulsionLinePowerMode::Boost:
        return &_boostToElectric;
    default:
        return nullptr;
    }
}

Transition* ParallelHybridOutputController::GetTransitionToGeneration( PropulsionLinePowerMode from ) const
{
    switch ( from )
    {
    case PropulsionLinePowerMode::Electric:
        return ( ElectricMachineTorqueIsAvailable() == Transition::TorqueControl::Yes ) ? &_electricToGeneration : &_electricToGenerationUnmatched;
    case PropulsionLinePowerMode::Diesel:
        return &_dieselToGeneration;
    case PropulsionLinePowerMode::Generation:
        return &_nullTransition;
    case PropulsionLinePowerMode::Boost:
        return &_boostToGeneration;
    default:
        return nullptr;
    }
}

Transition* ParallelHybridOutputController::GetTransitionToBoost( PropulsionLinePowerMode from ) const
{
    switch ( from )
    {
    case PropulsionLinePowerMode::Electric:
        return &_electricToBoost;
    case PropulsionLinePowerMode::Diesel:
        return &_dieselToBoost;
    case PropulsionLinePowerMode::Generation:
        return &_generationToBoost;
    case PropulsionLinePowerMode::Boost:
        return &_nullTransition;
    default:
        return nullptr;
    }
}

bool ParallelHybridOutputController::GenerationToElectricTransitionSpecialRequirementsAreMet() const
{
    return ( PropulsionControlParameters::AllowTransitionsBetweenGenerationAndElectric() &&
             WithinDisengageGenerationRPMBounds() );
}

bool ParallelHybridOutputController::ElectricToGenerationSpecialRequirementsAreMet() const
{
    return ( PropulsionControlParameters::AllowTransitionsBetweenGenerationAndElectric() &&
             WithinEngageGenerationRPMBounds() &&
             ShaftEngagementInDriveOrGenerationAllowedToEngageDrive() );
}

bool ParallelHybridOutputController::ShaftEngagementInDriveOrGenerationAllowedToEngageDrive() const
{
    // If we're not currently in Drive, and gearbox control is disallowed in Generation, disallow transitions into Generation,
    // as there's no point entering it if we can't engage from there.
    // In Electric the Gearbox will be in Neutral, but if we've allowed Transitions from Electric to Generation
    // then when the Shaft Engagement is Drive, the Transition will engage Gear before engaging the Generation Clutch.
    // So we check ShaftEngagementFeedback rather than GearboxManager::Gear.
    return ( PropulsionControlParameters::AllowShaftEngagementControlInGeneration() ||
            ( ( ShaftEngagementFeedback() == GearboxState::Drive ) &&
              ( _shaftEngagementOutput == GearboxState::Drive ) ) );
}

bool ParallelHybridOutputController::PhysicalGearboxInDriveOrGenerationAllowedToEngageDrive() const
{
    // If we're not currently in Drive, and gearbox control is disallowed in Generation, disallow transitions into Generation,
    // as there's no point entering it if we can't engage from there.
    // Check GearboxManager::Gear() here: to avoid transient "generation OK" during E->D Transitions when the Shaft Engagement
    // is Drive but the Gearbox is in Neutral.
    return ( PropulsionControlParameters::AllowShaftEngagementControlInGeneration() ||
             ( ( GearboxManager::Gear() == GearboxState::Drive ) &&
               ( _shaftEngagementOutput == GearboxState::Drive ) ) );
}

bool ParallelHybridOutputController::ElectricMachineClutchAbleToEngageIfNeeded() const
{
    // If the Gearbox is currently engaged (in any Gear), and we have an Auxiliary Clutch for the Electric Machine.
    return ( ( GearboxManager::Gear() == GearboxState::Neutral ) ||
             !_powertrain.HasElectricMachineAuxiliaryClutch() ||
             !GearboxManager::AuxiliaryShiftInhibited( Discrete::On ) );
}

bool ParallelHybridOutputController::WithinEngageGenerationRPMBounds() const
{
    return _powertrain.EngageGenerationJetShaftRPMBounds().IsBounded( _powertrain.SelectedJetShaftRPMFeedback().Value );
}

bool ParallelHybridOutputController::WithinDisengageGenerationRPMBounds() const
{
    return _powertrain.DisengageGenerationJetShaftRPMBounds().IsBounded( _powertrain.SelectedJetShaftRPMFeedback().Value );
}

bool ParallelHybridOutputController::IsLockedInPowerMode( PropulsionLinePowerMode mode ) const
{
    // PENDING - Power Mode Lock has been removed from the Engine Adjustments Screen as this feature isn't ready yet
    const auto powerModeLock = PropulsionControlAdjustments::PropulsionLinePowerModeLock();
    return ( ( powerModeLock == PropulsionLinePowerModeLock::Diesel && mode == PropulsionLinePowerMode::Diesel ) ||
             ( powerModeLock == PropulsionLinePowerModeLock::Electric && mode == PropulsionLinePowerMode::Electric ) ||
             ( powerModeLock == PropulsionLinePowerModeLock::Generation && mode == PropulsionLinePowerMode::Generation ) ||
             ( powerModeLock == PropulsionLinePowerModeLock::Boost && mode == PropulsionLinePowerMode::Boost ) );
}

void ParallelHybridOutputController::ResetAutomaticStopTimers()
{
    _automaticEngineStopTimer.Stop();
    _automaticEngineStopIsPending = true;
    EngineStateManager::RestoreNormalIgnition();
}

bool ParallelHybridOutputController::InitialisePowerCurve( PropulsionControl::PowerCurve& powerCurve, PowerCurvePointGetter pointGetter )
{
    Point2D points[PropulsionControl::MaxPowerCurvePoints];
    uint32_t pointCount = 0;
    for ( pointCount = 0; pointCount < PropulsionControl::MaxPowerCurvePoints; ++pointCount )
    {
        ShaftSpeedPowerPair pair = pointGetter( pointCount );

        if ( IsInRange( pair ) )
        {
            points[pointCount].X = Convert::ToFloat( pair.ShaftSpeed );
            points[pointCount].Y = Convert::ToFloat( pair.Power );
        }
        else
        {
            break;
        }
    }
    return ( powerCurve.Init( points, pointCount ) == ErrorOK );
}

PowerUltraHighBipolar ParallelHybridOutputController::PowerAtRPM( float rpm, const PropulsionControl::PowerCurve& powerCurve )
{
    float power = 0.0f;
    ErrorNo result = powerCurve.YFromX( rpm, power );
    // Note - power is in Watts
    return ( result == ErrorOK ) ? Convert::FloatTo<PowerUltraHighBipolar>( power ) :
        PowerUltraHighBipolar::Error;
}

HJTypes::PercentageShort ParallelHybridOutputController::ElectricThrottleContribution()
{
    if ( _pelectricMachineInterface == nullptr )
    {
        return HJTypes::PercentageShort::Error;
    }

    // Use the throttle feedback to estimate the shaft RPM. This is because the electric throttle contribution is
    // to be interpreted as a percentage of the Throttle Feedback
    const auto shaftRPM = FeedbackManager::ExpectedDieselJetShaftRPM();
    HJTypes::PercentageShort contribution = HJTypes::PercentageShort::Error;

    static constexpr auto hundredPercent = Convert::ConstantTo<HJTypes::PercentageShort>( 100 );

    switch ( _pelectricMachineInterface->ModeFeedback().Value( HJTypes::ElectricMachineMode::Unknown ) )
    {
    case HJTypes::ElectricMachineMode::Off:
        contribution = Zero<PercentageShort>;
        break;
    case HJTypes::ElectricMachineMode::RPM:
    {
        if ( GearboxManager::Gear() == GearboxState::Neutral )
        {
            // Set 100% here regardless of whether the aux clutch (if fitted) is engaged
            // - we want to show 100% electric throttle even when in Electric Neutral
            contribution = hundredPercent;
        }
        else
        {
            // The main clutch is engaged! This only happens in fault conditions, but we assume the
            // Diesel will dominate here
            contribution = Zero<PercentageShort>;
        }
        break;
    }
    case HJTypes::ElectricMachineMode::Power:
    {
        if ( !PropulsionControlParameters::GenerationPowerControlIsFitted() )
        {
            // In Power mode, but not in control of the power
            // We assume that this is only ever used for Generation
            contribution = Zero<PercentageShort>;
        }
        else
        {
            auto powerFeedback = _pelectricMachineInterface->PowerFeedback().Value( HJTypes::PowerUltraHighBipolar::Error );
            auto power = JetMechanics::JetShaftPowerAtRPM( shaftRPM, GearboxManager::Gear() );
            if ( !IsInRange( powerFeedback ) )
            {
                // Leave at Error
            }
            else if ( ( powerFeedback <= 0 ) || ( _powertrain.ElectricMachineAuxiliaryClutchFeedback() == Discrete::Off ) || !IsInRange( power ) )
            {
                contribution = Zero<PercentageShort>;
            }
            else
            {
                contribution = Convert::ScaleTo<HJTypes::PercentageShort>( (HJTypes::PowerUltraHighBipolar)( -1 * powerFeedback ),
                    Zero<HJTypes::PowerUltraHighBipolar>, power );
            }
        }
        break;
    }
    case HJTypes::ElectricMachineMode::Torque:
    {
        auto torqueFeedback = _pelectricMachineInterface->TorqueFeedback().Value( HJTypes::TorqueBipolar::Error );
        if ( !IsInRange( torqueFeedback ) )
        {
            // Leave at Error
        }
        else if ( ( torqueFeedback <= 0 ) || ( _powertrain.ElectricMachineAuxiliaryClutchFeedback() == Discrete::Off ) )
        {
            contribution = Zero<PercentageShort>;
        }
        else
        {
            contribution = Convert::ScaleTo<HJTypes::PercentageShort>( torqueFeedback,
                Zero<HJTypes::TorqueBipolar>, JetMechanics::JetShaftTorqueAtRPM( shaftRPM ) );

        }
        break;
    }
    case HJTypes::ElectricMachineMode::Unknown:
    default:
        // The ElectricMachineMode can validly be Unknown (e.g. during transitions with a Danfoss ECS), but sending
        // Error will cause a Source Functionality Fault in the receivers of this feedback,
        // so set to Zero.
        contribution = Zero<PercentageShort>;
        break;
    }

    return contribution;
}

void ParallelHybridOutputController::UpdateHybridPowerModeLimits( HJTypes::RPM& maxElectricRPM,
                                                                  HJTypes::RPM& maxDieselRPM,
                                                                  HJTypes::RPM& maxGenerationRPM,
                                                                  HJTypes::RPM& maxBoostRPM,
                                                                  HamJet::Types::HJTypes::RPMUnipolarCoarse& maximumGenerationPowerRPM ) const
{
    auto vesselPowerMode = VesselPowerMode();
    if ( vesselPowerMode == VesselPowerMode::ElectricOrDieselOrBoost ||
         vesselPowerMode == VesselPowerMode::ElectricOrGenerationOrBoost )
    {
        if ( BoostIsAvailable() )
        {
            maxBoostRPM = PropulsionControlParameters::MaximumRPM().Value;
        }

        auto dieselBoostTransitionRPM = JetMechanics::ThrottleOutputToShaftRPMLinear( LinearThrottle( _powerModeSTM.DieselBoostTransition ) );
        if ( GenerationIsAvailable() && vesselPowerMode == VesselPowerMode::ElectricOrGenerationOrBoost )
        {
            maxGenerationRPM = dieselBoostTransitionRPM.Value;
        }
        else if ( DieselIsAvailable() )
        {
            maxDieselRPM = dieselBoostTransitionRPM.Value;
        }

        if ( ElectricIsAvailable() )
        {
            maxElectricRPM = PropulsionControlParameters::MaximumElectricOnlyRPM().Value;
        }
    }
    else
    {
        switch ( PowerMode() )
        {
            case PropulsionLinePowerMode::Diesel:
            case PropulsionLinePowerMode::EngagingDiesel:
                maxDieselRPM = Utilities::InRangeValueOrFallback( PropulsionControlParameters::MaximumDieselOnlyRPM(),
                                                                  PropulsionControlParameters::MaximumRPM() ).Value;
                break;
            case PropulsionLinePowerMode::Generation:
            case PropulsionLinePowerMode::EngagingGeneration:
                maxGenerationRPM = Utilities::InRangeValueOrFallback( PropulsionControlParameters::MaximumDieselOnlyRPM(),
                                                                      PropulsionControlParameters::MaximumRPM() ).Value;
                break;
            case PropulsionLinePowerMode::Boost:
            case PropulsionLinePowerMode::EngagingBoost:
                maxBoostRPM = PropulsionControlParameters::MaximumRPM().Value;
                break;
            case PropulsionLinePowerMode::Electric:
            case PropulsionLinePowerMode::EngagingElectric:
                maxElectricRPM = Utilities::InRangeValueOrFallback( PropulsionControlParameters::MaximumElectricOnlyRPM(),
                                                                    PropulsionControlParameters::MaximumRPM() ).Value;
                break;
            default:
                break;
        }
    }

    // TypeTo promotes NotFitted to Error, so we manually check for that here
    if ( IsNotFitted( _maximumGenerationPowerRPM ) )
    {
        maximumGenerationPowerRPM = HJTypes::RPMUnipolarCoarse::NotFitted;
    }
    else
    {
        maximumGenerationPowerRPM = Convert::TypeTo<HJTypes::RPMUnipolarCoarse, HJTypes::RPM>( _maximumGenerationPowerRPM );
    }
}

JetShaftRPM ParallelHybridOutputController::IdleRPM( const LinearThrottle& minimumThrottle ) const
{
    switch ( PowerMode() )
    {
        case PropulsionLinePowerMode::Electric:
        case PropulsionLinePowerMode::EngagingElectric:
            return JetMechanics::ThrottleOutputToElectricModeShaftRPM( minimumThrottle );
            break;
        default:
            return JetMechanics::ThrottleOutputToShaftRPMLinear( minimumThrottle );
            break;
    }
}

bool ParallelHybridOutputController::PowerLimitIsActive() const
{
    if ( _powertrain.ElectricTransmissionIsEngaged() ||
         _powertrain.BoostIsEngaged() )
    {
        return ( _pelectricMachineInterface != nullptr ) &&
                 _pelectricMachineInterface->PowerLimitIsActive().Value( false );
    }
    // else: the Electric Machine is not the limiting factor for Propulsion-Line Power
    return false;
}
