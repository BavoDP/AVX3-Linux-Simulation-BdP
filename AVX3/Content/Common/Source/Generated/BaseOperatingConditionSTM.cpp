/// OperatingConditionSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.


///


/// Automagically generated - Do not edit!


///


/// Generator:


///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py


/// XML Model:


///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py


/// Generator Command Line:


///     -m OperatingConditionSTM -Dpower_2_states=1 -Dadditional_includes=HJNetworkComms/NetworkService.h,FaultMonitor.h,LeadershipManager.h,MembershipManager.h,HJHAL/HAL.h,HJTypes/Types.h,Node.h -Dadditional_namespaces=HamJet::Comms::Network,HamJet::Drivers -o Source/Generated/BaseOperatingConditionSTM.cpp -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.cpp.tmpl Source/OperatingConditionSTM.mdxml


///


/// $generated


///


//Includes


#include <stdint.h>
#include "BaseOperatingConditionSTM.h"
#include "HJNetworkComms/NetworkService.h"


#include "FaultMonitor.h"
#include "LeadershipManager.h"
#include "MembershipManager.h"
#include "HJHAL/HAL.h"


#include "HJTypes/Types.h"


#include "Node.h"
using namespace HamJet::Comms::Network;
using namespace HamJet::Drivers;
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


    void BaseOperatingConditionSTM::HardwareInitialised()

    {
        if (_state == State::Init)

        {
            SetState(State::FunctionalInitialisation);
        }
        else
        {
            // In some other state


        }
    }
    void BaseOperatingConditionSTM::CriticalFault()

    {
        if (_state == State::FunctionalInitialisation)

        {
            SetState(State::NonFunctionalWithCriticalFaults);
        }
        else if (InOperational())

        {
            SetState(State::Reset);
        }
        else if (InNonParticipating())

        {
            SetState(State::Reset);
        }
        else
        {
            // In some other state


        }
    }
    void BaseOperatingConditionSTM::CriticalFaultsHealed()

    {
        if (_state == State::NonFunctionalWithCriticalFaults)

        {
            SetState(State::Reset);
        }
        else
        {
            // In some other state


        }
    }
    void BaseOperatingConditionSTM::NonCriticalFault()

    {
        if (_state == State::FullyOperational)

        {
            SetState(State::OperationalWithNonCriticalFaults);
        }
        else
        {
            // In some other state


        }
    }
    void BaseOperatingConditionSTM::NonCriticalFaultsHealed()

    {
        if (_state == State::OperationalWithNonCriticalFaults)

        {
            SetState(State::FullyOperational);
        }
        else
        {
            // In some other state


        }
    }
    void BaseOperatingConditionSTM::FunctionsInitialised()

    {
        if (_state == State::FunctionalInitialisation)

        {
            if (NetworkService::IsCommsEstablished())
            {
                if (!LeadershipManager::IsALeader() ||
                    LeadershipManager::IsLeadershipEstablished())
                {
                    if (MembershipManager::IsMembershipEstablished())
                    {
                        if (Node::NodeRecordExists())
                        {
                            if (FaultMonitor::HaveNonCriticalFault())
                            {
                                SetState(State::OperationalWithNonCriticalFaults);
                            }
                            else
                            {
                                SetState(State::FullyOperational);
                            }
                        }
                        else
                        {
                            SetState(State::InvalidNodeRecord);
                        }
                    }
                    else
                    {
                        SetState(State::EstablishingMembershipState);
                    }
                }
                else
                {
                    SetState(State::EstablishingLeadershipState);
                }
            }
            else
            {
                SetState(State::EstablishingComms);
            }
        }
        else
        {
            // In some other state


        }
    }
    void BaseOperatingConditionSTM::MembershipEstablished()

    {
        if (_state == State::EstablishingMembershipState)

        {
            if (Node::NodeRecordExists())
            {
                if (FaultMonitor::HaveNonCriticalFault())
                {
                    SetState(State::OperationalWithNonCriticalFaults);
                }
                else
                {
                    SetState(State::FullyOperational);
                }
            }
            else
            {
                SetState(State::InvalidNodeRecord);
            }
        }
        else
        {
            // In some other state


        }
    }
    void BaseOperatingConditionSTM::AllMembersLostTrust()

    {
        if (InOperational())

        {
            if (NetworkService::IsCommsEstablished())
            {
                if (!LeadershipManager::IsALeader() ||
                    LeadershipManager::IsLeadershipEstablished())
                {
                    if (MembershipManager::IsMembershipEstablished())
                    {
                        if (Node::NodeRecordExists())
                        {
                            if (FaultMonitor::HaveNonCriticalFault())
                            {
                                SetState(State::OperationalWithNonCriticalFaults);
                            }
                            else
                            {
                                SetState(State::FullyOperational);
                            }
                        }
                        else
                        {
                            SetState(State::InvalidNodeRecord);
                        }
                    }
                    else
                    {
                        SetState(State::EstablishingMembershipState);
                    }
                }
                else
                {
                    SetState(State::EstablishingLeadershipState);
                }
            }
            else
            {
                SetState(State::EstablishingComms);
            }
        }
        else
        {
            // In some other state


        }
    }
    void BaseOperatingConditionSTM::Stopped()

    {
        if (InOperational())

        {
            SetState(State::Stopped);
        }
        else if (InNonParticipating())

        {
            SetState(State::Stopped);
        }
        else
        {
            // In some other state


        }
    }
    void BaseOperatingConditionSTM::StoppedCancelled()

    {
        if (_state == State::Stopped)

        {
            if (NetworkService::IsCommsEstablished())
            {
                if (!LeadershipManager::IsALeader() ||
                    LeadershipManager::IsLeadershipEstablished())
                {
                    if (MembershipManager::IsMembershipEstablished())
                    {
                        if (Node::NodeRecordExists())
                        {
                            if (FaultMonitor::HaveNonCriticalFault())
                            {
                                SetState(State::OperationalWithNonCriticalFaults);
                            }
                            else
                            {
                                SetState(State::FullyOperational);
                            }
                        }
                        else
                        {
                            SetState(State::InvalidNodeRecord);
                        }
                    }
                    else
                    {
                        SetState(State::EstablishingMembershipState);
                    }
                }
                else
                {
                    SetState(State::EstablishingLeadershipState);
                }
            }
            else
            {
                SetState(State::EstablishingComms);
            }
        }
        else
        {
            // In some other state


        }
    }
    void BaseOperatingConditionSTM::CommsLost()

    {
        if (InOperational())

        {
            if (NetworkService::IsCommsEstablished())
            {
                if (!LeadershipManager::IsALeader() ||
                    LeadershipManager::IsLeadershipEstablished())
                {
                    if (MembershipManager::IsMembershipEstablished())
                    {
                        if (Node::NodeRecordExists())
                        {
                            if (FaultMonitor::HaveNonCriticalFault())
                            {
                                SetState(State::OperationalWithNonCriticalFaults);
                            }
                            else
                            {
                                SetState(State::FullyOperational);
                            }
                        }
                        else
                        {
                            SetState(State::InvalidNodeRecord);
                        }
                    }
                    else
                    {
                        SetState(State::EstablishingMembershipState);
                    }
                }
                else
                {
                    SetState(State::EstablishingLeadershipState);
                }
            }
            else
            {
                SetState(State::EstablishingComms);
            }
        }
        else
        {
            // In some other state


        }
    }
    void BaseOperatingConditionSTM::LeadershipEstablished()

    {
        if (_state == State::EstablishingLeadershipState)

        {
            if (MembershipManager::IsMembershipEstablished())
            {
                if (Node::NodeRecordExists())
                {
                    if (FaultMonitor::HaveNonCriticalFault())
                    {
                        SetState(State::OperationalWithNonCriticalFaults);
                    }
                    else
                    {
                        SetState(State::FullyOperational);
                    }
                }
                else
                {
                    SetState(State::InvalidNodeRecord);
                }
            }
            else
            {
                SetState(State::EstablishingMembershipState);
            }
        }
        else
        {
            // In some other state


        }
    }
    void BaseOperatingConditionSTM::CommsEstablished()

    {
        if (_state == State::EstablishingComms)

        {
            if (!LeadershipManager::IsALeader() ||
                LeadershipManager::IsLeadershipEstablished())
            {
                if (MembershipManager::IsMembershipEstablished())
                {
                    if (Node::NodeRecordExists())
                    {
                        if (FaultMonitor::HaveNonCriticalFault())
                        {
                            SetState(State::OperationalWithNonCriticalFaults);
                        }
                        else
                        {
                            SetState(State::FullyOperational);
                        }
                    }
                    else
                    {
                        SetState(State::InvalidNodeRecord);
                    }
                }
                else
                {
                    SetState(State::EstablishingMembershipState);
                }
            }
            else
            {
                SetState(State::EstablishingLeadershipState);
            }
        }
        else
        {
            // In some other state


        }
    }
    void BaseOperatingConditionSTM::LeaderMissing()

    {
        if (InOperational() && (
            !LeadershipManager::IsALeader()))

    {
        if (NetworkService::IsCommsEstablished())
        {
            if (!LeadershipManager::IsALeader() ||
                LeadershipManager::IsLeadershipEstablished())
            {
                if (MembershipManager::IsMembershipEstablished())
                {
                    if (Node::NodeRecordExists())
                    {
                        if (FaultMonitor::HaveNonCriticalFault())
                        {
                            SetState(State::OperationalWithNonCriticalFaults);
                        }
                        else
                        {
                            SetState(State::FullyOperational);
                        }
                    }
                    else
                    {
                        SetState(State::InvalidNodeRecord);
                    }
                }
                else
                {
                    SetState(State::EstablishingMembershipState);
                }
            }
            else
            {
                SetState(State::EstablishingLeadershipState);
            }
        }
        else
        {
            SetState(State::EstablishingComms);
        }
    }
    else
    {
        // In some other state


    }
}
/// Returns true if the given state is a substate of the Running region


