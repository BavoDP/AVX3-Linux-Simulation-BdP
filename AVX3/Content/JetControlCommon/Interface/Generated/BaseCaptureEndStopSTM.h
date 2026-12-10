/// CaptureEndStopSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py
/// XML Model:
///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py
/// Generator Command Line:
///     -m CaptureEndStopSTM -Dpower_2_states=1 -o Interface/Generated/BaseCaptureEndStopSTM.h -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.h.tmpl Source/CaptureEndStopSTM.mdxml
///
/// $generated
///


#pragma once
//Includes
#include "HamRTime/Patterns/IStateMachine.h"


namespace AVX3 {
    /** The possible states of the machine.
    Do not use this enum directly - use the alias BaseCaptureEndStopSTM::State instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _CaptureEndStopSTMState
    {
        /** For internal use */
        Invalid,
        Idle = 0x2,
        CapturingEndStop = 0x4,
    };
    /** The possible signals emitted by the machine.
    Do not use this enum directly - use the alias BaseCaptureEndStopSTM::Signal instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _CaptureEndStopSTMSignal
    {
        /** No signals are emitted */
        None
    };
    class BaseCaptureEndStopSTM : protected HamJet::RTE::Patterns::IStateMachine<_CaptureEndStopSTMState, _CaptureEndStopSTMSignal>
    {
public:
        /** The possible states of the machine. */
        using State = _CaptureEndStopSTMState;
        /** The possible signals emitted by the machine. */
        using Signal = _CaptureEndStopSTMSignal;
        State GetState() const override { return _state; }
        bool SubstateOfRunning(State state) const;
        bool InRunning() const;
        // Events


        void Start(    );
        void Failed(    );
        void Cancelled(    );
        void CurrentTimeout(    );
        // Actions
protected:
        static const bool _Power2States = true;
        // Actions


        virtual void ApplyEndStopCurrentPulse() = 0;
        virtual void ReportResult() = 0;
        virtual void StartCaptureTimer() = 0;
        // Generic state machine functions
        void SetState(State state) override;
        void ExitTo(State next) override;
        void EnterFrom(State previous) override;
        void StartMachine() override;
        // Variable to store current state
        State _state;
    };
}
