/// JetAxisSupervisorSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py
/// XML Model:
///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py
/// Generator Command Line:
///     -m JetAxisSupervisorSTM -Dpower_2_states=1 -o Interface/Generated/BaseJetAxisSupervisorSTM.h -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.h.tmpl Source/JetAxisSupervisorSTM.mdxml
///
/// $generated
///


#pragma once
//Includes
#include "HamRTime/Patterns/IStateMachine.h"


namespace AVX3 {
    /** The possible states of the machine.
    Do not use this enum directly - use the alias BaseJetAxisSupervisorSTM::State instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _JetAxisSupervisorSTMState
    {
        /** For internal use */
        Invalid,
        Recovering = 0x2,
        Recovered = 0x4,
        Moving = 0x8,
        Settling = 0x10,
        Achieved = 0x20,
        Stuck = 0x40,
        Disturbed = 0x80,
        GaveUp = 0x100,
        Ready = 0x200,
        WaitingForSP = 0x400,
        Error = 0x800,
        OpenLoop = 0x1000,
        JetSetupPositionCommand = 0x2000,
        Idle = 0x4000,
    };
    /** The possible signals emitted by the machine.
    Do not use this enum directly - use the alias BaseJetAxisSupervisorSTM::Signal instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _JetAxisSupervisorSTMSignal
    {
        /** No signals are emitted */
        None
    };
    class BaseJetAxisSupervisorSTM : protected HamJet::RTE::Patterns::IStateMachine<_JetAxisSupervisorSTMState, _JetAxisSupervisorSTMSignal>
    {
public:
        /** The possible states of the machine. */
        using State = _JetAxisSupervisorSTMState;
        /** The possible signals emitted by the machine. */
        using Signal = _JetAxisSupervisorSTMSignal;
        State GetState() const override { return _state; }
        bool SubstateOfOn(State state) const;
        bool InOn() const;
        bool SubstateOfControlling(State state) const;
        bool InControlling() const;
        bool SubstateOfDriving(State state) const;
        bool InDriving() const;
        bool SubstateOfRecovery(State state) const;
        bool InRecovery() const;
        bool SubstateOfOff(State state) const;
        bool InOff() const;
        // Events


        void EnterOpenLoop(    );
        void ExitOpenLoop(    );
        void JetSetupCommandToPosition(    );
        // Actions
protected:
        static const bool _Power2States = true;
        // Events


        void Start(    );
        void Stop(    );
        void Good(    );
        void Bad(    );
        /// Called when some aspect that affects hydraulic control of the
        /// axis has changed. This may be the Demand, the JHPU switching
        /// on and off, etc.
        void SomethingChanged(    );
        void Moved(    );
        void Timeout(    );
        void At(    );
        void NotAt(    );
        void RunTimeout(    );
        // Guards


        virtual bool PVGood() = 0;
        // Actions


        virtual void ClearStuckFault() = 0;
        virtual void SetStuckFault() = 0;
        virtual void StartController() = 0;
        virtual void StartMovementTimer() = 0;
        virtual void StartRecoveryTimer() = 0;
        virtual void StartRunTimer() = 0;
        virtual void StartSettlementTimer() = 0;
        virtual void StopController() = 0;
        virtual void StopSetpointTimer() = 0;
        // Generic state machine functions
        void SetState(State state) override;
        void ExitTo(State next) override;
        void EnterFrom(State previous) override;
        void StartMachine() override;
        // Variable to store current state
        State _state;
    };
}
