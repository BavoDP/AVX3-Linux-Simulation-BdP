/// The ViewModel for the Main Area
/// Contains sub-ViewModels for each of the screens.
///

#pragma once

#include "ViewModel.h"
#include "Types.h"

#include "CommonFeedbackViewModel.h"
#include "ThreeAxisFeedbackViewModel.h"
#include "StandardControlSetScreenViewModel.h"
#include "StandardFeedbackViewModel.h"
#include "ThreeAxisControlSetViewModel.h"
#include "PropulsionLineViewModel.h"
#include "MainMenuViewModel.h"
#include "TextListViewModel.h"
#include "ActiveAlarmsViewModel.h"
#include "AlarmDetailsViewModel.h"
#include "AlarmMenuViewModel.h"
#include "DiagnosticMenuViewModel.h"
#include "DiagnosticSubMenuViewModel.h"
#include "DiagnosticListViewModel.h"
#include "ActiveFaultsViewModel.h"
#include "UnitFaultsViewModel.h"
#include "NodeFaultsViewModel.h"
#include "NotificationViewModel.h"
#include "SystemMenuViewModel.h"
#include "PasscodeViewModel.h"
#include "WifiSettingsViewModel.h"
#include "LampTestViewModel.h"
#include "SetPointTrackingViewModel.h"
#include "VirtualAnchorViewModel.h"
#include "HeadingAndVelocityViewModel.h"
#include "AdjustmentsMenuViewModel.h"
#include "AdjustmentListViewModel.h"
#include "AdjustmentViewModel.h"
#include "SelectionListViewModel.h"
#include "PropulsionSettingsMenuViewModel.h"
#include "PropulsionAdjustmentListViewModel.h"
#include "JetSetupProcedureListViewModel.h"
#include "JetSetupViewModel.h"
#include "JetSetupSummaryViewModel.h"
#include "NTUCANTerminationViewModel.h"
#include "PropulsionSettingCategoryListViewModel.h"
#include "RepairMenuViewModel.h"
#include "RegistrationStatusViewModel.h"
#include "EnterSetupWarningViewModel.h"
#include "SupportProcedureViewModel.h"
#include "UnitReplacementViewModel.h"
#include "MissingUnitListViewModel.h"
#include "UnexpectedUnitListViewModel.h"
#include "MovedUnitListViewModel.h"
#include "ReplacementConfirmationListViewModel.h"
#include "SoftwareCompatibilityViewModel.h"
#include "RemoteBackupControlFeedbackViewModel.h"
#include "BatteryStatusViewModel.h"
#include "NotParticipatingViewModel.h"
#include "ShoreChargingViewModel.h"
#include "ConfirmationViewModel.h"

#include <stdint.h>
#include "qlist.h"

