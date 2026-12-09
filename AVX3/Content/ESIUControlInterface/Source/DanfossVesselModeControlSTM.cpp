#include "DanfossVesselModeControlSTM.h"
#include "ESIUControlInterfaceParameters.h"

#include "DanfossECSTypes/Types.h"
#include "HJDataUtilities/Convert.h"


using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::DanfossECSTypes;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Diagnostics;

using HamJet::Data::Utilities::Convert::ToInteger;
using HamJet::RTE::Timing::ExpiryTimer;
using HamJet::Models::System::DanfossECS::ModeStatusFlags;

namespace
{
    template<typename T>
    bool DiscretionaryChanged( const Discretionary<T>& oldValue, const Discretionary<T>& newValue )
    {
        if ( newValue.HasValue() )
        {
            if ( oldValue.HasValue() )
            {
                // Both functional, check for change
                return oldValue.Value() != newValue.Value();
            }
            else
            {
                // Just became functional - count this as a change
                return true;
            }
        }
        else
        {
            // Both non-functional - don't count this as a change
            return false;
        }
    }

    // Just to make debug output easier to read!
    const char* ToString( DanfossVesselModeControlSTM::State state )
    {
        switch ( state )
        {
        case DanfossVesselModeControlSTM::State::Invalid:
            return "Invalid";
        case DanfossVesselModeControlSTM::State::CommandingReset:
            return "CommandReset";
        case DanfossVesselModeControlSTM::State::ResetInProgress:
            return "ResetInProgress";
        case DanfossVesselModeControlSTM::State::WaitingForFullyInModeFromReset:
            return "WaitingForFullyInModeFromReset";
        case DanfossVesselModeControlSTM::State::CommandingMode:
            return "CommandingMode";
        case DanfossVesselModeControlSTM::State::TransitionInProgress:
            return "TransitionInProgress";
        case DanfossVesselModeControlSTM::State::WaitingForFullyInModeFromTransition:
            return "WaitingForFullyInModeFromTransition";
        case DanfossVesselModeControlSTM::State::InDesiredMode:
            return "InDesiredMode";
        case DanfossVesselModeControlSTM::State::NotFullyInMode:
            return "NotFullyInMode";
        case DanfossVesselModeControlSTM::State::NotInDesiredMode:
            return "NotInDesiredMode";
        case DanfossVesselModeControlSTM::State::WaitForFeedbackUpdate:
            return "WaitForFeedbackUpdate";
        case DanfossVesselModeControlSTM::State::StartupDelay:
            return "StartupDelay";
        case DanfossVesselModeControlSTM::State::ECSOffline:
            return "ECSOffline";
        default:
            _DEBUG_ASSERT_( false );
            return "Unknown";
        }
    }

