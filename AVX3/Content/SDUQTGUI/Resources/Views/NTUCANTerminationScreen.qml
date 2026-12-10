import QtQuick 2.5
import QtQuick.Controls 2.2
import "../CustomStyles"
import "../Components"

Rectangle
{
    property QtObject ntuCANTerminationViewModel
    id: rootID
    anchors.fill: parent
    color: Colours.menuBlue

    TitleText
    {
        id: titleTextID
        text: "NTU CAN Termination"
    }

    FancyBusyIndicator
    {
        anchors.top: titleTextID.bottom
        anchors.topMargin: 20
        anchors.horizontalCenter: rootID.horizontalCenter

        running: ( ntuCANTerminationViewModel.updating ) == true;
        visible: ( ntuCANTerminationViewModel.updating ) == true;
        text: "Scanning for NTUs..."
    }

    StandardText
    {
        anchors.top: titleTextID.bottom
        anchors.topMargin: 20
        anchors.left: titleTextID.left
        anchors.leftMargin: 20

        text: "No NTUs visible"
        visible: ( ( ntuCANTerminationViewModel.ntusVisible ) == false ) &&
                 ( ( ntuCANTerminationViewModel.updating ) == false );
    }

    Grid
    {
        id: ntuCANTerminationGridID
        anchors.top: titleTextID.bottom
        anchors.topMargin: 20
        anchors.left: titleTextID.left
        anchors.leftMargin: 20
        rows: 3
        columns: 2
        rowSpacing: 20
        columnSpacing: 20
        visible: ( ( ntuCANTerminationViewModel.ntusVisible ) == true ) &&
                 ( ( ntuCANTerminationViewModel.updating ) == false );

        StandardText
        {
            text: "Set Termination"
        }

        Setting
        {
            width: 40
            text:
            {
                switch( ntuCANTerminationViewModel.canTerminationSetting.selection )
                {
                case 0:
                    return "Off"
                case 1:
                    return "On"
                default:
                    return "Unknown"
                }
            }
            state: ntuCANTerminationViewModel.canTerminationSetting.state
        }

        StandardText
        {
            text: ntuCANTerminationViewModel.ntu0Label
        }

        StandardText
        {
            text: ntuCANTerminationViewModel.ntu0CANTerminationState
        }

        StandardText
        {
            text: ntuCANTerminationViewModel.ntu1Label
        }

        StandardText
        {
            text: ntuCANTerminationViewModel.ntu1CANTerminationState
        }
    }
}