namespace AVX3
{
    class MainAreaViewModel : public ViewModel
    {
        Q_OBJECT
        Q_PROPERTY( SDUGUITypes::Screen currentScreen READ currentScreen NOTIFY currentScreenChanged )
        Q_PROPERTY( bool widescreen READ widescreen NOTIFY widescreenChanged )
        Q_PROPERTY( QObject* commonFeedback READ commonFeedback CONSTANT )
        Q_PROPERTY( QObject* standardFeedback READ standardFeedback CONSTANT )
        Q_PROPERTY( QObject* standardControlSet READ standardControlSet CONSTANT )
        Q_PROPERTY( QObject* propulsionLine READ propulsionLine CONSTANT )
        Q_PROPERTY( QObject* mainMenu READ mainMenu CONSTANT )
        Q_PROPERTY( QObject* alarmMenu READ alarmMenu CONSTANT )
        Q_PROPERTY( QObject* diagnosticMenu READ diagnosticMenu CONSTANT )
        Q_PROPERTY( QObject* diagnosticSubMenu READ diagnosticSubMenu CONSTANT )
        Q_PROPERTY( QObject* diagnosticList READ diagnosticList CONSTANT )
        Q_PROPERTY( QObject* adjustmentsMenu READ adjustmentsMenu CONSTANT )
        Q_PROPERTY( QObject* propulsionSettingsMenu READ propulsionSettingsMenu CONSTANT )
        Q_PROPERTY( QObject* systemMenu READ systemMenu CONSTANT )
        Q_PROPERTY( QObject* activeAlarms READ activeAlarms CONSTANT )
        Q_PROPERTY( QObject* alarmDetails READ alarmDetails CONSTANT )
        Q_PROPERTY( QObject* activeFaults READ activeFaults CONSTANT )
        Q_PROPERTY( QObject* unitFaults READ unitFaults CONSTANT )
        Q_PROPERTY( QObject* nodeFaults READ nodeFaults CONSTANT )
        Q_PROPERTY( QObject* supportPasscode READ supportPasscode CONSTANT )
        Q_PROPERTY( QObject* wifiSettings READ wifiSettings CONSTANT )
        Q_PROPERTY( QObject* lampTest READ lampTest CONSTANT )
        Q_PROPERTY( QObject* threeAxisInput READ threeAxisInput CONSTANT )
        Q_PROPERTY( QObject* threeAxisFeedback READ threeAxisFeedback CONSTANT )
        Q_PROPERTY( QObject* setPointTracking READ setPointTracking CONSTANT )
        Q_PROPERTY( QObject* virtualAnchor READ virtualAnchor CONSTANT )
        Q_PROPERTY( QObject* headingAndVelocity READ headingAndVelocity CONSTANT )
        Q_PROPERTY( QObject* adjustmentList READ adjustmentList CONSTANT )
        Q_PROPERTY( QObject* jetSetup READ jetSetup CONSTANT )
        Q_PROPERTY( QObject* jetSetupSummary READ jetSetupSummary CONSTANT )
        Q_PROPERTY( QObject* propulsionAdjustmentList READ propulsionAdjustmentList CONSTANT )
        Q_PROPERTY( QObject* jetSetupProcedureList READ jetSetupProcedureList CONSTANT )
        Q_PROPERTY( QObject* propulsionSettingCategoryList READ propulsionSettingCategoryList CONSTANT )
        Q_PROPERTY( QObject* adjustment READ adjustment CONSTANT )
        Q_PROPERTY( QObject* selection READ selection CONSTANT )
        Q_PROPERTY( QObject* repairMenu READ repairMenu CONSTANT )
        Q_PROPERTY( QObject* registrationStatus READ registrationStatus CONSTANT )
        Q_PROPERTY( QObject* info READ info CONSTANT )
        Q_PROPERTY( QObject* alert READ alert CONSTANT )
        Q_PROPERTY( QObject* ntuCANTermination READ ntuCANTermination CONSTANT )
        Q_PROPERTY( QObject* enterSetupWarning READ enterSetupWarning CONSTANT )
        Q_PROPERTY( QObject* systemRecovery READ systemRecovery CONSTANT )
        Q_PROPERTY( QObject* unitReplacement READ unitReplacement CONSTANT )
        Q_PROPERTY( QObject* missingUnitList READ missingUnitList CONSTANT )
        Q_PROPERTY( QObject* unexpectedUnitList READ unexpectedUnitList CONSTANT )
        Q_PROPERTY( QObject* movedUnitList READ movedUnitList CONSTANT )
        Q_PROPERTY( QObject* replacementConfirmationList READ replacementConfirmationList CONSTANT )
        Q_PROPERTY( QObject* updateRegistration READ updateRegistration CONSTANT )
        Q_PROPERTY( QObject* replacementConfirmationProgress READ replacementConfirmationProgress CONSTANT )
        Q_PROPERTY( QObject* softwareCompatibility READ softwareCompatibility CONSTANT )
        Q_PROPERTY( QObject* automaticSoftwareUpdateProgress READ automaticSoftwareUpdateProgress CONSTANT )
        Q_PROPERTY( QObject* remoteBackupControlFeedback READ remoteBackupControlFeedback CONSTANT )
        Q_PROPERTY( QList<QObject*> batteryStatusList READ batteryStatusList CONSTANT )
        Q_PROPERTY( QObject* aggregatedBatteryStatus READ aggregatedBatteryStatus CONSTANT )
        Q_PROPERTY( QObject* notParticipating READ notParticipating CONSTANT )
        Q_PROPERTY( QObject* shoreCharging READ shoreCharging CONSTANT )
        Q_PROPERTY( QObject* clearElectricalSystemFaultsConfirmation READ clearElectricalSystemFaultsConfirmation CONSTANT )

