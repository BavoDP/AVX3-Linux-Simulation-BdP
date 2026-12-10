/// MeasureEndStopsSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.


///


/// Automagically generated - Do not edit!


///


/// Generator:


///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py


/// XML Model:


///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py


/// Generator Command Line:


///     -m MeasureEndStopsSTM -Dpower_2_states=1 -o Source/Generated/BaseMeasureEndStopsSTM.cpp -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.cpp.tmpl Source/MeasureEndStopsSTM.mdxml


///


/// $generated


///


//Includes


#include <stdint.h>
#include "BaseMeasureEndStopsSTM.h"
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


    void BaseMeasureEndStopsSTM::Start()

    {
        if (_state == State::Ready)

        {
            SetState(State::FindMovementMinus);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMeasureEndStopsSTM::Failed()

    {
        if (InRunning())

        {
            SetState(State::ReportResult);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMeasureEndStopsSTM::StepFailed()

    {
    }
    void BaseMeasureEndStopsSTM::StepSucceed()

    {
        if (_state == State::FindEndStopPlus)

        {
            SetState(State::CaptureEndStopPlus);
        }
        else if (_state == State::FindEndStopMinus)

        {
            SetState(State::CaptureEndStopMinus);
        }
        else if (_state == State::FindMovementPlus)

        {
            SetState(State::FindEndStopPlus);
        }
        else if (_state == State::FindMovementMinus)

        {
            SetState(State::FindEndStopMinus);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMeasureEndStopsSTM::Retry()

    {
        if (_state == State::FindMovementMinus)

        {
            SetState(State::FindMovementPlus);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMeasureEndStopsSTM::MeasureOtherDirection()

    {
        if (_state == State::CaptureEndStopMinus)

        {
            SetState(State::FindMovementPlus);
        }
        else if (_state == State::CaptureEndStopPlus)

        {
            SetState(State::FindMovementMinus);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMeasureEndStopsSTM::DoneMeasuring()

    {
        if (_state == State::CaptureEndStopPlus)

        {
            SetState(State::ReturnToMiddle);
        }
        else if (_state == State::CaptureEndStopMinus)

        {
            SetState(State::ReturnToMiddle);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMeasureEndStopsSTM::ProcedureSucceed()

    {
        if (_state == State::ReturnToMiddle)

        {
            SetState(State::ReportResult);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMeasureEndStopsSTM::Cancelled()

    {
        if (InRunning())

        {
            SetState(State::Ready);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMeasureEndStopsSTM::Stopped()

    {
        if (_state == State::Off)

        {
            SetState(State::Ready);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMeasureEndStopsSTM::NotStopped()

    {
        if (InOn())

        {
            SetState(State::Off);
        }
        else
        {
            // In some other state


        }
    }
    /// Returns true if the given state is a substate of the On region


    bool BaseMeasureEndStopsSTM::SubstateOfOn(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::Ready)
        | static_cast<uint32_t>(State::FindMovementPlus)
        | static_cast<uint32_t>(State::FindEndStopMinus)
        | static_cast<uint32_t>(State::FindEndStopPlus)
        | static_cast<uint32_t>(State::FindMovementMinus)
        | static_cast<uint32_t>(State::ReturnToMiddle)
        | static_cast<uint32_t>(State::CaptureEndStopMinus)
        | static_cast<uint32_t>(State::CaptureEndStopPlus)
        | static_cast<uint32_t>(State::ReportResult)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the On region


    bool BaseMeasureEndStopsSTM::InOn() const
    {
        return SubstateOfOn(_state);
    }
    /// Returns true if the given state is a substate of the Running region


    bool BaseMeasureEndStopsSTM::SubstateOfRunning(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::FindMovementPlus)
        | static_cast<uint32_t>(State::FindEndStopMinus)
        | static_cast<uint32_t>(State::FindEndStopPlus)
        | static_cast<uint32_t>(State::FindMovementMinus)
        | static_cast<uint32_t>(State::ReturnToMiddle)
        | static_cast<uint32_t>(State::CaptureEndStopMinus)
        | static_cast<uint32_t>(State::CaptureEndStopPlus)
        | static_cast<uint32_t>(State::ReportResult)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Running region


    bool BaseMeasureEndStopsSTM::InRunning() const
    {
        return SubstateOfRunning(_state);
    }
    /// Performs a state change by moving from the current state to the


    /// new given state.


    ///


    void BaseMeasureEndStopsSTM::SetState(State state)
    {
        State previous = _state;
        ExitTo(state);
        _state = state;
        EnterFrom(previous);
        Changed(previous, state);
    }
    /// Performs any actions on exiting a state.


    void BaseMeasureEndStopsSTM::ExitTo(State next)
    {
        // remove compiler warning for potentially unused variable


        (void)next;
        // NOTE this switches on the CURRENT '_state'


        switch (_state)
        {
        case State::Ready:
            break;
        case State::FindMovementPlus:
            break;
        case State::FindEndStopMinus:
            break;
        case State::FindEndStopPlus:
            break;
        case State::FindMovementMinus:
            break;
        case State::ReturnToMiddle:
            break;
        case State::CaptureEndStopMinus:
            break;
        case State::CaptureEndStopPlus:
            break;
        case State::ReportResult:
            break;
        case State::Off:
            break;
        case State::Invalid:
        default:
            break;
        }
    }
    /// Performs any actions on entering a state


    void BaseMeasureEndStopsSTM::EnterFrom(State previous)
    {
        // remove compiler warning for potentially unused variable


        (void)previous;
        // NOTE this switches on the CURRENT '_state'


        switch (_state)
        {
        case State::Ready:
            break;
        case State::FindMovementPlus:
            StartFindMovementPlus();
            break;
        case State::FindEndStopMinus:
            StartFindEndStopMinus();
            break;
        case State::FindEndStopPlus:
            StartFindEndStopPlus();
            break;
        case State::FindMovementMinus:
            StartFindMovementMinus();
            break;
        case State::ReturnToMiddle:
            StartReturnToMiddle();
            break;
        case State::CaptureEndStopMinus:
            CaptureEndStopMinus();
            break;
        case State::CaptureEndStopPlus:
            CaptureEndStopPlus();
            break;
        case State::ReportResult:
            ReportResult();
            break;
        case State::Off:
            break;
        case State::Invalid:
        default:
            break;
        }
    }
    /// Call to initialize the state machine including moving to the


    /// initial state.


    ///


    void BaseMeasureEndStopsSTM::StartMachine()
    {
        _state = State::Invalid;
        SetState(State::Off);
    }
}
