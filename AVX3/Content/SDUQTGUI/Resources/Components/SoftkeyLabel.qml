import QtQuick 2.5
import SDUGUITypes 1.0
import "../CustomStyles"

Item
{
    id: rootID
    FontLoader { id: fontID; source:"qrc:/Fonts/Exo-Regular.ttf"}
    // Of type SoftkeyState:
    property int state
    // Of type ShaftBrakeStatus
    property int shaftBrakeStatus

    Image
    {
        id: stateImageID
        anchors.centerIn: rootID
    }

    Text
    {
        id: stateTextID
        anchors.centerIn: rootID

        font.pointSize: 25
        font.family: fontID.name
        font.styleName: "Regular"
        font.bold: true
        color: Colours.white
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
    }

    ShaftBrakeIndicator
    {
        anchors.left: stateTextID.right
        anchors.bottom: stateTextID.bottom
        anchors.bottomMargin: 5
        anchors.leftMargin: 2

        color:
            ( rootID.shaftBrakeStatus === SDUGUITypes.ShaftBrakeStatus.Active ) ? Colours.white :
            ( rootID.shaftBrakeStatus === SDUGUITypes.ShaftBrakeStatus.Inhibited ) ? Colours.orange :
            ( rootID.shaftBrakeStatus === SDUGUITypes.ShaftBrakeStatus.Failed ||
              rootID.shaftBrakeStatus === SDUGUITypes.ShaftBrakeStatus.Error ) ? Colours.red :
            Colours.transparent
        visible: rootID.shaftBrakeStatus != SDUGUITypes.ShaftBrakeStatus.NotFitted
        isError: rootID.shaftBrakeStatus === SDUGUITypes.ShaftBrakeStatus.Error
    }

    Text
    {
        id: autoTextID
        text: "AUTO"
        font.pointSize: 9
        font.family: fontID.name
        font.bold: true
        color: Colours.white
        anchors.left: stateTextID.right
        anchors.bottom: stateTextID.bottom
        anchors.bottomMargin: 5
        anchors.leftMargin: 2
        visible: false
    }

    Text
    {
        id: highRatioTextID
        text: "2"
        font.pointSize: 9
        font.family: fontID.name
        font.bold: true
        color: Colours.white
        anchors.left: stateTextID.right
        anchors.bottom: stateTextID.bottom
        anchors.bottomMargin: 5
        anchors.leftMargin: 2
        visible: false

        SequentialAnimation
        {
            id: highRatioPulseAnimationID
            loops: Animation.Infinite
            // Start the animation only when needed so that the appearance is consistent
            running: false

            OpacityAnimator
            {
                target: highRatioTextID
                duration: 250
                from: 0
                to: 1.0
                easing.type: Easing.InOutQuad
            }
            OpacityAnimator
            {
                target: highRatioTextID
                duration: 250
                from: 1.0
                to: 0
                easing.type: Easing.InOutQuad
            }
        }
    }

    Image
    {
        id: arrowImageID
        anchors.left: stateTextID.right
        anchors.top: stateTextID.top
        anchors.topMargin: 10
        source: Images.path + "GearboxArrow.svg"
        visible: false
    }

    Text
    {
        id: toTextID
        anchors.left: arrowImageID.right
        anchors.verticalCenter: arrowImageID.verticalCenter
        font.pointSize: ( rootID.shaftBrakeStatus === SDUGUITypes.ShaftBrakeStatus.NotFitted ) ? 16 : 14
        font.family: fontID.name
        font.styleName: "Regular"
        font.bold: true
        color: Colours.white

        SequentialAnimation
        {
            id: toPulseAnimationID
            loops: Animation.Infinite
            // Start the animation only when needed so that the appearance is consistent
            running: false

            OpacityAnimator
            {
                target: toTextID
                duration: 250
                from: 0
                to: 1.0
                easing.type: Easing.InOutQuad
            }

            OpacityAnimator
            {
                target: toTextID
                duration: 250
                from: 1.0
                to: 0
                easing.type: Easing.InOutQuad
            }
        }

    }

    states: [
        State
        {
            name: "notFitted"
            when: rootID.state === SDUGUITypes.SoftkeyState.NotFitted
        },

        State
        {
            name: "unknown"
            when: rootID.state === SDUGUITypes.SoftkeyState.UnknownSoftkeyState
            PropertyChanges { target: stateTextID; text: "-" }
        },

        State
        {
            name: "backflush"
            when: rootID.state === SDUGUITypes.SoftkeyState.Backflush
            PropertyChanges { target: stateTextID; text: "B" }
        },

        State
        {
            name: "neutralToB"
            when: rootID.state === SDUGUITypes.SoftkeyState.NeutralToBackflush
            PropertyChanges { target: stateTextID; text: "N" }
            PropertyChanges { target: arrowImageID; visible: true }
            PropertyChanges { target: toTextID; text: "B" }
            PropertyChanges { target: toPulseAnimationID; running: true }
        },

        State
        {
            name: "neutral"
            when: rootID.state === SDUGUITypes.SoftkeyState.Neutral
            PropertyChanges { target: stateTextID; text: "N" }
            PropertyChanges { target: highRatioTextID; visible: false }
        },

        State
        {
            name: "backflushToN"
            when: rootID.state === SDUGUITypes.SoftkeyState.BackflushToNeutral
            PropertyChanges { target: stateTextID; text: "B" }
            PropertyChanges { target: arrowImageID; visible: true }
            PropertyChanges { target: toTextID; text: "N" }
            PropertyChanges { target: toPulseAnimationID; running: true }
        },

        State
        {
            name: "drive"
            when: rootID.state === SDUGUITypes.SoftkeyState.Drive
            PropertyChanges { target: stateTextID; text: "D" }
            PropertyChanges { target: highRatioTextID; visible: false }
        },

        State
        {
            name: "neutralToD"
            when: rootID.state === SDUGUITypes.SoftkeyState.NeutralToDrive
            PropertyChanges { target: stateTextID; text: "N" }
            PropertyChanges { target: arrowImageID; visible: true }
            PropertyChanges { target: toTextID; text: "D" }
            PropertyChanges { target: toPulseAnimationID; running: true }
        },

        State
        {
            name: "driveToN"
            when: rootID.state === SDUGUITypes.SoftkeyState.DriveToNeutral
            PropertyChanges { target: stateTextID; text: "D" }
            PropertyChanges { target: arrowImageID; visible: true }
            PropertyChanges { target: toTextID; text: "N" }
            PropertyChanges { target: toPulseAnimationID; running: true }
        },

        State
        {
            name: "drive2"
            when: rootID.state === SDUGUITypes.SoftkeyState.Drive2
            PropertyChanges { target: stateTextID; text: "D" }
            // Refresh the opacity as it can be left at 0 due to the animation...
            PropertyChanges { target: highRatioTextID; visible: true; opacity: 1.0 }
        },

        State
        {
            // N -> D2 (before High Ratio has engaged)
            name: "neutralToD2"
            when: rootID.state === SDUGUITypes.SoftkeyState.NeutralToDrive2
            PropertyChanges { target: stateTextID; text: "N" }
            PropertyChanges { target: arrowImageID; visible: true }
            PropertyChanges { target: toTextID; text: "D" }
            PropertyChanges { target: toPulseAnimationID; running: true }
            PropertyChanges { target: highRatioTextID; visible: true }
            PropertyChanges { target: highRatioPulseAnimationID; running: true }
        },

        State
        {
            // N -> D2 (when High Ratio has engaged before 'D')
            name: "neutral2ToD2"
            when: rootID.state === SDUGUITypes.SoftkeyState.Neutral2ToDrive2
            PropertyChanges { target: stateTextID; text: "N" }
            PropertyChanges { target: arrowImageID; visible: true }
            PropertyChanges { target: toTextID; text: "D" }
            PropertyChanges { target: toPulseAnimationID; running: true }
            PropertyChanges { target: highRatioTextID; visible: true }
            PropertyChanges { target: highRatioPulseAnimationID; running: false }
        },

        State
        {
            // D2 -> N
            name: "drive2ToN"
            when: rootID.state === SDUGUITypes.SoftkeyState.Drive2ToNeutral
            PropertyChanges { target: stateTextID; text: "D" }
            PropertyChanges { target: arrowImageID; visible: true }
            PropertyChanges { target: toTextID; text: "N" }
            PropertyChanges { target: toPulseAnimationID; running: true }
            PropertyChanges { target: highRatioTextID; visible: true }
            PropertyChanges { target: highRatioPulseAnimationID; running: true }
        },

        State
        {
            // N2 -> N
            name: "neutral2ToN"
            when: rootID.state === SDUGUITypes.SoftkeyState.Neutral2ToNeutral
            PropertyChanges { target: stateTextID; text: "N" }
            PropertyChanges { target: highRatioTextID; visible: true }
            PropertyChanges { target: highRatioPulseAnimationID; running: true }
        },

        State
        {
            // D2 -> D *OR* D -> D2
            name: "drive2ToDOrdriveToD2"
            when: ( rootID.state === SDUGUITypes.SoftkeyState.Drive2ToDrive ) || ( rootID.state === SDUGUITypes.SoftkeyState.DriveToDrive2 )
            PropertyChanges { target: stateTextID; text: "D" }
            PropertyChanges { target: highRatioTextID; visible: true }
            PropertyChanges { target: highRatioPulseAnimationID; running: true }
        },

        State
        {
            name: "driveAuto"
            when: rootID.state === SDUGUITypes.SoftkeyState.AutoDrive
            PropertyChanges { target: stateTextID; text: "D" }
            PropertyChanges { target: autoTextID; visible: true }
        },

        State
        {
            name: "neutralAuto"
            when: rootID.state === SDUGUITypes.SoftkeyState.AutoNeutral
            PropertyChanges { target: stateTextID; text: "N" }
            PropertyChanges { target: autoTextID; visible: true }
        },

        State
        {
            name: "autoNeutralToAutoDrive"
            when: rootID.state === SDUGUITypes.SoftkeyState.AutoNeutralToAutoDrive
            PropertyChanges { target: stateTextID; text: "N" }
            PropertyChanges { target: arrowImageID; visible: true }
            PropertyChanges { target: toTextID; text: "D" }
            PropertyChanges { target: toPulseAnimationID; running: true }
            PropertyChanges { target: autoTextID; visible: true }
        },

        State
        {
            name: "autoDriveToAutoNeutral"
            when: rootID.state === SDUGUITypes.SoftkeyState.AutoDriveToAutoNeutral
            PropertyChanges { target: stateTextID; text: "D" }
            PropertyChanges { target: arrowImageID; visible: true }
            PropertyChanges { target: toTextID; text: "N" }
            PropertyChanges { target: toPulseAnimationID; running: true }
            PropertyChanges { target: autoTextID; visible: true }
        },

        State
        {
            name: "autoDriveToNeutral"
            when: rootID.state === SDUGUITypes.SoftkeyState.AutoDriveToNeutral
            PropertyChanges { target: stateTextID; text: "D" }
            PropertyChanges { target: arrowImageID; visible: true }
            PropertyChanges { target: toTextID; text: "N" }
            PropertyChanges { target: toPulseAnimationID; running: true }
            PropertyChanges { target: autoTextID; visible: true }
        },

        State
        {
            name: "back"
            when: rootID.state === SDUGUITypes.SoftkeyState.Back
            PropertyChanges { target: stateImageID; source: Images.path + "SoftkeyBack.svg" }
        },

        State
        {
            name: "backToHomeScreen"
            when: rootID.state === SDUGUITypes.SoftkeyState.BackToHomeScreen
            PropertyChanges { target: stateImageID; source: Images.path + "SoftkeyBack.svg" }
        },

        State
        {
            name: "engineIdleAdjustment"
            when: rootID.state === SDUGUITypes.SoftkeyState.EngineIdleAdjustment
            PropertyChanges { target: stateImageID; source: Images.path + "SoftkeyEngineAdjustments.svg" }
        },

        State
        {
            name: "enterBackupControlConfirmation"
            when: rootID.state === SDUGUITypes.SoftkeyState.EnterBackupControlConfirmation
            PropertyChanges { target: stateImageID; source: Images.path + "Backup.svg" }
        },

        State
        {
            name: "backupUnavailable"
            when: rootID.state === SDUGUITypes.SoftkeyState.BackupUnavailable
            PropertyChanges { target: stateImageID; source: Images.path + "BackupUnavailable.svg" }
        },

        State
        {
            name: "backupControlSteeringDec"
            when: rootID.state === SDUGUITypes.SoftkeyState.BackupControlSteeringDec
            PropertyChanges { target: stateImageID; source: Images.path + "LeftArrow.svg" }
        },

        State
        {
            name: "backupControlSteeringInc"
            when: rootID.state === SDUGUITypes.SoftkeyState.BackupControlSteeringInc
            PropertyChanges { target: stateImageID; source: Images.path + "RightArrow.svg" }
        },

        State
        {
            name: "backupControlToGearboxSelect"
            when: rootID.state === SDUGUITypes.SoftkeyState.BackupControlToGearboxSelect
            PropertyChanges { target: stateImageID; source: Images.path + "ToGearboxControl.svg" }
        },

        State
        {
            name: "backupControlToGearboxNVISSelect"
            when: rootID.state === SDUGUITypes.SoftkeyState.BackupControlToGearboxNVISSelect
            PropertyChanges { target: stateImageID; source: Images.path + "ToGearboxNVISControl.svg" }
        },

        State
        {
            name: "backupControlSwitchToRevControl"
            when: rootID.state === SDUGUITypes.SoftkeyState.BackupControlSwitchToRevControl
            PropertyChanges { target: stateImageID; source: Images.path + "ForwardREV.svg" }
        },

        State
        {
            name: "backupControlSwitchToRPMControl"
            when: rootID.state === SDUGUITypes.SoftkeyState.BackupControlSwitchToRPMControl
            PropertyChanges { target: stateImageID; source: Images.path + "ForwardRPM.svg" }
        },

        State
        {
            name: "backupControlToHelpScreen"
            when: rootID.state === SDUGUITypes.SoftkeyState.BackupControlToHelpScreen
            PropertyChanges { target: stateImageID; source: Images.path + "Help.svg" }
        },

        State
        {
            name: "backupControlExitToHomeScreen"
            when: rootID.state === SDUGUITypes.SoftkeyState.BackupControlExitToHomeScreen
            PropertyChanges { target: stateImageID; source: Images.path + "Exit.svg" }
        },

        State
        {
            name: "threeAxisGainAdjustment"
            when: rootID.state === SDUGUITypes.SoftkeyState.ThreeAxisGainAdjustment
            PropertyChanges { target: stateImageID; source: Images.path + "BoatIcon.svg" }
        },

        State
        {
            name: "nightVisionModeAdjustment"
            when: rootID.state === SDUGUITypes.SoftkeyState.NightVisionModeAdjustment
            PropertyChanges { target: stateImageID; source: Images.path + "NightVisionGoogles.svg" }
        },

        State
        {
            name: "hybridAutomaticActive"
            when: rootID.state === SDUGUITypes.SoftkeyState.HybridAutomaticActive
            PropertyChanges { target: stateTextID; text: "Auto" }
        },

        State
        {
            name: "hybridAutomaticInactive"
            when: rootID.state === SDUGUITypes.SoftkeyState.HybridAutomaticInactive
            PropertyChanges { target: stateTextID; text: "Auto"; opacity: 0.5 }
        },

        State
        {
            name: "hybridVesselInformation"
            when: rootID.state === SDUGUITypes.SoftkeyState.HybridVesselInformation
            PropertyChanges { target: stateImageID; source: Images.path + "SoftkeyHybridVesselInformation.svg" }
        },

        State
        {
            name: "hybridElectricMachineInformation"
            when: rootID.state === SDUGUITypes.SoftkeyState.HybridElectricMachineInformation
            PropertyChanges { target: stateImageID; source: Images.path + "SoftkeyHybridElectricMachineInformation.svg" }
        },

        State
        {
            name: "hybridBatteryInformation"
            when: rootID.state === SDUGUITypes.SoftkeyState.HybridBatteryInformation
            PropertyChanges { target: stateImageID; source: Images.path + "SoftkeyHybridBatteryInformation.svg" }
        },

        State
        {
            name: "hybridTemperatureInformation"
            when: rootID.state === SDUGUITypes.SoftkeyState.HybridTemperatureInformation
            PropertyChanges { target: stateImageID; source: Images.path + "SoftkeyHybridTemperatureInformation.svg" }
        },

        State
        {
            name: "hybridSafetyInformation"
            when: rootID.state === SDUGUITypes.SoftkeyState.HybridSafetyInformation
            PropertyChanges { target: stateImageID; source: Images.path + "SoftkeyHybridSafetyInformation.svg" }
        },

        State
        {
            name: "hybridElectricMachineTemperatureInformation"
            when: rootID.state === SDUGUITypes.SoftkeyState.HybridElectricMachineTemperatureInformation
            PropertyChanges { target: stateImageID; source: Images.path + "SoftkeyHybridElectricMachineTemperatureInformation.svg" }
        },

        State
        {
            name: "hybridBatteryTemperatureInformation"
            when: rootID.state === SDUGUITypes.SoftkeyState.HybridBatteryTemperatureInformation
            PropertyChanges { target: stateImageID; source: Images.path + "SoftkeyHybridBatteryTemperatureInformation.svg" }
        },

        State
        {
            name: "toShoreChargingScreen"
            when: rootID.state === SDUGUITypes.SoftkeyState.ShoreChargingScreen
            PropertyChanges { target: stateImageID; source: Images.path + "ToShoreCharging.svg" }
        }

    ]

}
