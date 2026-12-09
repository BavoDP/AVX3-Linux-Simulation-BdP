import QtQuick 2.5
import "../CustomStyles"
import "../Components"
import SDUGUITypes 1.0

Rectangle
{
    id: rootID
    anchors.fill: parent
    color: Colours.menuBlue

    property QtObject supportProcedureViewModel

    TitleText
    {
        id: titleTextID
        text: supportProcedureViewModel.state === SDUGUITypes.SupportProcedureState.Starting
            ? "Entering Setup..."
            : supportProcedureViewModel.state === SDUGUITypes.SupportProcedureState.InProgress
            ? "Attempting Recovery..."
            : supportProcedureViewModel.state === SDUGUITypes.SupportProcedureState.Succeeded
            ? "System Recovery Complete"
            : "System Recovery Failed"
    }

    ProgressBar
    {
        id: progressBarID
        anchors.top: titleTextID.bottom
        anchors.topMargin: 10
        anchors.horizontalCenter: rootID.horizontalCenter

        visible: ( supportProcedureViewModel.state === SDUGUITypes.SupportProcedureState.Starting ) ||
                 ( supportProcedureViewModel.state === SDUGUITypes.SupportProcedureState.InProgress )
        value: supportProcedureViewModel.progress
    }


    StandardText
    {
        id: warningTextID
        anchors.top: (progressBarID.visible) ? progressBarID.bottom : titleTextID.bottom
        anchors.topMargin: 10
        anchors.horizontalCenter: parent.horizontalCenter
        width: rootID.width - 50
        // PENDING: Finalise text
        text: supportProcedureViewModel.state === SDUGUITypes.SupportProcedureState.Starting
            ? "Exiting this screen at any time will attempt to return control."
            : supportProcedureViewModel.state === SDUGUITypes.SupportProcedureState.InProgress
            ? "Exiting this screen will attempt to return control. Only units that have been repaired will be operational."
            : supportProcedureViewModel.state === SDUGUITypes.SupportProcedureState.Succeeded
            ? "Exiting this screen will return control. Please confirm that the system behaves as expected. If not, contact your HamiltonJet supplier."
            : "The system could not be fully repaired. Exiting this screen will attempt to return control to the operational units. Contact your HamiltonJet supplier."
    }

    Button
    {
        anchors.bottom: rootID.bottom
        anchors.bottomMargin: 10
        anchors.horizontalCenter: rootID.horizontalCenter
        text: supportProcedureViewModel.state === SDUGUITypes.SupportProcedureState.Succeeded
            ? "Confirm"
            : "Exit"
    }
}