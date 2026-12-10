import QtQuick 2.5
import SDUGUITypes 1.0
import "../CustomStyles"

Item
{
    id: rootID

    property QtObject batteryStatusViewModel
    readonly property int batteryWidth: 60
    readonly property int batteryHeight: 72
    property bool isDischarging: batteryStatusViewModel.batteryStatus === SDUGUITypes.BatteryStatus.Discharging
    property bool isConnected: ( batteryStatusViewModel.batteryStatus === SDUGUITypes.BatteryStatus.Discharging ||
                                 batteryStatusViewModel.batteryStatus === SDUGUITypes.BatteryStatus.Charging )
    width: 70

    ChargingStatusIndicator
    {
        id: chargeStatusID
        shoreChargingState: batteryStatusViewModel.shoreChargingState
        powerSupplyStatus: batteryStatusViewModel.powerSupplyStatus
        anchors.bottom: energyFlowDirectionID.top
        anchors.horizontalCenter: batteryID.horizontalCenter
        anchors.bottomMargin: isDischarging ? 10 : 8
        color: Colours.transparent
        visible: isConnected && !isDischarging

    }

    ColouredImage
    {
        id: energyFlowDirectionID
        width: 12
        height: 14
        anchors.bottom: batteryID.top
        anchors.bottomMargin: 8
        anchors.horizontalCenter: batteryID.horizontalCenter
        source: Images.path + "PowerFlowArrow.svg"
        visible: isConnected
        color: Colours.transparent
        // Value of origin.y is height/2
        transform: Scale{ origin.y: 7 ; yScale: isDischarging ? -1 : 1  }
    }

    Battery
    {
        id: batteryID
        anchors.bottom: rootID.bottom
        anchors.horizontalCenter: rootID.horizontalCenter
        height: rootID.batteryHeight
        width: rootID.batteryWidth
        batteryStatusViewModel: rootID.batteryStatusViewModel
        isBatteryConnected: isConnected
    }

    ValueLabel
    {
        id: chargePercentageID
        anchors.bottom: chargeEnergyID.top
        anchors.horizontalCenter: chargeEnergyID.horizontalCenter
        value: batteryStatusViewModel.chargePercentage
        min: 0
        max: 100
        format: "%1%"
    }

    ValueLabel
    {
        id: chargeEnergyID
        anchors.left: batteryID.right
        anchors.bottom: rootID.bottom
        visible: isConnected
        value: Math.abs( batteryStatusViewModel.dischargePower )
        format: "%1 kW"
        min: 0
        max: 32750
    }
}
