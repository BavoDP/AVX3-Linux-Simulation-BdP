import QtQuick 2.5
import "../CustomStyles"
import "../Components"

Rectangle
{
    id: rootID
    anchors.fill: parent
    color: Colours.menuRed
    property QtObject confirmationViewModel

    TitleText
    {
        id: titleTextID
        text: confirmationViewModel.title
        font.pointSize: 17
    }

    StandardText
    {
        id: warningTextID
        anchors.top: titleTextID.bottom
        anchors.topMargin: 20
        anchors.horizontalCenter: parent.horizontalCenter
        width: rootID.width - 50
        text: "The Electrical System should only be reset after investigating the cause of the problem.\nDo you wish to proceed?"
        wrapMode: Text.WordWrap
    }

    Button
    {
        id: okButtonID
        anchors.bottom: parent.bottom
        anchors.bottomMargin: 25
        anchors.horizontalCenter: parent.horizontalCenter
        text: "Yes - Reset"
        width: 150
    }

}