bool BaseOperatingConditionSTM::SubstateOfRunning(State state) const
{     // remove compiler warning for potentially unused variable


    (void)state;
    static const uint32_t mask =
    static_cast<uint32_t>(State::FullyOperational)
    | static_cast<uint32_t>(State::OperationalWithNonCriticalFaults)
    | static_cast<uint32_t>(State::Init)
    | static_cast<uint32_t>(State::EstablishingComms)
    | static_cast<uint32_t>(State::EstablishingLeadershipState)
    | static_cast<uint32_t>(State::EstablishingMembershipState)
    | static_cast<uint32_t>(State::Stopped)
    | static_cast<uint32_t>(State::InvalidNodeRecord)
    | static_cast<uint32_t>(State::NonFunctionalWithCriticalFaults)
    | static_cast<uint32_t>(State::FunctionalInitialisation)
    | static_cast<uint32_t>(State::Reset)
    ;
    return (static_cast<uint32_t>(state) & mask) != 0;
}
/// Returns true if the current state is part of the Running region


bool BaseOperatingConditionSTM::InRunning() const
{
    return SubstateOfRunning(_state);
}
/// Returns true if the given state is a substate of the Operational region


bool BaseOperatingConditionSTM::SubstateOfOperational(State state) const
{     // remove compiler warning for potentially unused variable


    (void)state;
    static const uint32_t mask =
    static_cast<uint32_t>(State::FullyOperational)
    | static_cast<uint32_t>(State::OperationalWithNonCriticalFaults)
    ;
    return (static_cast<uint32_t>(state) & mask) != 0;
}
/// Returns true if the current state is part of the Operational region


