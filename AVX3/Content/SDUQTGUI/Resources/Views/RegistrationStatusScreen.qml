import QtQuick 2.5
import SDUGUITypes 1.0
import "../CustomStyles"
import "../Components"

Rectangle
{
    id: rootID
    anchors.fill: parent
    color: Colours.menuBlue
    property QtObject registrationStatusViewModel

    TitleText
    {
        id: titleTextID
        text: "Registration Status"
    }

    Column
    {
        id: statusColumnID
        anchors.top: titleTextID.bottom
        anchors.left: rootID.left
        anchors.right: rootID.right
        anchors.leftMargin: 35
        anchors.topMargin: 15

        spacing: 5

        StandardText
        {
            id: vesselKeyTextID
            width: statusColumnID.width
            horizontalAlignment: Text.AlignLeft
            text: registrationStatusViewModel.vesselKey
        }

        StandardText
        {
            id: statusTextID
            width: statusColumnID.width
            horizontalAlignment: Text.AlignLeft
            text: ( registrationStatusViewModel.status == SDUGUITypes.RegistrationStatus.Unknown )
                ? "Registration is not available at this time."
                : ( registrationStatusViewModel.status == SDUGUITypes.RegistrationStatus.Exempt )
                ? "Registration is not required for this Vessel."
                : ( registrationStatusViewModel.status == SDUGUITypes.RegistrationStatus.UpToDate )
                ? "The current Registration is up to date."
                : ( registrationStatusViewModel.status == SDUGUITypes.RegistrationStatus.Mismatch )
                ? "A partial Registration has been detected."
                : "The current Registration is out of date."

        }

        StandardText
        {
            id: actionTextID
            width: statusColumnID.width
            horizontalAlignment: Text.AlignLeft
            text: ( registrationStatusViewModel.status == SDUGUITypes.RegistrationStatus.Unknown )
                ? ""
                : ( registrationStatusViewModel.status == SDUGUITypes.RegistrationStatus.Exempt ) ||
                  ( registrationStatusViewModel.status == SDUGUITypes.RegistrationStatus.UpToDate )
                ? "No further action is required."
                : "Please contact your HamiltonJet Supplier."
        }

        Table
        {
            id: tableID
            height: itemHeight * 3
            anchors.left: statusColumnID.left
            anchors.leftMargin: 35
            anchors.right: statusColumnID.right
            anchors.rightMargin: 35
            visible: registrationStatusViewModel.status === SDUGUITypes.RegistrationStatus.RequiredWithUpdateData

            viewModel: registrationStatusViewModel.table

            itemHeight: 24
            titleWidth: 98
            itemWidth: 120
            titleTextList: ["Removed:", "Added:"]
            delegate: Column
            {
                id: textListItemID
                opacity: (index === registrationStatusViewModel.table.cursor ) ? 1.0 : 0.0

                Behavior on opacity
                {
                    SmoothMovementAnimation {}
                }

                StandardText
                {
                    height: tableID.itemHeight
                    width: tableID.itemWidth
                    text: registrationStatusViewModel.table.row0[index]
                }

                StandardText
                {
                    height: tableID.itemHeight
                    width: tableID.itemWidth
                    text: registrationStatusViewModel.table.row1[index]
                }
            }
        }
    }
}
