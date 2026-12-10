/// ShaftBrakeSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.


///


/// Automagically generated - Do not edit!


///


/// Generator:


///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py


/// XML Model:


///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py


/// Generator Command Line:


///     -m ShaftBrakeSTM -Dpower_2_states=1 -o Source/Generated/BaseShaftBrakeSTM.cpp -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.cpp.tmpl Source/ShaftBrakeSTM.mdxml


///


/// $generated


///


//Includes


#include <stdint.h>
#include "BaseShaftBrakeSTM.h"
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


    void BaseShaftBrakeSTM::ShaftEngagementFeedbackNeutral()

    {
        if (_state == State::ReduceThrottle)

        {
            SetState(State::GearShiftDeny);
        }
        else if (_state == State::DisengageGearbox)

        {
            SetState(State::GearShiftDeny);
        }
        else if (_state == State::ManualShaftBrakeActiveDisengageGearbox)

        {
            SetState(State::ManualShaftBrakeActive);
        }
        else if (_state == State::ManualShaftBrakeActiveDelay)

        {
            SetState(State::ManualShaftBrakeActive);
        }
        else
        {
            // In some other state


        }
    }
    void BaseShaftBrakeSTM::ShaftBrakeTimerExpired()

    {
        if (_state == State::NotificationShaftBrakeFailed)

        {
            if (InputShaftBrakeEngaged())
            {
                SetState(State::ReduceThrottle);
            }
            else
            {
                SetState(State::ShaftBrakeUnavailable);
            }
        }
        else if (_state == State::ShaftBrakeDeactivateGearRequest)

        {
            if (InputShaftBrakeEngaged())
            {
                SetState(State::ReduceThrottle);
            }
            else
            {
                SetState(State::ShaftBrakeUnavailable);
            }
        }
        else if (_state == State::ShaftBrakeDeactivate)

        {
            if (InputShaftBrakeEngaged())
            {
                SetState(State::ReduceThrottle);
            }
            else
            {
                SetState(State::ShaftBrakeUnavailable);
            }
        }
        else if (_state == State::ReduceThrottle)

        {
            SetState(State::DisengageGearbox);
        }
        else if (_state == State::ManualShaftBrakeActiveDelay)

        {
            SetState(State::ManualShaftBrakeActiveDisengageGearbox);
        }
        else if (_state == State::ShaftBrakeActiveRequest)

        {
            SetState(State::ShaftBrakeActiveMonitor);
        }
        else if (_state == State::ShaftBrakeActiveDelay)

        {
            SetState(State::ShaftBrakeActiveRequest);
        }
        else
        {
            // In some other state


        }
    }
    void BaseShaftBrakeSTM::InputBrakeFailed()

    {
        if (_state == State::ShaftBrakeUnavailable)

        {
            SetState(State::ShaftBrakeFailure);
        }
        else if (InAutoShaftBrakeActive())

        {
            SetState(State::ShaftBrakeFailure);
        }
        else
        {
            // In some other state


        }
    }
    void BaseShaftBrakeSTM::InputBrakeInhibited()

    {
        if (_state == State::ShaftBrakeUnavailable)

        {
            SetState(State::ShaftBrakeInhibited);
        }
        else if (InAutoShaftBrakeActive())

        {
            SetState(State::ShaftBrakeInhibited);
        }
        else
        {
            // In some other state


        }
    }
    void BaseShaftBrakeSTM::InputBrakeEngaged()

    {
        if (_state == State::ShaftBrakeFailure)

        {
            SetState(State::ReduceThrottle);
        }
        else if (_state == State::ShaftBrakeInhibited)

        {
            SetState(State::ReduceThrottle);
        }
        else if (_state == State::ShaftBrakeUnavailable)

        {
            SetState(State::ReduceThrottle);
        }
        else if (_state == State::ShaftBrakeActiveRequest)

        {
            SetState(State::ShaftBrakeActiveMonitor);
        }
        else if (_state == State::ManualShaftBrakeInactive)

        {
            if (ShaftEngagementFeedbackIsNeutral()&&
                ShaftEngagementDemandIsNeutral())
            {
                SetState(State::ManualShaftBrakeActive);
            }
            else
            {
                SetState(State::ManualShaftBrakeActiveDelay);
            }
        }
        else
        {
            // In some other state


        }
    }
    void BaseShaftBrakeSTM::InputBrakeNotEngaged()

    {
        if (InManualShaftBrakeActive())

        {
            SetState(State::ManualShaftBrakeInactive);
        }
        else if (InShaftBrakeEngagedFault())

        {
            SetState(State::ShaftBrakeUnavailable);
        }
        else
        {
            // In some other state


        }
    }
    void BaseShaftBrakeSTM::InputBrakeNotFailed()

    {
        if (_state == State::ShaftBrakeFailure)

        {
            SetState(State::ShaftBrakeUnavailable);
        }
        else
        {
            // In some other state


        }
    }
    void BaseShaftBrakeSTM::InputBrakeNotInhibited()

    {
        if (_state == State::ShaftBrakeInhibited)

        {
            SetState(State::ShaftBrakeUnavailable);
        }
        else
        {
            // In some other state


        }
    }
    void BaseShaftBrakeSTM::ActivateShaftBrake()

    {
        if (_state == State::ShaftBrakeUnavailable && (ShaftEngagementFeedbackIsNeutral()&&
            ShaftEngagementDemandIsNeutral()&&
            ShaftSpeedIsBelowOrEqualThreshold()))

    {
        SetState(State::ShaftBrakeActiveDelay);
    }
    else
    {
        // In some other state


    }
}
void BaseShaftBrakeSTM::DeactivateShaftBrake()

