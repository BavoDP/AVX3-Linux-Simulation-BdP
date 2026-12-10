/// MainAreaSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py
/// XML Model:
///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py
/// Generator Command Line:
///     -m MainAreaSTM -o Source/Generated/BaseMainAreaSTM.h -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.h.tmpl Source/MainAreaSTM.mdxml
///
/// $generated
///


#pragma once
//Includes
#include "HamRTime/Patterns/IStateMachine.h"


namespace AVX3 {
    /** The possible states of the machine.
    Do not use this enum directly - use the alias BaseMainAreaSTM::State instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _MainAreaSTMState
    {
        /** For internal use */
        Invalid,
        HomeNotParticipating,
        HomeInControlFeedback,
        HomeNotInControl,
        HomeNotInRemote,
        ThreeAxisHomeInControlFeedback,
        ThreeAxisHomeNotInControl,
        HomeVirtualAnchor,
        HomeSetPointTracking,
        HomeNotTracking,
        HomeInControlFeedbackWithBattery,
        RemoteBackupNotInControlFeedback,
        RemoteBackupInControlFeedback,
        HomeWifiSettings,
        HomeHeadingAndVelocity,
        WifiSettings,
        MenuMain,
        AlarmDetails,
        UnitFaultList,
        ActiveFaultList,
        SupportPasscodeForWiFiSettings,
        NodeFaultList,
        MenuSystem,
        ActiveAlarmList,
        MenuAlarm,
        MenuPropulsionSettings,
        PropulsionAdjustmentList,
        PropulsionAdjustment,
        PropulsionSettingCategoryList,
        LampTest,
        RepairMenu,
        RegistrationStatus,
        NTUCANTerminationWarning,
        NTUCANTermination,
        SystemRecovery,
        SystemRecoveryWarning,
        UnitReplacement,
        MissingUnitList,
        UnexpectedUnitList,
        MovedUnitList,
        ReplacementConfirmationList,
        UpdateRegistration,
        ReplacementConfirmationProgress,
        SupportPasscodeForSystemRecovery,
        SupportPasscodeForNTUCANTermination,
        SupportPasscodeForReplacementConfirmation,
        ReplacementConfirmationWarning,
        SoftwareCompatibility,
        SupportPasscodeForAutomaticSoftwareUpdate,
        AutomaticSoftwareUpdateWarning,
        AutomaticSoftwareUpdateProgress,
        JetSetupProcedureList,
        JetSetup,
        JetSetupSummary,
        JetSetupWarning,
        Adjustment,
        AdjustmentList,
        MenuAdjustments,
        RetrySoftwareCompatibility,
        RetryAutomaticSoftwareUpdateWarning,
        FullSystemUpgradeProgress,
        MenuDiagnostic,
        DiagnosticSubMenu,
        DiagnosticList,
        ClearElectricalSystemFaultsConfirmation,
        UnitReplacementUnavailable,
        ShoreCharging,
        PropulsionLineDiagnosticMenu,
        PropulsionLineDiagnosticSubMenu,
        PropulsionLineDiagnosticList,
        BackupControlHelp,
        BackupControlConfirmation,
    };
    /** The possible signals emitted by the machine.
    Do not use this enum directly - use the alias BaseMainAreaSTM::Signal instead.
    This is only declared here so it can be passed into the IStateMachine template.
    */
    enum class _MainAreaSTMSignal
    {
        /** No signals are emitted */
        None
    };
    class BaseMainAreaSTM : protected HamJet::RTE::Patterns::IStateMachine<_MainAreaSTMState, _MainAreaSTMSignal>
    {
public:
        /** The possible states of the machine. */
        using State = _MainAreaSTMState;
        /** The possible signals emitted by the machine. */
        using Signal = _MainAreaSTMSignal;
        State GetState() const override { return _state; }
        bool SubstateOfMainArea(State state) const;
        bool InMainArea() const;
        bool SubstateOfHome(State state) const;
        bool InHome() const;
        bool SubstateOfMenu(State state) const;
        bool InMenu() const;
        bool SubstateOfRemoteBackupControl(State state) const;
        bool InRemoteBackupControl() const;
        // Events


        void EnterMenuAlarm(    );
        void EnterMenuSystem(    );
        void EnterWifiSettings(    );
        void BackPressed(    );
        void EnterActiveAlarmList(    );
        void EnterAlarmDetails(    );
        void EnterActiveFaultList(    );
        void EnterUnitFaultList(    );
        void EnterNodeFaultList(    );
        void EnterMenu(    );
        void CheckHome(    );
        void EnterHome(    );
        void EnterMenuAdjustments(    );
        void EnterAdjustmentList(    );
        void EnterAdjustment(    );
        void AdjustmentListShortcutPressed(    );
        void EnterMenuPropulsionSettings(    );
        void EnterPropulsionAdjustmentList(    );
        void EnterPropulsionAdjustment(    );
        void EnterPropulsionSettingCategoryList(    );
        void EnterLampTest(    );
        void EnterRegistrationStatus(    );
        void EnterNTUCANTerminationWarning(    );
        void EnterRepairMenu(    );
        void ConfirmOrExit(    );
        void Exit(    );
        void EnterMissingUnitList(    );
        void EnterUnexpectedUnitList(    );
        void EnterMovedUnitList(    );
        void EnterReplacementConfirmationList(    );
        void EnterUpdateRegistration(    );
        void EnterUnitReplacement(    );
        void EnterSupportPasscodeForWiFiSettings(    );
        void EnterSupportPasscodeForNTUCANTermination(    );
        void EnterSupportPasscodeForSystemRecovery(    );
        void EnterSystemRecoveryWarning(    );
        void EnterSupportPasscodeForReplacementConfirmation(    );
        void EnterReplacementConfirmationWarning(    );
        void SupportPasscodeConfirmed(    );
        void WarningAcknowledged(    );
        void EnterSuportPasscodeForAutomaticSoftwareUpdate(    );
        void EnterAutomaticSoftwareUpdateWarning(    );
        void EnterJetSetupProcedureList(    );
        void EnterJetSetupSummary(    );
        void EnterJetSetup(    );
        void EnterRetrySoftwareCompatibility(    );
        void EnterSystemSoftwareUpgrade(    );
        void EnterMenuDiagnostic(    );
        void EnterDiagnosticSubMenu(    );
        void EnterDiagnosticList(    );
        void EnterClearElectricalSystemFaultsConfirmation(    );
        void ConfirmClearElectricalSystemFaults(    );
        void RemoteBackupControlPressed(    );
        void TimerExpired(    );
        void EnterRemoteBackupControlFeedback(    );
        void EnterBackupControlHelp(    );
        void EnterUnitReplacementUnavailable(    );
        void EnterShoreCharging(    );
        void ShoreChargingShortcutPressed(    );
        void EnterPropulsionLineDiagnosticMenu(    );
        void EnterPropulsionLineDiagnosticSubMenu(    );
        void EnterPropulsionLineDiagnosticList(    );
        // Actions
protected:
        static const bool _Power2States = false;
        // Guards


        virtual bool AdjustmentsMenuIsDisabled() = 0;
        virtual bool AnyNotInRemote() = 0;
        virtual bool ControlActionIsHolding() = 0;
        virtual bool ControlMethodIsDirectSurface() = 0;
        virtual bool ControlModeIsHeadingAndVelocity() = 0;
        virtual bool ControlModeIsVirtualAnchor() = 0;
        virtual bool ControlSetTypeIsThreeAxis() = 0;
        virtual bool InControl() = 0;
        virtual bool InExternalProgramming() = 0;
        virtual bool IsTrackingSetPoint() = 0;
        virtual bool OutOfInitialWait() = 0;
        virtual bool Participating() = 0;
        virtual bool RemoteBackupControllerIsActive() = 0;
        virtual bool UseWithBatteryScreen() = 0;
        // Actions


        virtual void FinishSupportOperation() = 0;
        // Generic state machine functions
        void SetState(State state) override;
        void ExitTo(State next) override;
        void EnterFrom(State previous) override;
        void StartMachine() override;
        // Variable to store current state
        State _state;
    };
}
