/// BackupAvailabilitySTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py
/// XML Model:
///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py
/// Generator Command Line:
///     -m BackupAvailabilitySTM -Dpower_2_states=1 -o Source/Generated/BaseBackupAvailabilitySTM.h -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.h.tmpl Source/BackupAvailabilitySTM.mdxml
///
/// $generated
///


#pragma once
//Includes
#include "HamRTime/Patterns/IStateMachine.h"


namespace AVX3 {
    /** The possible states of the machine.
    Do not use this enum directly - use the alias BaseBackupAvailabilitySTM::State instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _BackupAvailabilitySTMState
    {
        /** For internal use */
        Invalid,
        Unavailable = 0x2,
        Standby = 0x4,
        ActiveAndStationInControl = 0x8,
        ActiveAndStationNotInControl = 0x10,
    };
    /** The possible signals emitted by the machine.
    Do not use this enum directly - use the alias BaseBackupAvailabilitySTM::Signal instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _BackupAvailabilitySTMSignal
    {
        AnyStationActivatedBackup,
        EnteredActive,
        EnteredStandby,
        InControlStationDeactivatedBackup,
    };
    class BaseBackupAvailabilitySTM : protected HamJet::RTE::Patterns::IStateMachine<_BackupAvailabilitySTMState, _BackupAvailabilitySTMSignal>
    {
public:
        /** The possible states of the machine. */
        using State = _BackupAvailabilitySTMState;
        /** The possible signals emitted by the machine. */
        using Signal = _BackupAvailabilitySTMSignal;
        State GetState() const override { return _state; }
        bool SubstateOfRunning(State state) const;
        bool InRunning() const;
        bool SubstateOfActive(State state) const;
        bool InActive() const;
        // Events


        void Unlocked(    );
        void LockedOut(    );
        void OnOffPressed(    );
        void ControlTransferred(    );
        void InControlStationDeactivatedBackup(    );
        void AnyStationActivatedBackup(    );
        void AllBIUsLostComms(    );
protected:
        static const bool _Power2States = true;
        // Guards


        virtual bool InControl() = 0;
        virtual bool RequestingBackup() = 0;
        // Generic state machine functions
        void SetState(State state) override;
        void ExitTo(State next) override;
        void EnterFrom(State previous) override;
        void StartMachine() override;
        // Variable to store current state
        State _state;
    };
}
