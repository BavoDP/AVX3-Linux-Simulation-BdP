import QtQuick 2.5
import "../CustomStyles"
import "../Components"


Column
{
    id: rootID

    property int value

    readonly property color adjustmentColour: Colours.white
    spacing: 5

    Image
    {
        source: Images.path + "UpArrowWhite.svg"
        anchors.horizontalCenter: rootID.horizontalCenter
    }

    Rectangle
    {
        anchors.horizontalCenter: rootID.horizontalCenter
        border.color: Colours.lightGrey
        border.width: 2
        color: Colours.transparent
        radius: 3

        height: 40
        width: 100

        StandardText
        {
            anchors.fill: parent
            font.pointSize: 14
            verticalAlignment: Text.AlignVCenter

            // Strict check for bool
            text: ( rootID.value === 0 ) ? "Disabled" 
                : ( rootID.value === 1 ) ? "Enabled" 
                : "-"
        }
    }

    Image
    {
        source: Images.path + "DownArrowWhite.svg"
        anchors.horizontalCenter: rootID.horizontalCenter
    }
}