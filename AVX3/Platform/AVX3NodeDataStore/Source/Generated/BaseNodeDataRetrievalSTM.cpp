/// NodeDataRetrievalSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.


///


/// Automagically generated - Do not edit!


///


/// Generator:


///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py


/// XML Model:


///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py


/// Generator Command Line:


///     -m NodeDataRetrievalSTM -Dpower_2_states=1 -o Source/Generated/BaseNodeDataRetrievalSTM.cpp -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.cpp.tmpl Source/NodeDataRetrievalSTM.mdxml


///


/// $generated


///


//Includes


#include <stdint.h>
#include "BaseNodeDataRetrievalSTM.h"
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


                void BaseNodeDataRetrievalSTM::Start()

                {
                    if (InIdle())

                    {
                        SetState(State::RetrievingOwnNodeData);
                    }
                    else
                    {
                        // In some other state


                    }
                }
                void BaseNodeDataRetrievalSTM::RetrievalSucceeded()

                {
                    if (_state == State::RetrievingNodeData)

                    {
                        if (MoreToRetrieve())
                        {
                            SetState(State::RetrievingNodeData);
                        }
                        else
                        {
                            SetState(State::Succeeded);
                        }
                    }
                    else if (_state == State::RetrievingOwnNodeData)

                    {
                        if (MoreToRetrieve())
                        {
                            SetState(State::RetrievingNodeData);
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
                void BaseNodeDataRetrievalSTM::RetrievalFailed()

                {
                    if (_state == State::RetrievingNodeData)

                    {
                        SetState(State::Failed);
                    }
                    else if (_state == State::RetrievingOwnNodeData)

                    {
                        SetState(State::Failed);
                    }
                    else
                    {
                        // In some other state


                    }
                }
                void BaseNodeDataRetrievalSTM::Stop()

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
                /// Returns true if the given state is a substate of the Running region


                bool BaseNodeDataRetrievalSTM::SubstateOfRunning(State state) const
                {     // remove compiler warning for potentially unused variable


                    (void)state;
                    static const uint32_t mask =
                    static_cast<uint32_t>(State::RetrievingOwnNodeData)
                    | static_cast<uint32_t>(State::RetrievingNodeData)
                    ;
                    return (static_cast<uint32_t>(state) & mask) != 0;
                }
                /// Returns true if the current state is part of the Running region


                bool BaseNodeDataRetrievalSTM::InRunning() const
                {
                    return SubstateOfRunning(_state);
                }
                /// Returns true if the given state is a substate of the Idle region


                bool BaseNodeDataRetrievalSTM::SubstateOfIdle(State state) const
                {     // remove compiler warning for potentially unused variable


                    (void)state;
                    static const uint32_t mask =
                    static_cast<uint32_t>(State::Failed)
                    | static_cast<uint32_t>(State::Stopped)
                    | static_cast<uint32_t>(State::Succeeded)
                    ;
                    return (static_cast<uint32_t>(state) & mask) != 0;
                }
                /// Returns true if the current state is part of the Idle region


                bool BaseNodeDataRetrievalSTM::InIdle() const
                {
                    return SubstateOfIdle(_state);
                }
                /// Performs a state change by moving from the current state to the


                /// new given state.


                ///


                void BaseNodeDataRetrievalSTM::SetState(State state)
                {
                    State previous = _state;
                    ExitTo(state);
                    _state = state;
                    EnterFrom(previous);
                    Changed(previous, state);
                }
                /// Performs any actions on exiting a state.


                void BaseNodeDataRetrievalSTM::ExitTo(State next)
                {
                    // remove compiler warning for potentially unused variable


                    (void)next;
                    // NOTE this switches on the CURRENT '_state'


                    switch (_state)
                    {
                    case State::RetrievingOwnNodeData:
                        break;
                    case State::RetrievingNodeData:
                        break;
                    case State::Failed:
                        break;
                    case State::Stopped:
                        break;
                    case State::Succeeded:
                        break;
                    case State::Invalid:
                    default:
                        break;
                    }
                }
                /// Performs any actions on entering a state


                void BaseNodeDataRetrievalSTM::EnterFrom(State previous)
                {
                    // remove compiler warning for potentially unused variable


                    (void)previous;
                    // NOTE this switches on the CURRENT '_state'


                    switch (_state)
                    {
                    case State::RetrievingOwnNodeData:
                        StartOwnDataRetrieval();
                        break;
                    case State::RetrievingNodeData:
                        StartRetrieveData();
                        break;
                    case State::Failed:
                        DispatchFailure();
                        break;
                    case State::Stopped:
                        StopRetrievals();
                        break;
                    case State::Succeeded:
                        DispatchSuccess();
                        break;
                    case State::Invalid:
                    default:
                        break;
                    }
                }
                /// Call to initialize the state machine including moving to the


                /// initial state.


                ///


                void BaseNodeDataRetrievalSTM::StartMachine()
                {
                    _state = State::Invalid;
                    SetState(State::Stopped);
                }
            }
        }
    }
}
