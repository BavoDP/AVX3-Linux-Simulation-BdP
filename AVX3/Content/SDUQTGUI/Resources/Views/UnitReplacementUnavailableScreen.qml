import QtQuick 2.5
import "../CustomStyles"
import "../Components"

Rectangle
{
    id: rootID
    anchors.fill: parent
    color: Colours.menuRed

    TitleText
    {
        id: titleTextID
        text: "Unit Replacement"
    }

    StandardText
    {
        id: messageTextID
        anchors.top: titleTextID.bottom
        anchors.topMargin: 20
        anchors.horizontalCenter: parent.horizontalCenter
        width: rootID.width - 50
        // PENDING:-NVIS: Placeholder text. This will need approval from Systems Engr.
        text: "Unit Replacement is not available when Night Vision Mode is enabled"
    }

    Button
    {
        anchors.bottom: rootID.bottom
        anchors.bottomMargin: 20
        anchors.horizontalCenter: rootID.horizontalCenter
        text: "Exit"
    }

}
