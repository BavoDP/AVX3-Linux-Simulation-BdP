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
        text: "WARNING"
    }

    StandardText
    {
        id: warningTextID
        anchors.top: titleTextID.bottom
        anchors.topMargin: 20
        anchors.horizontalCenter: parent.horizontalCenter
        width: rootID.width - 50
        text: "Do not proceed unless the vessel is in a safe and secure state. The following action can result in a loss of AVX control. For more information refer to the manual."
        wrapMode: Text.WordWrap
    }

    Button
    {
        id: okButtonID
        anchors.top: warningTextID.bottom
        anchors.topMargin: 25
        anchors.horizontalCenter: parent.horizontalCenter
        text: "OK"
    }

}
