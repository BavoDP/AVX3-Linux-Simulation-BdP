/// LeadershipSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.


///


/// Automagically generated - Do not edit!


///


/// Generator:


///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py


/// XML Model:


///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py


/// Generator Command Line:


///     -m LeadershipSTM -Dpower_2_states=1 -o Source/Generated/BaseLeadershipSTM.cpp -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.cpp.tmpl Source/LeadershipSTM.mdxml


///


/// $generated


///


//Includes


#include <stdint.h>
#include "BaseLeadershipSTM.h"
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


    void BaseLeadershipSTM::IWin()

    {
        if (_state == State::Active)

        {
            SetState(State::Active);
        }
        else if (_state == State::Activating)

        {
            SetState(State::Activating);
        }
        else if (_state == State::StandDown)

        {
            SetState(State::Active);
        }
        else if (_state == State::LocalInitialised)

        {
            SetState(State::Activating);
        }
        else
        {
            // In some other state


        }
    }
    void BaseLeadershipSTM::ILose()

    {
        if (_state == State::StandDown)

        {
            SetState(State::StandDown);
        }
        else if (_state == State::LocalInitialised)

        {
            SetState(State::Standby);
        }
        else if (_state == State::Active)

        {
            SetState(State::StandDown);
        }
        else if (_state == State::Activating)

        {
            SetState(State::Standby);
        }
        else
        {
            // In some other state


        }
    }
    void BaseLeadershipSTM::PeerIsMissing()

    {
        if (_state == State::Standby)

        {
            SetState(State::Active);
        }
        else if (_state == State::StandDown)

        {
            SetState(State::Active);
        }
        else if (_state == State::LocalInitialised)

        {
            SetState(State::Active);
        }
        else if (_state == State::Activating)

        {
            SetState(State::Active);
        }
        else
        {
            // In some other state


        }
    }
    void BaseLeadershipSTM::PeerIsStandby()

    {
        if (_state == State::Standby)

        {
            SetState(State::Activating);
        }
        else if (_state == State::Activating)

        {
            SetState(State::Active);
        }
        else
        {
            // In some other state


        }
    }
    void BaseLeadershipSTM::PeerIsActive()

    {
        if (_state == State::LocalInitialised)

        {
            SetState(State::Standby);
        }
        else if (_state == State::Activating)

        {
            SetState(State::Standby);
        }
        else
        {
            // In some other state


        }
    }
    void BaseLeadershipSTM::RelinquishLeadership()

    {
        if (_state == State::Active)

        {
            SetState(State::StandDown);
        }
        else
        {
            // In some other state


        }
    }
    void BaseLeadershipSTM::SynchronisedWithPeer()

    {
        if (_state == State::StandDownReserve)

        {
            SetState(State::Reserve);
        }
        else if (_state == State::StandDown)

        {
            SetState(State::Standby);
        }
        else
        {
            // In some other state


        }
    }
    void BaseLeadershipSTM::PeerHasStoodDown()

    {
        if (_state == State::Activating)

        {
            SetState(State::Active);
        }
        else if (_state == State::Standby)

        {
            SetState(State::Active);
        }
        else
        {
            // In some other state


        }
    }
    void BaseLeadershipSTM::PeerIsInitialising()

    {
        if (_state == State::StandDown)

        {
            SetState(State::Active);
        }
        else if (_state == State::Standby)

        {
            SetState(State::Active);
        }
        else
        {
            // In some other state


        }
    }
    void BaseLeadershipSTM::IWinLocal()

    {
        if (_state == State::StandDownReserve)

        {
            SetState(State::Standby);
        }
        else if (_state == State::Uninitialised)

        {
            SetState(State::ActivatingLocal);
        }
        else
        {
            // In some other state


        }
    }
    void BaseLeadershipSTM::ILoseLocal()

    {
        if (_state == State::Active)

        {
            SetState(State::StandDownReserve);
        }
        else if (_state == State::ActivatingLocal)

        {
            SetState(State::Reserve);
        }
        else if (_state == State::StandDownReserve)

        {
            SetState(State::StandDownReserve);
        }
        else if (_state == State::Standby)

        {
            SetState(State::StandDownReserve);
        }
        else if (_state == State::Uninitialised)

        {
            SetState(State::Reserve);
        }
        else
        {
            // In some other state


        }
    }
    void BaseLeadershipSTM::LocalPeerIsMissing()

    {
        if (_state == State::Reserve)

        {
            SetState(State::Standby);
        }
        else if (_state == State::ActivatingLocal)

        {
            SetState(State::LocalInitialised);
        }
        else if (_state == State::StandDownReserve)

        {
            SetState(State::Standby);
        }
        else if (_state == State::Uninitialised)

        {
            SetState(State::LocalInitialised);
        }
        else
        {
            // In some other state


        }
    }
    void BaseLeadershipSTM::LocalPeerIsLeading()

    {
        if (_state == State::ActivatingLocal)

        {
            SetState(State::Reserve);
        }
        else if (_state == State::Uninitialised)

        {
            SetState(State::Reserve);
        }
        else
        {
            // In some other state


        }
    }
    void BaseLeadershipSTM::RelinquishLocalLeadership()

    {
        if (_state == State::Active)

        {
            SetState(State::StandDownReserve);
        }
        else if (_state == State::Standby)

        {
            SetState(State::StandDownReserve);
        }
        else
        {
            // In some other state


        }
    }
    void BaseLeadershipSTM::LocalPeerIsUninitialised()

    {
        if (_state == State::Reserve)

        {
            SetState(State::Standby);
        }
        else if (_state == State::StandDownReserve)

        {
            SetState(State::Standby);
        }
        else
        {
            // In some other state


        }
    }
    void BaseLeadershipSTM::LocalPeerIsReserve()

    {
        if (_state == State::ActivatingLocal)

        {
            SetState(State::LocalInitialised);
        }
        else if (_state == State::Reserve)

        {
            SetState(State::ActivatingLocal);
        }
        else
        {
            // In some other state


        }
    }
    void BaseLeadershipSTM::LocalPeerIsStandDownReserve()

    {
        if (_state == State::ActivatingLocal)

        {
            SetState(State::LocalInitialised);
        }
        else if (_state == State::Reserve)

        {
            SetState(State::Standby);
        }
        else
        {
            // In some other state


        }
    }
    /// Returns true if the given state is a substate of the Established region


    bool BaseLeadershipSTM::SubstateOfEstablished(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::Active)
        | static_cast<uint32_t>(State::Standby)
        | static_cast<uint32_t>(State::StandDown)
        | static_cast<uint32_t>(State::StandDownReserve)
        | static_cast<uint32_t>(State::Reserve)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Established region


    bool BaseLeadershipSTM::InEstablished() const
    {
        return SubstateOfEstablished(_state);
    }
    /// Performs a state change by moving from the current state to the


    /// new given state.


    ///


    void BaseLeadershipSTM::SetState(State state)
    {
        State previous = _state;
        ExitTo(state);
        _state = state;
        EnterFrom(previous);
        Changed(previous, state);
    }
    /// Performs any actions on exiting a state.


    void BaseLeadershipSTM::ExitTo(State next)
    {
        // remove compiler warning for potentially unused variable


        (void)next;
        // NOTE this switches on the CURRENT '_state'


        switch (_state)
        {
        case State::Activating:
            break;
        case State::Uninitialised:
            break;
        case State::Active:
            break;
        case State::Standby:
            break;
        case State::StandDown:
            break;
        case State::StandDownReserve:
            break;
        case State::Reserve:
            break;
        case State::LocalInitialised:
            break;
        case State::ActivatingLocal:
            break;
        case State::Invalid:
        default:
            break;
        }
    }
    /// Performs any actions on entering a state


    void BaseLeadershipSTM::EnterFrom(State previous)
    {
        // remove compiler warning for potentially unused variable


        (void)previous;
        // NOTE this switches on the CURRENT '_state'


        switch (_state)
        {
        case State::Activating:
            break;
        case State::Uninitialised:
            break;
        case State::Active:
            break;
        case State::Standby:
            break;
        case State::StandDown:
            break;
        case State::StandDownReserve:
            break;
        case State::Reserve:
            break;
        case State::LocalInitialised:
            break;
        case State::ActivatingLocal:
            break;
        case State::Invalid:
        default:
            break;
        }
    }
    /// Call to initialize the state machine including moving to the


    /// initial state.


    ///


    void BaseLeadershipSTM::StartMachine()
    {
        _state = State::Invalid;
        SetState(State::Uninitialised);
    }
}
