import QtQuick 2.5
import QtQuick.Controls 2.2
import "../CustomStyles"
import "../Components"
import SDUGUITypes 1.0

Rectangle
{
    id: rootID
    anchors.fill: parent
    color: Colours.menuBlue
    property QtObject softwareCompatibilityViewModel

    TitleText
    {
        id: titleTextID
        text: "Unit Replacement"
    }

    StandardText
    {
        id: statusTextID
        anchors.top: titleTextID.bottom
        anchors.left: rootID.left
        anchors.right: rootID.right
        anchors.leftMargin: 35
        anchors.topMargin: 15
        horizontalAlignment: Text.AlignLeft
        text: rootID.softwareCompatibilityViewModel.result === SDUGUITypes.SoftwareCompatibilityResult.AutomaticUpdateNotAllowed
            ? "Software compatibility could not be verified.\nUnit Replacement is not available.\n\nContact your HamiltonJet supplier."
            : rootID.softwareCompatibilityViewModel.result === SDUGUITypes.SoftwareCompatibilityResult.AutomaticUpdateRequired
            ? rootID.softwareCompatibilityViewModel.table.count == 1
                ? "An automatic Software Update is required\nfor the following unit:"
                : "An automatic Software Update is required\nfor the following units:"
            : ""
    }

    FancyBusyIndicator
    {
        anchors.top: titleTextID.bottom
        anchors.topMargin: 20
        anchors.horizontalCenter: rootID.horizontalCenter
        visible: rootID.softwareCompatibilityViewModel.result === SDUGUITypes.SoftwareCompatibilityResult.Checking
        running: visible
        text: "Checking system software compatibility..."
    }

    Table
    {
        id: tableID
        height: itemHeight * 3

        anchors.top: statusTextID.bottom
        anchors.topMargin: 10
        anchors.left: rootID.left
        anchors.leftMargin: 35
        anchors.right: rootID.right
        anchors.rightMargin: 35
        visible: rootID.softwareCompatibilityViewModel.result === SDUGUITypes.SoftwareCompatibilityResult.AutomaticUpdateRequired

        viewModel: softwareCompatibilityViewModel.table

        itemHeight: 24
        titleWidth: 98
        itemWidth: 120
        titleTextList: ["Unit S/N:", "Package:"]
        delegate: Column
        {
            id: textListItemID
            opacity: (index === softwareCompatibilityViewModel.table.cursor ) ? 1.0 : 0.0

            Behavior on opacity
            {
                SmoothMovementAnimation {}
            }

            StandardText
            {
                height: tableID.itemHeight
                width: tableID.itemWidth
                text: softwareCompatibilityViewModel.table.row0[index]
            }

            StandardText
            {
                height: tableID.itemHeight
                width: tableID.itemWidth
                text: softwareCompatibilityViewModel.table.row1[index]
            }
        }
    }


    Button
    {
        id: startButtonID
        anchors.bottom: rootID.bottom
        anchors.bottomMargin: 15
        anchors.horizontalCenter: parent.horizontalCenter
        visible: rootID.softwareCompatibilityViewModel.result !== SDUGUITypes.SoftwareCompatibilityResult.Checking
        text: rootID.softwareCompatibilityViewModel.result === SDUGUITypes.SoftwareCompatibilityResult.AutomaticUpdateRequired ? "Update" : "Exit"
    }
}
