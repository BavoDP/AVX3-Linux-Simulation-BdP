/// ParallelHybridPowerModeSTM class to implement state machine functions
///

// Includes
#include "ParallelHybridPowerModeSTM.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HJDataUtilities/Convert.h"
#include "OperatingConditionManager.h"
#include "LeadershipManager.h"
#include "MuxManager.h"
#include "PropulsionControlParameters.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Data::Utilities;

using HamJet::Types::AVX3Types::VesselPowerMode;
using HamJet::Types::AVX3Types::PropulsionLinePowerMode;
using HamJet::Types::AVX3Types::PropulsionLineMode;
using HamJet::Types::AVX3Types::OperatingCondition;

namespace
{
    const char* ToString( ParallelHybridPowerModeSTM::State state )
    {
        switch ( state )
        {
            case ParallelHybridPowerModeSTM::State::Invalid: return "Invalid";
            case ParallelHybridPowerModeSTM::State::Electric: return "Electric";
            case ParallelHybridPowerModeSTM::State::Diesel: return "Diesel";
            case ParallelHybridPowerModeSTM::State::Generation: return "Generation";
            case ParallelHybridPowerModeSTM::State::Boost: return "Boost";
            case ParallelHybridPowerModeSTM::State::Failsafe: return "Failsafe";
            case ParallelHybridPowerModeSTM::State::EngagingDiesel: return "EngagingDiesel";
            case ParallelHybridPowerModeSTM::State::EngagingElectric: return "EngagingElectric";
            case ParallelHybridPowerModeSTM::State::EngagingGeneration: return "EngagingGeneration";
            case ParallelHybridPowerModeSTM::State::EngagingBoost: return "EngagingBoost";
            case ParallelHybridPowerModeSTM::State::EngagingFailsafe: return "EngagingFailsafe";
        }
        return "Unknown";
    }
}


ParallelHybridPowerModeSTM::ParallelHybridPowerModeSTM( OutputController& parentController ) :
    _throttleChangeDetector( Convert::IntegerTo<HJTypes::PercentageUnipolar>( 0 ), Convert::IntegerTo<HJTypes::PercentageUnipolar>( 1 ), IsInRange ),
    _vesselPowerModeChangeDetector( VesselPowerMode::Invalid, 0 ),
    _parentController( parentController ),
    _wasInAutoWithDieselInvolved( false )
{ }

void ParallelHybridPowerModeSTM::Start()
{
    StartMachine();
}

void ParallelHybridPowerModeSTM::ResetToDiesel()
{
    // A graceful failure (which will call EngagementFailed()) cannot return to the last engaged state.
    // Setting _lastEngagedState to Invalid here will effectively escalate a graceful failure into a critical failure,
    // by causing a transition to FailSafe.
    _lastEngagedState = State::Invalid;
    Trace::WriteLineIf( _Trace, "%s: Reset PowerMode STM", __FUNCTION__ );
    Reset();
}

AVX3Types::PropulsionLinePowerMode ParallelHybridPowerModeSTM::Mode() const
{
    return StateToPowerMode( GetState() );
}

