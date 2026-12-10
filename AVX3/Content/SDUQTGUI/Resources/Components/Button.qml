import QtQuick 2.5
import "../CustomStyles"
import "../Components"

Rectangle
{
    property alias text: buttonTextID.text
    property bool enabled: true

    color: Colours.transparent
    border.color: enabled ? Colours.white : Colours.lightGrey
    height: 30
    width: 120

    StandardText
    {
        id: buttonTextID
        anchors.centerIn: parent
        color: parent.enabled ? Colours.white : Colours.lightGrey
    }
}