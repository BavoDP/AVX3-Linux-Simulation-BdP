/// CaptureEndStopSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.


///


/// Automagically generated - Do not edit!


///


/// Generator:


///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py


/// XML Model:


///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py


/// Generator Command Line:


///     -m CaptureEndStopSTM -Dpower_2_states=1 -o Source/Generated/BaseCaptureEndStopSTM.cpp -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.cpp.tmpl Source/CaptureEndStopSTM.mdxml


///


/// $generated


///


//Includes


#include <stdint.h>
#include "BaseCaptureEndStopSTM.h"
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


    void BaseCaptureEndStopSTM::Start()

    {
        if (_state == State::Idle)

        {
            SetState(State::CapturingEndStop);
        }
        else
        {
            // In some other state


        }
    }
    void BaseCaptureEndStopSTM::Failed()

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
    void BaseCaptureEndStopSTM::Cancelled()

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
    void BaseCaptureEndStopSTM::CurrentTimeout()

    {
        if (_state == State::CapturingEndStop)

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


    bool BaseCaptureEndStopSTM::SubstateOfRunning(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::CapturingEndStop)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Running region


    bool BaseCaptureEndStopSTM::InRunning() const
    {
        return SubstateOfRunning(_state);
    }
    /// Performs a state change by moving from the current state to the


    /// new given state.


    ///


    void BaseCaptureEndStopSTM::SetState(State state)
    {
        State previous = _state;
        ExitTo(state);
        _state = state;
        EnterFrom(previous);
        Changed(previous, state);
    }
    /// Performs any actions on exiting a state.


    void BaseCaptureEndStopSTM::ExitTo(State next)
    {
        // remove compiler warning for potentially unused variable


        (void)next;
        // NOTE this switches on the CURRENT '_state'


        switch (_state)
        {
        case State::Idle:
            break;
        case State::CapturingEndStop:
            break;
        case State::Invalid:
        default:
            break;
        }
    }
    /// Performs any actions on entering a state


    void BaseCaptureEndStopSTM::EnterFrom(State previous)
    {
        // remove compiler warning for potentially unused variable


        (void)previous;
        // NOTE this switches on the CURRENT '_state'


        switch (_state)
        {
        case State::Idle:
            break;
        case State::CapturingEndStop:
            ApplyEndStopCurrentPulse();
            StartCaptureTimer();
            break;
        case State::Invalid:
        default:
            break;
        }
    }
    /// Call to initialize the state machine including moving to the


    /// initial state.


    ///


    void BaseCaptureEndStopSTM::StartMachine()
    {
        _state = State::Invalid;
        SetState(State::Idle);
    }
}
