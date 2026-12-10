/// ConnectedModeOriginatorSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.


///


/// Automagically generated - Do not edit!


///


/// Generator:


///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py


/// XML Model:


///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py


/// Generator Command Line:


///     -m ConnectedModeOriginatorSTM -o Source/Generated/BaseConnectedModeOriginatorSTM.cpp -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.cpp.tmpl -D include_name=ISO11783Comms/BaseConnectedModeOriginatorSTM.h Source/ConnectedModeOriginatorSTM.mdxml


///


/// $generated


///


//Includes


#include "ISO11783Comms/BaseConnectedModeOriginatorSTM.h"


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


            void BaseConnectedModeOriginatorSTM::InitiateConnection()

            {
                if (_state == State::Idle)

                {
                    SetState(State::Initiating);
                }
                else
                {
                    // In some other state


                }
            }
            void BaseConnectedModeOriginatorSTM::Abort()

            {
                if (_state == State::Connected)

                {
                    AbortConnection();
                    SetState(State::Idle);
                }
                else if (_state == State::Initiating)

                {
                    AbortConnection();
                    SetState(State::Idle);
                }
                else
                {
                    // In some other state


                }
            }
            void BaseConnectedModeOriginatorSTM::ConnectionEstablished()

            {
                if (_state == State::Initiating)

                {
                    StartAbortTimer();
                    StopRTSTimer();
                    SendData();
                    SetState(State::Connected);
                }
                else
                {
                    // In some other state


                }
            }
            void BaseConnectedModeOriginatorSTM::PeerAborted()

            {
                if (_state == State::Connected)

                {
                    SetState(State::Idle);
                }
                else if (_state == State::Initiating)

                {
                    SetState(State::Idle);
                }
                else
                {
                    // In some other state


                }
            }
            void BaseConnectedModeOriginatorSTM::TransferCompleted()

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
            void BaseConnectedModeOriginatorSTM::InOrderCTS()

            {
                if (_state == State::Connected)

                {
                    SendData();
                    StartAbortTimer();
                    SetState(State::Connected);
                }
                else
                {
                    // In some other state


                }
            }
            void BaseConnectedModeOriginatorSTM::RewindCTS()

            {
                if (_state == State::Connected)

                {
                    SendData();
                    SetState(State::Connected);
                }
                else
                {
                    // In some other state


                }
            }
            void BaseConnectedModeOriginatorSTM::PauseCTS()

            {
                if (_state == State::Connected)

                {
                    StartAbortTimerPause();
                    SetState(State::Connected);
                }
                else
                {
                    // In some other state


                }
            }
            /// Returns true if the given state is a substate of the ConnectedModeOriginatorSTM region


            bool BaseConnectedModeOriginatorSTM::SubstateOfConnectedModeOriginatorSTM(State state) const
            {     // remove compiler warning for potentially unused variable


                (void)state;
                return state == State::Idle
                || state == State::Initiating
                || state == State::Connected
                ;
            }
            /// Returns true if the current state is part of the ConnectedModeOriginatorSTM region


            bool BaseConnectedModeOriginatorSTM::InConnectedModeOriginatorSTM() const
            {
                return SubstateOfConnectedModeOriginatorSTM(_state);
            }
            /// Performs a state change by moving from the current state to the


            /// new given state.


            ///


            void BaseConnectedModeOriginatorSTM::SetState(State state)
            {
                State previous = _state;
                ExitTo(state);
                _state = state;
                EnterFrom(previous);
                Changed(previous, state);
            }
            /// Performs any actions on exiting a state.


            void BaseConnectedModeOriginatorSTM::ExitTo(State next)
            {
                // remove compiler warning for potentially unused variable


                (void)next;
                // NOTE this switches on the CURRENT '_state'


                switch (_state)
                {
                case State::Idle:
                    break;
                case State::Initiating:
                    break;
                case State::Connected:
                    break;
                case State::Invalid:
                default:
                    break;
                }
            }
            /// Performs any actions on entering a state


            void BaseConnectedModeOriginatorSTM::EnterFrom(State previous)
            {
                // remove compiler warning for potentially unused variable


                (void)previous;
                // NOTE this switches on the CURRENT '_state'


                switch (_state)
                {
                case State::Idle:
                    Reset();
                    StopAbortTimer();
                    break;
                case State::Initiating:
                    StartAbortTimer();
                    SendRTS();
                    break;
                case State::Connected:
                    break;
                case State::Invalid:
                default:
                    break;
                }
            }
            /// Call to initialize the state machine including moving to the


            /// initial state.


            ///


            void BaseConnectedModeOriginatorSTM::StartMachine()
            {
                _state = State::Invalid;
                SetState(State::Idle);
            }
        }
    }
}
