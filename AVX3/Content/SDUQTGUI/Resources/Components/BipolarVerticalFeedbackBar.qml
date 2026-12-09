import QtQuick 2.5
import "../CustomStyles"

Rectangle
{
    id: rootID

    property color innerColor
    property int value: 0
    property bool barIsVisible: true

    readonly property bool valueIsValid: ( value >= -100 && value <= 100 )

    height: 100
    width: 25
    border.color: Colours.lightGrey
    border.width: 2
    color: Colours.transparent
    // Setting radius like this means there will be an inner radius on the outer rectangle
    // matching the radius of the inner rectangle :)
    radius: border.width + positiveInnerID.radius

    // Note: divide the innerHeight into 2 so there is a positive and negative side
    readonly property int innerHeight: ( ( height / 2 ) - border.width )
    readonly property int innerWidth: ( width - ( border.width * 2 ) )

    Rectangle
    {
        id: positiveInnerID
        property int value: rootID.valueIsValid ? rootID.value : 0
        anchors.horizontalCenter: rootID.horizontalCenter
        anchors.bottom: rootID.verticalCenter
        width: rootID.innerWidth
        height: ( rootID.innerHeight * value ) / 100
        radius: 1
        color: rootID.innerColor
        visible: ( value > 0 )
        Behavior on height
        {
            SmoothMovementAnimation {}
        }
    }

    Rectangle
    {
        id: negativeInnerID
        property int value: rootID.valueIsValid ? rootID.value : 0
        anchors.horizontalCenter: rootID.horizontalCenter
        anchors.top: rootID.verticalCenter
        width: rootID.innerWidth
        height: ( rootID.innerHeight * -1 * value ) / 100
        radius: positiveInnerID.radius
        color: rootID.innerColor
        visible: ( value < 0 )
        Behavior on height
        {
            SmoothMovementAnimation {}
        }
    }

    Rectangle
    {
        id: barID
        anchors.horizontalCenter: rootID.horizontalCenter
        anchors.verticalCenter: rootID.verticalCenter
        width: rootID.innerWidth
        height: rootID.border.width
        color: rootID.border.color
        visible: barIsVisible
    }
}

