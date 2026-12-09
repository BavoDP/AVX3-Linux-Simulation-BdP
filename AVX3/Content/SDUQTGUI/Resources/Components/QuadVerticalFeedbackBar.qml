import QtQuick 2.5
import "../CustomStyles"


Rectangle
{
    id: rootID

    property color innerColor
    property int barValue: 0
    property int valueLeftOuter: 0
    property int valueLeftInner: 0
    property int valueRightOuter: 0
    property int valueRightInner: 0

    readonly property bool valueIsValid: ( value >= 0 && value <= 100 )

    height: 100
    width: 100
    border.color: Colours.lightGrey
    border.width: 2
    color: Colours.transparent
    // Setting radius like this means there will be an inner radius on the outer rectangle
    // matching the radius of the inner rectangle :)
    radius: border.width + innerID.radius

    readonly property int barCenter: ( height - ( border.width * 2 ) ) * barValue / 100
    readonly property int innerHeight: ( height - border.width - barCenter  )
    readonly property int innerWidth: ( width - ( border.width * 2 ) )

    // PENDING - Not implemented proiperly yet!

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
}
