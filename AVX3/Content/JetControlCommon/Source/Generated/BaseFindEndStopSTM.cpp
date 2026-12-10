/// FindEndStopSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.


///


/// Automagically generated - Do not edit!


///


/// Generator:


///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py


/// XML Model:


///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py


/// Generator Command Line:


///     -m FindEndStopSTM -Dpower_2_states=1 -o Source/Generated/BaseFindEndStopSTM.cpp -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.cpp.tmpl Source/FindEndStopSTM.mdxml


///


/// $generated


///


//Includes


#include <stdint.h>
#include "BaseFindEndStopSTM.h"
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


    void BaseFindEndStopSTM::Start()

    {
        if (_state == State::Idle)

        {
            SetState(State::ApplyCurrentPulse);
        }
        else
        {
            // In some other state


        }
    }
    void BaseFindEndStopSTM::Failed()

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
    void BaseFindEndStopSTM::Cancelled()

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
    void BaseFindEndStopSTM::CurrentTimeout()

    {
        if (_state == State::ApplyCurrentPulse)

        {
            SetState(State::ApplyCurrentPulse);
        }
        else
        {
            // In some other state


        }
    }
    void BaseFindEndStopSTM::NotMoved()

    {
        if (_state == State::ApplyCurrentPulse)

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


    bool BaseFindEndStopSTM::SubstateOfRunning(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::ApplyCurrentPulse)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Running region


    bool BaseFindEndStopSTM::InRunning() const
    {
        return SubstateOfRunning(_state);
    }
    /// Performs a state change by moving from the current state to the


    /// new given state.


    ///


    void BaseFindEndStopSTM::SetState(State state)
    {
        State previous = _state;
        ExitTo(state);
        _state = state;
        EnterFrom(previous);
        Changed(previous, state);
    }
    /// Performs any actions on exiting a state.


    void BaseFindEndStopSTM::ExitTo(State next)
    {
        // remove compiler warning for potentially unused variable


        (void)next;
        // NOTE this switches on the CURRENT '_state'


        switch (_state)
        {
        case State::Idle:
            break;
        case State::ApplyCurrentPulse:
            break;
        case State::Invalid:
        default:
            break;
        }
    }
    /// Performs any actions on entering a state


    void BaseFindEndStopSTM::EnterFrom(State previous)
    {
        // remove compiler warning for potentially unused variable


        (void)previous;
        // NOTE this switches on the CURRENT '_state'


        switch (_state)
        {
        case State::Idle:
            break;
        case State::ApplyCurrentPulse:
            ApplyCurrentPulse();
            break;
        case State::Invalid:
        default:
            break;
        }
    }
    /// Call to initialize the state machine including moving to the


    /// initial state.


    ///


    void BaseFindEndStopSTM::StartMachine()
    {
        _state = State::Invalid;
        SetState(State::Idle);
    }
}
