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
///     -m ConnectedModeOriginatorSTM -o Interface/ISO11783Comms/BaseConnectedModeOriginatorSTM.h -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.h.tmpl Source/ConnectedModeOriginatorSTM.mdxml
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
            Do not use this enum directly - use the alias BaseConnectedModeOriginatorSTM::State instead.
            This is only declared here so it can be passed into the IStateMachine template.
            */
            enum class _ConnectedModeOriginatorSTMState
            {
                /** For internal use */
                Invalid,
                Idle,
                Initiating,
                Connected,
            };
            /** The possible signals emitted by the machine.
            Do not use this enum directly - use the alias BaseConnectedModeOriginatorSTM::Signal instead.
            This is only declared here so it can be passed into the IStateMachine template.
            */
            enum class _ConnectedModeOriginatorSTMSignal
            {
                /** No signals are emitted */
                None
            };
            class BaseConnectedModeOriginatorSTM : protected HamJet::RTE::Patterns::IStateMachine<_ConnectedModeOriginatorSTMState, _ConnectedModeOriginatorSTMSignal>
            {
public:
                /** The possible states of the machine. */
                using State = _ConnectedModeOriginatorSTMState;
                /** The possible signals emitted by the machine. */
                using Signal = _ConnectedModeOriginatorSTMSignal;
                State GetState() const override { return _state; }
                bool SubstateOfConnectedModeOriginatorSTM(State state) const;
                bool InConnectedModeOriginatorSTM() const;
                // Events


                void InitiateConnection(    );
                void Abort(    );
                void ConnectionEstablished(    );
                void PeerAborted(    );
                void TransferCompleted(    );
                void InOrderCTS(    );
                void RewindCTS(    );
                void PauseCTS(    );
                // Actions
protected:
                static const bool _Power2States = false;
                // Actions


                virtual void AbortConnection() = 0;
                virtual void Reset() = 0;
                virtual void SendData() = 0;
                virtual void SendRTS() = 0;
                virtual void StartAbortTimer() = 0;
                virtual void StartAbortTimerPause() = 0;
                virtual void StopAbortTimer() = 0;
                virtual void StopRTSTimer() = 0;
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