void ParallelHybridPowerModeSTM::Update( Unlimited<LinearThrottle> throttleDemand,
                                         VesselPowerMode vesselPowerMode,
                                         uint8_t powerModeSequence,
                                         PropulsionLineMode propulsionLineMode,
                                         bool transitionIsInProgress,
                                         bool powerModeIsLocked,
                                         bool inHybridAutomatic )
{
    // Note this doesn't get called while non-operational, so the
    // Propulsion-Line Power Mode remains at whatever it was when we went
    // non-operational - but that's OK because nothing uses it while non-operational.
    // When the node comes operational again the Propulsion-Line mode will be ThrottleShutdown
    // which means the throttle will be idle, and the Vessel Power Mode will be failsafe, so we'll start off again in that mode.

    // Figure out if we need to call DetermineMode, which may trigger a transition
    // We only actually call DetermineMode if we're in Remote (or ThrottleShutdown in Failsafe),
    // but we need to check all the change detectors whatever the Propulsion-Line mode because
    // otherwise we may end up reacting to a change that happened ages ago.
    bool vesselPowerModeOrSequenceChanged = false;
    _vesselPowerModeChangeDetector.DetectChange( vesselPowerModeOrSequenceChanged, vesselPowerMode, powerModeSequence );
    Trace::WriteLineIf( _Trace && vesselPowerModeOrSequenceChanged, "%s: ( VesselPowerMode | powerModeSequence ) Changed", __FUNCTION__ );

    const bool inFailsafe = ( Mode() == PropulsionLinePowerMode::Failsafe );

    bool throttleChanged = false;
    _throttleChangeDetector.DetectChange( throttleChanged, throttleDemand.Value );
    Trace::WriteLineIf( _Trace && throttleChanged, "%s: Throttle Changed %u", __FUNCTION__, (uint32_t)throttleDemand.Value );

    // Re-try a transition if the a relevant mode availability has changed, but only when in Automatic mode
    // Note that we re-use the same ChangeDetector with different conditions, which may cause
    // incorrect results when the vesselPowerMode changes. However, if the vesselPowerMode has changed,
    // then changed = true anyway so it doesn't matter, and we'll get the correct result next time
    // when it does matter.
    // PENDING: It may be better to exit Automatic mode on a failed transition and leave it up to the operator what to do
    // This would require co-ordination with the Vessel Controller to set the Vessel Power Mode accordingly
    bool modeAvailabilityChanged = false;
    if ( vesselPowerMode == AVX3Types::VesselPowerMode::ElectricOrDieselOrBoost )
    {
        _relevantModesBecameAvailable.DetectChange( modeAvailabilityChanged, ElectricIsAvailable(), DieselIsAvailable(), BoostIsAvailable() );
    }
    else if ( vesselPowerMode == AVX3Types::VesselPowerMode::ElectricOrGenerationOrBoost )

    {
        _relevantModesBecameAvailable.DetectChange( modeAvailabilityChanged, ElectricIsAvailable(), GenerationIsAvailable(), BoostIsAvailable() );
    }
    // else Don't care about mode availability changing - we don't restart transitions based on mode availability
    // in manual modes, and in Failsafe we always just try and get out of it to diesel

    static auto previousPropulsionLineMode = PropulsionLineMode::Unknown;
    const bool enteredRemote = ( propulsionLineMode == PropulsionLineMode::Remote ) && ( previousPropulsionLineMode != PropulsionLineMode::Remote );
    previousPropulsionLineMode = propulsionLineMode;

    bool delayTimerExpired = false;
    _delayTimerExpiredChangeDetector.DetectChange( delayTimerExpired, _dieselToElectricDelayTimer.IsExpired() );

    // For manual (non-automatic) modes, we ONLY trigger a mode change off an input from the user,
    // i.e. either the Vessel Power Mode or the Vessel Power Mode Sequence changed (i.e. the user re-asserted a mode)
    // The only exception to this is that we ALWAYS try and exit from failsafe.
    // At startup or on exit from Stopped, or following the loss of availability of current mode, the machine will be Reset
    // by other means, which will trigger a transition either to Diesel (if possible) or to failsafe.
    //
    // In Automatic mode we're a bit more responsive, and will also trigger mode changes from
    // mode availability changes and throttle demand changes, as well as entering Remote (which may be a result of exiting Backup or Local).
    const bool determineMode = ( vesselPowerModeOrSequenceChanged || inFailsafe ||
        ( inHybridAutomatic && ( throttleChanged || modeAvailabilityChanged || enteredRemote || delayTimerExpired ) ) );

    switch ( propulsionLineMode )
    {
    case PropulsionLineMode::Backup:
    case PropulsionLineMode::Local:
        // This will start a transition to Diesel, unless we're already in
        // Diesel or another transition is complete (in which case a subsequent
        // call will start it once the current transition finishes).
        if ( DieselIsAvailable() )
        {
            WantDiesel();
        }
        else
        {
            ForceFailsafe();
        }
        break;
    case PropulsionLineMode::Remote:
        if ( IsValid( vesselPowerMode ) &&
             !transitionIsInProgress && determineMode )
        {
            // Update the power mode STM - but not if a transition is in progress.
            // Due to the way the STM is written once a transition is in progress
            // it will continue until it succeeds or fails, even if it is no longer needed.
            // By doing nothing until then we give ourselves the ability to action
            // the change once the transition finishes.
            DetermineMode( throttleDemand, vesselPowerMode, propulsionLineMode, powerModeIsLocked, inHybridAutomatic );
        }
        // else don't change mode, and rely on expiries to handle loss of valid demand / mode
        break;
    case PropulsionLineMode::Direct:
        // NOTE: Direct Propulsion Control is not valid for Parallel Hybrid
        _DEBUG_ASSERT_( false );
        // Fall through:
    case PropulsionLineMode::Initial:
    case PropulsionLineMode::Unknown:
        ForceFailsafe();
        break;
    case PropulsionLineMode::ThrottleShutdown:
        // This may be caused by the usual Throttle Shutdown causes, or it
        // could be due to us going into Failsafe. We only allow for
        // transitions out of failsafe while in Throttle Shutdown (to restore
        // propulsion as soon as possible). Otherwise we just remain in
        // whatever mode we were in when the throttle-shutdown started, no
        // matter what the vessel power mode or throttle demand!
        if ( !transitionIsInProgress &&
             Mode() == PropulsionLinePowerMode::Failsafe )
        {
            DetermineMode( throttleDemand, vesselPowerMode, propulsionLineMode, powerModeIsLocked, inHybridAutomatic );
        }
        break;
    }
}