{
    if (_state == State::ShaftBrakeDeactivateGearRequest)

    {
        SetState(State::ShaftBrakeUnavailable);
    }
    else if (InAutoShaftBrakeActive())

    {
        SetState(State::ShaftBrakeDeactivate);
    }
    else
    {
        // In some other state


    }
}
void BaseShaftBrakeSTM::ShaftEngagementDemandIsNeutralOrShiftInhibited()

{
    if (_state == State::ShaftBrakeDeactivateGearRequest)

    {
        SetState(State::ShaftBrakeActiveDelay);
    }
    else
    {
        // In some other state


    }
}
void BaseShaftBrakeSTM::GearDemandIsNotNeutral()

{
    if (InAutoShaftBrakeActive() && (GearShiftNotInhibited()))

    {
        SetState(State::ShaftBrakeDeactivateGearRequest);
    }
    else
    {
        // In some other state


    }
}
void BaseShaftBrakeSTM::ShaftEngagementFeedbackNotNeutral()

{
    if (_state == State::GearShiftDeny)

    {
        SetState(State::DisengageGearbox);
    }
    else if (_state == State::ManualShaftBrakeActive)

    {
        SetState(State::ManualShaftBrakeActiveDisengageGearbox);
    }
    else if (InAutoShaftBrakeActive())

    {
        SetState(State::ShaftBrakeDeactivate);
    }
    else
    {
        // In some other state


    }
}
void BaseShaftBrakeSTM::Stop()

{
    if (InNotificationShaftBrakeFailed())

    {
        SetState(State::Stopped);
    }
    else
    {
        // In some other state


    }
}
void BaseShaftBrakeSTM::ShaftSpeedIsAboveThreshold()

{
    if (_state == State::ShaftBrakeActiveMonitor)

    {
        SetState(State::NotificationShaftBrakeFailed);
    }
    else
    {
        // In some other state


    }
}
/// Returns true if the given state is a substate of the Notification Shaft Brake Failed region


bool BaseShaftBrakeSTM::SubstateOfNotificationShaftBrakeFailed(State state) const
{     // remove compiler warning for potentially unused variable


    (void)state;
    static const uint32_t mask =
    static_cast<uint32_t>(State::ShaftBrakeActiveDelay)
    | static_cast<uint32_t>(State::ShaftBrakeActiveRequest)
    | static_cast<uint32_t>(State::ShaftBrakeActiveMonitor)
    | static_cast<uint32_t>(State::ShaftBrakeUnavailable)
    | static_cast<uint32_t>(State::ShaftBrakeFailure)
    | static_cast<uint32_t>(State::ReduceThrottle)
    | static_cast<uint32_t>(State::DisengageGearbox)
    | static_cast<uint32_t>(State::GearShiftDeny)
    | static_cast<uint32_t>(State::ShaftBrakeInhibited)
    | static_cast<uint32_t>(State::ShaftBrakeDeactivateGearRequest)
    | static_cast<uint32_t>(State::ShaftBrakeDisabled)
    | static_cast<uint32_t>(State::ManualShaftBrakeInactive)
    | static_cast<uint32_t>(State::ManualShaftBrakeActiveDelay)
    | static_cast<uint32_t>(State::ManualShaftBrakeActiveDisengageGearbox)
    | static_cast<uint32_t>(State::ManualShaftBrakeActive)
    | static_cast<uint32_t>(State::ShaftBrakeDeactivate)
    | static_cast<uint32_t>(State::NotificationShaftBrakeFailed)
    ;
    return (static_cast<uint32_t>(state) & mask) != 0;
}
/// Returns true if the current state is part of the Notification Shaft Brake Failed region


