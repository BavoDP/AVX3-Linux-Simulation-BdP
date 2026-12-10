/// OperatingConditionSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py
/// XML Model:
///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py
/// Generator Command Line:
///     -m OperatingConditionSTM -Dpower_2_states=1 -o Interface/BaseOperatingConditionSTM.h -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.h.tmpl Source/OperatingConditionSTM.mdxml
///
/// $generated
///


#pragma once
//Includes
#include "HamRTime/Patterns/IStateMachine.h"


namespace AVX3 {
    /** The possible states of the machine.
    Do not use this enum directly - use the alias BaseOperatingConditionSTM::State instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _OperatingConditionSTMState
    {
        /** For internal use */
        Invalid,
        FullyOperational = 0x2,
        OperationalWithNonCriticalFaults = 0x4,
        Init = 0x8,
        EstablishingComms = 0x10,
        EstablishingLeadershipState = 0x20,
        EstablishingMembershipState = 0x40,
        Stopped = 0x80,
        InvalidNodeRecord = 0x100,
        NonFunctionalWithCriticalFaults = 0x200,
        FunctionalInitialisation = 0x400,
        Reset = 0x800,
    };
    /** The possible signals emitted by the machine.
    Do not use this enum directly - use the alias BaseOperatingConditionSTM::Signal instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _OperatingConditionSTMSignal
    {
        /** No signals are emitted */
        None
    };
    class BaseOperatingConditionSTM : protected HamJet::RTE::Patterns::IStateMachine<_OperatingConditionSTMState, _OperatingConditionSTMSignal>
    {
public:
        /** The possible states of the machine. */
        using State = _OperatingConditionSTMState;
        /** The possible signals emitted by the machine. */
        using Signal = _OperatingConditionSTMSignal;
        State GetState() const override { return _state; }
        bool SubstateOfRunning(State state) const;
        bool InRunning() const;
        bool SubstateOfOperational(State state) const;
        bool InOperational() const;
        bool SubstateOfNonParticipating(State state) const;
        bool InNonParticipating() const;
        bool SubstateOfNonFunctional(State state) const;
        bool InNonFunctional() const;
        // Events


        void HardwareInitialised(    );
        void CriticalFault(    );
        void CriticalFaultsHealed(    );
        void NonCriticalFault(    );
        void NonCriticalFaultsHealed(    );
        void FunctionsInitialised(    );
        void MembershipEstablished(    );
        void AllMembersLostTrust(    );
        void Stopped(    );
        void StoppedCancelled(    );
        void CommsLost(    );
        void LeadershipEstablished(    );
        void CommsEstablished(    );
        void LeaderMissing(    );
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