void ParallelHybridPowerModeSTM::DetermineMode( Unlimited<LinearThrottle> throttleDemand,
                                                AVX3Types::VesselPowerMode vesselPowerMode,
                                                AVX3Types::PropulsionLineMode propulsionLineMode,
                                                bool powerModeIsLocked, bool inHybridAutomatic )
{
    if ( powerModeIsLocked )
    {
        // Don't do anything, except Failsafe
        if ( vesselPowerMode == VesselPowerMode::Failsafe )
        {
            ForceFailsafe();
        }
    }
    else if ( Mode() == PropulsionLinePowerMode::Failsafe )
    {
        if ( LeadershipManager::IsLeading( AVX3Types::Group::PropulsionLine ) && MuxManager::HaveMux() )
        {
            // See if we can recover. The only way out of failsafe is to Diesel
            // However if we're not leading, or don't have the Mux, just stay in failsafe - we may be in failsafe because
            // we came up when our peer was in the middle of a transition and we don't know what's going on.
            // When our peer achieves a mode, we'll get synchronised to that mode.
            // If we have to take over before this happens, we can start the failsafe recovery at that point.
            WantDiesel();
        }
    }
    else
    {
        // No need to check the current state here - calling Want<Mode>
        // while already in that mode (or trying to engage it) will have no effect
        switch ( vesselPowerMode )
        {
        case VesselPowerMode::Electric:
            WantElectric();
            break;
        case VesselPowerMode::Boost:
            WantBoost();
            break;
        case VesselPowerMode::Diesel:
            WantDiesel();
            break;
        case VesselPowerMode::Generation:
            WantGeneration();
            break;
        case VesselPowerMode::ElectricOrDieselOrBoost:
            // Fall-through:
        case VesselPowerMode::ElectricOrGenerationOrBoost:
            DetermineAutoMode( throttleDemand, ( vesselPowerMode == VesselPowerMode::ElectricOrGenerationOrBoost ) );
            break;
        case VesselPowerMode::Failsafe:
            ForceFailsafe();
            break;
        default:
            _DEBUG_ASSERT_( false );
            break;
        }

        if ( !inHybridAutomatic )
        {
            SetInAutoWithDieselInvolved( false );
        }
    }
}

