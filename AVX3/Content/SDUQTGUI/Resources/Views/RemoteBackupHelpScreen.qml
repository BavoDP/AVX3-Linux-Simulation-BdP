import QtQuick 2.5
import "../CustomStyles"
import "../Components"

Item
{
    id: rootID

    property QtObject backupStandardFeedbackViewModel

    readonly property bool singleJet: ( ( backupStandardFeedbackViewModel.showCentre == true ) &&
                                        ( backupStandardFeedbackViewModel.showLeft == false ) &&
                                        ( backupStandardFeedbackViewModel.showRight == false ) )

    Rectangle
    {
        id: mainAreaID
        anchors.fill: parent

        anchors.rightMargin: 4
        border.width: 2
        border.color: helpHeaderID.color
        radius: 1
        color: Colours.transparent
    }

    Rectangle
    {
        id: helpHeaderID
        anchors.top: mainAreaID.top
        anchors.left: mainAreaID.left
        anchors.right: mainAreaID.right
        anchors.margins: 2
        height: 40
        color: Colours.red

        NotificationTitleText
        {
            id: headerTextID;
            anchors.centerIn: helpHeaderID
            text: "Backup Help"
        }
    }

    Rectangle
    {
        id: contentID
        anchors.top: helpHeaderID.bottom
        anchors.topMargin: ( rootID.height - helpHeaderID.height - helpContentID.height ) / 2
        color: Colours.black

        StandardText
        {
            id: helpContentID
            horizontalAlignment: Text.AlignHCenter
            font.pointSize: 16
            width: rootID.width - 5
            text: rootID.singleJet ? "Backup mode transfers waterjet control to the SDU buttons." :
                                     "Backup mode transfers waterjet control to the SDU buttons. Other control devices maintain control of waterjets that have not been transfer to backup mode"
        }
    }
}
