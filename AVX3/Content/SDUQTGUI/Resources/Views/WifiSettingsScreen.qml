import QtQuick 2.5
import "../CustomStyles"
import "../Components"

Rectangle
{
    property QtObject wifiSettingsViewModel
    id: rootID
    color: Colours.menuBlue

    TitleText
    {
        id: titleTextID
        text: "Wireless Settings"
    }

    Grid
    {
        id: wifiSettingsGridID
        anchors.top: titleTextID.bottom
        anchors.topMargin: 20
        anchors.left: titleTextID.left
        anchors.leftMargin: 20
        rows: 4
        columns: 2
        rowSpacing: 20
        columnSpacing: 20

        StandardText
        {
            text: "Wifi"
        }

        Setting
        {
            width: 200
            text:
            {
                switch( wifiSettingsViewModel.wifiEnableSetting.selection )
                {
                case 0:
                    return "Off"
                case 1:
                    return "On"
                default:
                    return "-"
                }
            }
            state: wifiSettingsViewModel.wifiEnableSetting.state
        }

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
}