bool BaseShaftBrakeSTM::InNotificationShaftBrakeFailed() const
{
    return SubstateOfNotificationShaftBrakeFailed(_state);
}
/// Returns true if the given state is a substate of the Auto ShaftBrakeActive region


bool BaseShaftBrakeSTM::SubstateOfAutoShaftBrakeActive(State state) const
{     // remove compiler warning for potentially unused variable


    (void)state;
    static const uint32_t mask =
    static_cast<uint32_t>(State::ShaftBrakeActiveDelay)
    | static_cast<uint32_t>(State::ShaftBrakeActiveRequest)
    | static_cast<uint32_t>(State::ShaftBrakeActiveMonitor)
    ;
    return (static_cast<uint32_t>(state) & mask) != 0;
}
/// Returns true if the current state is part of the Auto ShaftBrakeActive region


bool BaseShaftBrakeSTM::InAutoShaftBrakeActive() const
{
    return SubstateOfAutoShaftBrakeActive(_state);
}
/// Returns true if the given state is a substate of the Auto ShaftBrakeInactive region


bool BaseShaftBrakeSTM::SubstateOfAutoShaftBrakeInactive(State state) const
{     // remove compiler warning for potentially unused variable


    (void)state;
    static const uint32_t mask =
    static_cast<uint32_t>(State::ShaftBrakeUnavailable)
    | static_cast<uint32_t>(State::ShaftBrakeFailure)
    | static_cast<uint32_t>(State::ReduceThrottle)
    | static_cast<uint32_t>(State::DisengageGearbox)
    | static_cast<uint32_t>(State::GearShiftDeny)
    | static_cast<uint32_t>(State::ShaftBrakeInhibited)
    ;
    return (static_cast<uint32_t>(state) & mask) != 0;
}
/// Returns true if the current state is part of the Auto ShaftBrakeInactive region


bool BaseShaftBrakeSTM::InAutoShaftBrakeInactive() const
{
    return SubstateOfAutoShaftBrakeInactive(_state);
}
/// Returns true if the given state is a substate of the Shaft Brake Failed region


bool BaseShaftBrakeSTM::SubstateOfShaftBrakeFailed(State state) const
{     // remove compiler warning for potentially unused variable


    (void)state;
    static const uint32_t mask =
    static_cast<uint32_t>(State::ShaftBrakeFailure)
    | static_cast<uint32_t>(State::ReduceThrottle)
    | static_cast<uint32_t>(State::DisengageGearbox)
    | static_cast<uint32_t>(State::GearShiftDeny)
    ;
    return (static_cast<uint32_t>(state) & mask) != 0;
}
/// Returns true if the current state is part of the Shaft Brake Failed region


bool BaseShaftBrakeSTM::InShaftBrakeFailed() const
{
    return SubstateOfShaftBrakeFailed(_state);
}
/// Returns true if the given state is a substate of the Shaft Brake Engaged Fault region


bool BaseShaftBrakeSTM::SubstateOfShaftBrakeEngagedFault(State state) const
{     // remove compiler warning for potentially unused variable


    (void)state;
    static const uint32_t mask =
    static_cast<uint32_t>(State::ReduceThrottle)
    | static_cast<uint32_t>(State::DisengageGearbox)
    | static_cast<uint32_t>(State::GearShiftDeny)
    ;
    return (static_cast<uint32_t>(state) & mask) != 0;
}
/// Returns true if the current state is part of the Shaft Brake Engaged Fault region


