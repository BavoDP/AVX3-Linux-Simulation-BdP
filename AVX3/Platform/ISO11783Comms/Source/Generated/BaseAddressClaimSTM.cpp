/// AddressClaimSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.


///


/// Automagically generated - Do not edit!


///


/// Generator:


///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py


/// XML Model:


///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py


/// Generator Command Line:


///     -m AddressClaimSTM -o Source/Generated/BaseAddressClaimSTM.cpp -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.cpp.tmpl -D include_name=ISO11783Comms/BaseAddressClaimSTM.h Source/AddressClaimSTM.mdxml


///


/// $generated


///


//Includes


#include "ISO11783Comms/BaseAddressClaimSTM.h"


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


            void BaseAddressClaimSTM::Stop()

            {
                if (InAddressClaimSTM())

                {
                    SetState(State::Idle);
                }
                else
                {
                    // In some other state


                }
            }
            void BaseAddressClaimSTM::Start()

            {
                if (InAddressClaimSTM())

                {
                    if (ConfigurationIsValid())
                    {
                        SetState(State::InitialWait);
                    }
                    else
                    {
                        Emit(Signal::ConfigurationIsNotValid);
                        SetState(State::CouldntClaim);
                    }
                }
                else
                {
                    // In some other state


                }
            }
            void BaseAddressClaimSTM::TimerExpired()

            {
                if (_state == State::CouldntClaim)

                {
                    SendCannotClaim();
                }
                else if (_state == State::Claiming)

                {
                    SetState(State::Active);
                }
                else if (_state == State::InitialWait)

                {
                    SetState(State::Claiming);
                }
                else
                {
                    // In some other state


                }
            }
            void BaseAddressClaimSTM::IWin()

            {
                if (_state == State::Active)

                {
                    SendClaim();
                }
                else if (_state == State::Claiming)

                {
                    SetState(State::Claiming);
                }
                else
                {
                    // In some other state


                }
            }
            void BaseAddressClaimSTM::ILose()

            {
                if (_state == State::Active)

                {
                    PickNextAddress();
                    Emit(Signal::LostAddress);
                    SetState(State::Claiming);
                }
                else if (_state == State::Claiming)

                {
                    PickNextAddress();
                    SetState(State::Claiming);
                }
                else
                {
                    // In some other state


                }
            }
            void BaseAddressClaimSTM::Failed()

            {
                if (_state == State::Active)

                {
                    Emit(Signal::LostAddress);
                    SetState(State::CouldntClaim);
                }
                else if (_state == State::Claiming)

                {
                    SetState(State::CouldntClaim);
                }
                else
                {
                    // In some other state


                }
            }
            /// Returns true if the given state is a substate of the AddressClaimSTM region


            bool BaseAddressClaimSTM::SubstateOfAddressClaimSTM(State state) const
            {     // remove compiler warning for potentially unused variable


                (void)state;
                return true;
            }
            /// Returns true if the current state is part of the AddressClaimSTM region


            bool BaseAddressClaimSTM::InAddressClaimSTM() const
            {
                return SubstateOfAddressClaimSTM(_state);
            }
            /// Performs a state change by moving from the current state to the


            /// new given state.


            ///


            void BaseAddressClaimSTM::SetState(State state)
            {
                State previous = _state;
                ExitTo(state);
                _state = state;
                EnterFrom(previous);
                Changed(previous, state);
            }
            /// Performs any actions on exiting a state.


            void BaseAddressClaimSTM::ExitTo(State next)
            {
                // remove compiler warning for potentially unused variable


                (void)next;
                // NOTE this switches on the CURRENT '_state'


                switch (_state)
                {
                case State::Idle:
                    break;
                case State::InitialWait:
                    PickStartAddress();
                    break;
                case State::Claiming:
                    break;
                case State::Active:
                    break;
                case State::CouldntClaim:
                    break;
                case State::Invalid:
                default:
                    break;
                }
            }
            /// Performs any actions on entering a state


            void BaseAddressClaimSTM::EnterFrom(State previous)
            {
                // remove compiler warning for potentially unused variable


                (void)previous;
                // NOTE this switches on the CURRENT '_state'


                switch (_state)
                {
                case State::Idle:
                    ClearAddress();
                    Emit(Signal::Stopped);
                    break;
                case State::InitialWait:
                    StartRandomTimer();
                    Emit(Signal::Started);
                    break;
                case State::Claiming:
                    SendClaim();
                    StartWaitTimer();
                    break;
                case State::Active:
                    Emit(Signal::GotAddress);
                    break;
                case State::CouldntClaim:
                    StartRandomTimer();
                    Emit(Signal::CouldntClaimAddress);
                    break;
                case State::Invalid:
                default:
                    break;
                }
            }
            /// Call to initialize the state machine including moving to the


            /// initial state.


            ///


            void BaseAddressClaimSTM::StartMachine()
            {
                _state = State::Invalid;
                SetState(State::Idle);
            }
        }
    }
}
