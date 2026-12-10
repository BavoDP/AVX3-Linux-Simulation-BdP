/// ParallelHybridPowerModeSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py
/// XML Model:
///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py
/// Generator Command Line:
///     -m ParallelHybridPowerModeSTM -Dpower_2_states=1 -o Interface/Generated/BaseParallelHybridPowerModeSTM.h -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.h.tmpl Source/ParallelHybridPowerModeSTM.mdxml
///
/// $generated
///


#pragma once
//Includes
#include "HamRTime/Patterns/IStateMachine.h"


namespace AVX3 {
    /** The possible states of the machine.
    Do not use this enum directly - use the alias BaseParallelHybridPowerModeSTM::State instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _ParallelHybridPowerModeSTMState
    {
        /** For internal use */
        Invalid,
        Electric = 0x2,
        Diesel = 0x4,
        Generation = 0x8,
        Boost = 0x10,
        Failsafe = 0x20,
        EngagingDiesel = 0x40,
        EngagingElectric = 0x80,
        EngagingGeneration = 0x100,
        EngagingBoost = 0x200,
        EngagingFailsafe = 0x400,
    };
    /** The possible signals emitted by the machine.
    Do not use this enum directly - use the alias BaseParallelHybridPowerModeSTM::Signal instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _ParallelHybridPowerModeSTMSignal
    {
        /** No signals are emitted */
        None
    };
    class BaseParallelHybridPowerModeSTM : protected HamJet::RTE::Patterns::IStateMachine<_ParallelHybridPowerModeSTMState, _ParallelHybridPowerModeSTMSignal>
    {
public:
        /** The possible states of the machine. */
        using State = _ParallelHybridPowerModeSTMState;
        /** The possible signals emitted by the machine. */
        using Signal = _ParallelHybridPowerModeSTMSignal;
        State GetState() const override { return _state; }
        bool SubstateOfRunning(State state) const;
        bool InRunning() const;
        bool SubstateOfEngaged(State state) const;
        bool InEngaged() const;
        bool SubstateOfTransitioning(State state) const;
        bool InTransitioning() const;
        // Events


        void Reset(    );
        void EngagementComplete(    );
        void WantDiesel(    );
        void WantElectric(    );
        void WantGeneration(    );
        void WantBoost(    );
        void EngagementFailed(    );
        void ForceFailsafe(    );
        void ForceDiesel(    );
        void ForceElectric(    );
        void ForceGeneration(    );
        void ForceBoost(    );
protected:
        static const bool _Power2States = true;
        // Guards


        virtual bool BoostIsAvailable() = 0;
        virtual bool DieselIsAvailable() = 0;
        virtual bool ElectricIsAvailable() = 0;
        virtual bool GenerationIsAvailable() = 0;
        // Generic state machine functions
        void SetState(State state) override;
        void ExitTo(State next) override;
        void EnterFrom(State previous) override;
        void StartMachine() override;
        // Variable to store current state
        State _state;
        State _lastEngagedState;
    };
}
