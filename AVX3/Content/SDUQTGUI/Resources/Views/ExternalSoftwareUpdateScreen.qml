import QtQuick 2.5
import QtQuick.Window 2.2
import "../CustomStyles"
import "../Components"

Rectangle
{
    id: rootID
    property QtObject wifiSettingsViewModel
    anchors.fill: parent
    color: Colours.menuBlue

    TitleText
    {
        id: titleTextID
        text: "Software Update In Progress"
    }
    Column
    {
        id: subtitleTextID
        anchors.top: titleTextID.bottom
        anchors.topMargin: 20
        anchors.left: titleTextID.left
        anchors.leftMargin: 20
        width: parent.width
        spacing: 10
        StandardText
        {
            text: "WiFi on this SDU has been automatically enabled."
        }
        StandardText
        {
            text: "See other SDU for Software Update status."
        }
    }
    Grid
    {
        id: wifiSettingsGridID
        anchors.top: subtitleTextID.bottom
        anchors.topMargin: 30
        anchors.left: subtitleTextID.left
        rows: 2
        columns: 2
        rowSpacing: 10
        columnSpacing: 20

        StandardText
        {
            text: "ESSID"
        }

        StandardText
        {
            text: wifiSettingsViewModel.essid
        }

        StandardText
        {
            text: "Passkey"
        }

        StandardText
        {
            text: wifiSettingsViewModel.passkey
        }
    }

    WifiIndicator
    {
        anchors.left: rootID.left
        anchors.top: rootID.top
        anchors.topMargin: 5
        wifiState: wifiSettingsViewModel.wifiState
    }
}
