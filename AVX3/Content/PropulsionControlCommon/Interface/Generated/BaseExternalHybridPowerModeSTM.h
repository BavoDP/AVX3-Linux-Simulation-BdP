/// ExternalHybridPowerModeSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py
/// XML Model:
///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py
/// Generator Command Line:
///     -m ExternalHybridPowerModeSTM -Dpower_2_states=1 -o Interface/Generated/BaseExternalHybridPowerModeSTM.h -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.h.tmpl Source/ExternalHybridPowerModeSTM.mdxml
///
/// $generated
///


#pragma once
//Includes
#include "HamRTime/Patterns/IStateMachine.h"


namespace AVX3 {
    /** The possible states of the machine.
    Do not use this enum directly - use the alias BaseExternalHybridPowerModeSTM::State instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _ExternalHybridPowerModeSTMState
    {
        /** For internal use */
        Invalid,
        Failsafe = 0x2,
        Diesel = 0x4,
        Electric = 0x8,
        Boost = 0x10,
        Generation = 0x20,
        EngagingDiesel = 0x40,
        EngagingElectric = 0x80,
        EngagingBoost = 0x100,
        EngagingGeneration = 0x200,
    };
    /** The possible signals emitted by the machine.
    Do not use this enum directly - use the alias BaseExternalHybridPowerModeSTM::Signal instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _ExternalHybridPowerModeSTMSignal
    {
        /** No signals are emitted */
        None
    };
    class BaseExternalHybridPowerModeSTM : protected HamJet::RTE::Patterns::IStateMachine<_ExternalHybridPowerModeSTMState, _ExternalHybridPowerModeSTMSignal>
    {
public:
        /** The possible states of the machine. */
        using State = _ExternalHybridPowerModeSTMState;
        /** The possible signals emitted by the machine. */
        using Signal = _ExternalHybridPowerModeSTMSignal;
        State GetState() const override { return _state; }
        bool SubstateOfRunning(State state) const;
        bool InRunning() const;
        bool SubstateOfEngaged(State state) const;
        bool InEngaged() const;
        bool SubstateOfTransitioning(State state) const;
        bool InTransitioning() const;
        // Events


        void InFailsafe(    );
        void InDiesel(    );
        void InElectric(    );
        void InBoost(    );
        void InGeneration(    );
        void WantDiesel(    );
        void WantElectric(    );
        void WantBoost(    );
        void WantGeneration(    );
        void EngagementFailed(    );
        void ForceDiesel(    );
        void ForceElectric(    );
        // Actions
protected:
        static const bool _Power2States = true;
        // Guards


        virtual bool BoostIsDisengagedAndAvailable() = 0;
        virtual bool DieselIsAvailable() = 0;
        virtual bool DieselIsDisengaged() = 0;
        virtual bool ElectricIsAvailable() = 0;
        virtual bool ElectricIsDisengaged() = 0;
        virtual bool GenerationIsDisengagedAndAvailable() = 0;
        // Actions


        virtual void StartGiveUpTimer() = 0;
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
