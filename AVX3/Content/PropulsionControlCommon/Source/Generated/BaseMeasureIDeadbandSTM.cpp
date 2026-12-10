/// MeasureIDeadbandSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.


///


/// Automagically generated - Do not edit!


///


/// Generator:


///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py


/// XML Model:


///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py


/// Generator Command Line:


///     -m MeasureIDeadbandSTM -Dpower_2_states=1 -o Source/Generated/BaseMeasureIDeadbandSTM.cpp -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.cpp.tmpl Source/MeasureIDeadbandSTM.mdxml


///


/// $generated


///


//Includes


#include <stdint.h>
#include "BaseMeasureIDeadbandSTM.h"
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


    void BaseMeasureIDeadbandSTM::Start()

    {
        if (_state == State::Ready)

        {
            SetState(State::RetunToMiddle);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMeasureIDeadbandSTM::Failed()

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
    void BaseMeasureIDeadbandSTM::TooFarFromMiddle()

    {
        if (_state == State::FindMovementPlus)

        {
            SetState(State::RetunToMiddle);
        }
        else if (_state == State::FindMovementMinus)

        {
            SetState(State::RetunToMiddle);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMeasureIDeadbandSTM::StepSucceed()

    {
        if (_state == State::FindMovementPlus)

        {
            if (NeedToMeasureIDeadbandMinus())
            {
                SetState(State::FindMovementMinus);
            }
            else
            {
                SetState(State::FindMovementPlus);
            }
        }
        else if (_state == State::FindMovementMinus)

        {
            if (NeedToMeasureIDeadbandPlus())
            {
                SetState(State::FindMovementPlus);
            }
            else
            {
                SetState(State::FindMovementMinus);
            }
        }
        else
        {
            // In some other state


        }
    }
    void BaseMeasureIDeadbandSTM::AtMiddle()

    {
        if (_state == State::RetunToMiddle)

        {
            if (NeedToMeasureIDeadbandMinus())
            {
                SetState(State::FindMovementMinus);
            }
            else
            {
                SetState(State::FindMovementPlus);
            }
        }
        else
        {
            // In some other state


        }
    }
    void BaseMeasureIDeadbandSTM::ProcedureSucceed()

    {
        if (_state == State::ApplyMeasurements)

        {
            SetState(State::ReportResult);
        }
        else
        {
            // In some other state


        }
    }
    void BaseMeasureIDeadbandSTM::Cancelled()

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
    void BaseMeasureIDeadbandSTM::Stopped()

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
    void BaseMeasureIDeadbandSTM::NotStopped()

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
    void BaseMeasureIDeadbandSTM::BothDirectionsMeasured()

    {
        if (InRunning())

        {
            SetState(State::ApplyMeasurements);
        }
        else
        {
            // In some other state


        }
    }
    /// Returns true if the given state is a substate of the On region


    bool BaseMeasureIDeadbandSTM::SubstateOfOn(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::Ready)
        | static_cast<uint32_t>(State::FindMovementPlus)
        | static_cast<uint32_t>(State::RetunToMiddle)
        | static_cast<uint32_t>(State::FindMovementMinus)
        | static_cast<uint32_t>(State::ReportResult)
        | static_cast<uint32_t>(State::ApplyMeasurements)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the On region


    bool BaseMeasureIDeadbandSTM::InOn() const
    {
        return SubstateOfOn(_state);
    }
    /// Returns true if the given state is a substate of the Running region


    bool BaseMeasureIDeadbandSTM::SubstateOfRunning(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::FindMovementPlus)
        | static_cast<uint32_t>(State::RetunToMiddle)
        | static_cast<uint32_t>(State::FindMovementMinus)
        | static_cast<uint32_t>(State::ReportResult)
        | static_cast<uint32_t>(State::ApplyMeasurements)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Running region


    bool BaseMeasureIDeadbandSTM::InRunning() const
    {
        return SubstateOfRunning(_state);
    }
    /// Performs a state change by moving from the current state to the


    /// new given state.


    ///


    void BaseMeasureIDeadbandSTM::SetState(State state)
    {
        State previous = _state;
        ExitTo(state);
        _state = state;
        EnterFrom(previous);
        Changed(previous, state);
    }
    /// Performs any actions on exiting a state.


    void BaseMeasureIDeadbandSTM::ExitTo(State next)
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
        case State::RetunToMiddle:
            break;
        case State::FindMovementMinus:
            break;
        case State::ReportResult:
            break;
        case State::ApplyMeasurements:
            break;
        case State::Off:
            break;
        case State::Invalid:
        default:
            break;
        }
    }
    /// Performs any actions on entering a state


    void BaseMeasureIDeadbandSTM::EnterFrom(State previous)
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
        case State::RetunToMiddle:
            StartReturnToMiddle();
            break;
        case State::FindMovementMinus:
            StartFindMovementMinus();
            break;
        case State::ReportResult:
            ReportResult();
            break;
        case State::ApplyMeasurements:
            ApplyIDeadbands();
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


    void BaseMeasureIDeadbandSTM::StartMachine()
    {
        _state = State::Invalid;
        SetState(State::Off);
    }
}