bool BaseOperatingConditionSTM::InOperational() const
{
    return SubstateOfOperational(_state);
}
/// Returns true if the given state is a substate of the Non-Participating region


bool BaseOperatingConditionSTM::SubstateOfNonParticipating(State state) const
{     // remove compiler warning for potentially unused variable


    (void)state;
    static const uint32_t mask =
    static_cast<uint32_t>(State::EstablishingComms)
    | static_cast<uint32_t>(State::EstablishingLeadershipState)
    | static_cast<uint32_t>(State::EstablishingMembershipState)
    | static_cast<uint32_t>(State::Stopped)
    | static_cast<uint32_t>(State::InvalidNodeRecord)
    ;
    return (static_cast<uint32_t>(state) & mask) != 0;
}
/// Returns true if the current state is part of the Non-Participating region


bool BaseOperatingConditionSTM::InNonParticipating() const
{
    return SubstateOfNonParticipating(_state);
}
/// Returns true if the given state is a substate of the Non-Functional region


bool BaseOperatingConditionSTM::SubstateOfNonFunctional(State state) const
{     // remove compiler warning for potentially unused variable


    (void)state;
    static const uint32_t mask =
    static_cast<uint32_t>(State::NonFunctionalWithCriticalFaults)
    | static_cast<uint32_t>(State::FunctionalInitialisation)
    ;
    return (static_cast<uint32_t>(state) & mask) != 0;
}
/// Returns true if the current state is part of the Non-Functional region


