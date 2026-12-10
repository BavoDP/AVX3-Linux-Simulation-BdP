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

         text: ( supportProcedureViewModel.state === SDUGUITypes.SupportProcedureState.Starting )
            ? "Entering Setup..."
            : ( supportProcedureViewModel.state === SDUGUITypes.SupportProcedureState.InProgress )
            ? "Updating Software..."
            : ( supportProcedureViewModel.state === SDUGUITypes.SupportProcedureState.Succeeded )
            ? "Software Update Complete"
            : "Software Update Failed"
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
        anchors.top: progressBarID.bottom
        anchors.topMargin: 10
        anchors.horizontalCenter: parent.horizontalCenter
        width: rootID.width - 50
        // PENDING: Finalise text
        text: supportProcedureViewModel.state === SDUGUITypes.SupportProcedureState.Starting ||
              supportProcedureViewModel.state === SDUGUITypes.SupportProcedureState.InProgress
            ? "Full Unit Replacement will not be available until all units have compatible Software"
            : supportProcedureViewModel.state === SDUGUITypes.SupportProcedureState.Succeeded
            ? "Full Unit Replacement is now available"
            : "Some units could not be fully updated. Full Unit Replacement is unavailable. Contact your HamiltonJet Supplier."
    }

    Button
    {
        anchors.bottom: rootID.bottom
        anchors.bottomMargin: 10
        anchors.horizontalCenter: rootID.horizontalCenter
        visible: supportProcedureViewModel.state === SDUGUITypes.SupportProcedureState.Succeeded ||
                 supportProcedureViewModel.state === SDUGUITypes.SupportProcedureState.Failed
        text: supportProcedureViewModel.state === SDUGUITypes.SupportProcedureState.Succeeded
            ? "Confirm"
            : "Exit"
    }
}