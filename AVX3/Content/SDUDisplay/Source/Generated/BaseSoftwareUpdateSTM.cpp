/// SoftwareUpdateSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.


///


/// Automagically generated - Do not edit!


///


/// Generator:


///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py


/// XML Model:


///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py


/// Generator Command Line:


///     -m SoftwareUpdateSTM -o Source/Generated/BaseSoftwareUpdateSTM.cpp -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.cpp.tmpl Source/SoftwareUpdateSTM.mdxml


///


/// $generated


///


//Includes


#include "BaseSoftwareUpdateSTM.h"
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


    void BaseSoftwareUpdateSTM::ProgressOK()

    {
        if (_state == State::ProgramNetworkNodes)

        {
            SetState(State::ProgramNetworkNodes);
        }
        else if (_state == State::ResetEntireNetwork)

        {
            SetState(State::ProgramLocalConsoleNode);
        }
        else if (_state == State::WaitForNetworkExitBoot)

        {
            if (NeedToSwitchNetwork())
            {
                SwitchToNetwork1();
                if (UpdateLocalConsoleNodeRequired())
                {
                    SetState(State::ResetEntireNetwork);
                }
                else
                {
                    AddSkippedLocalConsolePercentage();
                    SetState(State::ResetNetworkExceptLocalConsoleNode);
                }
            }
            else
            {
                if (AllNodesProgrammedOK())
                {
                    SetState(State::ReportSuccess);
                }
                else
                {
                    SetState(State::ReportFailure);
                }
            }
        }
        else if (_state == State::WaitForLocalConsoleNodeExitBoot)

        {
            SetState(State::ResetNetworkExceptLocalConsoleNode);
        }
        else if (_state == State::ResetNetworkExceptLocalConsoleNode)

        {
            SetState(State::ProgramNetworkNodes);
        }
        else if (_state == State::ProgramLocalConsoleNode)

        {
            SetState(State::WaitForLocalConsoleNodeExitBoot);
        }
        else
        {
            // In some other state


        }
    }
    void BaseSoftwareUpdateSTM::NoMoreNodesToProgram()

    {
        if (_state == State::ProgramLocalConsoleNode)

        {
            AddSkippedNetworkNodesPercentage();
            SetState(State::WaitForNetworkExitBoot);
        }
        else if (_state == State::ProgramNetworkNodes)

        {
            SetState(State::WaitForNetworkExitBoot);
        }
        else
        {
            // In some other state


        }
    }
    void BaseSoftwareUpdateSTM::Start()

    {
        if (InIdle())

        {
            if (UpdateLocalConsoleNodeRequired())
            {
                SetState(State::ResetEntireNetwork);
            }
            else
            {
                AddSkippedLocalConsolePercentage();
                SetState(State::ResetNetworkExceptLocalConsoleNode);
            }
        }
        else
        {
            // In some other state


        }
    }
    void BaseSoftwareUpdateSTM::ReportFailure()

    {
        if (_state == State::None)

        {
            SetState(State::ReportFailure);
        }
        else if (InInProgress())

        {
            SetState(State::ReportFailure);
        }
        else
        {
            // In some other state


        }
    }
    void BaseSoftwareUpdateSTM::Retry()

    {
        if (_state == State::ProgramLocalConsoleNode)

        {
            ClearNetworkProgress();
            if (UpdateLocalConsoleNodeRequired())
            {
                SetState(State::ResetEntireNetwork);
            }
            else
            {
                AddSkippedLocalConsolePercentage();
                SetState(State::ResetNetworkExceptLocalConsoleNode);
            }
        }
        else if (_state == State::ProgramNetworkNodes)

        {
            ClearNetworkProgress();
            if (UpdateLocalConsoleNodeRequired())
            {
                SetState(State::ResetEntireNetwork);
            }
            else
            {
                AddSkippedLocalConsolePercentage();
                SetState(State::ResetNetworkExceptLocalConsoleNode);
            }
        }
        else
        {
            // In some other state


        }
    }
    /// Returns true if the given state is a substate of the In Progress region


    bool BaseSoftwareUpdateSTM::SubstateOfInProgress(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        return state == State::ResetEntireNetwork
        || state == State::ProgramLocalConsoleNode
        || state == State::ResetNetworkExceptLocalConsoleNode
        || state == State::ProgramNetworkNodes
        || state == State::WaitForLocalConsoleNodeExitBoot
        || state == State::WaitForNetworkExitBoot
        ;
    }
    /// Returns true if the current state is part of the In Progress region


    bool BaseSoftwareUpdateSTM::InInProgress() const
    {
        return SubstateOfInProgress(_state);
    }
    /// Returns true if the given state is a substate of the Idle region


    bool BaseSoftwareUpdateSTM::SubstateOfIdle(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        return state == State::ReportFailure
        || state == State::ReportSuccess
        || state == State::None
        ;
    }
    /// Returns true if the current state is part of the Idle region


    bool BaseSoftwareUpdateSTM::InIdle() const
    {
        return SubstateOfIdle(_state);
    }
    /// Performs a state change by moving from the current state to the


    /// new given state.


    ///


    void BaseSoftwareUpdateSTM::SetState(State state)
    {
        State previous = _state;
        ExitTo(state);
        _state = state;
        EnterFrom(previous);
        Changed(previous, state);
    }
    /// Performs any actions on exiting a state.


    void BaseSoftwareUpdateSTM::ExitTo(State next)
    {
        // remove compiler warning for potentially unused variable


        (void)next;
        // NOTE this switches on the CURRENT '_state'


        switch (_state)
        {
        case State::ResetEntireNetwork:
            AddProgress();
            break;
        case State::ProgramLocalConsoleNode:
            break;
        case State::ResetNetworkExceptLocalConsoleNode:
            AddProgress();
            break;
        case State::ProgramNetworkNodes:
            break;
        case State::WaitForLocalConsoleNodeExitBoot:
            AddProgress();
            break;
        case State::WaitForNetworkExitBoot:
            AddProgress();
            break;
        case State::ReportFailure:
            break;
        case State::ReportSuccess:
            break;
        case State::None:
            break;
        case State::Invalid:
        default:
            break;
        }
    }
    /// Performs any actions on entering a state


    void BaseSoftwareUpdateSTM::EnterFrom(State previous)
    {
        // remove compiler warning for potentially unused variable


        (void)previous;
        // NOTE this switches on the CURRENT '_state'


        switch (_state)
        {
        case State::ResetEntireNetwork:
            break;
        case State::ProgramLocalConsoleNode:
            break;
        case State::ResetNetworkExceptLocalConsoleNode:
            break;
        case State::ProgramNetworkNodes:
            break;
        case State::WaitForLocalConsoleNodeExitBoot:
            break;
        case State::WaitForNetworkExitBoot:
            break;
        case State::ReportFailure:
            break;
        case State::ReportSuccess:
            break;
        case State::None:
            break;
        case State::Invalid:
        default:
            break;
        }
    }
    /// Call to initialize the state machine including moving to the


    /// initial state.


    ///


    void BaseSoftwareUpdateSTM::StartMachine()
    {
        _state = State::Invalid;
        SetState(State::None);
    }
}
