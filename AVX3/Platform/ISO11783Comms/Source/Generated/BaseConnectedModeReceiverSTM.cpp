/// ConnectedModeReceiverSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.


///


/// Automagically generated - Do not edit!


///


/// Generator:


///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py


/// XML Model:


///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py


/// Generator Command Line:


///     -m ConnectedModeReceiverSTM -o Source/Generated/BaseConnectedModeReceiverSTM.cpp -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.cpp.tmpl -D include_name=ISO11783Comms/BaseConnectedModeReceiverSTM.h Source/ConnectedModeReceiverSTM.mdxml


///


/// $generated


///


//Includes


#include "ISO11783Comms/BaseConnectedModeReceiverSTM.h"


// Defines


namespace HamJet {
namespace Comms {
namespace ISO11783 {
            // Types


            // External data


            // Local data


            // Constant data


            // Global data


            // Macros


            // External Functions


            // Local Functions


            void BaseConnectedModeReceiverSTM::ConnectionEstablished()

            {
                if (_state == State::Idle)

                {
                    SendCTS();
                    StartAbortTimerPostCTS();
                    StartCTSTimer();
                    SetState(State::Connected);
                }
                else
                {
                    // In some other state


                }
            }
            void BaseConnectedModeReceiverSTM::Abort()

            {
                if (_state == State::Connected)

                {
                    AbortConnection();
                    SetState(State::Idle);
                }
                else
                {
                    // In some other state


                }
            }
            void BaseConnectedModeReceiverSTM::CTSTimerExpiry()

            {
                if (_state == State::Connected)

                {
                    SendCTS();
                    SetState(State::Connected);
                }
                else
                {
                    // In some other state


                }
            }
            void BaseConnectedModeReceiverSTM::DataReceived()

            {
                if (_state == State::Connected)

                {
                    if (MessageIsComplete())
                    {
                        SendEOM();
                        SetState(State::MessageComplete);
                    }
                    else
                    {
                        if (NewCTSNeeded())
                        {
                            ScheduleCTS();
                            StartAbortTimerPostCTS();
                            SetState(State::Connected);
                        }
                        else
                        {
                            StartCTSTimer();
                            StartAbortTimerPostData();
                            SetState(State::Connected);
                        }
                    }
                }
                else
                {
                    // In some other state


                }
            }
            void BaseConnectedModeReceiverSTM::PeerAborted()

            {
                if (_state == State::Connected)

                {
                    SetState(State::Idle);
                }
                else
                {
                    // In some other state


                }
            }
            void BaseConnectedModeReceiverSTM::MessageRead()

            {
                if (_state == State::MessageComplete)

                {
                    SetState(State::Idle);
                }
                else
                {
                    // In some other state


                }
            }
            /// Returns true if the given state is a substate of the ConnectedModeReceiverSTM region


            bool BaseConnectedModeReceiverSTM::SubstateOfConnectedModeReceiverSTM(State state) const
            {     // remove compiler warning for potentially unused variable


                (void)state;
                return state == State::Connected
                || state == State::Idle
                || state == State::MessageComplete
                ;
            }
            /// Returns true if the current state is part of the ConnectedModeReceiverSTM region


            bool BaseConnectedModeReceiverSTM::InConnectedModeReceiverSTM() const
            {
                return SubstateOfConnectedModeReceiverSTM(_state);
            }
            /// Performs a state change by moving from the current state to the


            /// new given state.


            ///


            void BaseConnectedModeReceiverSTM::SetState(State state)
            {
                State previous = _state;
                ExitTo(state);
                _state = state;
                EnterFrom(previous);
                Changed(previous, state);
            }
            /// Performs any actions on exiting a state.


            void BaseConnectedModeReceiverSTM::ExitTo(State next)
            {
                // remove compiler warning for potentially unused variable


                (void)next;
                // NOTE this switches on the CURRENT '_state'


                switch (_state)
                {
                case State::Connected:
                    break;
                case State::Idle:
                    break;
                case State::MessageComplete:
                    break;
                case State::Invalid:
                default:
                    break;
                }
            }
            /// Performs any actions on entering a state


            void BaseConnectedModeReceiverSTM::EnterFrom(State previous)
            {
                // remove compiler warning for potentially unused variable


                (void)previous;
                // NOTE this switches on the CURRENT '_state'


                switch (_state)
                {
                case State::Connected:
                    break;
                case State::Idle:
                    Reset();
                    StopAbortTimer();
                    StopCTSTimer();
                    break;
                case State::MessageComplete:
                    StopCTSTimer();
                    break;
                case State::Invalid:
                default:
                    break;
                }
            }
            /// Call to initialize the state machine including moving to the


            /// initial state.


            ///


            void BaseConnectedModeReceiverSTM::StartMachine()
            {
                _state = State::Invalid;
                SetState(State::Idle);
            }
        }
    }
}
