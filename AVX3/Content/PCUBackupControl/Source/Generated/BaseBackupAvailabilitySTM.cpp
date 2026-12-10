/// BackupAvailabilitySTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.


///


/// Automagically generated - Do not edit!


///


/// Generator:


///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py


/// XML Model:


///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py


/// Generator Command Line:


///     -m BackupAvailabilitySTM -Dpower_2_states=1 -o Source/Generated/BaseBackupAvailabilitySTM.cpp -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.cpp.tmpl Source/BackupAvailabilitySTM.mdxml


///


/// $generated


///


//Includes


#include <stdint.h>
#include "BaseBackupAvailabilitySTM.h"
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


    void BaseBackupAvailabilitySTM::Unlocked()

    {
        if (_state == State::Unavailable)

        {
            if (RequestingBackup())
            {
                if (InControl())
                {
                    SetState(State::ActiveAndStationInControl);
                }
                else
                {
                    SetState(State::ActiveAndStationNotInControl);
                }
            }
            else
            {
                SetState(State::Standby);
            }
        }
        else
        {
            // In some other state


        }
    }
    void BaseBackupAvailabilitySTM::LockedOut()

    {
        if (InRunning())

        {
            SetState(State::Unavailable);
        }
        else
        {
            // In some other state


        }
    }
    void BaseBackupAvailabilitySTM::OnOffPressed()

    {
        if (_state == State::Standby)

        {
            Emit(Signal::AnyStationActivatedBackup);
            if (InControl())
            {
                SetState(State::ActiveAndStationInControl);
            }
            else
            {
                SetState(State::ActiveAndStationNotInControl);
            }
        }
        else if (_state == State::ActiveAndStationInControl)

        {
            Emit(Signal::InControlStationDeactivatedBackup);
            SetState(State::Standby);
        }
        else
        {
            // In some other state


        }
    }
    void BaseBackupAvailabilitySTM::ControlTransferred()

    {
        if (_state == State::ActiveAndStationNotInControl)

        {
            if (InControl())
            {
                SetState(State::ActiveAndStationInControl);
            }
            else
            {
                SetState(State::ActiveAndStationNotInControl);
            }
        }
        else if (_state == State::ActiveAndStationInControl)

        {
            if (InControl())
            {
                SetState(State::ActiveAndStationInControl);
            }
            else
            {
                SetState(State::ActiveAndStationNotInControl);
            }
        }
        else
        {
            // In some other state


        }
    }
    void BaseBackupAvailabilitySTM::InControlStationDeactivatedBackup()

    {
        if (InActive())

        {
            SetState(State::Standby);
        }
        else
        {
            // In some other state


        }
    }
    void BaseBackupAvailabilitySTM::AnyStationActivatedBackup()

    {
        if (_state == State::Standby)

        {
            if (InControl())
            {
                SetState(State::ActiveAndStationInControl);
            }
            else
            {
                SetState(State::ActiveAndStationNotInControl);
            }
        }
        else
        {
            // In some other state


        }
    }
    void BaseBackupAvailabilitySTM::AllBIUsLostComms()

    {
        if (InRunning())

        {
            SetState(State::Standby);
        }
        else
        {
            // In some other state


        }
    }
    /// Returns true if the given state is a substate of the Running region


    bool BaseBackupAvailabilitySTM::SubstateOfRunning(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::Unavailable)
        | static_cast<uint32_t>(State::Standby)
        | static_cast<uint32_t>(State::ActiveAndStationInControl)
        | static_cast<uint32_t>(State::ActiveAndStationNotInControl)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Running region


    bool BaseBackupAvailabilitySTM::InRunning() const
    {
        return SubstateOfRunning(_state);
    }
    /// Returns true if the given state is a substate of the Active region


    bool BaseBackupAvailabilitySTM::SubstateOfActive(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::ActiveAndStationInControl)
        | static_cast<uint32_t>(State::ActiveAndStationNotInControl)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Active region


    bool BaseBackupAvailabilitySTM::InActive() const
    {
        return SubstateOfActive(_state);
    }
    /// Performs a state change by moving from the current state to the


    /// new given state.


    ///


    void BaseBackupAvailabilitySTM::SetState(State state)
    {
        State previous = _state;
        ExitTo(state);
        _state = state;
        EnterFrom(previous);
        Changed(previous, state);
    }
    /// Performs any actions on exiting a state.


    void BaseBackupAvailabilitySTM::ExitTo(State next)
    {
        // remove compiler warning for potentially unused variable


        (void)next;
        // NOTE this switches on the CURRENT '_state'


        switch (_state)
        {
        case State::Unavailable:
            break;
        case State::Standby:
            break;
        case State::ActiveAndStationInControl:
            break;
        case State::ActiveAndStationNotInControl:
            break;
        case State::Invalid:
        default:
            break;
        }
    }
    /// Performs any actions on entering a state


    void BaseBackupAvailabilitySTM::EnterFrom(State previous)
    {
        // remove compiler warning for potentially unused variable


        (void)previous;
        if (InActive() && !SubstateOfActive(previous))
        {
            Emit(Signal::EnteredActive);
        }
        // NOTE this switches on the CURRENT '_state'


        switch (_state)
        {
        case State::Unavailable:
            break;
        case State::Standby:
            Emit(Signal::EnteredStandby);
            break;
        case State::ActiveAndStationInControl:
            break;
        case State::ActiveAndStationNotInControl:
            break;
        case State::Invalid:
        default:
            break;
        }
    }
    /// Call to initialize the state machine including moving to the


    /// initial state.


    ///


    void BaseBackupAvailabilitySTM::StartMachine()
    {
        _state = State::Invalid;
        SetState(State::Standby);
    }
}
