/// GoToPositionSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.


///


/// Automagically generated - Do not edit!


///


/// Generator:


///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py


/// XML Model:


///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py


/// Generator Command Line:


///     -m GoToPositionSTM -Dpower_2_states=1 -o Source/Generated/BaseGoToPositionSTM.cpp -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.cpp.tmpl Source/GoToPositionSTM.mdxml


///


/// $generated


///


//Includes


#include <stdint.h>
#include "BaseGoToPositionSTM.h"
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


    void BaseGoToPositionSTM::Start()

    {
        if (_state == State::Idle)

        {
            SetState(State::MoveToPosition);
        }
        else
        {
            // In some other state


        }
    }
    void BaseGoToPositionSTM::Failed()

    {
        if (InRunning())

        {
            ReportResult();
            SetState(State::Idle);
        }
        else
        {
            // In some other state


        }
    }
    void BaseGoToPositionSTM::Cancelled()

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
    void BaseGoToPositionSTM::At()

    {
        if (_state == State::MoveToPosition)

        {
            ReportResult();
            SetState(State::Idle);
        }
        else
        {
            // In some other state


        }
    }
    /// Returns true if the given state is a substate of the Running region


    bool BaseGoToPositionSTM::SubstateOfRunning(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::MoveToPosition)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Running region


    bool BaseGoToPositionSTM::InRunning() const
    {
        return SubstateOfRunning(_state);
    }
    /// Performs a state change by moving from the current state to the


    /// new given state.


    ///


    void BaseGoToPositionSTM::SetState(State state)
    {
        State previous = _state;
        ExitTo(state);
        _state = state;
        EnterFrom(previous);
        Changed(previous, state);
    }
    /// Performs any actions on exiting a state.


    void BaseGoToPositionSTM::ExitTo(State next)
    {
        // remove compiler warning for potentially unused variable


        (void)next;
        // NOTE this switches on the CURRENT '_state'


        switch (_state)
        {
        case State::Idle:
            break;
        case State::MoveToPosition:
            break;
        case State::Invalid:
        default:
            break;
        }
    }
    /// Performs any actions on entering a state


    void BaseGoToPositionSTM::EnterFrom(State previous)
    {
        // remove compiler warning for potentially unused variable


        (void)previous;
        // NOTE this switches on the CURRENT '_state'


        switch (_state)
        {
        case State::Idle:
            break;
        case State::MoveToPosition:
            CommandToPosition();
            break;
        case State::Invalid:
        default:
            break;
        }
    }
    /// Call to initialize the state machine including moving to the


    /// initial state.


    ///


    void BaseGoToPositionSTM::StartMachine()
    {
        _state = State::Invalid;
        SetState(State::Idle);
    }
}
