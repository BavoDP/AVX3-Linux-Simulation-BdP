import QtQuick 2.5
import "../CustomStyles"

Rectangle
{
    id: rootID

    property color innerColor
    property int valueLeft: 0
    property int valueRight: 0
    property bool barIsVisible: true

    readonly property bool valueLeftIsValid: ( valueLeft >= -100 && valueLeft <= 100 )
    readonly property bool valueRightIsValid: ( valueRight >= -100 && valueRight <= 100 )

    height: 100
    width: 50
    border.color: Colours.lightGrey
    border.width: 2
    color: Colours.transparent
    // Setting radius like this means there will be an inner radius on the outer rectangle
    // matching the radius of the inner rectangle :)
    radius: border.width + positiveInnerLeftID.radius

    // Note: divide the innerHeight into 2 so there is a positive and negative side
    readonly property int innerHeight: ( ( height / 2 ) - border.width )
    readonly property int innerWidth: ( ( width - border.width*2 - innerMargin ) / 2 )
    readonly property int innerMargin: 2
    readonly property int innerRadius: 1

    Rectangle
    {
        id: positiveInnerLeftID
        property int value: rootID.valueLeftIsValid ? rootID.valueLeft : 0
        anchors.left: rootID.left
        anchors.bottom: rootID.verticalCenter
        anchors.leftMargin: rootID.border.width
        width: rootID.innerWidth
        height: ( rootID.innerHeight * value ) / 100
        radius: rootID.innerRadius
        color: rootID.innerColor
        visible: ( value > 0 )
        Behavior on height
        {
            SmoothMovementAnimation {}
        }
    }

    Rectangle
    {
        id: negativeInnerLeftID
        property int value: rootID.valueLeftIsValid ? rootID.valueLeft : 0
        anchors.left: rootID.left
        anchors.top: rootID.verticalCenter
        anchors.leftMargin: rootID.border.width
        width: rootID.innerWidth
        height: ( rootID.innerHeight * -1 * value ) / 100
        radius: positiveInnerLeftID.radius
        color: rootID.innerColor
        visible: ( value < 0 )
        Behavior on height
        {
            SmoothMovementAnimation {}
        }
    }

    Rectangle
    {
        id: positiveInnerRightID
        property int value: rootID.valueRightIsValid ? rootID.valueRight : 0
        anchors.left: positiveInnerLeftID.right
        anchors.bottom: rootID.verticalCenter
        anchors.leftMargin: innerMargin
        width: rootID.innerWidth
        height: ( rootID.innerHeight * value ) / 100
        radius: rootID.innerRadius
        color: rootID.innerColor
        visible: ( value > 0 )
        Behavior on height
        {
            SmoothMovementAnimation {}
        }
    }

    Rectangle
    {
        id: negativeInnerRightID
        property int value: rootID.valueRightIsValid ? rootID.valueRight : 0
        anchors.left: negativeInnerLeftID.right
        anchors.top: rootID.verticalCenter
        anchors.leftMargin: innerMargin
        width: rootID.innerWidth
        height: ( rootID.innerHeight * -1 * value ) / 100
        radius: positiveInnerLeftID.radius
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
        width: rootID.width
        height: rootID.border.width
        color: rootID.border.color
        visible: barIsVisible
    }
}