    uint32_t CommandAckWaitTime()
    {
        static constexpr uint32_t DefaultAckWaitTime = 5'000;

        // If the parameter is out of range, we use a sensible default
        return IsInRange( ESIUControlInterfaceParameters::ElectricalSystemModeCommandAcknowledgeWaitTime() ) ?
               ToInteger<uint32_t>( ESIUControlInterfaceParameters::ElectricalSystemModeCommandAcknowledgeWaitTime(), 1'000 ) :
               DefaultAckWaitTime;
    }

    uint32_t CommandCompletionWaitTime()
    {
        static constexpr uint32_t DefaultCompletionWaitTime = 40'000;

        // If the parameter is out of range, we use a sensible default
        return IsInRange( ESIUControlInterfaceParameters::ElectricalSystemModeCommandCompletionWaitTime() ) ?
               ToInteger<uint32_t>( ESIUControlInterfaceParameters::ElectricalSystemModeCommandCompletionWaitTime(), 1'000 ) :
               DefaultCompletionWaitTime;
    }

    bool ModeIsAllowed( ModeStatusFlags allowedModes, DanfossECSTypes::SeriesMode mode )
    {
        switch ( mode )
        {
        case DanfossECSTypes::SeriesMode::Off:
            return allowedModes.Contains( DanfossECSTypes::ModeStatusFlagID::Off );
        case DanfossECSTypes::SeriesMode::DieselElectric:
            return allowedModes.Contains( DanfossECSTypes::ModeStatusFlagID::DieselElectric );
        case DanfossECSTypes::SeriesMode::Hybrid:
            return allowedModes.Contains( DanfossECSTypes::ModeStatusFlagID::Hybrid );
        case DanfossECSTypes::SeriesMode::Electric:
            return allowedModes.Contains( DanfossECSTypes::ModeStatusFlagID::Electric );
        case DanfossECSTypes::SeriesMode::ShoreCharging:
            return allowedModes.Contains( DanfossECSTypes::ModeStatusFlagID::ShoreCharging );
        default:
            _DEBUG_ASSERT_( false );
            return false;
        }
    }
}

bool ECSFeedback::UpdateAndDetectModeChange( const ECSFeedback& newValue )
{
    bool changed = DiscretionaryChanged( VesselModeFeedback, newValue.VesselModeFeedback ) ||
        DiscretionaryChanged( ModeResetFeedback, newValue.ModeResetFeedback );

    CurrentVesselMode = newValue.CurrentVesselMode;
    VesselModeFeedback = newValue.VesselModeFeedback;
    ModeResetFeedback = newValue.ModeResetFeedback;
    ModeChangeNotCompleted = newValue.ModeChangeNotCompleted;
    ModeChangeTimeout = newValue.ModeChangeTimeout;

    return changed;
}

DanfossVesselModeControlSTM::DanfossVesselModeControlSTM( CommandResultHandler& resultHandler, FullyInModeFunctor& fullyInMode ) :
    _commandResultHandler( resultHandler ),
    _fullyInMode( fullyInMode ),
    _feedback(),
    _lastFunctionalVesselModeFeedback( SeriesMode::Off ),
    _desiredMode( SeriesMode::Off ),
    _modeCommand( SeriesMode::Off ),
    _resetCommand( ModeResetCommand::NoAction ),
    _desiredModeIsAvailable( false ),
    _ecsCommandingIsAllowed( false ),
    _modeChangedUnexpectedly( false )
{
}

void DanfossVesselModeControlSTM::Update( ECSFeedback feedback,
                                          std::optional<SeriesMode> desiredMode,
                                          ModeStatusFlags allowedModes,
                                          bool resetIsAvailable,
                                          bool ecsCommandingIsAllowed,
                                          bool ecsIsOnline )
{
    // First detect changes and update state for decision making variables
    bool desiredModeChanged = false;
    if ( desiredMode.has_value() )
    {
        desiredModeChanged = desiredMode.value() != _desiredMode;
        if ( desiredModeChanged && _Trace )
        {
            Trace::WriteLine( "%s: Desired Mode: %s -> %s", __FUNCTION__,
                              ToString( _desiredMode ), ToString( desiredMode.value() ) );
        }

        _desiredMode = desiredMode.value();
    }

    // If ModeChangeTimeout has changed from false to true, then the command has timed out
    bool commandTimedOut = feedback.ModeChangeTimeout && !_feedback.ModeChangeTimeout;

    // If ModeChangeNotCompleted has changed from true to false, then the command has completed -
    // unless Danfoss are also indicating a timeout
    bool commandCompleted = !feedback.ModeChangeNotCompleted && _feedback.ModeChangeNotCompleted &&
                            !commandTimedOut;

    _lastFunctionalVesselModeFeedback = feedback.VesselModeFeedback.ValueOr( _lastFunctionalVesselModeFeedback );

    Trace::WriteLineIf( _Trace && ( _resetIsAvailable != resetIsAvailable ),
                        "%s: ResetIsAvailable: %s -> %s", __FUNCTION__,
                        _resetIsAvailable ? "T" : "F",
                        resetIsAvailable ? "T" : "F" );

    bool currentVesselModeChanged = DiscretionaryChanged( _feedback.CurrentVesselMode, feedback.CurrentVesselMode );
    bool ecsFeedbackChanged = _feedback.UpdateAndDetectModeChange( feedback );

    _desiredModeIsAvailable = ModeIsAllowed( allowedModes, _desiredMode );
    _ecsCommandingIsAllowed = ecsCommandingIsAllowed;
    _resetIsAvailable = resetIsAvailable;

    if ( !InRunning() && ( _state != State::StartupDelay ) )
    {
        // Start on first update
        StartMachine();
    }

    // Now pull any relevant triggers

    if ( ecsIsOnline )
    {
        ECSCommsOnline();
    }
    else
    {
        ClearPendingOperation();
        ECSCommsOffline();
    }

    // We handled ECS feedback changes first, as if the feedback changed we want to
    // apply a delay to ensure we've read all the registers before doing anything else
    if ( currentVesselModeChanged )
    {
        CurrentVesselModeChanged();
    }
    if ( ecsFeedbackChanged )
    {
        ECSFeedbackChanged();
    }

    if ( desiredModeChanged )
    {
        // No need to apply a delay if the desired mode changed
        _retryStandOffTimer.Stop();
        DesiredModeChanged();
    }

    // Don't check for ModeChangeNotCompleted here, as we may miss it being high
    // if the transition completes very quickly
    if ( feedback.VesselModeFeedback.HasValue() &&
         feedback.VesselModeFeedback.Value() == _modeCommand )
    {
        TransitionStarted();
    }
    if ( feedback.ModeResetFeedback.HasValue() &&
         feedback.ModeResetFeedback.Value() == _resetCommand )
    {
        ResetStarted();
    }

    if ( commandTimedOut )
    {
        DanfossReportsTimeout();
    }

    if ( _stateTimer.IsExpired() )
    {
        TimerExpired();
    }

    bool fullyInCommandedMode = _fullyInMode( _modeCommand ) &&
        feedback.VesselModeFeedback.Equals( _modeCommand ) &&
        feedback.CurrentVesselMode.Equals( _modeCommand );

    // The second condition here is to catch cases where the transition completed so quickly that we missed
    // ModeChangeNotCompleted toggling: but only if ModeChangeNotCompleted is low: if it's high, give Danfoss some time
    // to "complete" whatever they're doing, even if from our point of view we are "fully in mode".
    if ( commandCompleted || ( !_feedback.ModeChangeNotCompleted && fullyInCommandedMode ) )
    {
        CommandCompleted();
    }

    if ( fullyInCommandedMode )
    {
        FullyInCommandedMode();
    }

    // Call this after CommandCompleted so that if the command completed and
    // we are fully in mode, then we can go straight to the FullyInDesiredMode state
    if ( IsFullyInDesiredMode() )
    {
        FullyInDesiredMode();
        _modeChangedUnexpectedly = false;
    }
    else
    {
        NotFullyInDesiredMode();
    }

    {
        // We don't need to check any preconditions before calling this.
        // The STM will take care of only attempting recovery if it is needed, possible, and allowed.
        AttemptRecovery();
    }

    // Stop timers if expired
    _retryStandOffTimer.StopIfExpired();
    _stateTimer.StopIfExpired();
}

void DanfossVesselModeControlSTM::Changed( State previous, State oldValue ) const
{
    // This method gets called even if we re-enter the same state
    Trace::WriteLineIf( _Trace && ( oldValue != previous ),
                        "%s: %s -> %s", __FUNCTION__,
                        ToString( previous ), ToString( oldValue ) );
}

void DanfossVesselModeControlSTM::SyncCommandToFeedback()
{
    _modeCommand = _lastFunctionalVesselModeFeedback;
}

void DanfossVesselModeControlSTM::CommandReset()
{
    Trace::WriteLineIf( _Trace, "%s", __FUNCTION__ );
    _stateTimer.Start( CommandAckWaitTime() );
    _resetCommand = ModeResetCommand::ModeReset;
    // A Mode Reset should always reflect the desired mode, not some stale mode.
    // This should always be the case anyway, but just as a guarantee against edge cases:
    _modeCommand = _desiredMode;
    _commandResultHandler( CommandResult::ResetCommandStarted );
}

void DanfossVesselModeControlSTM::ResetCommandNotActioned()
{
    Trace::WriteLineIf( _Trace, "%s", __FUNCTION__ );
    _commandResultHandler( CommandResult::ResetCommandNotAccepted );
    _resetCommand = ModeResetCommand::NoAction;
    _retryStandOffTimer.Start( CommandStandOffTime );
}

void DanfossVesselModeControlSTM::ResetCommandTimedOut()
{
    Trace::WriteLineIf( _Trace, "%s", __FUNCTION__ );
    _commandResultHandler( CommandResult::ResetCommandTimedOut );
    _resetCommand = ModeResetCommand::NoAction;
    _retryStandOffTimer.Start( CommandStandOffTime );
}

void DanfossVesselModeControlSTM::ResetCommandSucceeded()
{
    Trace::WriteLineIf( _Trace, "%s Succeeded", __FUNCTION__ );
    _commandResultHandler( CommandResult::ResetCommandSucceeded );
    _resetCommand = ModeResetCommand::NoAction;
}

void DanfossVesselModeControlSTM::ResetCommandFailed()
{
    Trace::WriteLineIf( _Trace, "%s Failed", __FUNCTION__ );
    _commandResultHandler( CommandResult::ResetCommandFailed );
    _retryStandOffTimer.Start( CommandStandOffTime );
    _resetCommand = ModeResetCommand::NoAction;
}

void DanfossVesselModeControlSTM::CommandMode()
{
    Trace::WriteLineIf( _Trace, "%s %s", __FUNCTION__, ToString( _desiredMode ) );
    _stateTimer.Start( CommandAckWaitTime() );
    _modeCommand = _desiredMode;
    _commandResultHandler( CommandResult::ModeCommandStarted );
}

void DanfossVesselModeControlSTM::ModeCommandNotActioned()
{
    Trace::WriteLineIf( _Trace, "%s", __FUNCTION__ );
    _commandResultHandler( CommandResult::ModeCommandNotAccepted );
    // Set the command back to the last vessel mode feedback that we saw from the ECS
    _modeCommand = _lastFunctionalVesselModeFeedback;
    _retryStandOffTimer.Start( CommandStandOffTime );
}

void DanfossVesselModeControlSTM::ModeCommandTimedOut()
{
    Trace::WriteLineIf( _Trace, "%s", __FUNCTION__ );
    _commandResultHandler( CommandResult::ModeCommandTimedOut );
    // We may have partially entered the mode, so to continue from here
    // we need to either do a mode reset or try a different mode.
    // Leave the command as the last one that Danfoss acted on - in most
    // cases this will be a no-op.
    _modeCommand = _lastFunctionalVesselModeFeedback;
    _retryStandOffTimer.Start( CommandStandOffTime );
}

void DanfossVesselModeControlSTM::ModeCommandSucceeded()
{
    Trace::WriteLineIf( _Trace, "%s", __FUNCTION__ );
    _modeCommand = _feedback.CurrentVesselMode.ValueOr( _modeCommand );
    _commandResultHandler( CommandResult::ModeCommandSucceeded );
}

void DanfossVesselModeControlSTM::ModeCommandFailed()
{
    Trace::WriteLineIf( _Trace, "%s", __FUNCTION__ );
    // We may have partially entered the mode, so to continue from here
    // we need to either do a mode reset or try a different mode
    // Leave the command as the last one that Danfoss acted on - in most
    // cases this will be a no-op.
    _modeCommand = _lastFunctionalVesselModeFeedback;
    _retryStandOffTimer.Start( CommandStandOffTime );
    _commandResultHandler( CommandResult::ModeCommandFailed );
}

void DanfossVesselModeControlSTM::StartCommandTimer()
{
    _stateTimer.Start( CommandCompletionWaitTime() );
}

void DanfossVesselModeControlSTM::StartFullyInModeTimer()
{
    // The ECS may report that the transition has completed before the relevant components have actually finished following up.
    // This was observed in the case of the Genset start, where the ECS signalled completion when it began cranking the Genset, not once it was fully online.
    // This can happen as a result of a Mode Command if the Genset was in cooldown or had a warm start.
    // It can also happen as a result of a Mode Reset, for an unknown reason.
    // Therefore, delay for a longer time before signalling that a Transition has failed due to not achieving FullyInMode.
    // This has been chosen as the CommandCompletionWaitTime, which should match how long components are expected to take to follow up.
    // If the ECS actually is waiting for components to follow up before signalling the transition is complete, this time will be overly conservative and delay the Alarm.
    // However in the case that all goes well, this won't cause any extra delay as we will still see FullyInMode at the usual time.
    _stateTimer.Start( CommandCompletionWaitTime() );
}

void DanfossVesselModeControlSTM::StartStableFeedbackTimer()
{
    _stateTimer.Start( StableFeedbackDelay );
}

void DanfossVesselModeControlSTM::FeedbackUpdated()
{
    // The feedback changed when we were in a steady state
    // This could happen if we didn't have the Mux, and the ESIU that does
    // can see the remote controller and we can't, or vice-versa, or if someone
    // else is messing with the ECS.

    // Sync our mode command to the vessel mode feedback (the last command the ECS acted on)
    // This won't result in a transition (because it matches the command the ECS is already following)
    // So we don't need to check ECSCommandingIsAllowed
    _modeCommand = _lastFunctionalVesselModeFeedback;

}

void DanfossVesselModeControlSTM::FeedbackChangedUnexpectedly()
{
    // PENDING: No errors currently triggered if the ECS Feedback (what it says it has seen from us)
    // changes unexpectedly. We'll get an Error if the Current Vessel Mode changes though.
}

void DanfossVesselModeControlSTM::CurrentVesselModeChangedUnexpectedly()
{
    // Signal an error
    _modeChangedUnexpectedly = true;
}

void DanfossVesselModeControlSTM::ClearPendingOperation()
{
    if ( InModeTransitioning() || InModeReset() )
    {
        Trace::WriteLineIf( _Trace, "%s", __FUNCTION__ );

        // Determine whether the pending operation was a Reset or a Command.
        auto result = _resetCommand != ModeResetCommand::NoAction ?
            CommandResult::ResetCommandCancelled :
            CommandResult::ModeCommandCancelled;
        _commandResultHandler( result );

        // Set the command back to the last vessel mode feedback that we saw from the ECS.
        _modeCommand = _lastFunctionalVesselModeFeedback;
        _retryStandOffTimer.Start( CommandStandOffTime );
    }
}

bool DanfossVesselModeControlSTM::LastAcceptedCommandMatchesDesiredMode()
{
    return _lastFunctionalVesselModeFeedback == _desiredMode;
}

bool DanfossVesselModeControlSTM::IsFullyInDesiredMode()
{
    // Return false if we don't know
    // The ECS can practically be fully in the desired mode, but if it's still
    // mirroring our last command (via VesselModeFeedback), that doesn't count.
    // We need to send a Command to assert the current mode to get back in sync,
    // otherwise we can end up being stuck demanding that mode forever.
    return _feedback.CurrentVesselMode.Equals( _desiredMode ) &&
           _feedback.VesselModeFeedback.Equals( _desiredMode ) &&
           _fullyInMode( _desiredMode );
}

bool DanfossVesselModeControlSTM::RetryStandOffNotActive()
{
    return !_retryStandOffTimer.IsActive();
}

