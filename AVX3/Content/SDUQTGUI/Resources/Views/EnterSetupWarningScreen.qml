import QtQuick 2.5
import "../CustomStyles"
import "../Components"

Rectangle
{
    id: rootID
    anchors.fill: parent
    color: Colours.menuRed

    property QtObject enterSetupWarningViewModel
    readonly property bool waitingForSupport : !enterSetupWarningViewModel.available && enterSetupWarningViewModel.initialising

    TitleText
    {
        id: titleTextID
        text: "WARNING"
        visible: !waitingForSupport
    }

    FancyBusyIndicator
    {
        anchors.top: titleTextID.bottom
        anchors.horizontalCenter: rootID.horizontalCenter
        visible: waitingForSupport
        running: visible
        text: "Initialising Support operations..."
    }

    StandardText
    {
        id: warningTextID
        anchors.top: titleTextID.bottom
        anchors.topMargin: 20
        anchors.horizontalCenter: parent.horizontalCenter
        width: rootID.width - 50
        text: enterSetupWarningViewModel.available ? "Use of this feature will cause total loss of system functionality for the duration of the operation, so should only be used while the vessel is in a safe state"
            : "Support operations are not currently available. Please contact your HamiltonJet supplier."
        wrapMode: Text.WordWrap
        visible: !waitingForSupport
    }

    Button
    {
        anchors.bottom: rootID.bottom
        anchors.bottomMargin: 20
        anchors.horizontalCenter: rootID.horizontalCenter
        text: enterSetupWarningViewModel.available ? "OK"
            : "Exit"
    }

}
