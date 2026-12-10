/// IndividualNodeDataRetrievalSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.


///


/// Automagically generated - Do not edit!


///


/// Generator:


///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py


/// XML Model:


///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py


/// Generator Command Line:


///     -m IndividualNodeDataRetrievalSTM -Dpower_2_states=1 -o Source/Generated/BaseIndividualNodeDataRetrievalSTM.cpp -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.cpp.tmpl Source/IndividualNodeDataRetrievalSTM.mdxml


///


/// $generated


///


//Includes


#include <stdint.h>
#include "BaseIndividualNodeDataRetrievalSTM.h"
// Defines


namespace HamJet {
namespace Repositories {
namespace System {
namespace AVX3Node {
                // Types


                // External data


                // Local data


                // Constant data


                // Global data


                // Macros


                // External Functions


                // Local Functions


                void BaseIndividualNodeDataRetrievalSTM::Start()

                {
                    if (InIdle())

                    {
                        SetState(State::RetrievingNodeRecord);
                    }
                    else
                    {
                        // In some other state


                    }
                }
                void BaseIndividualNodeDataRetrievalSTM::RequestSucceeded()

                {
                    if (_state == State::RetrievingCRUD)

                    {
                        SetState(State::RetrievingRegistration);
                    }
                    else if (_state == State::RetrievingRegistration)

                    {
                        SetState(State::Succeeded);
                    }
                    else if (_state == State::RetrievingMemberMap)

                    {
                        if (IsRegistrationNode())
                        {
                            SetState(State::RetrievingCRUD);
                        }
                        else
                        {
                            SetState(State::Succeeded);
                        }
                    }
                    else if (_state == State::RetrievingNodeRecord)

                    {
                        if (HasMemberMap())
                        {
                            SetState(State::RetrievingMemberMap);
                        }
                        else
                        {
                            SetState(State::Succeeded);
                        }
                    }
                    else
                    {
                        // In some other state


                    }
                }
                void BaseIndividualNodeDataRetrievalSTM::RequestFailed()

                {
                    if (_state == State::RetrievingCRUD)

                    {
                        SetState(State::Failed);
                    }
                    else if (_state == State::RetrievingRegistration)

                    {
                        SetState(State::Failed);
                    }
                    else if (_state == State::RetrievingMemberMap)

                    {
                        SetState(State::Failed);
                    }
                    else if (_state == State::RetrievingNodeRecord)

                    {
                        SetState(State::Failed);
                    }
                    else
                    {
                        // In some other state


                    }
                }
                void BaseIndividualNodeDataRetrievalSTM::Stop()

                {
                    if (InRunning())

                    {
                        SetState(State::Stopped);
                    }
                    else
                    {
                        // In some other state


                    }
                }
                void BaseIndividualNodeDataRetrievalSTM::Retry()

                {
                    if (_state == State::RetrievingCRUD)

                    {
                        SetState(State::RetrievingCRUD);
                    }
                    else if (_state == State::RetrievingMemberMap)

                    {
                        SetState(State::RetrievingMemberMap);
                    }
                    else if (_state == State::RetrievingRegistration)

                    {
                        SetState(State::RetrievingRegistration);
                    }
                    else if (_state == State::RetrievingNodeRecord)

                    {
                        SetState(State::RetrievingNodeRecord);
                    }
                    else
                    {
                        // In some other state


                    }
                }
                /// Returns true if the given state is a substate of the Running region


                bool BaseIndividualNodeDataRetrievalSTM::SubstateOfRunning(State state) const
                {     // remove compiler warning for potentially unused variable


                    (void)state;
                    static const uint32_t mask =
                    static_cast<uint32_t>(State::RetrievingNodeRecord)
                    | static_cast<uint32_t>(State::RetrievingMemberMap)
                    | static_cast<uint32_t>(State::RetrievingRegistration)
                    | static_cast<uint32_t>(State::RetrievingCRUD)
                    ;
                    return (static_cast<uint32_t>(state) & mask) != 0;
                }
                /// Returns true if the current state is part of the Running region


                bool BaseIndividualNodeDataRetrievalSTM::InRunning() const
                {
                    return SubstateOfRunning(_state);
                }
                /// Returns true if the given state is a substate of the Idle region


                bool BaseIndividualNodeDataRetrievalSTM::SubstateOfIdle(State state) const
                {     // remove compiler warning for potentially unused variable


                    (void)state;
                    static const uint32_t mask =
                    static_cast<uint32_t>(State::Failed)
                    | static_cast<uint32_t>(State::Succeeded)
                    | static_cast<uint32_t>(State::Stopped)
                    ;
                    return (static_cast<uint32_t>(state) & mask) != 0;
                }
                /// Returns true if the current state is part of the Idle region


                bool BaseIndividualNodeDataRetrievalSTM::InIdle() const
                {
                    return SubstateOfIdle(_state);
                }
                /// Performs a state change by moving from the current state to the


                /// new given state.


                ///


                void BaseIndividualNodeDataRetrievalSTM::SetState(State state)
                {
                    State previous = _state;
                    ExitTo(state);
                    _state = state;
                    EnterFrom(previous);
                    Changed(previous, state);
                }
                /// Performs any actions on exiting a state.


                void BaseIndividualNodeDataRetrievalSTM::ExitTo(State next)
                {
                    // remove compiler warning for potentially unused variable


                    (void)next;
                    // NOTE this switches on the CURRENT '_state'


                    switch (_state)
                    {
                    case State::RetrievingNodeRecord:
                        break;
                    case State::RetrievingMemberMap:
                        break;
                    case State::RetrievingRegistration:
                        break;
                    case State::RetrievingCRUD:
                        break;
                    case State::Failed:
                        break;
                    case State::Succeeded:
                        break;
                    case State::Stopped:
                        break;
                    case State::Invalid:
                    default:
                        break;
                    }
                }
                /// Performs any actions on entering a state


                void BaseIndividualNodeDataRetrievalSTM::EnterFrom(State previous)
                {
                    // remove compiler warning for potentially unused variable


                    (void)previous;
                    if (InIdle() && !SubstateOfIdle(previous))
                    {
                        ResetRetryCount();
                    }
                    // NOTE this switches on the CURRENT '_state'


                    switch (_state)
                    {
                    case State::RetrievingNodeRecord:
                        RequestNodeRecord();
                        break;
                    case State::RetrievingMemberMap:
                        RequestMemberMap();
                        break;
                    case State::RetrievingRegistration:
                        RequestRegistration();
                        break;
                    case State::RetrievingCRUD:
                        RequestCRUD();
                        break;
                    case State::Failed:
                        DispatchFailure();
                        break;
                    case State::Succeeded:
                        DispatchSuccess();
                        break;
                    case State::Stopped:
                        StopRequests();
                        break;
                    case State::Invalid:
                    default:
                        break;
                    }
                }
                /// Call to initialize the state machine including moving to the


                /// initial state.


                ///


                void BaseIndividualNodeDataRetrievalSTM::StartMachine()
                {
                    _state = State::Invalid;
                    SetState(State::Stopped);
                }
            }
        }
    }
}
