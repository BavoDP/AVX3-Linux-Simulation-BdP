import QtQuick 2.5
import QtQuick.Controls 2.2

Item
{
    id: rootID
    property alias running : spinAnimationID.running
    property alias text: textID.text
    readonly property int spinnerSize: 75
    // Add some space between the spinner and the text
    height: spinnerSize + textID.height + 20
    width: spinnerSize

    /// PENDING: Replace with something "fancier"
    BusyIndicator
    {
        id: spinAnimationID
    }

    StandardText
    {
        id: textID
        anchors.bottom: rootID.bottom
        anchors.horizontalCenter: rootID.horizontalCenter
        text: "Please Wait..."
    }
}