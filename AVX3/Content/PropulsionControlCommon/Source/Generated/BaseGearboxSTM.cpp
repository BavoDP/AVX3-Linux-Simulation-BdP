/// GearboxSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.


///


/// Automagically generated - Do not edit!


///


/// Generator:


///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py


/// XML Model:


///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py


/// Generator Command Line:


///     -m GearboxSTM -Dpower_2_states=1 -o Source/Generated/BaseGearboxSTM.cpp -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.cpp.tmpl Source/GearboxSTM.mdxml


///


/// $generated


///


//Includes


#include <stdint.h>
#include "BaseGearboxSTM.h"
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


    void BaseGearboxSTM::WantDrive()

    {
        if (_state == State::CancellingDriveEngagement && (!ShiftInhibitedToDrive()))

        {
            SetState(State::EngagingDrive);
        }
        else if (_state == State::EngagingBackflush && (!ShiftInhibitedToNeutral()))

        {
            SetState(State::CancellingBackflushEngagement);
        }
        else if (_state == State::Backflush && (!ShiftInhibitedToNeutral()))

        {
            SetState(State::DisengagingBackflush);
        }
        else if (_state == State::Neutral && (!ShiftInhibitedToDrive() && FeedbackIsNeutral()))

        {
            SetState(State::EngagingDrive);
        }
        else
        {
            // In some other state


        }
    }
    void BaseGearboxSTM::WantNeutral()

    {
        if (_state == State::EngagingDrive && (!ShiftInhibitedToNeutral()))

        {
            SetState(State::CancellingDriveEngagement);
        }
        else if (_state == State::EngagingBackflush && (!ShiftInhibitedToNeutral()))

        {
            SetState(State::CancellingBackflushEngagement);
        }
        else if (_state == State::Drive && (!ShiftInhibitedToNeutral()))

        {
            SetState(State::DisengagingDrive);
        }
        else if (_state == State::Backflush && (!ShiftInhibitedToNeutral()))

        {
            SetState(State::DisengagingBackflush);
        }
        else
        {
            // In some other state


        }
    }
    void BaseGearboxSTM::WantBackflush()

    {
        if (_state == State::CancellingBackflushEngagement && (!ShiftInhibitedToBackflush() && BackflushIsFitted()))

        {
            SetState(State::EngagingBackflush);
        }
        else if (_state == State::EngagingDrive && (!ShiftInhibitedToNeutral()))

        {
            SetState(State::CancellingDriveEngagement);
        }
        else if (_state == State::Drive && (!ShiftInhibitedToNeutral()))

        {
            SetState(State::DisengagingDrive);
        }
        else if (_state == State::Neutral && (!ShiftInhibitedToBackflush() && BackflushIsFitted() && FeedbackIsNeutral()))

        {
            SetState(State::EngagingBackflush);
        }
        else
        {
            // In some other state


        }
    }
    void BaseGearboxSTM::ForceDrive()

    {
        if (InRunning())

        {
            SetState(State::Drive);
        }
        else
        {
            // In some other state


        }
    }
    void BaseGearboxSTM::ForceNeutral()

    {
        if (InRunning())

        {
            SetState(State::Neutral);
        }
        else
        {
            // In some other state


        }
    }
    void BaseGearboxSTM::ForceBackflush()

    {
        if (InRunning())

        {
            SetState(State::Backflush);
        }
        else
        {
            // In some other state


        }
    }
    void BaseGearboxSTM::ForceUnknown()

    {
    }
    void BaseGearboxSTM::FeedbackNeutral()

    {
        if (_state == State::CancellingBackflushEngagement)

        {
            SetState(State::Neutral);
        }
        else if (_state == State::CancellingDriveEngagement)

        {
            SetState(State::Neutral);
        }
        else if (_state == State::DisengagingBackflush)

        {
            SetState(State::Neutral);
        }
        else if (_state == State::DisengagingDrive)

        {
            SetState(State::Neutral);
        }
        else if (_state == State::Unknown)

        {
            SetState(State::Neutral);
        }
        else
        {
            // In some other state


        }
    }
    void BaseGearboxSTM::FeedbackBackflush()

    {
        if (_state == State::Unknown)

        {
            SetState(State::Backflush);
        }
        else if (_state == State::EngagingBackflush)

        {
            SetState(State::Backflush);
        }
        else
        {
            // In some other state


        }
    }
    void BaseGearboxSTM::FeedbackDrive()

    {
        if (_state == State::EngagingDrive)

        {
            SetState(State::Drive);
        }
        else if (_state == State::Unknown)

        {
            SetState(State::Drive);
        }
        else
        {
            // In some other state


        }
    }
    /// Returns true if the given state is a substate of the Running region


    bool BaseGearboxSTM::SubstateOfRunning(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::Neutral)
        | static_cast<uint32_t>(State::EngagingBackflush)
        | static_cast<uint32_t>(State::EngagingDrive)
        | static_cast<uint32_t>(State::CancellingDriveEngagement)
        | static_cast<uint32_t>(State::CancellingBackflushEngagement)
        | static_cast<uint32_t>(State::Drive)
        | static_cast<uint32_t>(State::DisengagingDrive)
        | static_cast<uint32_t>(State::Backflush)
        | static_cast<uint32_t>(State::DisengagingBackflush)
        | static_cast<uint32_t>(State::Unknown)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Running region


    bool BaseGearboxSTM::InRunning() const
    {
        return SubstateOfRunning(_state);
    }
    /// Returns true if the given state is a substate of the In Neutral region


    bool BaseGearboxSTM::SubstateOfInNeutral(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::Neutral)
        | static_cast<uint32_t>(State::EngagingBackflush)
        | static_cast<uint32_t>(State::EngagingDrive)
        | static_cast<uint32_t>(State::CancellingDriveEngagement)
        | static_cast<uint32_t>(State::CancellingBackflushEngagement)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the In Neutral region


    bool BaseGearboxSTM::InInNeutral() const
    {
        return SubstateOfInNeutral(_state);
    }
    /// Returns true if the given state is a substate of the In Drive region


    bool BaseGearboxSTM::SubstateOfInDrive(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::Drive)
        | static_cast<uint32_t>(State::DisengagingDrive)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the In Drive region


    bool BaseGearboxSTM::InInDrive() const
    {
        return SubstateOfInDrive(_state);
    }
    /// Returns true if the given state is a substate of the In Backflush region


    bool BaseGearboxSTM::SubstateOfInBackflush(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::Backflush)
        | static_cast<uint32_t>(State::DisengagingBackflush)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the In Backflush region


    bool BaseGearboxSTM::InInBackflush() const
    {
        return SubstateOfInBackflush(_state);
    }
    /// Performs a state change by moving from the current state to the


    /// new given state.


    ///


    void BaseGearboxSTM::SetState(State state)
    {
        State previous = _state;
        ExitTo(state);
        _state = state;
        EnterFrom(previous);
        Changed(previous, state);
    }
    /// Performs any actions on exiting a state.


    void BaseGearboxSTM::ExitTo(State next)
    {
        // remove compiler warning for potentially unused variable


        (void)next;
        // NOTE this switches on the CURRENT '_state'


        switch (_state)
        {
        case State::Neutral:
            break;
        case State::EngagingBackflush:
            break;
        case State::EngagingDrive:
            break;
        case State::CancellingDriveEngagement:
            break;
        case State::CancellingBackflushEngagement:
            break;
        case State::Drive:
            break;
        case State::DisengagingDrive:
            break;
        case State::Backflush:
            break;
        case State::DisengagingBackflush:
            break;
        case State::Unknown:
            break;
        case State::Invalid:
        default:
            break;
        }
    }
    /// Performs any actions on entering a state


    void BaseGearboxSTM::EnterFrom(State previous)
    {
        // remove compiler warning for potentially unused variable


        (void)previous;
        // NOTE this switches on the CURRENT '_state'


        switch (_state)
        {
        case State::Neutral:
            break;
        case State::EngagingBackflush:
            break;
        case State::EngagingDrive:
            break;
        case State::CancellingDriveEngagement:
            break;
        case State::CancellingBackflushEngagement:
            break;
        case State::Drive:
            break;
        case State::DisengagingDrive:
            break;
        case State::Backflush:
            break;
        case State::DisengagingBackflush:
            break;
        case State::Unknown:
            break;
        case State::Invalid:
        default:
            break;
        }
    }
    /// Call to initialize the state machine including moving to the


    /// initial state.


    ///


    void BaseGearboxSTM::StartMachine()
    {
        _state = State::Invalid;
        SetState(State::Unknown);
    }
}
