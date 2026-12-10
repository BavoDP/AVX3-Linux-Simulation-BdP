/// TerminatorSetupSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.


///


/// Automagically generated - Do not edit!


///


/// Generator:


///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py


/// XML Model:


///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py


/// Generator Command Line:


///     -m TerminatorSetupSTM -Dpower_2_states=1 -o Source/Generated/BaseTerminatorSetupSTM.cpp -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.cpp.tmpl Source/TerminatorSetupSTM.mdxml


///


/// $generated


///


//Includes


#include <stdint.h>
#include "BaseTerminatorSetupSTM.h"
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


    void BaseTerminatorSetupSTM::NotOperational()

    {
        if (_state == State::NotInSetup)

        {
            SetState(State::CoolDown);
        }
        else
        {
            // In some other state


        }
    }
    void BaseTerminatorSetupSTM::Operational()

    {
        if (InInSetup())

        {
            SetState(State::NotInSetup);
        }
        else
        {
            // In some other state


        }
    }
    void BaseTerminatorSetupSTM::TwoButtonsPressed()

    {
        if (_state == State::WaitingForTwoButtonsPressed)

        {
            SetState(State::WaitingForThirdButtonPress);
        }
        else if (_state == State::CoolDown)

        {
            SetState(State::WaitingForTwoButtonsPressed);
        }
        else
        {
            // In some other state


        }
    }
    void BaseTerminatorSetupSTM::ThirdButtonPress()

    {
        if (_state == State::WaitingForThirdButtonPress)

        {
            if (TerminatorIsOn())
            {
                SetState(State::TerminatorOn);
            }
            else
            {
                SetState(State::TerminatorOff);
            }
        }
        else if (InSettingTerminator())

        {
            SetState(State::WaitingForTwoButtonsPressed);
        }
        else
        {
            // In some other state


        }
    }
    void BaseTerminatorSetupSTM::CoolDownTimeout()

    {
        if (_state == State::CoolDown)

        {
            SetState(State::WaitingForTwoButtonsPressed);
        }
        else
        {
            // In some other state


        }
    }
    void BaseTerminatorSetupSTM::TerminatorChanged()

    {
        if (_state == State::TerminatorOff)

        {
            if (TerminatorIsOn())
            {
                SetState(State::TerminatorOn);
            }
            else
            {
                SetState(State::TerminatorOff);
            }
        }
        else if (_state == State::TerminatorOn)

        {
            if (TerminatorIsOn())
            {
                SetState(State::TerminatorOn);
            }
            else
            {
                SetState(State::TerminatorOff);
            }
        }
        else
        {
            // In some other state


        }
    }
    void BaseTerminatorSetupSTM::ThirdButtonPressTimeout()

    {
        if (_state == State::WaitingForThirdButtonPress)

        {
            SetState(State::WaitingForTwoButtonsPressed);
        }
        else
        {
            // In some other state


        }
    }
    /// Returns true if the given state is a substate of the In Setup region


    bool BaseTerminatorSetupSTM::SubstateOfInSetup(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::CoolDown)
        | static_cast<uint32_t>(State::WaitingForThirdButtonPress)
        | static_cast<uint32_t>(State::WaitingForTwoButtonsPressed)
        | static_cast<uint32_t>(State::TerminatorOn)
        | static_cast<uint32_t>(State::TerminatorOff)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the In Setup region


    bool BaseTerminatorSetupSTM::InInSetup() const
    {
        return SubstateOfInSetup(_state);
    }
    /// Returns true if the given state is a substate of the Setting Terminator region


    bool BaseTerminatorSetupSTM::SubstateOfSettingTerminator(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::TerminatorOn)
        | static_cast<uint32_t>(State::TerminatorOff)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Setting Terminator region


    bool BaseTerminatorSetupSTM::InSettingTerminator() const
    {
        return SubstateOfSettingTerminator(_state);
    }
    /// Performs a state change by moving from the current state to the


    /// new given state.


    ///


    void BaseTerminatorSetupSTM::SetState(State state)
    {
        State previous = _state;
        ExitTo(state);
        _state = state;
        EnterFrom(previous);
        Changed(previous, state);
    }
    /// Performs any actions on exiting a state.


    void BaseTerminatorSetupSTM::ExitTo(State next)
    {
        // remove compiler warning for potentially unused variable


        (void)next;
        // NOTE this switches on the CURRENT '_state'


        switch (_state)
        {
        case State::CoolDown:
            break;
        case State::WaitingForThirdButtonPress:
            break;
        case State::WaitingForTwoButtonsPressed:
            break;
        case State::TerminatorOn:
            break;
        case State::TerminatorOff:
            break;
        case State::NotInSetup:
            break;
        case State::Invalid:
        default:
            break;
        }
    }
    /// Performs any actions on entering a state


    void BaseTerminatorSetupSTM::EnterFrom(State previous)
    {
        // remove compiler warning for potentially unused variable


        (void)previous;
        // NOTE this switches on the CURRENT '_state'


        switch (_state)
        {
        case State::CoolDown:
            StartCoolDownTimer();
            break;
        case State::WaitingForThirdButtonPress:
            StartThirdButtonTimer();
            break;
        case State::WaitingForTwoButtonsPressed:
            break;
        case State::TerminatorOn:
            break;
        case State::TerminatorOff:
            break;
        case State::NotInSetup:
            break;
        case State::Invalid:
        default:
            break;
        }
    }
    /// Call to initialize the state machine including moving to the


    /// initial state.


    ///


    void BaseTerminatorSetupSTM::StartMachine()
    {
        _state = State::Invalid;
        SetState(State::NotInSetup);
    }
}
