import QtQuick 2.5
import "../CustomStyles"
import "../Components"

Column
{
    id: rootID

    readonly property int barLength: 75
    readonly property int barWidth: 25
    property int value

    readonly property color adjustmentColour: Colours.white
    spacing: 5

    Image
    {
        source: Images.path + "UpArrowWhite.svg"
        anchors.horizontalCenter: rootID.horizontalCenter
    }

    VerticalFeedbackBar
    {
        height: rootID.barLength
        width: rootID.barWidth
        value: rootID.value
        innerColor: rootID.adjustmentColour
        anchors.horizontalCenter: rootID.horizontalCenter
    }

    Image
    {
        source: Images.path + "DownArrowWhite.svg"
        anchors.horizontalCenter: rootID.horizontalCenter
    }
}