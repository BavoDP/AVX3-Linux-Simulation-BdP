import QtQuick 2.5
import "../CustomStyles"


Rectangle
{
    id: rootID

    property color innerColor
    property int barValue: 0
    property int value: 0
    property bool highlightBorder: false
    property bool showRedBorder: false
    property bool showOrangeBorder: false

    readonly property bool valueIsValid: ( value >= 0 && value <= 100 )

    height: 100
    width: 25
    // Red takes priority
    border.color: showRedBorder
                  ? Colours.red
                    : showOrangeBorder
                    ? Colours.darkOrange
                  // Default colour
                  : Colours.lightGrey
    border.width: 2
    color: Colours.transparent
    // Setting radius like this means there will be an inner radius on the outer rectangle
    // matching the radius of the inner rectangle :)
    radius: border.width + innerID.radius

    readonly property int barCenter: ( height - ( border.width * 2 ) ) * barValue / 100
    readonly property int innerHeight: ( height - border.width - barCenter  )
    readonly property int innerWidth: ( width - ( border.width * 2 ) )

    Rectangle
    {
        id: innerID
        readonly property int value: valueIsValid ? rootID.value : 0
        anchors.horizontalCenter: rootID.horizontalCenter
        anchors.bottom: barID.verticalCenter
        width: rootID.innerWidth
        height: ( rootID.innerHeight * value ) / 100
        radius: 1
        color: rootID.innerColor
        Behavior on height
        {
            SmoothMovementAnimation {}
        }
    }

    Rectangle
    {
        id: belowBarID
        anchors.horizontalCenter: rootID.horizontalCenter
        anchors.bottom: rootID.bottom
        anchors.bottomMargin: ( rootID.border.width )
        anchors.top: barID.verticalCenter
        width: rootID.innerWidth
        color: rootID.innerColor
        radius: innerID.radius
        visible: valueIsValid
    }

    Rectangle
    {
        id: barID
        anchors.horizontalCenter: rootID.horizontalCenter
        anchors.bottom: rootID.bottom
        anchors.bottomMargin: rootID.barCenter - ( height / 2 )
        width: rootID.innerWidth
        height: rootID.border.width
        color: rootID.border.color
    }

    Rectangle
    {
        id: borderSelectID
        anchors.horizontalCenter: rootID.horizontalCenter
        anchors.verticalCenter: rootID.verticalCenter
        border.color: rootID.border.color
        // Line thickness
        border.width: 4
        // Sized to fit the root border
        width: rootID.width + borderSelectID.border.width
        height: rootID.height + borderSelectID.border.width
        radius: 2

        color: Colours.transparent
        visible: highlightBorder
    }
}
