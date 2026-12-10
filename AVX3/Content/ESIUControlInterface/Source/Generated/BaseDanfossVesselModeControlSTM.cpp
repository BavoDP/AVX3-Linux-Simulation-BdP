/// DanfossVesselModeControlSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.


///


/// Automagically generated - Do not edit!


///


/// Generator:


///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py


/// XML Model:


///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py


/// Generator Command Line:


///     -m DanfossVesselModeControlSTM -o Source/Generated/BaseDanfossVesselModeControlSTM.cpp -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.cpp.tmpl Source/DanfossVesselModeControlSTM.mdxml


///


/// $generated


///


//Includes


#include "BaseDanfossVesselModeControlSTM.h"
// Defines


namespace AVX3 {
    // Types


    // External data


    // Local data


    // Constant data


    // Global data


    // Macros


    // External Functions


    // Local Functions


    void BaseDanfossVesselModeControlSTM::DesiredModeChanged()

    {
        if (InSteadyState())

        {
            if (IsFullyInDesiredMode())
            {
                SetState(State::InDesiredMode);
            }
            else
            {
                if (LastAcceptedCommandMatchesDesiredMode())
                {
                    SetState(State::NotFullyInMode);
                }
                else
                {
                    if (DesiredModeIsAvailable() &&
                        ECSCommandingIsAllowed() &&
                        RetryStandOffNotActive())
                    {
                        SetState(State::CommandingMode);
                    }
                    else
                    {
                        SetState(State::NotInDesiredMode);
                    }
                }
            }
        }
        else if (InModeReset())

        {
            if (IsFullyInDesiredMode())
            {
                SetState(State::InDesiredMode);
            }
            else
            {
                if (LastAcceptedCommandMatchesDesiredMode())
                {
                    SetState(State::NotFullyInMode);
                }
                else
                {
                    if (DesiredModeIsAvailable() &&
                        ECSCommandingIsAllowed() &&
                        RetryStandOffNotActive())
                    {
                        SetState(State::CommandingMode);
                    }
                    else
                    {
                        SetState(State::NotInDesiredMode);
                    }
                }
            }
        }
        else if (InModeTransitioning())

        {
            if (IsFullyInDesiredMode())
            {
                SetState(State::InDesiredMode);
            }
            else
            {
                if (LastAcceptedCommandMatchesDesiredMode())
                {
                    SetState(State::NotFullyInMode);
                }
                else
                {
                    if (DesiredModeIsAvailable() &&
                        ECSCommandingIsAllowed() &&
                        RetryStandOffNotActive())
                    {
                        SetState(State::CommandingMode);
                    }
                    else
                    {
                        SetState(State::NotInDesiredMode);
                    }
                }
            }
        }
        else
        {
            // In some other state


        }
    }
    void BaseDanfossVesselModeControlSTM::ECSFeedbackChanged()

    {
        if (InSteadyState())

        {
            FeedbackChangedUnexpectedly();
            SetState(State::WaitForFeedbackUpdate);
        }
        else
        {
            // In some other state


        }
    }
    void BaseDanfossVesselModeControlSTM::AttemptRecovery()

