import QtQuick 2.5
import "../CustomStyles"

Row
{
    // Note: Defaults to a left arrow.
    // use layoutDirection: Qt.RightToLeft to change
    id: rootID

    // -45 for down, +45 for up when LeftToRight, and the opposite when RightToLeft
    property double angle: 0
    // the length of the body of the arrow, the tip is always 1/4 the length
    property double length: 40
    // Sometimes it looks nicer to hide the tip, it will still take up space to keep things aligned though
    property bool hideTip: false

    property alias text: textID

    // We MUST explicitly define width here otherwise using layoutDirection:Qt.RightToLeft will swap our anchors too
    // Just a quirk of Qt
    width: ( length * 1.25 ) + 40

    Rectangle
    {
        width: rootID.length / 4
        height: 1
        anchors.verticalCenter: parent.verticalCenter
        transform: Rotation { origin.x: ( rootID.layoutDirection === Qt.RightToLeft ) ? 0 : 10; origin.y: 0; angle: rootID.angle }
        antialiasing: true
        // Hide the tip if it's non-rotated, we want it to still take up space but it looks nicer
        color: rootID.hideTip ? Colours.transparent : Colours.white
    }
    Rectangle
    {
        width: rootID.length
        height: 1
        anchors.verticalCenter: parent.verticalCenter
        color: Colours.white
    }
    Rectangle
    {
        // Padding
        width: 5
        height: 1
        color: Colours.transparent
    }
    DiagnosticText
    {
        id: textID
    }
}
