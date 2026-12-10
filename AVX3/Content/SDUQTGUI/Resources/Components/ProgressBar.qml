import QtQuick 2.5
import "../CustomStyles"

Rectangle
{
    id: rootID

    property int value: 0
    readonly property bool valueIsValid: ( value >= 0 && value <= 100 )

    height: 25
    width: 200
    border.color: Colours.lightGrey
    border.width: 2
    color: Colours.transparent
    // Setting radius like this means there will be an inner radius on the outer rectangle
    // matching the radius of the inner rectangle :)
    radius: border.width + innerID.radius

    readonly property int innerHeight: ( height - ( border.width * 2 ) )
    readonly property int innerWidth: ( width - ( border.width * 2 ) )

    Rectangle
    {
        id: innerID
        readonly property int value: rootID.valueIsValid ? rootID.value : 0
        anchors.left: rootID.left
        anchors.leftMargin: rootID.border.width
        anchors.bottom: rootID.bottom
        anchors.bottomMargin: rootID.border.width
        width: ( rootID.innerWidth * value ) / 100
        height: rootID.innerHeight
        radius: 1
        color: Colours.white

        Behavior on width
        {
            SmoothMovementAnimation {}
        }
    }
}