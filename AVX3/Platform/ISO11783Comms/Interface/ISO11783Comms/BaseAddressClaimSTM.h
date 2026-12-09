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
///     -m AddressClaimSTM -o Interface/ISO11783Comms/BaseAddressClaimSTM.h -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.h.tmpl Source/AddressClaimSTM.mdxml
///
/// $generated
///


#pragma once
//Includes
#include "HamRTime/Patterns/IStateMachine.h"


namespace HamJet {
namespace Comms {
namespace ISO11783 {
            /** The possible states of the machine.
            Do not use this enum directly - use the alias BaseAddressClaimSTM::State instead.
            This is only declared here so it can be passed into the IStateMachine template.
            */
            enum class _AddressClaimSTMState
            {
                /** For internal use */
                Invalid,
                Idle,
                InitialWait,
                Claiming,
                Active,
                CouldntClaim,
            };
            /** The possible signals emitted by the machine.
            Do not use this enum directly - use the alias BaseAddressClaimSTM::Signal instead.
            This is only declared here so it can be passed into the IStateMachine template.
            */
            enum class _AddressClaimSTMSignal
            {
                ConfigurationIsNotValid,
                CouldntClaimAddress,
                GotAddress,
                LostAddress,
                Started,
                Stopped,
            };
            class BaseAddressClaimSTM : protected HamJet::RTE::Patterns::IStateMachine<_AddressClaimSTMState, _AddressClaimSTMSignal>
            {
public:
                /** The possible states of the machine. */
                using State = _AddressClaimSTMState;
                /** The possible signals emitted by the machine. */
                using Signal = _AddressClaimSTMSignal;
                State GetState() const override { return _state; }
                bool SubstateOfAddressClaimSTM(State state) const;
                bool InAddressClaimSTM() const;
                // Events


                void Stop(    );
                void Start(    );
                // Actions
protected:
                static const bool _Power2States = false;
                // Events


                void TimerExpired(    );
                void IWin(    );
                void ILose(    );
                void Failed(    );
                // Guards


                virtual bool ConfigurationIsValid() = 0;
                // Actions


                virtual void ClearAddress() = 0;
                virtual void PickNextAddress() = 0;
                virtual void PickStartAddress() = 0;
                virtual void SendCannotClaim() = 0;
                virtual void SendClaim() = 0;
                virtual void StartRandomTimer() = 0;
                virtual void StartWaitTimer() = 0;
                // Generic state machine functions
                void SetState(State state) override;
                void ExitTo(State next) override;
                void EnterFrom(State previous) override;
                void StartMachine() override;
                // Variable to store current state
                State _state;
            };
        }
    }
}
