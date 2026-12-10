/// Propulsion-Line Power Mode State Machine to implement state machine functions for External Hybrid implementation.
///

// Includes
#include "ExternalHybridPowerModeSTM.h"

#include "OperatingConditionManager.h"
#include "PropulsionControlParameters.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HamRTime/Diagnostics/Trace.h"

using HamJet::RTE::Timing::ExpiryTimer;
using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Data::Utilities;

using HamJet::Types::AVX3Types::VesselPowerMode;
using HamJet::Types::AVX3Types::PropulsionLinePowerMode;
using HamJet::Types::AVX3Types::PropulsionLineMode;
using HamJet::Types::AVX3Types::OperatingCondition;


ExternalHybridPowerModeSTM::ExternalHybridPowerModeSTM( OutputController& parentController ) :
    _stateChangeDetector( VesselPowerMode::Invalid, 0, OperatingCondition::NonFunctional ),
    _parentController( parentController ),
    _modeSequence( HamJet::Protocols::AVX3Protocol::ExternalHybridOutput::MaxPowerModeSequence )
{ }

void ExternalHybridPowerModeSTM::Start()
{
    StartMachine();
}

AVX3Types::PropulsionLinePowerMode ExternalHybridPowerModeSTM::Mode() const
{
    return ToPowerMode( GetState() );
}

void ExternalHybridPowerModeSTM::Update( AVX3Types::VesselPowerMode vesselPowerMode,
                                         uint8_t vesselPowerModeSequence,
                                         AVX3Types::PropulsionLineMode propulsionLineMode,
                                         AVX3Types::PropulsionLinePowerMode externalSystemPowerMode,
                                         bool powerModeIsLocked )
{
    // Note this doesn't get called while non-operational, so the Propulsion-Line Power Mode remains at whatever it was when we went
    // non-operational - but thats OK because nothing uses it while non-operational.
    // When the node comes operational again the Propulsion-Line mode will be ThrottleShutdown; which means the throttle will be idle;
    // and we'll return to whatever mode we were in before.

    static ExpiryTimer timerIgnoreRemote;

    static AVX3Types::PropulsionLineMode lastPropulsionLineMode = PropulsionLineMode::Unknown;
    if ( ( lastPropulsionLineMode == AVX3Types::PropulsionLineMode::Backup ||
            lastPropulsionLineMode == AVX3Types::PropulsionLineMode::Local ) &&
            propulsionLineMode != AVX3Types::PropulsionLineMode::Backup &&
            propulsionLineMode != AVX3Types::PropulsionLineMode::Local )
    {
        Trace::WriteLineIf( _Trace, "%s: Exiting Backup/Local calling ForceElectric()", __func__ );

        // We've just exited the backup/local states, so we'll force the electric state to reflect
        // the Transfluid equipment power-on state. Note that this allows transitions between backup
        // and local without ForceElectric().
        ForceElectric();
        timerIgnoreRemote.Start( 2000 );
    }
    lastPropulsionLineMode = propulsionLineMode;

    // Only determine mode on change to avoid constantly restarting a failed transition - but always try and get
    // out of failsafe.
    // PropulsionLineMode has been purposefully left out of this change detector, as we don't want to initiate a transition
    // when exiting backup or local (we want to leave the propulsion line in diesel mode)

    bool changed = false;
    _stateChangeDetector.DetectChange( changed, vesselPowerMode,
                                                vesselPowerModeSequence,
                                                OperatingConditionManager::OperatingCondition() );

    // PENDING: For External Hybrid - Don't trigger a Power Mode State change when Availability changes. Instead we require a second button-press.
    // NOTE that this is different from SEHX - SEHX (for now anyway) tries again (if possible) if any availability changes from false to true.
    // At some point we should probably add a Parameter and check it here (and make the equivalent change to `ParallelHybridPowerModeSTM::Update()`
    // also too as well).
    //
    // E.g.
    // if ( DEPRECATEDVesselControlParameters::HybridAvailabilityChangeTriggersModeChange() )
    // {
    //     _availabilityToTrueChangeDetector.DetectChange( changed, _parentController.DieselIsAvailable(),
    //                                                              _parentController.ElectricIsAvailable(),
    //                                                              _parentController.GenerationIsAvailable(),
    //                                                              _parentController.BoostIsAvailable() );
    // }

    if ( timerIgnoreRemote.IsExpired() )
    {
        timerIgnoreRemote.Stop();
    }

    switch ( propulsionLineMode )
    {
        case PropulsionLineMode::Backup:
        case PropulsionLineMode::Local:
            // PENDING: For Backup and Local PLine modes, Transfluid vessels are forced into the Diesel Power Mode by the de-powering
            // of TF equipment. So, we reflect that by forcing the Diesel state here. This may not be correct behaviour for
            // future External-Hybrid vessels.
            ForceDiesel();
            break;
        case PropulsionLineMode::Remote:
            if ( IsValid( vesselPowerMode ) && changed && !timerIgnoreRemote.IsRunning() )
            {
                // Update the Power Mode STM - but not if the timerIgnoreRemote is running (i.e. we have just exited backup). We do
                // this, because the XCIU remote demand will linger in Diesel until the exiting of backup has been completed and
                // the 'Electric' demand established. (we have already performed the ForceElectric(), above)
                UpdateSTM( vesselPowerMode, powerModeIsLocked );
            }
            // else don't change mode, and rely on expiries to handle loss of valid demand / mode
            break;
        case PropulsionLineMode::Direct:
            // NOTE: Direct Propulsion Control is not valid for External Hybrid
            _DEBUG_ASSERT_( false );
            // Fall through:
        case PropulsionLineMode::Initial:
        case PropulsionLineMode::Unknown:
            // Nothing much else we can really do for External Hybrids...
            InFailsafe();
            break;
        case PropulsionLineMode::ThrottleShutdown:
            // This may be caused by the usual Throttle Shutdown causes, or it could be due to us going into Failsafe.
            // We only allow for transitions out of failsafe while in Throttle Shutdown (to restore propulsion as soon
            // as possible). Otherwise we just remain in whatever mode we were in when the throttle-shutdown started, no
            // matter what the vessel power mode or throttle demand!
            if ( !InTransitioning() && ( Mode() == PropulsionLinePowerMode::Failsafe ) )
            {
                UpdateSTM( vesselPowerMode, powerModeIsLocked );
            }
            break;
    }

    if ( changed )
    {
        // The Vessel Power mode has changed or is being re-asserted. If the propulsion line mode
        // is 'engaging' then we re-assert the PropulsionLine PowerMode by bumping the sequence,
        // which causes the XCIU to re-action the state against the External system.
        if ( InTransitioning() )
        {
            _modeSequence.Increment();
        }
    }

    if ( !timerIgnoreRemote.IsRunning() )
    {
        // Update based on the Feedback from the External Control
        // We ignore feedback when timerIgnoreRemote is running (i.e. we have just exited backup) because it takes
        // a short time for the feedback to update (it may linger in Diesel until the XCIU or emulator/TF system sends
        // the new 'Electric' feedback)
        UpdateSTM( externalSystemPowerMode );
    }
}


