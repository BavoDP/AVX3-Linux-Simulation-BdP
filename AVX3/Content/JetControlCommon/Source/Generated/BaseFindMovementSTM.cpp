/// FindMovementSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.


///


/// Automagically generated - Do not edit!


///


/// Generator:


///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py


/// XML Model:


///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py


/// Generator Command Line:


///     -m FindMovementSTM -Dpower_2_states=1 -o Source/Generated/BaseFindMovementSTM.cpp -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.cpp.tmpl Source/FindMovementSTM.mdxml


///


/// $generated


///


//Includes


#include <stdint.h>
#include "BaseFindMovementSTM.h"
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


    void BaseFindMovementSTM::Start()

    {
        if (InNotRunning())

        {
            SetState(State::WaitingForStop);
        }
        else
        {
            // In some other state


        }
    }
    void BaseFindMovementSTM::Failed()

    {
        if (InRunning())

        {
            SetState(State::Done);
        }
        else
        {
            // In some other state


        }
    }
    void BaseFindMovementSTM::Cancelled()

    {
        if (InRunning())

        {
            SetState(State::Idle);
        }
        else
        {
            // In some other state


        }
    }
    void BaseFindMovementSTM::Moved()

    {
        if (_state == State::WaitingForStop)

        {
            SetState(State::WaitingForStop);
        }
        else if (_state == State::ApplyCurrentPulse)

        {
            StopAxis();
            SetState(State::Done);
        }
        else
        {
            // In some other state


        }
    }
    void BaseFindMovementSTM::CurrentTimeout()

    {
        if (_state == State::ApplyCurrentPulse)

        {
            StepCurrent();
            SetState(State::ApplyCurrentPulse);
        }
        else
        {
            // In some other state


        }
    }
    void BaseFindMovementSTM::Stopped()

    {
        if (_state == State::WaitingForStop)

        {
            SetState(State::ApplyCurrentPulse);
        }
        else
        {
            // In some other state


        }
    }
    /// Returns true if the given state is a substate of the Running region


    bool BaseFindMovementSTM::SubstateOfRunning(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::ApplyCurrentPulse)
        | static_cast<uint32_t>(State::WaitingForStop)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Running region


    bool BaseFindMovementSTM::InRunning() const
    {
        return SubstateOfRunning(_state);
    }
    /// Returns true if the given state is a substate of the Not Running region


    bool BaseFindMovementSTM::SubstateOfNotRunning(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::Idle)
        | static_cast<uint32_t>(State::Done)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Not Running region


    bool BaseFindMovementSTM::InNotRunning() const
    {
        return SubstateOfNotRunning(_state);
    }
    /// Performs a state change by moving from the current state to the


    /// new given state.


    ///


    void BaseFindMovementSTM::SetState(State state)
    {
        State previous = _state;
        ExitTo(state);
        _state = state;
        EnterFrom(previous);
        Changed(previous, state);
    }
    /// Performs any actions on exiting a state.


    void BaseFindMovementSTM::ExitTo(State next)
    {
        // remove compiler warning for potentially unused variable


        (void)next;
        // NOTE this switches on the CURRENT '_state'


        switch (_state)
        {
        case State::ApplyCurrentPulse:
            break;
        case State::WaitingForStop:
            break;
        case State::Idle:
            break;
        case State::Done:
            break;
        case State::Invalid:
        default:
            break;
        }
    }
    /// Performs any actions on entering a state


    void BaseFindMovementSTM::EnterFrom(State previous)
    {
        // remove compiler warning for potentially unused variable


        (void)previous;
        // NOTE this switches on the CURRENT '_state'


        switch (_state)
        {
        case State::ApplyCurrentPulse:
            ApplyCurrentPulse();
            break;
        case State::WaitingForStop:
            WaitForStop();
            break;
        case State::Idle:
            break;
        case State::Done:
            ReportResult();
            break;
        case State::Invalid:
        default:
            break;
        }
    }
    /// Call to initialize the state machine including moving to the


    /// initial state.


    ///


    void BaseFindMovementSTM::StartMachine()
    {
        _state = State::Invalid;
        SetState(State::Idle);
    }
}
