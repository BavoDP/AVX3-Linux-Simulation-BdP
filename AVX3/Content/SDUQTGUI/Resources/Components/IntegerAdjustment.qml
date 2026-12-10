import QtQuick 2.5
import "../CustomStyles"
import "../Components"

Column
{
    id: rootID

    property int value
    property string text

    // Limit to between INT8_MIN and INT8_MAX
    readonly property bool valueIsValid: ( ( rootID.value > -126 ) && ( rootID.value < 127 ) )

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

            text: ( rootID.valueIsValid ) ? rootID.value
                                          : rootID.text
        }
    }

    Image
    {
        source: Images.path + "DownArrowWhite.svg"
        anchors.horizontalCenter: rootID.horizontalCenter
    }
}