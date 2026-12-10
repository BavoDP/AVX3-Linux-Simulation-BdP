import QtQuick 2.5
import "../CustomStyles"
import "../Components"
import SDUGUITypes 1.0

Item
{
    property QtObject mainAreaViewModel

    readonly property QtObject backupControlViewModel: mainAreaViewModel.remoteBackupControlFeedback
    readonly property bool notificationIsActive: ( ( mainAreaViewModel.alert.show ) || ( mainAreaViewModel.info.show ) )
    readonly property bool backupControlInControl: ( ( backupControlViewModel.inControl ) &&
                                                     ( mainAreaViewModel.currentScreen === SDUGUITypes.Screen.RemoteBackupFeedback ) )

    id: rootID

    NotificationArea
    {
        id: infoAreaID
        anchors.top: rootID.top
        anchors.bottom: rootID.bottom
        anchors.left: rootID.left
        anchors.right: menuBarID.left
        anchors.rightMargin: 4
        visible: ( mainAreaViewModel.alert.show ) === false && ( mainAreaViewModel.info.show === true )
        notificationViewModel: mainAreaViewModel.info
    }

    NotificationArea
    {
        id: alertAreaID
        anchors.top: rootID.top
        anchors.bottom: rootID.bottom
        anchors.left: rootID.left
        anchors.right: menuBarID.left
        anchors.rightMargin: 4
        visible: ( mainAreaViewModel.alert.show ) === true
        notificationViewModel: mainAreaViewModel.alert
    }

    Item
    {
        id: mainScreenID
        property bool menuBarIsVisible: false

        anchors.top: rootID.top
        anchors.bottom: rootID.bottom
        anchors.left: rootID.left
        // If the menu bar is going away, anchor to it as it slides (so that menus slide along as it leaves)
        // If it's coming in, anchor to the rootID right but offset by the width of the menuBar (so the layout is fixed)
        anchors.right: menuBarIsVisible ?  rootID.right : menuBarID.left
        anchors.rightMargin: menuBarIsVisible ?  menuBarID.implicitWidth + 5 : 0
        // Don't show when there are notifications
        visible: ( rootID.notificationIsActive === false )
        // Elements should be drawn OK without this, so it's turned off.
        // HLDM #1002: This was turned on to just to be on the safe side, which didn't let any screen draw outside the main area.
        // However clipping is turned off as it's quite expensive in terms of performance (which is why Qt leaves it off by default),
        // and in practice we are pretty good at colouring within the lines.
        clip: false

        // Screens are all instantiated and bound on startup, deferred to optimise startup time:
        DeferredLoader
        {
            id: standardControlSetScreenID
            source: "qrc:/Views/StandardControlSetScreen.qml"
            onLoaded: { item.standardControlSet = mainAreaViewModel.standardControlSet; }
        }
        DeferredLoader
        {
            id: standardFeedbackScreenID
            source: "qrc:/Views/StandardFeedbackScreen.qml"
            onLoaded: {
                        item.standardFeedbackViewModel = mainAreaViewModel.standardFeedback;
                        item.commonFeedbackViewModel = mainAreaViewModel.commonFeedback;
                      }
        }
        DeferredLoader
        {
            id: standardFeedbackScreenWithBatteryID
            source: "qrc:/Views/StandardFeedbackScreenWithBattery.qml"
            onLoaded: {
                        item.standardFeedbackViewModel = mainAreaViewModel.standardFeedback;
                        item.commonFeedbackViewModel = mainAreaViewModel.commonFeedback;
                        item.batteryStatusViewModelList = mainAreaViewModel.batteryStatusList;
                      }
        }
        DeferredLoader
        {
            id: propulsionLineScreenID
            source: "qrc:/Views/PropulsionLineScreen.qml"
            onLoaded: {
                        item.propulsionLineViewModel = mainAreaViewModel.propulsionLine;
                        item.commonFeedbackViewModel = mainAreaViewModel.commonFeedback;
                      }
        }
        DeferredLoader
        {
            id: mainMenuScreenID
            source: "qrc:/Views/MainMenuScreen.qml"
            onLoaded: { item.mainMenuViewModel = mainAreaViewModel.mainMenu; }
        }
        DeferredLoader
        {
            id: alarmMenuScreenID
            source: "qrc:/Components/TextPage.qml"
            onLoaded: { item.textPageViewModel = mainAreaViewModel.alarmMenu; }
        }
        DeferredLoader
        {
            id: diagnosticMenuScreenID
            source: "qrc:/Components/TextPage.qml"
            onLoaded: { item.textPageViewModel = mainAreaViewModel.diagnosticMenu; }
        }
        DeferredLoader
        {
            id: diagnosticSubMenuScreenID
            source: "qrc:/Components/TextPage.qml"
            onLoaded: { item.textPageViewModel = mainAreaViewModel.diagnosticSubMenu; }
        }
        DeferredLoader
        {
            id: diagnosticListScreenID
            source: "qrc:/Views/DiagnosticListScreen.qml"
            onLoaded: { item.diagnosticListViewModel = mainAreaViewModel.diagnosticList; }
        }
        DeferredLoader
        {
            id: systemMenuScreenID
            source: "qrc:/Components/TextPage.qml"
            onLoaded: { item.textPageViewModel = mainAreaViewModel.systemMenu; }
        }
        DeferredLoader
        {
            id: activeAlarmsScreenID
            source: "qrc:/Components/TextPage.qml"
            onLoaded: { item.textPageViewModel = mainAreaViewModel.activeAlarms; }
        }
        DeferredLoader
        {
            id: alarmDetailsScreenID
            source: "qrc:/Components/TextPage.qml"
            onLoaded: { item.textPageViewModel = mainAreaViewModel.alarmDetails; }
        }
        DeferredLoader
        {
            id: supportPasscodeScreenID
            source: "qrc:/Views/PasscodeScreen.qml"
            onLoaded: { item.passcodeViewModel = mainAreaViewModel.supportPasscode; }
        }
        DeferredLoader
        {
            id: wifiSettingsScreenID
            source: "qrc:/Views/WifiSettingsScreen.qml"
            onLoaded: { item.wifiSettingsViewModel = mainAreaViewModel.wifiSettings; }
        }
        DeferredLoader
        {
            id: notParticipatingScreenID
            source: "qrc:/Views/NotParticipatingScreen.qml"
            onLoaded: { item.notParticipatingViewModel = mainAreaViewModel.notParticipating; }
        }
        DeferredLoader
        {
            id: activeFaultsScreenID
            source: "qrc:/Components/TextPage.qml"
            onLoaded: { item.textPageViewModel = mainAreaViewModel.activeFaults; }
        }
        DeferredLoader
        {
            id: unitFaultsScreenID
            source: "qrc:/Components/TextPage.qml"
            onLoaded: { item.textPageViewModel = mainAreaViewModel.unitFaults; }
        }
        DeferredLoader
        {
            id: nodeFaultsScreenID
            source: "qrc:/Components/TextPage.qml"
            onLoaded: { item.textPageViewModel = mainAreaViewModel.nodeFaults; }
        }
        DeferredLoader
        {
            id: threeAxisFeedbackScreenID
            source: "qrc:/Views/ThreeAxisFeedbackScreen.qml"
            onLoaded: {
                        item.threeAxisFeedbackViewModel = mainAreaViewModel.threeAxisFeedback;
                        item.commonFeedbackViewModel = mainAreaViewModel.commonFeedback;
                        item.batteryStatusViewModel = mainAreaViewModel.aggregatedBatteryStatus;
                      }
        }
        DeferredLoader
        {
            id: threeAxisControlSetScreenID
            source: "qrc:/Views/ThreeAxisControlSetScreen.qml"
            onLoaded: { item.threeAxisInputViewModel = mainAreaViewModel.threeAxisInput; }
        }
        DeferredLoader
        {
            id: adjustmentsMenuScreenID
            source: "qrc:/Components/TextPage.qml"
            onLoaded: { item.textPageViewModel = mainAreaViewModel.adjustmentsMenu; }
        }
        DeferredLoader
        {
            id: adjustmentScreenID
            source: "qrc:/Views/AdjustmentScreen.qml"
            onLoaded: { item.adjustmentViewModel = mainAreaViewModel.adjustment; }
        }
        DeferredLoader
        {
            id: selectionScreenID
            source: "qrc:/Components/SelectionTextPage.qml"
            onLoaded: { item.selectionViewModel = mainAreaViewModel.selection; }
        }
        DeferredLoader
        {
            id: virtualAnchorScreenID
            source: "qrc:/Views/VirtualAnchorScreen.qml"
            onLoaded: {
                        item.virtualAnchorViewModel  = mainAreaViewModel.virtualAnchor;
                        item.commonFeedbackViewModel = mainAreaViewModel.commonFeedback;
                        item.batteryStatusViewModel = mainAreaViewModel.aggregatedBatteryStatus;
                      }
        }
        DeferredLoader
        {
            id: setPointTrackingScreenID
            source: "qrc:/Views/SetPointTrackingScreen.qml"
            onLoaded: {
                        item.setPointTrackingViewModel  = mainAreaViewModel.setPointTracking;
                        item.commonFeedbackViewModel = mainAreaViewModel.commonFeedback;
                        item.batteryStatusViewModel = mainAreaViewModel.aggregatedBatteryStatus;
                      }
        }
        DeferredLoader
        {
            id: headingAndVelocityScreenID
            source: "qrc:/Views/HeadingAndVelocityScreen.qml"
            onLoaded: { item.headingAndVelocityViewModel = mainAreaViewModel.headingAndVelocity; }
        }
        DeferredLoader
        {
            id: adjustmentListScreenID
            source: "qrc:/Components/TextPage.qml"
            onLoaded: { item.textPageViewModel = mainAreaViewModel.adjustmentList; }
        }
        DeferredLoader
        {
            id: propulsionSettingsMenuScreenID
            source: "qrc:/Components/TextPage.qml"
            onLoaded: { item.textPageViewModel = mainAreaViewModel.propulsionSettingsMenu; }
        }
        DeferredLoader
        {
            id: propulsionAdjustmentListScreenID
            source: "qrc:/Components/TextPage.qml"
            onLoaded: { item.textPageViewModel = mainAreaViewModel.propulsionAdjustmentList; }
        }
        DeferredLoader
        {
            id: jetSetupProcedureListScreenID
            source: "qrc:/Components/TextPage.qml"
            onLoaded: { item.textPageViewModel = mainAreaViewModel.jetSetupProcedureList; }
        }
        DeferredLoader
        {
            id: jetSetupScreenID
            source: "qrc:/Views/JetSetupScreen.qml"
            onLoaded: { item.jetSetupViewModel = mainAreaViewModel.jetSetup; }
        }
        DeferredLoader
        {
            id: jetSetupSummaryScreenID
            source: "qrc:/Views/JetSetupSummaryScreen.qml"
            onLoaded: { item.jetSetupSummaryViewModel = mainAreaViewModel.jetSetupSummary; }
        }
        DeferredLoader
        {
            id: propulsionAdjustmentScreenID
            source: "qrc:/Views/AdjustmentScreen.qml"
            onLoaded: { item.adjustmentViewModel = mainAreaViewModel.adjustment; }
                      }
        DeferredLoader
        {
            id: propulsionSettingCategoryListScreenID
            source: "qrc:/Components/TextPage.qml"
            onLoaded: { item.textPageViewModel = mainAreaViewModel.propulsionSettingCategoryList; }
        }
        DeferredLoader
        {
            id: repairMenuScreenID
            source: "qrc:/Components/TextPage.qml"
            onLoaded: { item.textPageViewModel = mainAreaViewModel.repairMenu; }
        }
        DeferredLoader
        {
            id: registrationStatusScreenID
            source: "qrc:/Views/RegistrationStatusScreen.qml"
            onLoaded: { item.registrationStatusViewModel = mainAreaViewModel.registrationStatus; }
        }
        DeferredLoader
        {
            id: ntuCANTerminationWarningScreenID
            source: "qrc:/Views/NTUCANTerminationWarningScreen.qml"
        }
        DeferredLoader
        {
            id: ntuCANTerminationScreenID
            source: "qrc:/Views/NTUCANTerminationScreen.qml"
            onLoaded: { item.ntuCANTerminationViewModel = mainAreaViewModel.ntuCANTermination; }
        }
        DeferredLoader
        {
            id: lampTestScreenID
            source: "qrc:/Views/LampTestScreen.qml"
            onLoaded: { item.lampTestViewModel = mainAreaViewModel.lampTest; }
        }
        DeferredLoader
        {
            id: enterSetupWarningScreenID
            source: "qrc:/Views/EnterSetupWarningScreen.qml"
            onLoaded: { item.enterSetupWarningViewModel = mainAreaViewModel.enterSetupWarning; }
        }
        DeferredLoader
        {
            id: systemRecoveryScreenID
            source: "qrc:/Views/SystemRecoveryScreen.qml"
            onLoaded: { item.supportProcedureViewModel = mainAreaViewModel.systemRecovery; }
        }
        DeferredLoader
        {
            id: unitReplacementScreenID
            source: "qrc:/Components/TextPage.qml"
            onLoaded: { item.textPageViewModel = mainAreaViewModel.unitReplacement; }
        }
        DeferredLoader
        {
            id: missingUnitListScreenID
            source: "qrc:/Components/TextPage.qml"
            onLoaded: { item.textPageViewModel = mainAreaViewModel.missingUnitList; }
        }
        DeferredLoader
        {
            id: unexpectedUnitListScreenID
            source: "qrc:/Components/TextPage.qml"
            onLoaded: { item.textPageViewModel = mainAreaViewModel.unexpectedUnitList; }
        }
        DeferredLoader
        {
            id: movedUnitListScreenID
            source: "qrc:/Components/TextPage.qml"
            onLoaded: { item.textPageViewModel = mainAreaViewModel.movedUnitList; }
        }
        DeferredLoader
        {
            id: replacementConfirmationListScreenID
            source: "qrc:/Components/TextPage.qml"
            onLoaded: { item.textPageViewModel = mainAreaViewModel.replacementConfirmationList; }
        }
        DeferredLoader
        {
            id: updateRegistrationScreenID
            source: "qrc:/Views/PasscodeScreen.qml"
            onLoaded: { item.passcodeViewModel = mainAreaViewModel.updateRegistration; }
        }
        DeferredLoader
        {
            id: replacementConfirmationProgressScreenID
            source: "qrc:/Views/ReplacementConfirmationProgressScreen.qml"
            onLoaded: { item.supportProcedureViewModel = mainAreaViewModel.replacementConfirmationProgress; }
        }
        DeferredLoader
        {
            id: softwareCompatibilityScreenID
            source: "qrc:/Views/SoftwareCompatibilityScreen.qml"
            onLoaded: { item.softwareCompatibilityViewModel = mainAreaViewModel.softwareCompatibility; }
        }
        DeferredLoader
        {
            id: automaticSoftwareUpdateProgressScreenID
            source: "qrc:/Views/SoftwareUpdateProgressScreen.qml"
            onLoaded: { item.supportProcedureViewModel = mainAreaViewModel.automaticSoftwareUpdateProgress; }
        }

        DeferredLoader
        {
            id: remoteBackupHelpScreenID
            source: "qrc:/Views/RemoteBackupHelpScreen.qml"
            onLoaded: { item.backupStandardFeedbackViewModel = mainAreaViewModel.standardFeedback; }
        }

        DeferredLoader
        {
            id: remoteBackupFeedbackScreenID
            source: "qrc:/Views/RemoteBackupFeedbackScreen.qml"
            onLoaded: { item.backupControlFeedbackViewModel = mainAreaViewModel.remoteBackupControlFeedback;
                        item.backupStandardFeedbackViewModel = mainAreaViewModel.standardFeedback; }
        }

        DeferredLoader
        {
            id: remoteBackupConfirmationScreenID
            source: "qrc:/Views/RemoteBackupConfirmationScreen.qml"
            onLoaded: { item.backupStandardFeedbackViewModel = mainAreaViewModel.standardFeedback; }
        }
        DeferredLoader
        {
            id: clearElectricalSystemFaultsConfirmationScreenID
            source: "qrc:/Views/ClearElectricalSystemFaultsConfirmationScreen.qml"
            onLoaded: { item.confirmationViewModel = mainAreaViewModel.clearElectricalSystemFaultsConfirmation; }
        }
        DeferredLoader
        {
            id: unitReplacementUnavailableScreenID
            source: "qrc:/Views/UnitReplacementUnavailableScreen.qml"
        }
        DeferredLoader
        {
            id: shoreChargingScreenID
            source: "qrc:/Views/ShoreChargingScreen.qml"
            onLoaded: { item.shoreChargingViewModel = mainAreaViewModel.shoreCharging;
                        item.batteryStatusViewModel = mainAreaViewModel.aggregatedBatteryStatus;
                        item.batteryStatusViewModelList = mainAreaViewModel.batteryStatusList;}
        }
    }

    // Screen selection is done by changing visibility based on the currentScreen enum:
    states:
    [
        State
        {
            // IMPORTANT: This state MUST go first as state conditions are evaluated in order of appearance.
            // This state is active when the mainAreaViewModel says so, or when there needs to
            // be an alignment happening.
            name: "standardControlSetScreen"
            when: ( mainAreaViewModel.currentScreen === SDUGUITypes.Screen.HomeNotInControl ) || ( mainAreaViewModel.standardControlSet.alignment.mode !== 0 )
            PropertyChanges { target: standardControlSetScreenID; visible: true }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: true }
        },

        State
        {
            name: "standardFeedbackScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.HomeInControl
            PropertyChanges { target: standardFeedbackScreenID; visible: true }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: true }
        },

        State
        {
            name: "propulsionLineScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.HomeNotInRemote
            PropertyChanges { target: propulsionLineScreenID; visible: true }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: true }
        },

        State
        {
            name: "mainMenuScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.MenuMain
            PropertyChanges { target: mainMenuScreenID; visible: true }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "alarmMenuScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.MenuAlarm
            PropertyChanges { target: alarmMenuScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "diagnosticMenuScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.MenuDiagnostic ||
                  mainAreaViewModel.currentScreen === SDUGUITypes.Screen.PropulsionLineDiagnosticMenu
            PropertyChanges { target: diagnosticMenuScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "diagnosticSubMenuScreen"
            when: ( mainAreaViewModel.currentScreen === SDUGUITypes.Screen.DiagnosticSubMenu ) ||
                  ( mainAreaViewModel.currentScreen === SDUGUITypes.Screen.PropulsionLineDiagnosticSubMenu)
            PropertyChanges { target: diagnosticSubMenuScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "diagnosticListScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.DiagnosticList ||
                  mainAreaViewModel.currentScreen === SDUGUITypes.Screen.PropulsionLineDiagnosticList
            PropertyChanges { target: diagnosticListScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "systemMenuScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.MenuSystem
            PropertyChanges { target: systemMenuScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "activeAlarmsScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.ActiveAlarmList
            PropertyChanges { target: activeAlarmsScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "alarmDetailsScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.AlarmDetails
            PropertyChanges { target: alarmDetailsScreen; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "supportPasscodeScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.SupportPasscode
            PropertyChanges { target: supportPasscodeScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "wifiSettingsScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.WifiSettings
            PropertyChanges { target: wifiSettingsScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "lampTestScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.LampTest
            PropertyChanges { target: lampTestScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "notParticipatingScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.HomeNotParticipating
            PropertyChanges { target: notParticipatingScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "activeFaultsScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.ActiveFaultList
            PropertyChanges { target: activeFaultsScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "unitFaultsScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.UnitFaultList
            PropertyChanges { target: unitFaultsScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "nodeFaultsScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.NodeFaultList
            PropertyChanges { target: nodeFaultsScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "threeAxisFeedbackScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.HomeInControlThreeAxis
            PropertyChanges { target: threeAxisFeedbackScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: true }
        },

        State
        {
            name: "threeAxisControlSetScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.HomeNotInControlThreeAxis
            PropertyChanges { target: threeAxisControlSetScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: true }
        },

        State
        {
            name: "adjustmentsMenuScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.MenuAdjustments
            PropertyChanges { target: adjustmentsMenuScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "virtualAnchorScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.HomeVirtualAnchor
            PropertyChanges { target: virtualAnchorScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: true }
        },

        State
        {
            name: "setPointTrackingScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.HomeSetPointTracking
            PropertyChanges { target: setPointTrackingScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: true }
        },

        State
        {
            name: "headingAndVelocityScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.HomeHeadingAndVelocity
            PropertyChanges { target: headingAndVelocityScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: true }
        },

        State
        {
            name: "adjustmentListScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.AdjustmentList
            PropertyChanges { target: adjustmentListScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "adjustmentScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.Adjustment
            PropertyChanges { target: adjustmentScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "selectionScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.Selection
            PropertyChanges { target: selectionScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "propulsionSettingsMenuScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.MenuPropulsionSettings
            PropertyChanges { target: propulsionSettingsMenuScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "propulsionSettingCategoryListScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.PropulsionSettingCategoryList
            PropertyChanges { target: propulsionSettingCategoryListScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "propulsionAdjustmentListScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.PropulsionAdjustmentList
            PropertyChanges { target: propulsionAdjustmentListScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "jetSetupProcedureListScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.JetSetupProcedureList
            PropertyChanges { target: jetSetupProcedureListScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "jetSetupScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.JetSetup
            PropertyChanges { target: jetSetupScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "jetSetupSummaryScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.JetSetupSummary
            PropertyChanges { target: jetSetupSummaryScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "propulsionAdjustmentScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.PropulsionAdjustment
            PropertyChanges { target: propulsionAdjustmentScreenID; visible: true; }
            // As we are reusing AdjustmentScreen.qml, we override the background color here
            PropertyChanges { target: propulsionAdjustmentScreenID.item; color: Colours.hjBlue; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "propulsionSettingCategoryList"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.PropulsionSettingategoryList
            PropertyChanges { target: propulsionSettingCategoryListScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "repairMenuScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.MenuRepair
            PropertyChanges { target: repairMenuScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "registrationStatusScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.RegistrationStatus
            PropertyChanges { target: registrationStatusScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "ntuCANTerminationWarningScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.NTUCANTerminationWarning
            PropertyChanges { target: ntuCANTerminationWarningScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "ntuCANTerminationScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.NTUCANTermination
            PropertyChanges { target: ntuCANTerminationScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "enterSetupWarningScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.EnterSetupWarning
            PropertyChanges { target: enterSetupWarningScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "systemRecoveryScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.SystemRecovery
            PropertyChanges { target: systemRecoveryScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "unitReplacementScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.UnitReplacement
            PropertyChanges { target: unitReplacementScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "missingUnitListScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.MissingUnitList
            PropertyChanges { target: missingUnitListScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "unexpectedUnitListScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.UnexpectedUnitList
            PropertyChanges { target: unexpectedUnitListScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "movedUnitListScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.MovedUnitList
            PropertyChanges { target: movedUnitListScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "replacementConfirmationListScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.ReplacementConfirmationList
            PropertyChanges { target: replacementConfirmationListScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "updateRegistrationScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.UpdateRegistration
            PropertyChanges { target: updateRegistrationScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "replacementConfirmationProgressScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.ReplacementConfirmationProgress
            PropertyChanges { target: replacementConfirmationProgressScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "softwareCompatibilityScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.SoftwareCompatibility
            PropertyChanges { target: softwareCompatibilityScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "automaticSoftwareUpdateProgressScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.AutomaticSoftwareUpdateProgress
            PropertyChanges { target: automaticSoftwareUpdateProgressScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "remoteBackupHelpScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.RemoteBackupHelp
            PropertyChanges { target: remoteBackupHelpScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "remoteBackupWarningScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.RemoteBackupConfirmation
            PropertyChanges { target: remoteBackupConfirmationScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "remoteBackupControlFeedbackScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.RemoteBackupFeedback
            PropertyChanges { target: remoteBackupFeedbackScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: true }
        },

        State
        {
            name: "standardFeedbackScreenWithBattery"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.HomeInControlWithBattery
            PropertyChanges { target: standardFeedbackScreenWithBatteryID; visible: true }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: true }
        },

        State
        {
            name: "clearElectricalSystemFaultsConfirmationScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.ClearElectricalSystemFaultsConfirmation
            PropertyChanges { target: clearElectricalSystemFaultsConfirmationScreenID; visible: true; }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "unitReplacementUnavailable"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.UnitReplacementUnavailable
            PropertyChanges { target: unitReplacementUnavailableScreenID; visible: true }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        },

        State
        {
            name: "shoreChargingScreen"
            when: mainAreaViewModel.currentScreen === SDUGUITypes.Screen.ShoreCharging
            PropertyChanges { target: shoreChargingScreenID; visible: true }
            PropertyChanges { target: mainScreenID; menuBarIsVisible: false }
        }
    ]

    WifiIndicator
    {
        anchors.left: rootID.left
        anchors.top: rootID.top
        anchors.topMargin: 5
        wifiState: mainAreaViewModel.wifiSettings.wifiState
    }

    MenuBar
    {
        id: menuBarID
        readonly property bool backupInThrottleCtrl: ( backupControlViewModel.reverseThrustControlOption === SDUGUITypes.ReverseThrustControlOption.ThrottleControl )
        anchors.top: rootID.top
        anchors.right: rootID.right
        anchors.bottom: rootID.bottom
        showIconOnly: rootID.backupControlInControl
        color: rootID.backupControlInControl ? Colours.darkGrey : Colours.black

        topIconSource: !rootID.backupControlInControl ? Images.path + "BrightnessHigh.svg" :
                                                        ( backupInThrottleCtrl  ? Images.path + "RPMInc.svg" : Images.path + "REVInc.svg"   )

        middleIconSource: !rootID.backupControlInControl ? Images.path + "MenuIcon.svg" :
                                                           ( backupInThrottleCtrl ? ( Images.path + "ZeroSpeedThrottle.svg" ) :
                                                                                    backupControlViewModel.reverseInOpenLoop ? ( Images.path + "BlankNavMenu.svg" ) : Images.path + ( "ZeroSpeedReverse.svg" ) )

        bottomIconSource: !rootID.backupControlInControl ? Images.path + "BrightnessLow.svg" :
                                                           ( backupInThrottleCtrl  ? Images.path + "RPMDec.svg" : Images.path + "REVDec.svg"   )

        // The menu bar is visible when the mainScreen warrants it, or when a Notification is Active
        isExpanded: ( mainScreenID.menuBarIsVisible || notificationIsActive ) ? implicitWidth : 0
         // Middle is available when the main screen is NOT covered by a Notification (including Alignment) or InControl SDU in BackupControl.
        middleIsAvailable: ( ( rootID.backupControlInControl ) || ( notificationIsActive === false ) ) && ( mainAreaViewModel.standardControlSet.alignment.mode === 0 )
    }
}
