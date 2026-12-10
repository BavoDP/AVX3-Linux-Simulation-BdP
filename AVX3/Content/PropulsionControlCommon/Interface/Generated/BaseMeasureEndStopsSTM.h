/// MeasureEndStopsSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py
/// XML Model:
///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py
/// Generator Command Line:
///     -m MeasureEndStopsSTM -Dpower_2_states=1 -o Interface/Generated/BaseMeasureEndStopsSTM.h -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.h.tmpl Source/MeasureEndStopsSTM.mdxml
///
/// $generated
///


#pragma once
//Includes
#include "HamRTime/Patterns/IStateMachine.h"


namespace AVX3 {
    /** The possible states of the machine.
    Do not use this enum directly - use the alias BaseMeasureEndStopsSTM::State instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _MeasureEndStopsSTMState
    {
        /** For internal use */
        Invalid,
        Ready = 0x2,
        FindMovementPlus = 0x4,
        FindEndStopMinus = 0x8,
        FindEndStopPlus = 0x10,
        FindMovementMinus = 0x20,
        ReturnToMiddle = 0x40,
        CaptureEndStopMinus = 0x80,
        CaptureEndStopPlus = 0x100,
        ReportResult = 0x200,
        Off = 0x400,
    };
    /** The possible signals emitted by the machine.
    Do not use this enum directly - use the alias BaseMeasureEndStopsSTM::Signal instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _MeasureEndStopsSTMSignal
    {
        /** No signals are emitted */
        None
    };
    class BaseMeasureEndStopsSTM : protected HamJet::RTE::Patterns::IStateMachine<_MeasureEndStopsSTMState, _MeasureEndStopsSTMSignal>
    {
public:
        /** The possible states of the machine. */
        using State = _MeasureEndStopsSTMState;
        /** The possible signals emitted by the machine. */
        using Signal = _MeasureEndStopsSTMSignal;
        State GetState() const override { return _state; }
        bool SubstateOfOn(State state) const;
        bool InOn() const;
        bool SubstateOfRunning(State state) const;
        bool InRunning() const;
        // Events


        void Start(    );
        void Failed(    );
        void StepFailed(    );
        void StepSucceed(    );
        void Retry(    );
        void MeasureOtherDirection(    );
        void DoneMeasuring(    );
        void ProcedureSucceed(    );
        void Cancelled(    );
        void Stopped(    );
        void NotStopped(    );
        // Actions
protected:
        static const bool _Power2States = true;
        // Actions


        virtual void CaptureEndStopMinus() = 0;
        virtual void CaptureEndStopPlus() = 0;
        virtual void ReportResult() = 0;
        virtual void StartFindEndStopMinus() = 0;
        virtual void StartFindEndStopPlus() = 0;
        virtual void StartFindMovementMinus() = 0;
        virtual void StartFindMovementPlus() = 0;
        virtual void StartReturnToMiddle() = 0;
        // Generic state machine functions
        void SetState(State state) override;
        void ExitTo(State next) override;
        void EnterFrom(State previous) override;
        void StartMachine() override;
        // Variable to store current state
        State _state;
    };
}
