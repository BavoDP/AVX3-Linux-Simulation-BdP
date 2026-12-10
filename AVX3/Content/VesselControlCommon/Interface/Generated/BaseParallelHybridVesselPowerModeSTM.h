/// ParallelHybridVesselPowerModeSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py
/// XML Model:
///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py
/// Generator Command Line:
///     -m ParallelHybridVesselPowerModeSTM -Dpower_2_states=1 -o Interface/Generated/BaseParallelHybridVesselPowerModeSTM.h -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.h.tmpl Source/ParallelHybridVesselPowerModeSTM.mdxml
///
/// $generated
///


#pragma once
//Includes
#include "HamRTime/Patterns/IStateMachine.h"


namespace AVX3 {
    /** The possible states of the machine.
    Do not use this enum directly - use the alias BaseParallelHybridVesselPowerModeSTM::State instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _ParallelHybridVesselPowerModeSTMState
    {
        /** For internal use */
        Invalid,
        ManualElectric = 0x2,
        ManualBoost = 0x4,
        ManualGeneration = 0x8,
        ManualDiesel = 0x10,
        ManualFailsafe = 0x20,
        AutomaticElectricDieselBoost = 0x40,
        AutomaticElectricGenerationBoost = 0x80,
        AutomaticGeneration = 0x100,
    };
    /** The possible signals emitted by the machine.
    Do not use this enum directly - use the alias BaseParallelHybridVesselPowerModeSTM::Signal instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _ParallelHybridVesselPowerModeSTMSignal
    {
        /** No signals are emitted */
        None
    };
    class BaseParallelHybridVesselPowerModeSTM : protected HamJet::RTE::Patterns::IStateMachine<_ParallelHybridVesselPowerModeSTMState, _ParallelHybridVesselPowerModeSTMSignal>
    {
public:
        /** The possible states of the machine. */
        using State = _ParallelHybridVesselPowerModeSTMState;
        /** The possible signals emitted by the machine. */
        using Signal = _ParallelHybridVesselPowerModeSTMSignal;
        State GetState() const override { return _state; }
        bool SubstateOfParallelHybridPowerModeSTM(State state) const;
        bool InParallelHybridPowerModeSTM() const;
        bool SubstateOfManual(State state) const;
        bool InManual() const;
        bool SubstateOfAutomatic(State state) const;
        bool InAutomatic() const;
        // Events


        void Reset(    );
        void ElectricButtonPressed(    );
        void BatteryFull(    );
        void DieselButtonPressed(    );
        void BatteryEmpty(    );
        void AutomaticButtonPressed(    );
        void BatteryLow(    );
        void BoostButtonPressed(    );
        void GenerationButtonPressed(    );
        void ForceFailsafe(    );
        void ForceElectric(    );
        void ForceBoost(    );
        void ForceDiesel(    );
        void ForceGeneration(    );
        void ForceAutomatic(    );
        void BatteryHigh(    );
        void BatteryMedium(    );
        void BatteryUnknown(    );
protected:
        static const bool _Power2States = true;
        // Guards


        virtual bool BatteryIsEnabled() = 0;
        virtual bool BatteryIsFullOrHigh() = 0;
        virtual bool BatteryIsMediumOrLow() = 0;
        virtual bool BoostAvailable() = 0;
        virtual bool DieselAvailable() = 0;
        virtual bool ElectricAvailable() = 0;
        virtual bool GenerationAvailable() = 0;
        virtual bool GenerationAvailableOnBatteryEmpty() = 0;
        virtual bool IsAutomaticHybrid() = 0;
        // Generic state machine functions
        void SetState(State state) override;
        void ExitTo(State next) override;
        void EnterFrom(State previous) override;
        void StartMachine() override;
        // Variable to store current state
        State _state;
    };
}