bool BaseOperatingConditionSTM::InNonFunctional() const
{
    return SubstateOfNonFunctional(_state);
}
/// Performs a state change by moving from the current state to the


/// new given state.


///


void BaseOperatingConditionSTM::SetState(State state)
{
    State previous = _state;
    ExitTo(state);
    _state = state;
    EnterFrom(previous);
    Changed(previous, state);
}
/// Performs any actions on exiting a state.


void BaseOperatingConditionSTM::ExitTo(State next)
{
    // remove compiler warning for potentially unused variable


    (void)next;
    // NOTE this switches on the CURRENT '_state'


    switch (_state)
    {
    case State::FullyOperational:
        break;
    case State::OperationalWithNonCriticalFaults:
        break;
    case State::Init:
        break;
    case State::EstablishingComms:
        break;
    case State::EstablishingLeadershipState:
        break;
    case State::EstablishingMembershipState:
        break;
    case State::Stopped:
        break;
    case State::InvalidNodeRecord:
        break;
    case State::NonFunctionalWithCriticalFaults:
        break;
    case State::FunctionalInitialisation:
        break;
    case State::Reset:
        break;
    case State::Invalid:
    default:
        break;
    }
}
/// Performs any actions on entering a state


void BaseOperatingConditionSTM::EnterFrom(State previous)
{
    // remove compiler warning for potentially unused variable


    (void)previous;
    // NOTE this switches on the CURRENT '_state'


    switch (_state)
    {
    case State::FullyOperational:
        break;
    case State::OperationalWithNonCriticalFaults:
        break;
    case State::Init:
        break;
    case State::EstablishingComms:
        break;
    case State::EstablishingLeadershipState:
        break;
    case State::EstablishingMembershipState:
        break;
    case State::Stopped:
        break;
    case State::InvalidNodeRecord:
        break;
    case State::NonFunctionalWithCriticalFaults:
        break;
    case State::FunctionalInitialisation:
        break;
    case State::Reset:
        HAL::Reset(HamJet::Types::HJTypes::ResetType::SoftwareReset);
        break;
    case State::Invalid:
    default:
        break;
    }
}
/// Call to initialize the state machine including moving to the


/// initial state.


///


void BaseOperatingConditionSTM::StartMachine()
{
    _state = State::Invalid;
    SetState(State::Init);
}
}
