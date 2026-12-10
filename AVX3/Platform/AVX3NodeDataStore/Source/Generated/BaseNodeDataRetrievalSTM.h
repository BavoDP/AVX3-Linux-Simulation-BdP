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
///     -m NodeDataRetrievalSTM -Dpower_2_states=1 -o Source/Generated/BaseNodeDataRetrievalSTM.h -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.h.tmpl Source/NodeDataRetrievalSTM.mdxml
///
/// $generated
///


#pragma once
//Includes
#include "HamRTime/Patterns/IStateMachine.h"


namespace HamJet {
namespace Repositories {
namespace System {
namespace AVX3Node {
                /** The possible states of the machine.
                Do not use this enum directly - use the alias BaseNodeDataRetrievalSTM::State instead.
                This is only declared here so it can be passed into the IStateMachine template.
                */
                enum class _NodeDataRetrievalSTMState
                {
                    /** For internal use */
                    Invalid,
                    RetrievingOwnNodeData = 0x2,
                    RetrievingNodeData = 0x4,
                    Failed = 0x8,
                    Stopped = 0x10,
                    Succeeded = 0x20,
                };
                /** The possible signals emitted by the machine.
                Do not use this enum directly - use the alias BaseNodeDataRetrievalSTM::Signal instead.
                This is only declared here so it can be passed into the IStateMachine template.
                */
                enum class _NodeDataRetrievalSTMSignal
                {
                    /** No signals are emitted */
                    None
                };
                class BaseNodeDataRetrievalSTM : protected HamJet::RTE::Patterns::IStateMachine<_NodeDataRetrievalSTMState, _NodeDataRetrievalSTMSignal>
                {
public:
                    /** The possible states of the machine. */
                    using State = _NodeDataRetrievalSTMState;
                    /** The possible signals emitted by the machine. */
                    using Signal = _NodeDataRetrievalSTMSignal;
                    State GetState() const override { return _state; }
                    bool SubstateOfRunning(State state) const;
                    bool InRunning() const;
                    bool SubstateOfIdle(State state) const;
                    bool InIdle() const;
                    // Events


                    void Start(    );
                    void RetrievalSucceeded(    );
                    void RetrievalFailed(    );
                    void Stop(    );
                    // Actions
protected:
                    static const bool _Power2States = true;
                    // Guards


                    virtual bool MoreToRetrieve() = 0;
                    // Actions


                    virtual void DispatchFailure() = 0;
                    virtual void DispatchSuccess() = 0;
                    virtual void StartOwnDataRetrieval() = 0;
                    virtual void StartRetrieveData() = 0;
                    virtual void StopRetrievals() = 0;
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
}
