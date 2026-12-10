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
///     -m ConnectedModeReceiverSTM -o Interface/ISO11783Comms/BaseConnectedModeReceiverSTM.h -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.h.tmpl Source/ConnectedModeReceiverSTM.mdxml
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
            Do not use this enum directly - use the alias BaseConnectedModeReceiverSTM::State instead.
            This is only declared here so it can be passed into the IStateMachine template.
            */
            enum class _ConnectedModeReceiverSTMState
            {
                /** For internal use */
                Invalid,
                Connected,
                Idle,
                MessageComplete,
            };
            /** The possible signals emitted by the machine.
            Do not use this enum directly - use the alias BaseConnectedModeReceiverSTM::Signal instead.
            This is only declared here so it can be passed into the IStateMachine template.
            */
            enum class _ConnectedModeReceiverSTMSignal
            {
                /** No signals are emitted */
                None
            };
            class BaseConnectedModeReceiverSTM : protected HamJet::RTE::Patterns::IStateMachine<_ConnectedModeReceiverSTMState, _ConnectedModeReceiverSTMSignal>
            {
public:
                /** The possible states of the machine. */
                using State = _ConnectedModeReceiverSTMState;
                /** The possible signals emitted by the machine. */
                using Signal = _ConnectedModeReceiverSTMSignal;
                State GetState() const override { return _state; }
                bool SubstateOfConnectedModeReceiverSTM(State state) const;
                bool InConnectedModeReceiverSTM() const;
                // Events


                void ConnectionEstablished(    );
                void Abort(    );
                void CTSTimerExpiry(    );
                void DataReceived(    );
                void PeerAborted(    );
                void MessageRead(    );
                // Actions
protected:
                static const bool _Power2States = false;
                // Guards


                virtual bool MessageIsComplete() = 0;
                virtual bool NewCTSNeeded() = 0;
                // Actions


                virtual void AbortConnection() = 0;
                virtual void Reset() = 0;
                virtual void ScheduleCTS() = 0;
                virtual void SendCTS() = 0;
                virtual void SendEOM() = 0;
                virtual void StartAbortTimerPostCTS() = 0;
                virtual void StartAbortTimerPostData() = 0;
                virtual void StartCTSTimer() = 0;
                virtual void StopAbortTimer() = 0;
                virtual void StopCTSTimer() = 0;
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
