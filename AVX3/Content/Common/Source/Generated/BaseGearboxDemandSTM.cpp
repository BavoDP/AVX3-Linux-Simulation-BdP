/// GearboxDemandSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.


///


/// Automagically generated - Do not edit!


///


/// Generator:


///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py


/// XML Model:


///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py


/// Generator Command Line:


///     -m GearboxDemandSTM -Dpower_2_states=1 -o Source/Generated/BaseGearboxDemandSTM.cpp -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.cpp.tmpl Source/GearboxDemandSTM.mdxml


///


/// $generated


///


//Includes


#include <stdint.h>
#include "BaseGearboxDemandSTM.h"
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


    void BaseGearboxDemandSTM::GearboxButtonPressed()

    {
        if (_state == State::Unknown)

        {
            SetState(State::RequestingNeutral);
        }
        else if (InDemandDrive())

        {
            if (GearboxButtonIsAvailable())
            {
                SetState(State::RequestingNeutralFromDrive);
            }
            else
            {
                Emit(Signal::GearboxButtonUnavailable);
                if (_lastDemanddriveState == State::Invalid)
                {
                    SetState(State::RequestingDrive);
                }
                else
                {
                    SetState(_lastDemanddriveState);
                }
            }
        }
        else if (InDemandNeutral())

        {
            if (GearboxButtonIsAvailable())
            {
                SetState(State::RequestingDrive);
            }
            else
            {
                Emit(Signal::GearboxButtonUnavailable);
                if (_lastDemandneutralState == State::Invalid)
                {
                    SetState(State::RequestingNeutral);
                }
                else
                {
                    SetState(_lastDemandneutralState);
                }
            }
        }
        else
        {
            // In some other state


        }
    }
    void BaseGearboxDemandSTM::GearboxButtonHeld()

    {
        if (_state == State::AchievedNeutral)

        {
            if (GearboxButtonIsAvailable())
            {
                if (BackflushIsAvailable())
                {
                    SetState(State::RequestingBackflush);
                }
                else
                {
                    Emit(Signal::BackflushUnavailable);
                    SetState(State::AchievedNeutral);
                }
            }
            else
            {
                Emit(Signal::GearboxButtonUnavailable);
                SetState(State::AchievedNeutral);
            }
        }
        else
        {
            // In some other state


        }
    }
    void BaseGearboxDemandSTM::GearboxButtonReleased()

    {
        if (InDemandBackflush())

        {
            if (GearboxButtonIsAvailable())
            {
                SetState(State::RequestingNeutral);
            }
            else
            {
                Emit(Signal::GearboxButtonUnavailable);
                if (_lastDemandbackflushState == State::Invalid)
                {
                    SetState(State::RequestingBackflush);
                }
                else
                {
                    SetState(_lastDemandbackflushState);
                }
            }
        }
        else
        {
            // In some other state


        }
    }
    void BaseGearboxDemandSTM::WaitForGearChangeTimerExpired()

    {
        if (_state == State::RequestingNeutralFromDrive)

        {
            SetState(State::RequestingDrive);
        }
        else if (_state == State::RequestingBackflush)

        {
            SetState(State::RequestingNeutral);
        }
        else if (_state == State::RequestingDrive)

        {
            SetState(State::RequestingNeutral);
        }
        else
        {
            // In some other state


        }
    }
    void BaseGearboxDemandSTM::ForceBackflush()

    {
        if (InRunning())

        {
            SetState(State::RequestingBackflush);
        }
        else
        {
            // In some other state


        }
    }
    void BaseGearboxDemandSTM::ForceNeutral()

    {
        if (_state == State::Unknown)

        {
            SetState(State::RequestingNeutral);
        }
        else if (InDemandBackflush())

        {
            SetState(State::RequestingNeutral);
        }
        else if (InDemandDrive())

        {
            SetState(State::RequestingNeutralFromDrive);
        }
        else
        {
            // In some other state


        }
    }
    void BaseGearboxDemandSTM::ForceDrive()

    {
        if (InRunning())

        {
            SetState(State::RequestingDrive);
        }
        else
        {
            // In some other state


        }
    }
    void BaseGearboxDemandSTM::FeedbackIsDrive()

    {
        if (_state == State::RequestingDrive)

        {
            SetState(State::AchievedDrive);
        }
        else
        {
            // In some other state


        }
    }
    void BaseGearboxDemandSTM::FeedbackIsNeutral()

    {
        if (_state == State::Unknown)

        {
            SetState(State::RequestingNeutral);
        }
        else if (InWaitingForNeutral())

        {
            SetState(State::AchievedNeutral);
        }
        else
        {
            // In some other state


        }
    }
    void BaseGearboxDemandSTM::FeedbackIsBackflush()

    {
        if (_state == State::RequestingBackflush)

        {
            SetState(State::AchievedBackflush);
        }
        else
        {
            // In some other state


        }
    }
    void BaseGearboxDemandSTM::ForceUnknown()

    {
        if (InRunning())

        {
            SetState(State::Unknown);
        }
        else
        {
            // In some other state


        }
    }
    void BaseGearboxDemandSTM::ForceNotFitted()

    {
        if (InRunning())

        {
            SetState(State::NotFitted);
        }
        else
        {
            // In some other state


        }
    }
    void BaseGearboxDemandSTM::GearboxFitted()

    {
        if (InStopped())

        {
            SetState(State::RequestingNeutral);
        }
        else
        {
            // In some other state


        }
    }
    /// Returns true if the given state is a substate of the Running region


    bool BaseGearboxDemandSTM::SubstateOfRunning(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::RequestingBackflush)
        | static_cast<uint32_t>(State::AchievedBackflush)
        | static_cast<uint32_t>(State::RequestingDrive)
        | static_cast<uint32_t>(State::AchievedDrive)
        | static_cast<uint32_t>(State::AchievedNeutral)
        | static_cast<uint32_t>(State::RequestingNeutralFromDrive)
        | static_cast<uint32_t>(State::RequestingNeutral)
        | static_cast<uint32_t>(State::Unknown)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Running region


    bool BaseGearboxDemandSTM::InRunning() const
    {
        return SubstateOfRunning(_state);
    }
    /// Returns true if the given state is a substate of the Demand Backflush region


    bool BaseGearboxDemandSTM::SubstateOfDemandBackflush(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::RequestingBackflush)
        | static_cast<uint32_t>(State::AchievedBackflush)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Demand Backflush region


    bool BaseGearboxDemandSTM::InDemandBackflush() const
    {
        return SubstateOfDemandBackflush(_state);
    }
    /// Returns true if the given state is a substate of the Demand Drive region


    bool BaseGearboxDemandSTM::SubstateOfDemandDrive(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::RequestingDrive)
        | static_cast<uint32_t>(State::AchievedDrive)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Demand Drive region


    bool BaseGearboxDemandSTM::InDemandDrive() const
    {
        return SubstateOfDemandDrive(_state);
    }
    /// Returns true if the given state is a substate of the Demand Neutral region


    bool BaseGearboxDemandSTM::SubstateOfDemandNeutral(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::AchievedNeutral)
        | static_cast<uint32_t>(State::RequestingNeutralFromDrive)
        | static_cast<uint32_t>(State::RequestingNeutral)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Demand Neutral region


    bool BaseGearboxDemandSTM::InDemandNeutral() const
    {
        return SubstateOfDemandNeutral(_state);
    }
    /// Returns true if the given state is a substate of the Waiting For Neutral region


    bool BaseGearboxDemandSTM::SubstateOfWaitingForNeutral(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::RequestingNeutralFromDrive)
        | static_cast<uint32_t>(State::RequestingNeutral)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Waiting For Neutral region


    bool BaseGearboxDemandSTM::InWaitingForNeutral() const
    {
        return SubstateOfWaitingForNeutral(_state);
    }
    /// Returns true if the given state is a substate of the Stopped region


    bool BaseGearboxDemandSTM::SubstateOfStopped(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::NotFitted)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Stopped region


    bool BaseGearboxDemandSTM::InStopped() const
    {
        return SubstateOfStopped(_state);
    }
    /// Performs a state change by moving from the current state to the


    /// new given state.


    ///


    void BaseGearboxDemandSTM::SetState(State state)
    {
        State previous = _state;
        ExitTo(state);
        _state = state;
        if (SubstateOfDemandBackflush(state))
        {
            _lastDemandbackflushState = state;
        }
        if (SubstateOfDemandDrive(state))
        {
            _lastDemanddriveState = state;
        }
        if (SubstateOfDemandNeutral(state))
        {
            _lastDemandneutralState = state;
        }
        EnterFrom(previous);
        Changed(previous, state);
    }
    /// Performs any actions on exiting a state.


    void BaseGearboxDemandSTM::ExitTo(State next)
    {
        // remove compiler warning for potentially unused variable


        (void)next;
        // NOTE this switches on the CURRENT '_state'


        switch (_state)
        {
        case State::RequestingBackflush:
            break;
        case State::AchievedBackflush:
            break;
        case State::RequestingDrive:
            break;
        case State::AchievedDrive:
            break;
        case State::AchievedNeutral:
            break;
        case State::RequestingNeutralFromDrive:
            break;
        case State::RequestingNeutral:
            break;
        case State::Unknown:
            break;
        case State::NotFitted:
            break;
        case State::Invalid:
        default:
            break;
        }
    }
    /// Performs any actions on entering a state


    void BaseGearboxDemandSTM::EnterFrom(State previous)
    {
        // remove compiler warning for potentially unused variable


        (void)previous;
        if (InDemandBackflush() && !SubstateOfDemandBackflush(previous))
        {
            Emit(Signal::StartDemandingBackflush);
        }
        if (InDemandDrive() && !SubstateOfDemandDrive(previous))
        {
            Emit(Signal::StartDemandingDrive);
        }
        if (InDemandNeutral() && !SubstateOfDemandNeutral(previous))
        {
            Emit(Signal::StartDemandingNeutral);
        }
        // NOTE this switches on the CURRENT '_state'


        switch (_state)
        {
        case State::RequestingBackflush:
            StartWaitForGearChangeTimer();
            break;
        case State::AchievedBackflush:
            StopWaitForGearChangeTimer();
            break;
        case State::RequestingDrive:
            StartWaitForGearChangeTimer();
            break;
        case State::AchievedDrive:
            StopWaitForGearChangeTimer();
            break;
        case State::AchievedNeutral:
            StopWaitForGearChangeTimer();
            break;
        case State::RequestingNeutralFromDrive:
            StartWaitForGearChangeTimer();
            break;
        case State::RequestingNeutral:
            break;
        case State::Unknown:
            break;
        case State::NotFitted:
            break;
        case State::Invalid:
        default:
            break;
        }
    }
    /// Call to initialize the state machine including moving to the


    /// initial state.


    ///


    void BaseGearboxDemandSTM::StartMachine()
    {
        _state = State::Invalid;
        _lastDemandbackflushState = State::Invalid;
        _lastDemanddriveState = State::Invalid;
        _lastDemandneutralState = State::Invalid;
        SetState(State::RequestingNeutral);
    }
}
