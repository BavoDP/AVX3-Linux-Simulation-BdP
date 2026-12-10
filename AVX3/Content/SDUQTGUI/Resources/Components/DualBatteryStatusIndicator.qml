import QtQuick 2.5
import SDUGUITypes 1.0
import "../CustomStyles"

Item
{
    id: rootID

    property QtObject portBatteryStatusViewModel
    property QtObject stbdBatteryStatusViewModel

    readonly property int batteryWidth: 50
    readonly property int batteryHeight: 60
    readonly property int batterySpacing: 20

    property bool isPortBatteryDischarging: portBatteryStatusViewModel.batteryStatus === SDUGUITypes.BatteryStatus.Discharging
    property bool isStbdBatteryDischarging: stbdBatteryStatusViewModel.batteryStatus === SDUGUITypes.BatteryStatus.Discharging
    property bool isPortBatteryConnected: ( portBatteryStatusViewModel.batteryStatus === SDUGUITypes.BatteryStatus.Discharging ) ||
                                          ( portBatteryStatusViewModel.batteryStatus === SDUGUITypes.BatteryStatus.Charging )
    property bool isStbdBatteryConnected: ( stbdBatteryStatusViewModel.batteryStatus === SDUGUITypes.BatteryStatus.Discharging ) ||
                                          ( stbdBatteryStatusViewModel.batteryStatus === SDUGUITypes.BatteryStatus.Charging )

    width: batteryWidth * 2 + batterySpacing

    ChargingStatusIndicator
    {
        id: portChargeStatusID
        shoreChargingState: portBatteryStatusViewModel.shoreChargingState
        powerSupplyStatus: portBatteryStatusViewModel.powerSupplyStatus
        anchors.bottom: portEnergyFlowDirectionID.top
        anchors.horizontalCenter: portBatteryID.horizontalCenter
        anchors.bottomMargin: isPortBatteryDischarging ? 10 : 8
        color: Colours.transparent
        visible: isPortBatteryConnected && !isPortBatteryDischarging
    }

    ColouredImage
    {
        id: portEnergyFlowDirectionID
        width: 12
        height: 14
        anchors.bottom: portBatteryID.top
        anchors.bottomMargin: 8
        anchors.horizontalCenter: portBatteryID.horizontalCenter
        source: Images.path + "PowerFlowArrow.svg"
        visible: isPortBatteryConnected
        color: Colours.transparent
        // Value of origin.y is height/2
        transform: Scale{ origin.y: 7 ; yScale: isPortBatteryDischarging ? -1 : 1  }
    }

    Battery
    {
        id: portBatteryID
        anchors.bottom: portChargePercentageID.top
        height: rootID.batteryHeight
        width: rootID.batteryWidth
        anchors.bottomMargin: 5
        batteryStatusViewModel: rootID.portBatteryStatusViewModel
        isBatteryConnected: isPortBatteryConnected
    }

    ValueLabel
    {
        id: portChargePercentageID
        anchors.bottom: portChargeEnergyID.top
        anchors.horizontalCenter: portBatteryID.horizontalCenter
        value: portBatteryStatusViewModel.chargePercentage
        min: 0
        max: 100
        format: "%1"
    }

    ValueLabel
    {
        id: portChargeEnergyID
        anchors.horizontalCenter: portBatteryID.horizontalCenter
        anchors.bottom: rootID.bottom
        value: isPortBatteryConnected ? Math.abs( portBatteryStatusViewModel.dischargePower ) : -1
        format: "%1"
        min: 0
        max: 32750
    }

    StandardText
    {
        id: percentageLabelID
        anchors.bottom: portChargePercentageID.bottom
        // Anchor to rootID to avoid twitching when the feedback values change
        anchors.horizontalCenter: rootID.horizontalCenter
        text: "%"
    }

    StandardText
    {
        id: energyLabelID
        anchors.bottom: rootID.bottom
        // Anchor to rootID to avoid twitching when the feedback values change
        anchors.horizontalCenter: rootID.horizontalCenter
        text: "kW"
    }

    ChargingStatusIndicator
    {
        id: stbdChargeStatusID
        shoreChargingState: stbdBatteryStatusViewModel.shoreChargingState
        powerSupplyStatus: stbdBatteryStatusViewModel.powerSupplyStatus
        anchors.bottom: stbdEnergyFlowDirectionID.top
        anchors.horizontalCenter: stbdBatteryID.horizontalCenter
        anchors.bottomMargin: isStbdBatteryDischarging ? 10 : 8
        color: Colours.transparent
        visible: isStbdBatteryConnected && !isStbdBatteryDischarging
    }

    ColouredImage
    {
        id: stbdEnergyFlowDirectionID
        width: 12
        height: 14
        anchors.bottom: stbdBatteryID.top
        anchors.bottomMargin: 8
        anchors.horizontalCenter: stbdBatteryID.horizontalCenter
        source: Images.path + "PowerFlowArrow.svg"
        visible: isStbdBatteryConnected
        color: Colours.transparent
        // Value of origin.y is height/2
        transform: Scale{ origin.y: 7 ; yScale: isStbdBatteryDischarging ? -1 : 1  }
    }

    Battery
    {
        id: stbdBatteryID
        height: rootID.batteryHeight
        width: rootID.batteryWidth
        anchors.left: portBatteryID.right
        anchors.leftMargin: rootID.batterySpacing
        anchors.bottom: stbdChargePercentageID.top
        anchors.bottomMargin: 5
        batteryStatusViewModel: rootID.stbdBatteryStatusViewModel
        isBatteryConnected: isStbdBatteryConnected
    }

    ValueLabel
    {
        id: stbdChargePercentageID
        anchors.bottom: stbdChargeEnergyID.top
        anchors.horizontalCenter: stbdBatteryID.horizontalCenter
        value: stbdBatteryStatusViewModel.chargePercentage
        min: 0
        max: 100
        format: "%1 "
    }

    ValueLabel
    {
        id: stbdChargeEnergyID
        anchors.horizontalCenter: stbdBatteryID.horizontalCenter
        anchors.bottom: rootID.bottom
        value: isStbdBatteryConnected ? Math.abs( stbdBatteryStatusViewModel.dischargePower ) : -1
        format: "%1 "
        min: 0
        max: 32750
    }

}
