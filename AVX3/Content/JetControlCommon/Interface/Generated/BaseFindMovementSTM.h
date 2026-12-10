/// FindMovementSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py
/// XML Model:
///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py
/// Generator Command Line:
///     -m FindMovementSTM -Dpower_2_states=1 -o Interface/Generated/BaseFindMovementSTM.h -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.h.tmpl Source/FindMovementSTM.mdxml
///
/// $generated
///


#pragma once
//Includes
#include "HamRTime/Patterns/IStateMachine.h"


namespace AVX3 {
    /** The possible states of the machine.
    Do not use this enum directly - use the alias BaseFindMovementSTM::State instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _FindMovementSTMState
    {
        /** For internal use */
        Invalid,
        ApplyCurrentPulse = 0x2,
        WaitingForStop = 0x4,
        Idle = 0x8,
        Done = 0x10,
    };
    /** The possible signals emitted by the machine.
    Do not use this enum directly - use the alias BaseFindMovementSTM::Signal instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _FindMovementSTMSignal
    {
        /** No signals are emitted */
        None
    };
    class BaseFindMovementSTM : protected HamJet::RTE::Patterns::IStateMachine<_FindMovementSTMState, _FindMovementSTMSignal>
    {
public:
        /** The possible states of the machine. */
        using State = _FindMovementSTMState;
        /** The possible signals emitted by the machine. */
        using Signal = _FindMovementSTMSignal;
        State GetState() const override { return _state; }
        bool SubstateOfRunning(State state) const;
        bool InRunning() const;
        bool SubstateOfNotRunning(State state) const;
        bool InNotRunning() const;
        // Events


        void Start(    );
        void Failed(    );
        void Cancelled(    );
        void Moved(    );
        void CurrentTimeout(    );
        void Stopped(    );
        // Actions
protected:
        static const bool _Power2States = true;
        // Actions


        virtual void ApplyCurrentPulse() = 0;
        virtual void ReportResult() = 0;
        virtual void StepCurrent() = 0;
        virtual void StopAxis() = 0;
        virtual void WaitForStop() = 0;
        // Generic state machine functions
        void SetState(State state) override;
        void ExitTo(State next) override;
        void EnterFrom(State previous) override;
        void StartMachine() override;
        // Variable to store current state
        State _state;
    };
}