void ParallelHybridPowerModeSTM::DetermineAutoMode( Unlimited<LinearThrottle> throttleDemand,
                                                    bool generateIfPossible )
{
    if ( !IsInRange( throttleDemand ) )
    {
        // Demand currently invalid. Stay where we are for now, and assume someone else will sort things out
    }
    else if ( throttleDemand.Value > DieselBoostTransition )
    {
        Debug::WriteLineIf( _Trace, "Throttle Demand %.1f - WantBoost", Convert::ToFloat( throttleDemand.Value ) );
        WantBoost();
        SetInAutoWithDieselInvolved( true );
    }
    else if ( _autoElectricToDieselFilter.Update( throttleDemand.Value,
                                                  JetMechanics::MinimumAutomaticDieselThrottlePercentage().Value,
                                                  JetMechanics::MaximumElectricThrottlePercentage().Value,
                                                  &IsInRange ) )
    {
        if ( generateIfPossible )
        {
            Debug::WriteLineIf( _Trace, "Throttle Demand %.1f - WantGeneration", Convert::ToFloat( throttleDemand.Value ) );
            WantGeneration();
        }
        else
        {
            Debug::WriteLineIf( _Trace, "Throttle Demand %.1f - WantDiesel", Convert::ToFloat( throttleDemand.Value ) );
            WantDiesel();
        }
        SetInAutoWithDieselInvolved( true );
    }
    else
    {
        if ( _wasInAutoWithDieselInvolved && !_dieselToElectricDelayTimer.IsRunning() )
        {
            // Note: OOR value will be converted to 0, i.e. an instantly expired timer.
            _dieselToElectricDelayTimer.Start( Convert::ToInteger( PropulsionControlParameters::AutomaticDieselToElectricDelay(), 1000 ) );
        }

        if ( !_wasInAutoWithDieselInvolved || _dieselToElectricDelayTimer.IsExpired() )
        {
            Debug::WriteLineIf( _Trace, "Throttle Demand %.1f - WantElectric", Convert::ToFloat( throttleDemand.Value ) );
            WantElectric();
            SetInAutoWithDieselInvolved( false );
        }
    }
}

void ParallelHybridPowerModeSTM::SetInAutoWithDieselInvolved( bool value )
{
    _wasInAutoWithDieselInvolved = value;
    // Reload the timer
    _dieselToElectricDelayTimer.Stop();
}

/// IStateMachine Changed() function implementation.
/// Calls the StateChanged() Trigger function.
///
void ParallelHybridPowerModeSTM::Changed( State previous, State current ) const
{
    Trace::WriteLineIf( _Trace, "%s: %s -> %s", __FUNCTION__, ToString( previous ), ToString( current ) );
    _parentController.HandlePowerModeSTMStateChanged( StateToPowerMode( previous ), StateToPowerMode( current ) );
}

/// IStateMachine Emit() function implementation.
///
void ParallelHybridPowerModeSTM::Emit( Signal signal ) const
{
    ( void )signal;
}

PropulsionLinePowerMode ParallelHybridPowerModeSTM::StateToPowerMode( State state ) const
{
    PropulsionLinePowerMode mode = PropulsionLinePowerMode::Invalid;

    switch ( state )
    {
    case ParallelHybridPowerModeSTM::State::Electric:
        mode = PropulsionLinePowerMode::Electric;
        break;
    case ParallelHybridPowerModeSTM::State::Boost:
        mode = PropulsionLinePowerMode::Boost;
        break;
    case ParallelHybridPowerModeSTM::State::Diesel:
        mode = PropulsionLinePowerMode::Diesel;
        break;
    case ParallelHybridPowerModeSTM::State::Generation:
        mode = PropulsionLinePowerMode::Generation;
        break;
    case ParallelHybridPowerModeSTM::State::EngagingElectric:
        mode = PropulsionLinePowerMode::EngagingElectric;
        break;
    case ParallelHybridPowerModeSTM::State::EngagingBoost:
        mode = PropulsionLinePowerMode::EngagingBoost;
        break;
    case ParallelHybridPowerModeSTM::State::EngagingDiesel:
        mode = PropulsionLinePowerMode::EngagingDiesel;
        break;
    case ParallelHybridPowerModeSTM::State::EngagingGeneration:
        mode = PropulsionLinePowerMode::EngagingGeneration;
        break;
    case ParallelHybridPowerModeSTM::State::EngagingFailsafe:
        mode = PropulsionLinePowerMode::EngagingFailsafe;
        break;
    case ParallelHybridPowerModeSTM::State::Failsafe:
        mode = PropulsionLinePowerMode::Failsafe;
        break;
    case ParallelHybridPowerModeSTM::State::Invalid:
        mode = PropulsionLinePowerMode::Invalid;
        break;
    }
    return mode;
}
