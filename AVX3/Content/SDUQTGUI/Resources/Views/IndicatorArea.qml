import QtQuick 2.5
import "../CustomStyles"
import "../Components"
import SDUGUITypes 1.0

Item
{
    id: rootID
    property QtObject indicatorAreaViewModel
    property QtObject batteryStatusViewModel
    property QtObject shoreChargingViewModel

    readonly property int iconWidth: 32
    property int colourBarWidth: 15
    property int textAreaHeight: batteryStatusViewModel.isFitted ? 30 : 45
    property int seperatorHeight: 2
    property int rowSpacing: 3
    property int batteryWidth: 18
    property int batteryHeight: 24

    // ControlItem area can display up to 3 icons. InputType, LockState, and JETfighter.
    // Depending on vessel configuration, it can display 1, 2, or 3 icons. At the very least InputType icon is always present.
    // It uses a single row to display 2-icons and second row for the third icon.
    //
    // A Lockable and Fire Fighting vessel will display 3 icons. JETfighter is shown in 2nd row.
    readonly property bool showSecondRowControlIcons: ( indicatorAreaViewModel.lockState !== SDUGUITypes.LockState.NotLockable &&
                                                        indicatorAreaViewModel.jetFighterStatus !== SDUGUITypes.JETfighterStatus.NotFitted )

    Component
    {
        id: seperatorComponentID
        Rectangle
        {
            anchors.left: parent.left
            anchors.leftMargin: 10
            width: rootID.width - ( anchors.leftMargin * 2 ) - colourBarWidth
            height: seperatorHeight
            color: Colours.lightBlue
            radius: 1
        }
    }

    Column
    {
        id: indicatorColumnID
        anchors.top: rootID.top
        anchors.left: rootID.left
        anchors.right: rootID.right
        spacing: rowSpacing - seperatorHeight

        Item
        {
            id: alarmItemID
            anchors.left: indicatorColumnID.left
            anchors.right: indicatorColumnID.right
            height: textAreaHeight

            Rectangle
            {
                id: alarmBackgroundColourID
                anchors.top: alarmItemID.top
                anchors.left: alarmItemID.left
                anchors.leftMargin: 2
                anchors.right: alarmColourBarID.left
                anchors.rightMargin: 2
                height: alarmItemID.height
                color: Colours.black
            }

            Rectangle
            {
                id: alarmColourBarID
                anchors.right: alarmItemID.right
                width: colourBarWidth
                height: alarmItemID.height
                radius: 1
            }

            IndicationText
            {
                id: alarmTextID
                anchors.left: alarmItemID.left
                anchors.right: alarmColourBarID.left
                anchors.verticalCenter: alarmItemID.verticalCenter
            }

            states:
            [
                State
                {
                    name: "showSystem"
                    when: indicatorAreaViewModel.showAlarm === 0
                    PropertyChanges { target: alarmTextID; text: "System" }
                    PropertyChanges { target: alarmColourBarID; color: Colours.indicatorAreaGreen }
                    PropertyChanges { target: alarmBackgroundColourID; color: Colours.black }
                    PropertyChanges { target: separatorAlarmItemID.item; color: Colours.lightBlue }
                },

                State
                {
                    name: "showAlarm"
                    when: indicatorAreaViewModel.showAlarm === 1
                    PropertyChanges { target: alarmTextID; text: "Alarm"; color: Colours.indicatorAlarmText }
                    PropertyChanges { target: alarmColourBarID; color: Colours.indicatorAlarmColourBarRed }
                    PropertyChanges { target: alarmBackgroundColourID; color: Colours.indicatorAlarmBackground }
                    PropertyChanges { target: separatorAlarmItemID.item; color: Colours.indicatorSeparatorLightBlue }
                },

                State
                {
                    name: "showWarning"
                    when: indicatorAreaViewModel.showAlarm === 2
                    PropertyChanges { target: alarmTextID; text: "Warning"; color: Colours.indicatorAlarmText }
                    PropertyChanges { target: alarmColourBarID; color: Colours.indicatorAlarmColourBarOrange }
                    PropertyChanges { target: alarmBackgroundColourID; color: Colours.indicatorAlarmBackground }
                    PropertyChanges { target: separatorAlarmItemID.item; color: Colours.indicatorSeparatorLightBlue }
                }
            ]
        }

        Loader
        {
            id: separatorAlarmItemID
            sourceComponent: seperatorComponentID
        }

        Item
        {
            id: propulsionItemID
            anchors.left: indicatorColumnID.left
            anchors.right: indicatorColumnID.right
            height: textAreaHeight

            Rectangle
            {
                id: propulsionBackgroundColourID
                anchors.top: propulsionItemID.top
                anchors.left: propulsionItemID.left
                anchors.leftMargin: 2
                anchors.right: propulsionColourBarID.left
                anchors.rightMargin: 2
                height: propulsionItemID.height
                color: Colours.black
            }

            Rectangle
            {
                id: propulsionColourBarID
                anchors.right: propulsionItemID.right
                width: colourBarWidth
                height: propulsionItemID.height
                radius: 1
                // Default colour when none of the below State conditions are satisfied:
                color: Colours.indicatorAreaGreen
            }


            // This cannot be replaced by the PrimeMoverIcon Component:
            // The "Indicator" version of the icon here for NVIS is defined to be black, so that it correctly
            // contrasts with the indicatorAlarmBackground colour.
            Image
            {
                id: propulsionImageID
                anchors.right: propulsionColourBarID.left
                anchors.rightMargin: 5
                anchors.verticalCenter: propulsionItemID.verticalCenter
                source: Images.path + "LowRPMIndicator.svg"
                width: indicatorAreaViewModel.showThrottleShutdown === 1 ? rootID.iconWidth : 0
                fillMode: Image.PreserveAspectFit
                Behavior on width
                {
                    FadeInOutAnimation { targetID: propulsionImageID; duration: 100 }
                }
            }

            IndicationText
            {
                id: propulsionTextID
                anchors.left: propulsionItemID.left
                anchors.right: propulsionImageID.left
                anchors.verticalCenter: propulsionItemID.verticalCenter
                // Default text when none of the below State conditions are satisfied:
                text: "Jet"
            }

            states:
            [
                // Listed in priority order as when multiple State conditions are satisfied Qt automatically chooses the first:
                State
                {
                    name: "showLocalControl"
                    when: indicatorAreaViewModel.showLocalControl === 1
                    PropertyChanges { target: propulsionTextID; text: "LC"; color: Colours.indicatorAlarmText }
                    PropertyChanges { target: propulsionColourBarID; color: Colours.indicatorAlarmColourBarRed }
                    PropertyChanges { target: propulsionBackgroundColourID; color: Colours.indicatorAlarmBackground }
                    PropertyChanges { target: separatorPropulsionItemID.item; color: Colours.indicatorSeparatorLightBlue }
                },

                State
                {
                    name: "showBackupControl"
                    when: indicatorAreaViewModel.showBackupControl === 1
                    PropertyChanges { target: propulsionTextID; text: "BU"; color: Colours.indicatorAlarmText }
                    PropertyChanges { target: propulsionColourBarID; color: Colours.indicatorAlarmColourBarRed }
                    PropertyChanges { target: propulsionBackgroundColourID; color: Colours.indicatorAlarmBackground }
                    PropertyChanges { target: separatorPropulsionItemID.item; color: Colours.indicatorSeparatorLightBlue }
                },

                State
                {
                    name: "showEmergencyDisengage"
                    when: { indicatorAreaViewModel.showEmergencyDisengage === 1 }
                    PropertyChanges { target: propulsionTextID; text: "ED"; color: Colours.indicatorAlarmText }
                    PropertyChanges { target: propulsionColourBarID; color: Colours.indicatorAlarmColourBarOrange }
                    PropertyChanges { target: propulsionBackgroundColourID; color: Colours.indicatorAlarmBackground }
                    PropertyChanges { target: separatorPropulsionItemID.item; color: Colours.indicatorSeparatorLightBlue }
                },

                State
                {
                    name: "showDirectPropulsion"
                    when: { indicatorAreaViewModel.directPropulsionPriority !== 0 }
                    PropertyChanges { target: propulsionTextID; text: "DP" + indicatorAreaViewModel.directPropulsionPriority; color: Colours.indicatorAlarmText }
                    PropertyChanges { target: propulsionColourBarID; color: Colours.indicatorAlarmColourBarOrange }
                    PropertyChanges { target: propulsionBackgroundColourID; color: Colours.indicatorAlarmBackground }
                    PropertyChanges { target: separatorPropulsionItemID.item; color: Colours.indicatorSeparatorLightBlue }
                },

                State
                {
                    name: "showThrottleShutdown"
                    when: indicatorAreaViewModel.showThrottleShutdown === 1
                    PropertyChanges { target: propulsionTextID; text: ""; color: Colours.indicatorAlarmText }
                    PropertyChanges { target: propulsionColourBarID; color: Colours.indicatorAlarmColourBarOrange }
                    PropertyChanges { target: propulsionBackgroundColourID; color: Colours.indicatorAlarmBackground }
                    PropertyChanges { target: separatorPropulsionItemID.item; color: Colours.indicatorSeparatorLightBlue }
                }

                // FiFi active does not change the text or bar colour
            ]
        }

        Loader
        {
            id: separatorPropulsionItemID
            sourceComponent: seperatorComponentID
        }

        Item
        {
            id: electricalSystemItemID
            anchors.left: indicatorColumnID.left
            anchors.right: indicatorColumnID.right
            height: textAreaHeight
            visible: rootID.batteryStatusViewModel.isFitted
            property bool shoreChargingHasFault: shoreChargingViewModel.lockState === SDUGUITypes.LockState.Error ||
                                                 shoreChargingViewModel.plugIsFaulty ||
                                                 batteryStatusViewModel.shoreChargingState === SDUGUITypes.ShoreChargingState.ChargingFault

            // We show the plug/lock/charge state icons when some form of charging is happening,
            // or the plug is connected, or there is a fault with the plug / lock / charger
            property bool showShoreChargingStatus: shoreChargingViewModel.plugIsConnected ||
                                                   shoreChargingHasFault

            property bool showBatteryStatus: ( batteryStatusViewModel.batteryStatus !== SDUGUITypes.BatteryStatus.Unknown ) &&
                                             !showShoreChargingStatus

            property bool batteryIsConnected: ( batteryStatusViewModel.batteryStatus === SDUGUITypes.BatteryStatus.Discharging ) ||
                                              ( batteryStatusViewModel.batteryStatus === SDUGUITypes.BatteryStatus.Charging )

            Rectangle
            {
                id: electricalSystemColourBarID
                anchors.right: electricalSystemItemID.right
                width: colourBarWidth
                height: electricalSystemItemID.height
                color: Colours.grey
                radius: 1
            }

            Row
            {
                id: shoreChargingInformationID
                anchors.left: parent.left
                anchors.right: electricalSystemColourBarID.left
                anchors.top: parent.top
                anchors.bottom: parent.bottom
                visible: electricalSystemItemID.showShoreChargingStatus
                anchors.leftMargin: 8
                anchors.rightMargin: 8
                spacing: 2

                Item
                {
                    width: parent.width / 2
                    height : parent.height
                    ShoreChargingPlugStatusIndicator
                    {
                        id: shoreChargingPlugID
                        shoreChargingViewModel: rootID.shoreChargingViewModel
                        batteryStatusViewModel: rootID.batteryStatusViewModel
                        anchors.verticalCenter: parent.verticalCenter
                        anchors.bottomMargin: 2
                        width: parent.width
                        height: parent.height
                    }

                    ShoreChargingLockStatusIndicator
                    {
                        anchors.left: parent.left
                        anchors.leftMargin: 14
                        anchors.bottom: parent.bottom
                        lockState: shoreChargingViewModel.lockState
                        width: 9
                        height: 11
                    }
                }

                ChargingStatusIndicator
                {
                    shoreChargingState: rootID.batteryStatusViewModel.shoreChargingState
                    powerSupplyStatus: rootID.batteryStatusViewModel.powerSupplyStatus
                    anchors.verticalCenter: parent.verticalCenter
                    width: parent.width / 2
                    height: parent.height - 2
                }
            }

            IndicationText
            {
                id: batteryTextID
                visible: !electricalSystemItemID.showShoreChargingStatus && !electricalSystemItemID.showBatteryStatus
                anchors.left: parent.left
                anchors.right: electricalSystemColourBarID.left
                anchors.verticalCenter: shoreChargingInformationID.verticalCenter
                text: "Battery"
            }

            Item
            {
                id: batteryItemID
                anchors.left: parent.left
                anchors.right: electricalSystemColourBarID.left
                height: electricalSystemItemID.height
                width: electricalSystemItemID.width
                Row
                {
                    id: batteryInformationID
                    anchors.horizontalCenter: parent.horizontalCenter
                    anchors.top: parent.top
                    anchors.bottom: parent.bottom
                    visible: electricalSystemItemID.showBatteryStatus
                    spacing: 5

                    Battery
                    {
                        id: batteryIconID
                        width: batteryWidth
                        height: batteryHeight
                        anchors.bottom: parent.bottom
                        anchors.bottomMargin: 2
                        batteryStatusViewModel: rootID.batteryStatusViewModel
                        isBatteryConnected: electricalSystemItemID.batteryIsConnected
                    }

                    ValueLabel
                    {
                        id: valueLabel
                        anchors.verticalCenter: parent.verticalCenter
                        value: batteryStatusViewModel.chargePercentage
                        min: 0
                        max: 100
                        format: "%1%"
                    }
                }
            }

            states:
            [
                State
                {
                    name: "Unknown"
                    when: !electricalSystemItemID.showBatteryStatus && !electricalSystemItemID.showShoreChargingStatus
                    PropertyChanges { target: electricalSystemColourBarID; color: Colours.indicatorControlLightGrey  }
                },

                State
                {
                    name: "Fault"
                    when: batteryStatusViewModel.hasFault || electricalSystemItemID.shoreChargingHasFault
                    PropertyChanges { target: electricalSystemColourBarID; color: Colours.red }
                },

                State
                {
                    name: "OnlineAndNoFault"
                    when: electricalSystemItemID.batteryIsConnected
                    PropertyChanges { target: electricalSystemColourBarID; color: Colours.green }
                },

                State
                {
                    name: "Offline"
                    when: batteryStatusViewModel.batteryStatus === SDUGUITypes.BatteryStatus.Disconnected
                    PropertyChanges { target: electricalSystemColourBarID; color: Colours.hybridOffline }
                }
            ]
        }

        Loader
        {
            sourceComponent: seperatorComponentID
            visible: rootID.batteryStatusViewModel.isFitted
        }
    }

    // Column is closed and re opened here so that controlColourBarID has something to anchor to
    // It is also convenient because the spacing between the icons (below column) and text area
    // separators (above column) are different
    Column
    {
        id: iconsColumnID
        anchors.top: indicatorColumnID.bottom
        anchors.left: rootID.left
        anchors.right: controlColourBarID.left
        spacing: 5

        Row
        {
            id: controlIconsRowID
            anchors.horizontalCenter: parent.horizontalCenter
            spacing: 5

            Image
            {
                id: inputTypeImageID
                width: rootID.iconWidth
                fillMode: Image.PreserveAspectFit

                states:
                [
                    State
                    {
                        name: "unknown"
                        when: indicatorAreaViewModel.inControlInputType === SDUGUITypes.InputType.Unknown
                        // Show nothing
                    },

                    State
                    {
                        name: "wheel"
                        when: indicatorAreaViewModel.inControlInputType === SDUGUITypes.InputType.Wheel
                        PropertyChanges { target: inputTypeImageID; source: Images.path + "Wheel.svg" }
                    },

                    State
                    {
                        name: "ap"
                        when: indicatorAreaViewModel.inControlInputType === SDUGUITypes.InputType.ApEngaged
                        PropertyChanges { target: inputTypeImageID; source: Images.path + "AP.svg" }
                    },
                    State
                    {
                        name: "notAP"
                        when: indicatorAreaViewModel.inControlInputType === SDUGUITypes.InputType.ApDisengaged
                        PropertyChanges { target: inputTypeImageID; source: Images.path + "APNot.svg" }
                    },

                    State
                    {
                        name: "boat"
                        when: indicatorAreaViewModel.inControlInputType === SDUGUITypes.InputType.Boat
                        PropertyChanges { target: inputTypeImageID; source: Images.path + "BoatIcon.svg" }
                    },

                    State
                    {
                        name: "boatWithPulse"
                        when: indicatorAreaViewModel.inControlInputType === SDUGUITypes.InputType.BoatWithPulse
                        PropertyChanges { target: inputTypeImageID; source: Images.path + "BoatIconWithPulse.svg" }
                    },

                    State
                    {
                        name: "boatWithForwardArrow"
                        when: indicatorAreaViewModel.inControlInputType === SDUGUITypes.InputType.BoatWithForwardArrow
                        PropertyChanges { target: inputTypeImageID; source: Images.path + "BoatIconWithForwardArrow.svg" }
                    },

                    State
                    {
                        name: "boatWithArrow"
                        when: indicatorAreaViewModel.inControlInputType === SDUGUITypes.InputType.BoatWithArrow
                        PropertyChanges { target: inputTypeImageID; source: Images.path + "BoatIconWithArrow.svg" }
                    },

                    State
                    {
                        name: "anchor"
                        when: indicatorAreaViewModel.inControlInputType === SDUGUITypes.InputType.Anchor
                        PropertyChanges { target: inputTypeImageID; source: Images.path + "Anchor.svg" }
                    }
                ]
            }

            // This area shows the Locked/Unlocked icon when Vessel is lockable.
            // For nonlockable vessels, JETfighter status can be shown here.
            Image
            {
                id: lockStateOrFiFiImageID
                width: rootID.iconWidth
                fillMode: Image.PreserveAspectFit

                Behavior on opacity
                {
                    SmoothOpacityAnimator {}
                }

                SequentialAnimation
                {
                    id: lockStateOrFiFiAnimationID
                    loops: Animation.Infinite
                    running: false
                    OpacityAnimator { target: lockStateOrFiFiImageID; from: 0.0; to: 1.0; duration: 1000; easing.type: Easing.InOutQuad }
                    OpacityAnimator { target: lockStateOrFiFiImageID; from: 1.0; to: 0.0; duration: 1000; easing.type: Easing.InOutQuad }
                }

                states:
                [
                    // Listed in priority order when multiple State conditions are satisfied Qt automatically chooses the first:
                    State
                    {
                        name: "unlocked"
                        when: indicatorAreaViewModel.lockState === SDUGUITypes.LockState.Unlocked
                        PropertyChanges { target: lockStateOrFiFiImageID; source: Images.path + "LockOpen.svg" }
                    },

                    State
                    {
                        name: "locked"
                        when: indicatorAreaViewModel.lockState === SDUGUITypes.LockState.Locked
                        PropertyChanges { target: lockStateOrFiFiImageID; source: Images.path + "Lock.svg" }
                    },

                    // From this state down, the LockState is Notlockable. Hence, No need to check for LockState.
                    State
                    {
                        name: "notLockableAndFiFiIsInactive"
                        when: indicatorAreaViewModel.jetFighterStatus === SDUGUITypes.JETfighterStatus.Inactive
                        PropertyChanges { target: lockStateOrFiFiImageID; opacity: 0.37; source: Images.path + "JETfighter.svg" }
                    },

                    State
                    {
                        name: "notLockableAndFiFiIsActive"
                        when: indicatorAreaViewModel.jetFighterStatus === SDUGUITypes.JETfighterStatus.Active
                        PropertyChanges { target: lockStateOrFiFiImageID; opacity: 1.0; source: Images.path + "JETfighter.svg" }
                    },

                    State
                    {
                        name: "notLockableAndFiFiIsPriming"
                        when: indicatorAreaViewModel.jetFighterStatus === SDUGUITypes.JETfighterStatus.Priming
                        PropertyChanges { target: lockStateOrFiFiImageID; visible: true; source: Images.path + "JETfighter.svg" }
                        PropertyChanges { target: lockStateOrFiFiAnimationID; running: true; }
                    }
                ]
            }
        }

        Row
        {
            id: controlIconsSecondRowID
            anchors.horizontalCenter: parent.horizontalCenter
            height: rootID.showSecondRowControlIcons ? rootID.iconHeight : 0
            spacing: 5
            visible: rootID.showSecondRowControlIcons

            Image
            {
                id: fifiStatusImageID
                height: rootID.iconHeight
                width: rootID.iconWidth
                fillMode: Image.PreserveAspectFit
                source: Images.path + "JETfighter.svg"

                Behavior on opacity
                {
                    SmoothOpacityAnimator {}
                }

                SequentialAnimation
                {
                    id: fifiStatusAnimationID
                    loops: Animation.Infinite
                    running: false
                    OpacityAnimator { target: fifiStatusImageID; from: 0.0; to: 1.0; duration: 1000; easing.type: Easing.InOutQuad }
                    OpacityAnimator { target: fifiStatusImageID; from: 1.0; to: 0.0; duration: 1000; easing.type: Easing.InOutQuad }
                }

                states:
                [
                    State
                    {
                        name: "fifiNotFitted"
                        when: indicatorAreaViewModel.jetFighterStatus === SDUGUITypes.JETfighterStatus.NotFitted
                        PropertyChanges { target: fifiStatusImageID; visible: false; }
                    },

                    State
                    {
                        name: "fifiInactive"
                        when: indicatorAreaViewModel.jetFighterStatus === SDUGUITypes.JETfighterStatus.Inactive
                        PropertyChanges { target: fifiStatusImageID; opacity: 0.37; visible: true; }
                    },

                    State
                    {
                        name: "fifiActive"
                        when: indicatorAreaViewModel.jetFighterStatus === SDUGUITypes.JETfighterStatus.Active
                        PropertyChanges { target: fifiStatusImageID; opacity: 1.0; visible: true; }
                    },

                    State
                    {
                        name: "fifiPriming"
                        when: indicatorAreaViewModel.jetFighterStatus === SDUGUITypes.JETfighterStatus.Priming
                        PropertyChanges { target: fifiStatusImageID; visible: true; }
                        PropertyChanges { target: fifiStatusAnimationID; running: true; }
                    }
                ]
            }
        }

        states:
        [
            State
            {
                name: "hideSecondRowControlIcons"
                when: !rootID.showSecondRowControlIcons
                PropertyChanges { target: iconsColumnID; anchors.topMargin: 23 }
            },
            State
            {
                name: "showSecondRowControlIcons"
                when: rootID.showSecondRowControlIcons
                PropertyChanges { target: iconsColumnID; anchors.topMargin: 10 }
            }
        ]
    }

    IndicationText
    {
        id: controlSetTextID
        // Fills the remaining space underneath the iconsColumnID
        anchors.left: parent.left
        anchors.right: controlColourBarID.left
        anchors.top: iconsColumnID.bottom
        anchors.bottom: parent.bottom
        // Text may be 1 or 2 lines
        verticalAlignment: Text.AlignVCenter

        // Give it some thick margins so it will wrap
        // nicely with the 2 or 3 word control station names
        anchors.leftMargin: 5
        anchors.rightMargin: 5
    }

    Rectangle
    {
        id: controlColourBarID
        anchors.right: rootID.right
        anchors.top: indicatorColumnID.bottom
        anchors.topMargin: seperatorHeight
        anchors.bottom: parent.bottom

        width: colourBarWidth
        radius: 1

        states:
        [
            State
            {
                name: "inControl"
                when: indicatorAreaViewModel.showInControl === 1
                PropertyChanges { target: controlSetTextID; text: "In Control" }
                PropertyChanges { target: controlColourBarID; color: (indicatorAreaViewModel.lockState === SDUGUITypes.LockState.Locked) ? Colours.indicatorControlOrange : Colours.indicatorAreaGreen }
            },

            State
            {
                name: "notInControl"
                when: indicatorAreaViewModel.showInControl === 0
                PropertyChanges { target: controlSetTextID; text: indicatorAreaViewModel.inControlStationName }
                PropertyChanges { target: controlColourBarID; color: Colours.indicatorControlLightGrey }
            }
        ]
    }
}


