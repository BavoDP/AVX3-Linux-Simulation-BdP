/// MeasureIDeadbandSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py
/// XML Model:
///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py
/// Generator Command Line:
///     -m MeasureIDeadbandSTM -Dpower_2_states=1 -o Interface/Generated/BaseMeasureIDeadbandSTM.h -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.h.tmpl Source/MeasureIDeadbandSTM.mdxml
///
/// $generated
///


#pragma once
//Includes
#include "HamRTime/Patterns/IStateMachine.h"


namespace AVX3 {
    /** The possible states of the machine.
    Do not use this enum directly - use the alias BaseMeasureIDeadbandSTM::State instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _MeasureIDeadbandSTMState
    {
        /** For internal use */
        Invalid,
        Ready = 0x2,
        FindMovementPlus = 0x4,
        RetunToMiddle = 0x8,
        FindMovementMinus = 0x10,
        ReportResult = 0x20,
        ApplyMeasurements = 0x40,
        Off = 0x80,
    };
    /** The possible signals emitted by the machine.
    Do not use this enum directly - use the alias BaseMeasureIDeadbandSTM::Signal instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _MeasureIDeadbandSTMSignal
    {
        /** No signals are emitted */
        None
    };
    class BaseMeasureIDeadbandSTM : protected HamJet::RTE::Patterns::IStateMachine<_MeasureIDeadbandSTMState, _MeasureIDeadbandSTMSignal>
    {
public:
        /** The possible states of the machine. */
        using State = _MeasureIDeadbandSTMState;
        /** The possible signals emitted by the machine. */
        using Signal = _MeasureIDeadbandSTMSignal;
        State GetState() const override { return _state; }
        bool SubstateOfOn(State state) const;
        bool InOn() const;
        bool SubstateOfRunning(State state) const;
        bool InRunning() const;
        // Events


        void Start(    );
        void Failed(    );
        void TooFarFromMiddle(    );
        void StepSucceed(    );
        void AtMiddle(    );
        void ProcedureSucceed(    );
        void Cancelled(    );
        void Stopped(    );
        void NotStopped(    );
        void BothDirectionsMeasured(    );
        // Actions
protected:
        static const bool _Power2States = true;
        // Guards


        virtual bool NeedToMeasureIDeadbandMinus() = 0;
        virtual bool NeedToMeasureIDeadbandPlus() = 0;
        // Actions


        virtual void ApplyIDeadbands() = 0;
        virtual void ReportResult() = 0;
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
