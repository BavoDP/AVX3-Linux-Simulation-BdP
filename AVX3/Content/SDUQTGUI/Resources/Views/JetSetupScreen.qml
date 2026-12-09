import QtQuick 2.5
import "../CustomStyles"
import "../Components"
import SDUGUITypes 1.0

Rectangle
{
    id: rootID
    property QtObject jetSetupViewModel

    anchors.fill: parent
    color: Colours.hjBlue

    Rectangle
    {
        anchors.left: titleID.left
        anchors.leftMargin: -10
        anchors.verticalCenter: titleID.verticalCenter
        color: Colours.hjBlue

        height: titleID.height + 4
        width: titleID.width + 20
        border.color: Colours.white
        border.width: 3

        visible: ( jetSetupViewModel.state !== SDUGUITypes.JetSetupStageState.EnteringSetup ) &&
                 ( jetSetupViewModel.state !== SDUGUITypes.JetSetupStageState.Finish )
    }

    TitleText
    {
        id: titleID
        text: jetSetupViewModel.state === SDUGUITypes.JetSetupStageState.EnteringSetup
            ? "Entering Setup..."
            : jetSetupViewModel.state === SDUGUITypes.JetSetupStageState.Finish
            ? "Finish"
            : jetSetupViewModel.state === SDUGUITypes.JetSetupStageState.Ready
            ? "Start Setup"
            : "Cancel"
    }

    StandardText
    {
        id: warningTextID
        anchors.verticalCenter: parent.verticalCenter
        anchors.horizontalCenter: parent.horizontalCenter
        width: rootID.width - 50
        text: "Exiting this screen at any time will attempt to return control."

        visible: jetSetupViewModel.state === SDUGUITypes.JetSetupStageState.EnteringSetup
    }

    Column
    {
        id: resultsTextID
        anchors.verticalCenter: parent.verticalCenter
        anchors.horizontalCenter: parent.horizontalCenter

        visible: ( jetSetupViewModel.state === SDUGUITypes.JetSetupStageState.Finish )

        StandardText
        {
            id: resultTextID
            anchors.horizontalCenter: parent.horizontalCenter
            width: rootID.width - 50
            text: ( jetSetupViewModel.result == SDUGUITypes.JetSetupResult.Succeed )
                  ? "JET SETUP SUCCEEDED"
                  : "JET SETUP FAILED"
        }

        StandardText
        {
            id: failureTextID
            anchors.horizontalCenter: parent.horizontalCenter
            width: rootID.width - 50
            visible: ( jetSetupViewModel.result != SDUGUITypes.JetSetupResult.Succeed )
            text: jetSetupViewModel.resultReason
        }
    }

    Button
    {
        anchors.bottom: rootID.bottom
        anchors.bottomMargin: 10
        anchors.horizontalCenter: rootID.horizontalCenter
        text: "Exit"

        visible: ( jetSetupViewModel.state === SDUGUITypes.JetSetupStageState.EnteringSetup ) ||
                 ( jetSetupViewModel.state === SDUGUITypes.JetSetupStageState.Finish )
    }

    Column
    {
        id: digitEntryBoxID
        anchors.topMargin: 5
        anchors.left: titleID.left
        anchors.right: rootID.right
        anchors.top: titleID.bottom
        spacing: 5

        visible: ( jetSetupViewModel.state !== SDUGUITypes.JetSetupStageState.EnteringSetup ) &&
                 ( jetSetupViewModel.state !== SDUGUITypes.JetSetupStageState.Finish )

        Row
        {
            spacing: 140
            StandardText
            {
                // Specify the width explicitly so the feedback for both Node 0 and
                // Node 1 line up, even if the font is not fixed width
                width: 80
                horizontalAlignment: Text.AlignLeft
                text: "Node 0"
                font.pointSize: 16
            }

            StandardText
            {
                text: jetSetupViewModel.state >= SDUGUITypes.JetSetupStageState.MeasuringIDeadband
                      ? jetSetupViewModel.positionFeedback0.toFixed(2) + "%"
                      : "-"
                font.pointSize: 16
            }
        }

        Row
        {
            spacing: 140
            StandardText
            {
                width: 80
                text: "Node 1"
                horizontalAlignment: Text.AlignLeft
                font.pointSize: 16
            }

            StandardText
            {
                text: jetSetupViewModel.state >= SDUGUITypes.JetSetupStageState.MeasuringIDeadband
                      ? jetSetupViewModel.positionFeedback1.toFixed(2) + "%"
                      : "-"
                font.pointSize: 16
            }
        }

        StandardText
        {
            text: "Solenoid Setup"
            font.pointSize: jetSetupViewModel.state === SDUGUITypes.JetSetupStageState.MeasuringIDeadband
                            ? 22
                            : 16
        }

        Row
        {
            spacing: 0
            StandardText
            {
                text: "End Stops & "
                font.pointSize: jetSetupViewModel.state === SDUGUITypes.JetSetupStageState.MeasuringEndStops
                                ? 22
                                : 16
            }

            StandardText
            {
                text: jetSetupViewModel.midPoint
                font.pointSize: jetSetupViewModel.state === SDUGUITypes.JetSetupStageState.MeasuringEndStops
                                ? 22
                                : 16
            }
        }
    }
}