    {
        if (_state == State::NotInDesiredMode)

        {
            if (DesiredModeIsAvailable() &&
                ECSCommandingIsAllowed() &&
                RetryStandOffNotActive())
            {
                SetState(State::CommandingMode);
            }
            else
            {
                SetState(State::NotInDesiredMode);
            }
        }
        else if (_state == State::NotFullyInMode && (
            ResetIsAvailable() &&
            ECSCommandingIsAllowed() &&
            RetryStandOffNotActive()))

    {
        SetState(State::CommandingReset);
    }
    else
    {
        // In some other state


    }
}
void BaseDanfossVesselModeControlSTM::NotFullyInDesiredMode()

{
    if (_state == State::InDesiredMode)

    {
        SetState(State::NotFullyInMode);
    }
    else
    {
        // In some other state


    }
}
void BaseDanfossVesselModeControlSTM::CommandCompleted()

{
    if (InModeTransitioning())

    {
        SetState(State::WaitingForFullyInModeFromTransition);
    }
    else if (InModeReset())

    {
        SetState(State::WaitingForFullyInModeFromReset);
    }
    else
    {
        // In some other state


    }
}
void BaseDanfossVesselModeControlSTM::TransitionStarted()

{
    if (_state == State::CommandingMode)

    {
        SetState(State::TransitionInProgress);
    }
    else
    {
        // In some other state


    }
}
void BaseDanfossVesselModeControlSTM::TimerExpired()

{
    if (_state == State::StartupDelay)

    {
        SyncCommandToFeedback();
        if (IsFullyInDesiredMode())
        {
            SetState(State::InDesiredMode);
        }
        else
        {
            if (LastAcceptedCommandMatchesDesiredMode())
            {
                SetState(State::NotFullyInMode);
            }
            else
            {
                if (DesiredModeIsAvailable() &&
                    ECSCommandingIsAllowed() &&
                    RetryStandOffNotActive())
                {
                    SetState(State::CommandingMode);
                }
                else
                {
                    SetState(State::NotInDesiredMode);
                }
            }
        }
    }
    else if (_state == State::TransitionInProgress)

    {
        ModeCommandTimedOut();
        if (IsFullyInDesiredMode())
        {
            SetState(State::InDesiredMode);
        }
        else
        {
            if (LastAcceptedCommandMatchesDesiredMode())
            {
                SetState(State::NotFullyInMode);
            }
            else
            {
                if (DesiredModeIsAvailable() &&
                    ECSCommandingIsAllowed() &&
                    RetryStandOffNotActive())
                {
                    SetState(State::CommandingMode);
                }
                else
                {
                    SetState(State::NotInDesiredMode);
                }
            }
        }
    }
    else if (_state == State::WaitingForFullyInModeFromReset)

    {
        ResetCommandFailed();
        if (IsFullyInDesiredMode())
        {
            SetState(State::InDesiredMode);
        }
        else
        {
            if (LastAcceptedCommandMatchesDesiredMode())
            {
                SetState(State::NotFullyInMode);
            }
            else
            {
                if (DesiredModeIsAvailable() &&
                    ECSCommandingIsAllowed() &&
                    RetryStandOffNotActive())
                {
                    SetState(State::CommandingMode);
                }
                else
                {
                    SetState(State::NotInDesiredMode);
                }
            }
        }
    }
    else if (_state == State::WaitingForFullyInModeFromTransition)

    {
        ModeCommandFailed();
        if (IsFullyInDesiredMode())
        {
            SetState(State::InDesiredMode);
        }
        else
        {
            if (LastAcceptedCommandMatchesDesiredMode())
            {
                SetState(State::NotFullyInMode);
            }
            else
            {
                if (DesiredModeIsAvailable() &&
                    ECSCommandingIsAllowed() &&
                    RetryStandOffNotActive())
                {
                    SetState(State::CommandingMode);
                }
                else
                {
                    SetState(State::NotInDesiredMode);
                }
            }
        }
    }
    else if (_state == State::CommandingReset)

    {
        ResetCommandNotActioned();
        if (IsFullyInDesiredMode())
        {
            SetState(State::InDesiredMode);
        }
        else
        {
            if (LastAcceptedCommandMatchesDesiredMode())
            {
                SetState(State::NotFullyInMode);
            }
            else
            {
                if (DesiredModeIsAvailable() &&
                    ECSCommandingIsAllowed() &&
                    RetryStandOffNotActive())
                {
                    SetState(State::CommandingMode);
                }
                else
                {
                    SetState(State::NotInDesiredMode);
                }
            }
        }
    }
    else if (_state == State::ResetInProgress)

    {
        ResetCommandTimedOut();
        if (IsFullyInDesiredMode())
        {
            SetState(State::InDesiredMode);
        }
        else
        {
            if (LastAcceptedCommandMatchesDesiredMode())
            {
                SetState(State::NotFullyInMode);
            }
            else
            {
                if (DesiredModeIsAvailable() &&
                    ECSCommandingIsAllowed() &&
                    RetryStandOffNotActive())
                {
                    SetState(State::CommandingMode);
                }
                else
                {
                    SetState(State::NotInDesiredMode);
                }
            }
        }
    }
    else if (_state == State::WaitForFeedbackUpdate)

    {
        FeedbackUpdated();
        if (IsFullyInDesiredMode())
        {
            SetState(State::InDesiredMode);
        }
        else
        {
            if (LastAcceptedCommandMatchesDesiredMode())
            {
                SetState(State::NotFullyInMode);
            }
            else
            {
                if (DesiredModeIsAvailable() &&
                    ECSCommandingIsAllowed() &&
                    RetryStandOffNotActive())
                {
                    SetState(State::CommandingMode);
                }
                else
                {
                    SetState(State::NotInDesiredMode);
                }
            }
        }
    }
    else if (_state == State::CommandingMode)

    {
        ModeCommandNotActioned();
        if (IsFullyInDesiredMode())
        {
            SetState(State::InDesiredMode);
        }
        else
        {
            if (LastAcceptedCommandMatchesDesiredMode())
            {
                SetState(State::NotFullyInMode);
            }
            else
            {
                if (DesiredModeIsAvailable() &&
                    ECSCommandingIsAllowed() &&
                    RetryStandOffNotActive())
                {
                    SetState(State::CommandingMode);
                }
                else
                {
                    SetState(State::NotInDesiredMode);
                }
            }
        }
    }
    else
    {
        // In some other state


    }
}
void BaseDanfossVesselModeControlSTM::ResetStarted()

{
    if (_state == State::CommandingReset)

    {
        SetState(State::ResetInProgress);
    }
    else
    {
        // In some other state


    }
}
void BaseDanfossVesselModeControlSTM::FullyInDesiredMode()

{
    if (_state == State::NotFullyInMode)

    {
        SetState(State::InDesiredMode);
    }
    else
    {
        // In some other state


    }
}
void BaseDanfossVesselModeControlSTM::DanfossReportsTimeout()

{
    if (_state == State::ResetInProgress)

    {
        ResetCommandTimedOut();
        if (IsFullyInDesiredMode())
        {
            SetState(State::InDesiredMode);
        }
        else
        {
            if (LastAcceptedCommandMatchesDesiredMode())
            {
                SetState(State::NotFullyInMode);
            }
            else
            {
                if (DesiredModeIsAvailable() &&
                    ECSCommandingIsAllowed() &&
                    RetryStandOffNotActive())
                {
                    SetState(State::CommandingMode);
                }
                else
                {
                    SetState(State::NotInDesiredMode);
                }
            }
        }
    }
    else if (_state == State::TransitionInProgress)

    {
        ModeCommandTimedOut();
        if (IsFullyInDesiredMode())
        {
            SetState(State::InDesiredMode);
        }
        else
        {
            if (LastAcceptedCommandMatchesDesiredMode())
            {
                SetState(State::NotFullyInMode);
            }
            else
            {
                if (DesiredModeIsAvailable() &&
                    ECSCommandingIsAllowed() &&
                    RetryStandOffNotActive())
                {
                    SetState(State::CommandingMode);
                }
                else
                {
                    SetState(State::NotInDesiredMode);
                }
            }
        }
    }
    else
    {
        // In some other state


    }
}
void BaseDanfossVesselModeControlSTM::FullyInCommandedMode()

{
    if (_state == State::WaitingForFullyInModeFromReset)

    {
        ResetCommandSucceeded();
        if (IsFullyInDesiredMode())
        {
            SetState(State::InDesiredMode);
        }
        else
        {
            if (LastAcceptedCommandMatchesDesiredMode())
            {
                SetState(State::NotFullyInMode);
            }
            else
            {
                if (DesiredModeIsAvailable() &&
                    ECSCommandingIsAllowed() &&
                    RetryStandOffNotActive())
                {
                    SetState(State::CommandingMode);
                }
                else
                {
                    SetState(State::NotInDesiredMode);
                }
            }
        }
    }
    else if (_state == State::WaitingForFullyInModeFromTransition)

    {
        ModeCommandSucceeded();
        if (IsFullyInDesiredMode())
        {
            SetState(State::InDesiredMode);
        }
        else
        {
            if (LastAcceptedCommandMatchesDesiredMode())
            {
                SetState(State::NotFullyInMode);
            }
            else
            {
                if (DesiredModeIsAvailable() &&
                    ECSCommandingIsAllowed() &&
                    RetryStandOffNotActive())
                {
                    SetState(State::CommandingMode);
                }
                else
                {
                    SetState(State::NotInDesiredMode);
                }
            }
        }
    }
    else
    {
        // In some other state


    }
}
void BaseDanfossVesselModeControlSTM::ECSCommsOffline()

{
    if (InRunning())

    {
        SetState(State::ECSOffline);
    }
    else
    {
        // In some other state


    }
}
void BaseDanfossVesselModeControlSTM::ECSCommsOnline()

{
    if (_state == State::ECSOffline)

    {
        SetState(State::WaitForFeedbackUpdate);
    }
    else
    {
        // In some other state


    }
}
void BaseDanfossVesselModeControlSTM::CurrentVesselModeChanged()

{
    if (InSteadyState())

    {
        CurrentVesselModeChangedUnexpectedly();
        SetState(State::WaitForFeedbackUpdate);
    }
    else
    {
        // In some other state


    }
}
/// Returns true if the given state is a substate of the Running region


bool BaseDanfossVesselModeControlSTM::SubstateOfRunning(State state) const
{     // remove compiler warning for potentially unused variable


    (void)state;
    return SubstateOfModeReset(state)
    || SubstateOfModeTransitioning(state)
    || SubstateOfSteadyState(state)
    || SubstateOfNotFullyFunctional(state)
    ;
}
/// Returns true if the current state is part of the Running region


bool BaseDanfossVesselModeControlSTM::InRunning() const
{
    return SubstateOfRunning(_state);
}
/// Returns true if the given state is a substate of the Mode Reset region


bool BaseDanfossVesselModeControlSTM::SubstateOfModeReset(State state) const
{     // remove compiler warning for potentially unused variable


    (void)state;
    return state == State::CommandingReset
    || state == State::ResetInProgress
    || state == State::WaitingForFullyInModeFromReset
    ;
}
/// Returns true if the current state is part of the Mode Reset region


bool BaseDanfossVesselModeControlSTM::InModeReset() const
{
    return SubstateOfModeReset(_state);
}
/// Returns true if the given state is a substate of the Mode Transitioning region


bool BaseDanfossVesselModeControlSTM::SubstateOfModeTransitioning(State state) const
{     // remove compiler warning for potentially unused variable


    (void)state;
    return state == State::CommandingMode
    || state == State::TransitionInProgress
    || state == State::WaitingForFullyInModeFromTransition
    ;
}
/// Returns true if the current state is part of the Mode Transitioning region


bool BaseDanfossVesselModeControlSTM::InModeTransitioning() const
{
    return SubstateOfModeTransitioning(_state);
}
/// Returns true if the given state is a substate of the Steady State region


bool BaseDanfossVesselModeControlSTM::SubstateOfSteadyState(State state) const
{     // remove compiler warning for potentially unused variable


    (void)state;
    return state == State::InDesiredMode
    || state == State::NotFullyInMode
    || state == State::NotInDesiredMode
    ;
}
/// Returns true if the current state is part of the Steady State region


bool BaseDanfossVesselModeControlSTM::InSteadyState() const
{
    return SubstateOfSteadyState(_state);
}
/// Returns true if the given state is a substate of the Not Fully Functional region


bool BaseDanfossVesselModeControlSTM::SubstateOfNotFullyFunctional(State state) const
{     // remove compiler warning for potentially unused variable


    (void)state;
    return state == State::WaitForFeedbackUpdate
    || state == State::ECSOffline
    ;
}
/// Returns true if the current state is part of the Not Fully Functional region


bool BaseDanfossVesselModeControlSTM::InNotFullyFunctional() const
{
    return SubstateOfNotFullyFunctional(_state);
}
/// Performs a state change by moving from the current state to the


/// new given state.


///


void BaseDanfossVesselModeControlSTM::SetState(State state)
{
    State previous = _state;
    ExitTo(state);
    _state = state;
    EnterFrom(previous);
    Changed(previous, state);
}
/// Performs any actions on exiting a state.


void BaseDanfossVesselModeControlSTM::ExitTo(State next)
{
    // remove compiler warning for potentially unused variable


    (void)next;
    // NOTE this switches on the CURRENT '_state'


    switch (_state)
    {
    case State::CommandingReset:
        break;
    case State::ResetInProgress:
        break;
    case State::WaitingForFullyInModeFromReset:
        break;
    case State::CommandingMode:
        break;
    case State::TransitionInProgress:
        break;
    case State::WaitingForFullyInModeFromTransition:
        break;
    case State::InDesiredMode:
        break;
    case State::NotFullyInMode:
        break;
    case State::NotInDesiredMode:
        break;
    case State::WaitForFeedbackUpdate:
        break;
    case State::ECSOffline:
        break;
    case State::StartupDelay:
        break;
    case State::Invalid:
    default:
        break;
    }
}
/// Performs any actions on entering a state


void BaseDanfossVesselModeControlSTM::EnterFrom(State previous)
{
    // remove compiler warning for potentially unused variable


    (void)previous;
    // NOTE this switches on the CURRENT '_state'


    switch (_state)
    {
    case State::CommandingReset:
        CommandReset();
        break;
    case State::ResetInProgress:
        StartCommandTimer();
        break;
    case State::WaitingForFullyInModeFromReset:
        StartFullyInModeTimer();
        break;
    case State::CommandingMode:
        CommandMode();
        break;
    case State::TransitionInProgress:
        StartCommandTimer();
        break;
    case State::WaitingForFullyInModeFromTransition:
        StartFullyInModeTimer();
        break;
    case State::InDesiredMode:
        break;
    case State::NotFullyInMode:
        break;
    case State::NotInDesiredMode:
        break;
    case State::WaitForFeedbackUpdate:
        StartStableFeedbackTimer();
        break;
    case State::ECSOffline:
        break;
    case State::StartupDelay:
        StartStableFeedbackTimer();
        break;
    case State::Invalid:
    default:
        break;
    }
}
/// Call to initialize the state machine including moving to the


/// initial state.


///


void BaseDanfossVesselModeControlSTM::StartMachine()
{
    _state = State::Invalid;
    SetState(State::StartupDelay);
}
}
