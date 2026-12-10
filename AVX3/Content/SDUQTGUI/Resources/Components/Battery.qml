import QtQuick 2.5
import SDUGUITypes 1.0
import "../CustomStyles"

Item
{
    id: rootID

    property QtObject batteryStatusViewModel
    property bool isBatteryConnected: true

    // Calculate proportions for different battery sizes
    property real widthProportion: 0.46
    property real bottomMarginProportion: width < 20 ? 0.08 : 0.08
    property int chargePercentageIsValid: ( ( 0 <= batteryStatusViewModel.chargePercentage ) &&
                                            ( batteryStatusViewModel.chargePercentage <= 100 ) )

    Image
    {
        id: imageID
        anchors.fill: parent
        source: isBatteryConnected ? Images.path + "BatteryIconOutlineOnline.svg" : Images.path + "BatteryIconOutlineOffline.svg"
        fillMode: Image.PreserveAspectFit
        mipmap: true
    }

    Rectangle
    {
        id: innerID
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.bottom: imageID.bottom
        anchors.bottomMargin: imageID.height * bottomMarginProportion
        width: parent.width * widthProportion
        // Don't let the height go all the way to 0. Even at 0% ensure there's a thin (3px) line left.
        height: chargePercentageIsValid ? Math.max( ( parent.height - ( 0.2 * imageID.height ) ) * ( batteryStatusViewModel.chargePercentage / 100.0 ), 3 ) : 0
        radius: width < 20 ? 1 : 2
        color: Colours.grey

        Behavior on height
        {
            SmoothMovementAnimation {}
        }

        states:
        [
            State
            {
                name: "High"
                when: batteryStatusViewModel.chargeLevel === SDUGUITypes.BatteryCharge.High
                PropertyChanges
                {
                    target: innerID
                    color: isBatteryConnected ? Colours.hybridGreen : Colours.hybridOfflineGreen
                }
            },

            State
            {
                name: "Medium"
                when: batteryStatusViewModel.chargeLevel === SDUGUITypes.BatteryCharge.Medium
                PropertyChanges
                {
                    target: innerID
                    color: isBatteryConnected ? Colours.hybridOrange : Colours.hybridOfflineOrange
                }
            },

            State
            {
                name: "Low"
                when: batteryStatusViewModel.chargeLevel === SDUGUITypes.BatteryCharge.Low
                PropertyChanges
                {
                    target: innerID
                    color: isBatteryConnected ? Colours.hybridRed :  Colours.hybridOfflineRed
                }
            }
        ]
    }

    Rectangle
    {
        // This rectangular is to create a flat surface on inner filling of the battery
        // - except when at 100%, where we want all corners to be rounded
        visible: rootID.chargePercentageIsValid &&
                 batteryStatusViewModel.chargePercentage != 100
        color: innerID.color
        anchors.horizontalCenter: imageID.horizontalCenter
        width: innerID.width
        height: innerID.radius
        anchors.top: innerID.top
    }

}