    public:
        MainAreaViewModel( QString splashScreenImagePath );

        SDUGUITypes::Screen currentScreen() { return _currentScreen; }

        bool widescreen() { return _widescreen; }

        QObject* commonFeedback() { return &_commonFeedback; }

        QObject* standardFeedback() { return &_standardFeedback; }

        QObject* standardControlSet() { return &_standardControlSet; }

        QObject* propulsionLine() { return &_propulsionLine; }

        QObject* mainMenu() { return &_mainMenu; }

        QObject* alarmMenu() { return &_alarmMenu; }

        QObject* diagnosticMenu() { return &_diagnosticMenu; }

        QObject* diagnosticSubMenu() { return &_diagnosticSubMenu; }

        QObject* diagnosticList() { return &_diagnosticList; }

        QObject* adjustmentsMenu() { return &_adjustmentsMenu; }

        QObject* propulsionSettingsMenu() { return &_propulsionSettingsMenu; }

        QObject* systemMenu() { return &_systemMenu; }

        QObject* activeAlarms() { return &_activeAlarms; }

        QObject* alarmDetails() { return &_alarmDetails; }

        QObject* activeFaults() { return &_activeFaults; }

        QObject* unitFaults() { return &_unitFaults; }

        QObject* nodeFaults() { return &_nodeFaults; }

        QObject* supportPasscode() { return &_supportPasscode; }

        QObject* wifiSettings() { return &_wifiSettings; }

        QObject* ntuCANTermination() { return &_ntuCANTermination; }

        QObject* lampTest() { return &_lampTest; }

        QObject* threeAxisInput() { return &_threeAxisInput; }

        QObject* threeAxisFeedback() { return &_threeAxisFeedback; }

        QObject* setPointTracking() { return &_setPointTracking; }

        QObject* virtualAnchor() { return &_virtualAnchor; }

        QObject* headingAndVelocity() { return &_headingAndVelocity; }

        QObject* adjustmentList() { return &_adjustmentList; }

        QObject* jetSetup() { return &_jetSetup; }

        QObject* jetSetupSummary() { return &_jetSetupSummary; }

        QObject* propulsionAdjustmentList() { return &_propulsionAdjustmentList; }

        QObject* jetSetupProcedureList() { return &_jetSetupProcedureList; }

        QObject* propulsionSettingCategoryList() { return &_propulsionSettingCategoryList; }

        QObject* adjustment() { return &_adjustment; }

        QObject* selection() { return &_selection; }

        QObject* repairMenu() { return &_repairMenu; }

        QObject* registrationStatus() { return &_registrationStatus; }

        QObject* enterSetupWarning() { return &_enterSetupWarning; }

        QObject* systemRecovery() { return &_systemRecovery; }

        QObject* unitReplacement() { return &_unitReplacement; }

        QObject* missingUnitList() { return &_missingUnitList; }

        QObject* unexpectedUnitList() { return &_unexpectedUnitList; }

        QObject* movedUnitList() { return &_movedUnitList; }

        QObject* replacementConfirmationList() { return &_replacementConfirmationList; }

        QObject* updateRegistration() { return &_updateRegistration; }

        QObject* replacementConfirmationProgress() { return &_replacementConfirmationProgress; }

        QObject* softwareCompatibility() { return &_softwareCompatibility; }

        QObject* automaticSoftwareUpdateProgress() { return &_automaticSoftwareUpdateProgress; }

        QList<QObject*> batteryStatusList() { return _batteryStatusList;  }

        QObject* aggregatedBatteryStatus() { return &_aggregatedBatteryStatus; }

        QObject* notParticipating() { return &_notParticipating; }

        QObject* alert() { return &_alert; }

