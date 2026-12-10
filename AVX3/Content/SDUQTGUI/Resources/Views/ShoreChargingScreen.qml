import QtQuick 2.5
import QtQuick.Controls 2.2
import SDUGUITypes 1.0
import "../CustomStyles"
import "../Components"

Rectangle {
    property QtObject batteryStatusViewModel
    property QtObject shoreChargingViewModel
    property list<QtObject> batteryStatusViewModelList

    readonly property int valueWidth: 60
    readonly property int labelWidth: 200
    property bool isPortChargingStatusVisible : batteryStatusViewModelList[0].shoreChargingState !== SDUGUITypes.ShoreChargingState.PlugNotConnected &&
                                                batteryStatusViewModelList[0].shoreChargingState !== SDUGUITypes.ShoreChargingState.NotFitted

    property bool isStbdChargingStatusVisible : batteryStatusViewModelList[1].shoreChargingState !== SDUGUITypes.ShoreChargingState.PlugNotConnected &&
                                                batteryStatusViewModelList[1].shoreChargingState !== SDUGUITypes.ShoreChargingState.NotFitted

    id: rootID
    anchors.fill: parent
    color: Colours.menuDarkBlue

    TitleText
    {
        id: titleTextID
        text: "Shore Charging"
        font.pointSize: 16
    }
    Rectangle
    {
        id: chargingStatusBackground0ID
        // PENDING - This rectangle is needed as the ChargingStatusIndicator
        // is designed with a black background in mind, and needs to be that way for the home screen
        // (the background colour is fixed by the colour of the svg mask)
        // If needed, we could make a variant of it, or do something smarter but once the
        // SDU redesign happens all these screens willbe black anyway, so this is a temporary workaround,
        // which looks OK IMO.
        color: Colours.black
        visible: isPortChargingStatusVisible
        height: 50
        width: 40
        radius: 5
        anchors.verticalCenter: titleTextID.verticalCenter
        anchors.left: titleTextID.right
        anchors.leftMargin: 42
        ChargingStatusIndicator
        {
            shoreChargingState: batteryStatusViewModelList[0].shoreChargingState
            // These Charging Status Indicators only ever show the Shore Charging States, so we don't check the powerSupplyStatus here at all.
            // If the shore charging state is PlugNotConnected or NotFitted, they will not be visible.
            powerSupplyStatus: SDUGUITypes.PowerSupplyStatus.ShoreCharging
            anchors.centerIn: parent
            width: 22
            height: 45
        }
    }
    Rectangle
    {
        // PENDING - This rectangle is needed as the ChargingStatusIndicator
        // is designed with a black background in mind, and needs to be that way for the home screen
        // (the background colour is fixed by the colour of the svg mask)
        // If needed, we could make a variant of it, or do something smarter but once the
        // SDU redesign happens all these screens willbe black anyway, so this is a temporary workaround,
        // which looks OK IMO.
        color: Colours.black
        visible: isStbdChargingStatusVisible
        height: 50
        width: 40
        radius: 5

        anchors.verticalCenter: titleTextID.verticalCenter
        anchors.right: rootID.right
        anchors.rightMargin: 55

        ChargingStatusIndicator
        {
            shoreChargingState: batteryStatusViewModelList[1].shoreChargingState
            // These Charging Status Indicators only ever show the Shore Charging States, so we don't check the powerSupplyStatus here at all.
            // If the shore charging state is PlugNotConnected or NotFitted, they will not be visible.
            powerSupplyStatus: SDUGUITypes.PowerSupplyStatus.ShoreCharging
            anchors.centerIn: parent
            width: 22
            height: 45
        }
    }

    Item
    {
        anchors.top: titleTextID.bottom
        anchors.left: rootID.left
        anchors.right: rootID.right
        anchors.bottom: buttonID.top

        Column
        {
            id: feedbackID
            anchors.centerIn: parent
            spacing: 3

            Row
            {
                StandardText
                {
                    horizontalAlignment: Text.AlignLeft
                    text: "Time to Full Charge"
                    width: labelWidth
                }

                StandardText
                {
                    text: batteryStatusViewModel.timeToFull
                }
            }

            Row
            {
                StandardText
                {
                    horizontalAlignment: Text.AlignLeft
                    text: "SOC, %"
                    width: labelWidth
                }

                ValueLabel
                {
                    horizontalAlignment: Text.AlignLeft
                    width: valueWidth
                    value: batteryStatusViewModelList[0].chargePercentage
                    min: 0
                    max: 100
                }

                ValueLabel
                {
                    horizontalAlignment: Text.AlignLeft
                    width: valueWidth
                    value: batteryStatusViewModelList[1].chargePercentage
                    min: 0
                    max: 100
                    visible: batteryStatusViewModelList[1].isFitted
                }
            }


            Row
            {
                StandardText
                {
                    horizontalAlignment: Text.AlignLeft
                    text: "Power, kW"
                    width: labelWidth
                }

                ValueLabel
                {
                    horizontalAlignment: Text.AlignLeft
                    width: valueWidth
                    value: shoreChargingViewModel.power[0]
                    // Note: Range is based on the range of the Power, Ultra High Bipolar type
                    min: -32750
                    max: 32750
                }

                ValueLabel
                {
                    horizontalAlignment: Text.AlignLeft
                    width: valueWidth
                    value: shoreChargingViewModel.power[1]
                    // Note: Range is based on the range of the Power, Ultra High Bipolar type
                    min: -32750
                    max: 32750
                    visible: ( ( -32750 <= value ) && ( value <= 32750 ) )
                }
            }
        }
    }

    Button
    {
        id: buttonID
        anchors.bottom: rootID.bottom
        anchors.bottomMargin: 10
        anchors.horizontalCenter: rootID.horizontalCenter
        text: shoreChargingViewModel.buttonText
        enabled: shoreChargingViewModel.buttonIsAvailable
    }
}