void ExternalHybridPowerModeSTM::StartGiveUpTimer()
{
    // Handle NotFitted
    if ( IsInRange( PropulsionControlParameters::HybridTransitionUpdateOutputsGiveUpTime() ) )
    {
        _transitionGiveUpTimer.Start( PropulsionControlParameters::HybridTransitionUpdateOutputsGiveUpTime() );
    }
}

void ExternalHybridPowerModeSTM::UpdateSTM( VesselPowerMode vesselPowerMode, bool powerModeIsLocked )
{
    if ( powerModeIsLocked )
    {
        // Don't do anything, except Failsafe
        if ( vesselPowerMode == VesselPowerMode::Failsafe )
        {
            InFailsafe();
        }
    }
    else
    {
        // No need to check the current state here - calling Want<Mode> while already in that mode (or trying to engage it) will have no effect
        static VesselPowerMode lastPM = VesselPowerMode::Invalid;
        switch ( vesselPowerMode )
        {
        case VesselPowerMode::Diesel:
            Trace::WriteLineIf( _Trace && (lastPM != vesselPowerMode), "%s: WantDiesel()", __func__ );
            WantDiesel();
            break;
        case VesselPowerMode::Electric:
            Trace::WriteLineIf( _Trace && ( lastPM != vesselPowerMode ), "%s: WantElectric()", __func__ );
            WantElectric();
            break;
        case VesselPowerMode::Generation:
            Trace::WriteLineIf( _Trace && ( lastPM != vesselPowerMode ), "%s: WantGeneration()", __func__ );
            WantGeneration();
            break;
        case VesselPowerMode::Boost:
            Trace::WriteLineIf( _Trace && ( lastPM != vesselPowerMode ), "%s: WantBoost()", __func__ );
            WantBoost();
            break;
        case VesselPowerMode::ElectricOrDieselOrBoost:
        case VesselPowerMode::ElectricOrGenerationOrBoost:
            break;
        case VesselPowerMode::Failsafe:
            // NOTE: For our ONE example thus far of an External Hybrid (Transfluid), we can't 'Force' Failsafe...
            // So do nothing...
            break;
        default:
            _DEBUG_ASSERT_( false );
            break;
        }
        lastPM = vesselPowerMode;
    }
}