bool BaseShaftBrakeSTM::InShaftBrakeEngagedFault() const
{
    return SubstateOfShaftBrakeEngagedFault(_state);
}
/// Returns true if the given state is a substate of the Manual Shaft Brake Active region


bool BaseShaftBrakeSTM::SubstateOfManualShaftBrakeActive(State state) const
{     // remove compiler warning for potentially unused variable


    (void)state;
    static const uint32_t mask =
    static_cast<uint32_t>(State::ManualShaftBrakeActiveDelay)
    | static_cast<uint32_t>(State::ManualShaftBrakeActiveDisengageGearbox)
    | static_cast<uint32_t>(State::ManualShaftBrakeActive)
    ;
    return (static_cast<uint32_t>(state) & mask) != 0;
}
/// Returns true if the current state is part of the Manual Shaft Brake Active region


bool BaseShaftBrakeSTM::InManualShaftBrakeActive() const
{
    return SubstateOfManualShaftBrakeActive(_state);
}
/// Performs a state change by moving from the current state to the


/// new given state.


///


void BaseShaftBrakeSTM::SetState(State state)
{
    State previous = _state;
    ExitTo(state);
    _state = state;
    EnterFrom(previous);
    Changed(previous, state);
}
/// Performs any actions on exiting a state.


void BaseShaftBrakeSTM::ExitTo(State next)
{
    // remove compiler warning for potentially unused variable


    (void)next;
    // NOTE this switches on the CURRENT '_state'


    switch (_state)
    {
    case State::ShaftBrakeActiveDelay:
        break;
    case State::ShaftBrakeActiveRequest:
        break;
    case State::ShaftBrakeActiveMonitor:
        break;
    case State::ShaftBrakeUnavailable:
        break;
    case State::ShaftBrakeFailure:
        break;
    case State::ReduceThrottle:
        break;
    case State::DisengageGearbox:
        break;
    case State::GearShiftDeny:
        break;
    case State::ShaftBrakeInhibited:
        break;
    case State::ShaftBrakeDeactivateGearRequest:
        break;
    case State::ShaftBrakeDisabled:
        break;
    case State::ManualShaftBrakeInactive:
        break;
    case State::ManualShaftBrakeActiveDelay:
        break;
    case State::ManualShaftBrakeActiveDisengageGearbox:
        break;
    case State::ManualShaftBrakeActive:
        break;
    case State::ShaftBrakeDeactivate:
        break;
    case State::NotificationShaftBrakeFailed:
        break;
    case State::Stopped:
        break;
    case State::Invalid:
    default:
        break;
    }
}
/// Performs any actions on entering a state


void BaseShaftBrakeSTM::EnterFrom(State previous)
{
    // remove compiler warning for potentially unused variable


    (void)previous;
    // NOTE this switches on the CURRENT '_state'


    switch (_state)
    {
    case State::ShaftBrakeActiveDelay:
        break;
    case State::ShaftBrakeActiveRequest:
        break;
    case State::ShaftBrakeActiveMonitor:
        break;
    case State::ShaftBrakeUnavailable:
        break;
    case State::ShaftBrakeFailure:
        break;
    case State::ReduceThrottle:
        break;
    case State::DisengageGearbox:
        break;
    case State::GearShiftDeny:
        break;
    case State::ShaftBrakeInhibited:
        break;
    case State::ShaftBrakeDeactivateGearRequest:
        break;
    case State::ShaftBrakeDisabled:
        break;
    case State::ManualShaftBrakeInactive:
        break;
    case State::ManualShaftBrakeActiveDelay:
        break;
    case State::ManualShaftBrakeActiveDisengageGearbox:
        break;
    case State::ManualShaftBrakeActive:
        break;
    case State::ShaftBrakeDeactivate:
        break;
    case State::NotificationShaftBrakeFailed:
        break;
    case State::Stopped:
        break;
    case State::Invalid:
    default:
        break;
    }
}
/// Call to initialize the state machine including moving to the


/// initial state.


///


void BaseShaftBrakeSTM::StartMachine()
{
    _state = State::Invalid;
    if (IsNotFitted())
    {
        SetState(State::ShaftBrakeDisabled);
    }
    else
    {
        if (IsManual())
        {
            SetState(State::ManualShaftBrakeInactive);
        }
        else
        {
            SetState(State::ShaftBrakeUnavailable);
        }
    }
}
}
