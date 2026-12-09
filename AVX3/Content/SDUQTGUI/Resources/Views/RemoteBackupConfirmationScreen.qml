import QtQuick 2.5
import "../CustomStyles"
import "../Components"

Item
{
    id: rootID

    property QtObject backupStandardFeedbackViewModel


    readonly property bool singleJet: ( ( backupStandardFeedbackViewModel.showCentre == 1 ) &&
                                        ( backupStandardFeedbackViewModel.showLeft == 0 ) &&
                                        ( backupStandardFeedbackViewModel.showRight == 0 ) )

    readonly property bool twinJet: ( ( backupStandardFeedbackViewModel.showCentre == 0 ) &&
                                      ( backupStandardFeedbackViewModel.showLeft == 1 ) &&
                                      ( backupStandardFeedbackViewModel.showRight == 1 ) )

    Rectangle
    {
        id: mainAreaID
        anchors.top: rootID.top
        anchors.left: rootID.left
        anchors.bottom: rootID.bottom
        anchors.right: menuBarID.left
        anchors.rightMargin: 4
        border.width: 2
        border.color: warningHeaderID.color
        radius: 1
        color: Colours.transparent
    }

    Rectangle
    {
        id: warningHeaderID
        anchors.top: mainAreaID.top
        anchors.left: mainAreaID.left
        anchors.right: mainAreaID.right
        anchors.margins: 2
        height: 40
        color: Colours.red

        NotificationTitleText
        {
            id: headerTextID;
            anchors.centerIn: warningHeaderID
            text: rootID.singleJet ? "Enable Backup" : "Backup Select"
        }
    }

    Rectangle
    {
        id: warningContentID
        anchors.top: warningHeaderID.bottom
        anchors.topMargin: ( mainAreaID.height - warningHeaderID.height - warningContentTextID.height ) / 2
        anchors.left: mainAreaID.left
        anchors.right: mainAreaID.right
        anchors.margins: 2
        color: Colours.black

        NotificationText
        {
            id: warningContentTextID
            anchors.top: warningContentID.top
            minimumPointSize: 22
            text:
            {
                rootID.singleJet ? "Confirm transfer to backup control"
                                 : rootID.twinJet ? "Select which waterjets will transfer to backup control"
                                                  : "Loading ... "
            }

        }
    }

    MenuBar
    {
        id: menuBarID
        anchors.top: rootID.top
        anchors.right: rootID.right
        anchors.bottom: rootID.bottom
        visible: true
        isExpanded: true
        middleIsAvailable: true
        showIconOnly: true
        color: Colours.darkGrey

        topIconSource: ( Images.path + ( rootID.twinJet ? "Port.svg" : "BlankNavMenu.svg" ) )
        middleIconSource: ( Images.path + ( rootID.singleJet ? "Ok.svg"
                                                             : rootID.twinJet ? "PortStbd.svg"
                                                                              : "BlankNavMenu.svg" ) )
        bottomIconSource: ( Images.path + ( rootID.twinJet ? "Stbd.svg" : "BlankNavMenu.svg" ) )
    }
}