void ExternalHybridPowerModeSTM::UpdateSTM( PropulsionLinePowerMode externalSystemPowerMode )
{
    if ( _transitionGiveUpTimer.IsExpired() )
    {
        Trace::WriteLineIf( _Trace && InTransitioning(), "%s: Give-Up Timer EXPIRED! Giving up...", __func__ );
        EngagementFailed();
        _transitionGiveUpTimer.Stop();
    }

    static PropulsionLinePowerMode lastPM = PropulsionLinePowerMode::Invalid;
    switch ( externalSystemPowerMode )
    {
        case PropulsionLinePowerMode::Diesel:
            Trace::WriteLineIf( _Trace && ( lastPM != externalSystemPowerMode ), "%s: InDiesel()", __func__ );
            InDiesel();
            break;
        case PropulsionLinePowerMode::Electric:
            Trace::WriteLineIf( _Trace && ( lastPM != externalSystemPowerMode ), "%s: InElectric()", __func__ );
            InElectric();
            break;
        case PropulsionLinePowerMode::Generation:
            Trace::WriteLineIf( _Trace && ( lastPM != externalSystemPowerMode ), "%s: InGeneration()", __func__ );
            InGeneration();
            break;
        case PropulsionLinePowerMode::Boost:
            Trace::WriteLineIf( _Trace && ( lastPM != externalSystemPowerMode ), "%s: InBoost()", __func__ );
            InBoost();
            break;
        case PropulsionLinePowerMode::Failsafe:
            Trace::WriteLineIf( _Trace && ( lastPM != externalSystemPowerMode ), "%s: InFailsafe()", __func__ );
            // We need to check for a change in state here as otherwise recurring InFailsafe() events will stop the
            // PropulsionLinePowerMode from exiting a transitioning powermode.
            // In particular, this was added to fix ticket #8455 (http://hamctl/trac/ticket/8455)
            // Without this check, when a user was in Failsafe on a single propulsion line, they were unable to 
            // reset the propulsion line power mode to match the power mode of the other propulsion line.
            if ( lastPM != externalSystemPowerMode )
            {
                InFailsafe();
            }
            break;
        case PropulsionLinePowerMode::EngagingDiesel:
        case PropulsionLinePowerMode::EngagingElectric:
        case PropulsionLinePowerMode::EngagingGeneration:
        case PropulsionLinePowerMode::EngagingBoost:
        case PropulsionLinePowerMode::EngagingFailsafe:
        case PropulsionLinePowerMode::Invalid:
            // No action needed
            break;
    }
    lastPM = externalSystemPowerMode;
}


/// IStateMachine Changed() function implementation.
/// Calls the StateChanged() Trigger function.
///
void ExternalHybridPowerModeSTM::Changed( State previous, State current ) const
{
    _parentController.HandlePowerModeSTMStateChanged( ToPowerMode( previous ), ToPowerMode( current ) );
}

/// IStateMachine Emit() function implementation.
///
void ExternalHybridPowerModeSTM::Emit( Signal signal ) const
{
    ( void )signal;
}

PropulsionLinePowerMode ExternalHybridPowerModeSTM::ToPowerMode( State state ) const
{
    PropulsionLinePowerMode mode = PropulsionLinePowerMode::Invalid;

    switch ( state )
    {
    case ExternalHybridPowerModeSTM::State::Diesel:
        mode = PropulsionLinePowerMode::Diesel;
        break;
    case ExternalHybridPowerModeSTM::State::Electric:
        mode = PropulsionLinePowerMode::Electric;
        break;
    case ExternalHybridPowerModeSTM::State::Generation:
        mode = PropulsionLinePowerMode::Generation;
        break;
    case ExternalHybridPowerModeSTM::State::Boost:
        mode = PropulsionLinePowerMode::Boost;
        break;
    case ExternalHybridPowerModeSTM::State::EngagingDiesel:
        mode = PropulsionLinePowerMode::EngagingDiesel;
        break;
    case ExternalHybridPowerModeSTM::State::EngagingElectric:
        mode = PropulsionLinePowerMode::EngagingElectric;
        break;
    case ExternalHybridPowerModeSTM::State::EngagingGeneration:
        mode = PropulsionLinePowerMode::EngagingGeneration;
        break;
    case ExternalHybridPowerModeSTM::State::EngagingBoost:
        mode = PropulsionLinePowerMode::EngagingBoost;
        break;
    // No such thing as 'EngagingFailsafe' for ExternalHybrid
    //
    case ExternalHybridPowerModeSTM::State::Failsafe:
        mode = PropulsionLinePowerMode::Failsafe;
        break;
    case ExternalHybridPowerModeSTM::State::Invalid:
        mode = PropulsionLinePowerMode::Invalid;
        break;
    }
    return mode;
}
