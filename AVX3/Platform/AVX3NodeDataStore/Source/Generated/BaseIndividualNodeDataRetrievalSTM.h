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
///     -m IndividualNodeDataRetrievalSTM -Dpower_2_states=1 -o Source/Generated/BaseIndividualNodeDataRetrievalSTM.h -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.h.tmpl Source/IndividualNodeDataRetrievalSTM.mdxml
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
                Do not use this enum directly - use the alias BaseIndividualNodeDataRetrievalSTM::State instead.
                This is only declared here so it can be passed into the IStateMachine template.
                */
                enum class _IndividualNodeDataRetrievalSTMState
                {
                    /** For internal use */
                    Invalid,
                    RetrievingNodeRecord = 0x2,
                    RetrievingMemberMap = 0x4,
                    RetrievingRegistration = 0x8,
                    RetrievingCRUD = 0x10,
                    Failed = 0x20,
                    Succeeded = 0x40,
                    Stopped = 0x80,
                };
                /** The possible signals emitted by the machine.
                Do not use this enum directly - use the alias BaseIndividualNodeDataRetrievalSTM::Signal instead.
                This is only declared here so it can be passed into the IStateMachine template.
                */
                enum class _IndividualNodeDataRetrievalSTMSignal
                {
                    /** No signals are emitted */
                    None
                };
                class BaseIndividualNodeDataRetrievalSTM : protected HamJet::RTE::Patterns::IStateMachine<_IndividualNodeDataRetrievalSTMState, _IndividualNodeDataRetrievalSTMSignal>
                {
public:
                    /** The possible states of the machine. */
                    using State = _IndividualNodeDataRetrievalSTMState;
                    /** The possible signals emitted by the machine. */
                    using Signal = _IndividualNodeDataRetrievalSTMSignal;
                    State GetState() const override { return _state; }
                    bool SubstateOfRunning(State state) const;
                    bool InRunning() const;
                    bool SubstateOfIdle(State state) const;
                    bool InIdle() const;
                    // Events


                    void Stop(    );
                    // Actions
protected:
protected:
                    // Events


                    void Start(    );
                    void RequestSucceeded(    );
                    void RequestFailed(    );
                    void Retry(    );
                    static const bool _Power2States = true;
                    // Guards


                    virtual bool HasMemberMap() = 0;
                    virtual bool IsRegistrationNode() = 0;
                    // Actions


                    virtual void DispatchFailure() = 0;
                    virtual void DispatchSuccess() = 0;
                    virtual void RequestCRUD() = 0;
                    virtual void RequestMemberMap() = 0;
                    virtual void RequestNodeRecord() = 0;
                    virtual void RequestRegistration() = 0;
                    virtual void ResetRetryCount() = 0;
                    virtual void StopRequests() = 0;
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
