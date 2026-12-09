/// LeadershipSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py
/// XML Model:
///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py
/// Generator Command Line:
///     -m LeadershipSTM -Dpower_2_states=1 -o Interface/BaseLeadershipSTM.h -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.h.tmpl Source/LeadershipSTM.mdxml
///
/// $generated
///


#pragma once
//Includes
#include "HamRTime/Patterns/IStateMachine.h"


namespace AVX3 {
    /** The possible states of the machine.
    Do not use this enum directly - use the alias BaseLeadershipSTM::State instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _LeadershipSTMState
    {
        /** For internal use */
        Invalid,
        Activating = 0x2,
        Uninitialised = 0x4,
        Active = 0x8,
        Standby = 0x10,
        StandDown = 0x20,
        StandDownReserve = 0x40,
        Reserve = 0x80,
        LocalInitialised = 0x100,
        ActivatingLocal = 0x200,
    };
    /** The possible signals emitted by the machine.
    Do not use this enum directly - use the alias BaseLeadershipSTM::Signal instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _LeadershipSTMSignal
    {
        /** No signals are emitted */
        None
    };
    class BaseLeadershipSTM : protected HamJet::RTE::Patterns::IStateMachine<_LeadershipSTMState, _LeadershipSTMSignal>
    {
public:
        /** The possible states of the machine. */
        using State = _LeadershipSTMState;
        /** The possible signals emitted by the machine. */
        using Signal = _LeadershipSTMSignal;
        State GetState() const override { return _state; }
        bool SubstateOfEstablished(State state) const;
        bool InEstablished() const;
        // Events


        void IWin(    );
        void ILose(    );
        void PeerIsMissing(    );
        void PeerIsStandby(    );
        void PeerIsActive(    );
        void RelinquishLeadership(    );
        void SynchronisedWithPeer(    );
        void PeerHasStoodDown(    );
        void PeerIsInitialising(    );
        void IWinLocal(    );
        void ILoseLocal(    );
        void LocalPeerIsMissing(    );
        void LocalPeerIsLeading(    );
        void RelinquishLocalLeadership(    );
        void LocalPeerIsUninitialised(    );
        void LocalPeerIsReserve(    );
        void LocalPeerIsStandDownReserve(    );
protected:
        static const bool _Power2States = true;
        // Generic state machine functions
        void SetState(State state) override;
        void ExitTo(State next) override;
        void EnterFrom(State previous) override;
        void StartMachine() override;
        // Variable to store current state
        State _state;
    };
}
