/// JetAxisSupervisorSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.


///


/// Automagically generated - Do not edit!


///


/// Generator:


///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py


/// XML Model:


///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py


/// Generator Command Line:


///     -m JetAxisSupervisorSTM -Dpower_2_states=1 -o Source/Generated/BaseJetAxisSupervisorSTM.cpp -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.cpp.tmpl Source/JetAxisSupervisorSTM.mdxml


///


/// $generated


///


//Includes


#include <stdint.h>
#include "BaseJetAxisSupervisorSTM.h"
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


    void BaseJetAxisSupervisorSTM::Start()

    {
        if (InOff())

        {
            if (PVGood())
            {
                SetState(State::WaitingForSP);
            }
            else
            {
                SetState(State::Error);
            }
        }
        else
        {
            // In some other state


        }
    }
    void BaseJetAxisSupervisorSTM::Stop()

    {
        if (_state == State::OpenLoop)

        {
            SetState(State::Idle);
        }
        else if (_state == State::JetSetupPositionCommand)

        {
            SetState(State::Idle);
        }
        else if (InOn())

        {
            SetState(State::Idle);
        }
        else
        {
            // In some other state


        }
    }
    void BaseJetAxisSupervisorSTM::Good()

    {
        if (_state == State::Error)

        {
            SetState(State::Ready);
        }
        else if (_state == State::WaitingForSP)

        {
            SetState(State::Ready);
        }
        else
        {
            // In some other state


        }
    }
    void BaseJetAxisSupervisorSTM::Bad()

    {
        if (InOn())

        {
            SetState(State::Error);
        }
        else
        {
            // In some other state


        }
    }
    /// Called when some aspect that affects hydraulic control of the axis
    ///has changed. This may be the Demand, the JHPU switching on and
    ///off, etc.


    void BaseJetAxisSupervisorSTM::SomethingChanged()

    {
        if (_state == State::Ready)

        {
            SetState(State::Moving);
        }
        else if (InDriving())

        {
            StartRunTimer();
            SetState(State::Moving);
        }
        else if (InControlling())

        {
            SetState(State::Moving);
        }
        else
        {
            // In some other state


        }
    }
    void BaseJetAxisSupervisorSTM::Moved()

    {
        if (_state == State::Moving)

        {
            ClearStuckFault();
            SetState(State::Moving);
        }
        else if (InDriving())

        {
            ClearStuckFault();
        }
        else
        {
            // In some other state


        }
    }
    void BaseJetAxisSupervisorSTM::Timeout()

    {
        if (_state == State::JetSetupPositionCommand)

        {
            SetState(State::Idle);
        }
        else if (_state == State::Moving)

        {
            SetState(State::Stuck);
        }
        else if (_state == State::Recovered)

        {
            SetState(State::Achieved);
        }
        else if (_state == State::Recovering)

        {
            SetState(State::Disturbed);
        }
        else if (_state == State::Settling)

        {
            SetState(State::Achieved);
        }
        else
        {
            // In some other state


        }
    }
    void BaseJetAxisSupervisorSTM::At()

    {
        if (_state == State::Recovering)

        {
            SetState(State::Recovered);
        }
        else if (_state == State::Moving)

        {
            SetState(State::Settling);
        }
        else
        {
            // In some other state


        }
    }
    void BaseJetAxisSupervisorSTM::NotAt()

    {
        if (_state == State::Recovered)

        {
            SetState(State::Recovering);
        }
        else if (_state == State::Achieved)

        {
            SetState(State::Recovering);
        }
        else if (_state == State::Settling)

        {
            SetState(State::Moving);
        }
        else
        {
            // In some other state


        }
    }
    void BaseJetAxisSupervisorSTM::RunTimeout()

    {
        if (InDriving())

        {
            SetState(State::GaveUp);
        }
        else
        {
            // In some other state


        }
    }
    void BaseJetAxisSupervisorSTM::EnterOpenLoop()

    {
        if (InOn())

        {
            SetState(State::OpenLoop);
        }
        else if (InOff())

        {
            SetState(State::OpenLoop);
        }
        else
        {
            // In some other state


        }
    }
    void BaseJetAxisSupervisorSTM::ExitOpenLoop()

    {
        if (_state == State::OpenLoop)

        {
            if (PVGood())
            {
                SetState(State::WaitingForSP);
            }
            else
            {
                SetState(State::Error);
            }
        }
        else
        {
            // In some other state


        }
    }
    void BaseJetAxisSupervisorSTM::JetSetupCommandToPosition()

    {
        if (_state == State::Idle)

        {
            SetState(State::JetSetupPositionCommand);
        }
        else
        {
            // In some other state


        }
    }
    /// Returns true if the given state is a substate of the On region


    bool BaseJetAxisSupervisorSTM::SubstateOfOn(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::Recovering)
        | static_cast<uint32_t>(State::Recovered)
        | static_cast<uint32_t>(State::Moving)
        | static_cast<uint32_t>(State::Settling)
        | static_cast<uint32_t>(State::Achieved)
        | static_cast<uint32_t>(State::Stuck)
        | static_cast<uint32_t>(State::Disturbed)
        | static_cast<uint32_t>(State::GaveUp)
        | static_cast<uint32_t>(State::Ready)
        | static_cast<uint32_t>(State::WaitingForSP)
        | static_cast<uint32_t>(State::Error)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the On region


    bool BaseJetAxisSupervisorSTM::InOn() const
    {
        return SubstateOfOn(_state);
    }
    /// Returns true if the given state is a substate of the Controlling region


    bool BaseJetAxisSupervisorSTM::SubstateOfControlling(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::Recovering)
        | static_cast<uint32_t>(State::Recovered)
        | static_cast<uint32_t>(State::Moving)
        | static_cast<uint32_t>(State::Settling)
        | static_cast<uint32_t>(State::Achieved)
        | static_cast<uint32_t>(State::Stuck)
        | static_cast<uint32_t>(State::Disturbed)
        | static_cast<uint32_t>(State::GaveUp)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Controlling region


    bool BaseJetAxisSupervisorSTM::InControlling() const
    {
        return SubstateOfControlling(_state);
    }
    /// Returns true if the given state is a substate of the Driving region


    bool BaseJetAxisSupervisorSTM::SubstateOfDriving(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::Recovering)
        | static_cast<uint32_t>(State::Recovered)
        | static_cast<uint32_t>(State::Moving)
        | static_cast<uint32_t>(State::Settling)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Driving region


    bool BaseJetAxisSupervisorSTM::InDriving() const
    {
        return SubstateOfDriving(_state);
    }
    /// Returns true if the given state is a substate of the Recovery region


    bool BaseJetAxisSupervisorSTM::SubstateOfRecovery(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::Recovering)
        | static_cast<uint32_t>(State::Recovered)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Recovery region


    bool BaseJetAxisSupervisorSTM::InRecovery() const
    {
        return SubstateOfRecovery(_state);
    }
    /// Returns true if the given state is a substate of the Off region


    bool BaseJetAxisSupervisorSTM::SubstateOfOff(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::JetSetupPositionCommand)
        | static_cast<uint32_t>(State::Idle)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Off region


    bool BaseJetAxisSupervisorSTM::InOff() const
    {
        return SubstateOfOff(_state);
    }
    /// Performs a state change by moving from the current state to the


    /// new given state.


    ///


    void BaseJetAxisSupervisorSTM::SetState(State state)
    {
        State previous = _state;
        ExitTo(state);
        _state = state;
        EnterFrom(previous);
        Changed(previous, state);
    }
    /// Performs any actions on exiting a state.


    void BaseJetAxisSupervisorSTM::ExitTo(State next)
    {
        // remove compiler warning for potentially unused variable


        (void)next;
        // NOTE this switches on the CURRENT '_state'


        switch (_state)
        {
        case State::Recovering:
            break;
        case State::Recovered:
            break;
        case State::Moving:
            break;
        case State::Settling:
            break;
        case State::Achieved:
            break;
        case State::Stuck:
            break;
        case State::Disturbed:
            break;
        case State::GaveUp:
            break;
        case State::Ready:
            break;
        case State::WaitingForSP:
            break;
        case State::Error:
            break;
        case State::OpenLoop:
            break;
        case State::JetSetupPositionCommand:
            StopController();
            break;
        case State::Idle:
            break;
        case State::Invalid:
        default:
            break;
        }
        if (InDriving() && !SubstateOfDriving(next))
        {
            StopController();
        }
    }
    /// Performs any actions on entering a state


    void BaseJetAxisSupervisorSTM::EnterFrom(State previous)
    {
        // remove compiler warning for potentially unused variable


        (void)previous;
        if (InDriving() && !SubstateOfDriving(previous))
        {
            StartController();
            StartRunTimer();
        }
        if (InRecovery() && !SubstateOfRecovery(previous))
        {
            StartRecoveryTimer();
        }
        // NOTE this switches on the CURRENT '_state'


        switch (_state)
        {
        case State::Recovering:
            break;
        case State::Recovered:
            break;
        case State::Moving:
            StartMovementTimer();
            break;
        case State::Settling:
            StartSettlementTimer();
            break;
        case State::Achieved:
            break;
        case State::Stuck:
            SetStuckFault();
            break;
        case State::Disturbed:
            break;
        case State::GaveUp:
            break;
        case State::Ready:
            break;
        case State::WaitingForSP:
            break;
        case State::Error:
            break;
        case State::OpenLoop:
            StopSetpointTimer();
            break;
        case State::JetSetupPositionCommand:
            StartController();
            StartRunTimer();
            break;
        case State::Idle:
            break;
        case State::Invalid:
        default:
            break;
        }
    }
    /// Call to initialize the state machine including moving to the


    /// initial state.


    ///


    void BaseJetAxisSupervisorSTM::StartMachine()
    {
        _state = State::Invalid;
        SetState(State::Idle);
    }
}
