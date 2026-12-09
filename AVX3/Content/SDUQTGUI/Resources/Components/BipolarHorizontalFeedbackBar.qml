import QtQuick 2.5
import "../CustomStyles"

Rectangle
{
    id: rootID

    property color innerColor
    property int value: 0

    readonly property bool valueIsValid: ( value >= -100 && value <= 100 )

    width: 200
    height: 20
    border.color: Colours.lightGrey
    border.width: 2
    color: Colours.transparent
    // Setting radius like this means there will be an inner radius on the outer rectangle
    // matching the radius of the inner rectangle :)
    radius: border.width + positiveInnerID.radius

    readonly property int innerHeight: ( height - ( border.width * 2 ) )
    // Note: divide the innerWidth into 2 so there is a positive and negative side
    readonly property int innerWidth: ( ( width / 2 ) - border.width )

    Rectangle
    {
        id: positiveInnerID
        readonly property int value: rootID.valueIsValid ? rootID.value : 0
        anchors.verticalCenter: rootID.verticalCenter
        anchors.left: rootID.horizontalCenter
        width: ( rootID.innerWidth * value ) / 100
        height: rootID.innerHeight
        radius: 1
        color: rootID.innerColor
        visible: ( value > 0 )
        Behavior on width
        {
            SmoothMovementAnimation {}
        }
    }

    Rectangle
    {
        id: negativeInnerID
        readonly property int value: rootID.valueIsValid ? ( rootID.value ) : 0
        anchors.verticalCenter: rootID.verticalCenter
        anchors.right: rootID.horizontalCenter
        width: ( rootID.innerWidth * -1 * value ) / 100
        height: rootID.innerHeight
        radius: positiveInnerID.radius
        color: rootID.innerColor
        visible: ( value < 0 )
        Behavior on width
        {
            SmoothMovementAnimation {}
        }
    }

    Rectangle
    {
        id: barID
        anchors.verticalCenter: rootID.verticalCenter
        anchors.horizontalCenter: rootID.horizontalCenter
        width: rootID.border.width
        height: rootID.innerHeight
        color: rootID.border.color
    }
}