        QObject* info() { return &_info; }

        QObject* remoteBackupControlFeedback() { return &_remoteBackupControlFeedback; }
        QObject* shoreCharging() { return &_shoreCharging; }

        QObject* clearElectricalSystemFaultsConfirmation() { return &_clearElectricalSystemFaultsConfirmation; }

    signals:
        void currentScreenChanged();

        void widescreenChanged();

    protected:
        /// @see ViewModel::Populate
        ///
        HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t argc, char *argv[] ) override;

    private:
        SDUGUITypes::Screen _currentScreen;
        bool _widescreen;

        // Screen ViewModels
        CommonFeedbackViewModel _commonFeedback;
        StandardFeedbackViewModel _standardFeedback;
        StandardControlSetScreenViewModel _standardControlSet;
        PropulsionLineViewModel _propulsionLine;
        MainMenuViewModel _mainMenu;
        AlarmMenuViewModel _alarmMenu;
        DiagnosticMenuViewModel _diagnosticMenu;
        DiagnosticSubMenuViewModel _diagnosticSubMenu;
        DiagnosticListViewModel _diagnosticList;
        AdjustmentsMenuViewModel _adjustmentsMenu;
        PropulsionSettingsMenuViewModel _propulsionSettingsMenu;
        SystemMenuViewModel _systemMenu;
        ActiveAlarmsViewModel _activeAlarms;
        AlarmDetailsViewModel _alarmDetails;
        ActiveFaultsViewModel _activeFaults;
        UnitFaultsViewModel _unitFaults;
        NodeFaultsViewModel _nodeFaults;
        PasscodeViewModel _supportPasscode;
        NTUCANTerminationViewModel _ntuCANTermination;
        WifiSettingsViewModel _wifiSettings;
        LampTestViewModel _lampTest;
        ThreeAxisControlSetViewModel _threeAxisInput;
        ThreeAxisFeedbackViewModel _threeAxisFeedback;
        SetPointTrackingViewModel _setPointTracking;
        VirtualAnchorViewModel _virtualAnchor;
        HeadingAndVelocityViewModel _headingAndVelocity;
        AdjustmentListViewModel _adjustmentList;
        JetSetupViewModel _jetSetup;
        JetSetupSummaryViewModel _jetSetupSummary;
        PropulsionAdjustmentListViewModel _propulsionAdjustmentList;
        JetSetupProcedureListViewModel _jetSetupProcedureList;
        PropulsionSettingCategoryListViewModel _propulsionSettingCategoryList;
        AdjustmentViewModel _adjustment;
        RepairMenuViewModel _repairMenu;
        RegistrationStatusViewModel _registrationStatus;
        EnterSetupWarningViewModel _enterSetupWarning;
        SupportProcedureViewModel _systemRecovery;
        UnitReplacementViewModel _unitReplacement;
        MissingUnitListViewModel _missingUnitList;
        UnexpectedUnitListViewModel _unexpectedUnitList;
        MovedUnitListViewModel _movedUnitList;
        ReplacementConfirmationListViewModel _replacementConfirmationList;
        PasscodeViewModel _updateRegistration;
        SupportProcedureViewModel _replacementConfirmationProgress;
        SoftwareCompatibilityViewModel _softwareCompatibility;
        SupportProcedureViewModel _automaticSoftwareUpdateProgress;
        RemoteBackupControlFeedbackViewModel _remoteBackupControlFeedback;
        QList<QObject*> _batteryStatusList;
        // There are two battery viewmodel : _batteryStatus0 for scope and _batteryStatus1 for starboard
        BatteryStatusViewModel _batteryStatus0;
        BatteryStatusViewModel _batteryStatus1;
        BatteryStatusViewModel _aggregatedBatteryStatus;
        NotParticipatingViewModel _notParticipating;
        SelectionListViewModel _selection;
        ShoreChargingViewModel _shoreCharging;
        ConfirmationViewModel _clearElectricalSystemFaultsConfirmation;

        // Notification ViewModels.
        NotificationViewModel _alert;
        NotificationViewModel _info;
    };
}

