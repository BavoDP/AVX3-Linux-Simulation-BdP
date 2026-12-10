import QtQuick 2.5
import SDUGUITypes 1.0
import "../CustomStyles"
import "../Components"

Rectangle
{
    id: rootID
    property QtObject lampTestViewModel

    anchors.fill: parent
    color: Colours.menuBlue

    TitleText
    {
        id: lampTestTitleTextID
        text: "Lamp Test"
    }

    Column
    {
        id: digitEntryBoxID
        anchors.verticalCenter: rootID.verticalCenter
        anchors.horizontalCenter: rootID.horizontalCenter
        spacing: 5
        visible: lampTestViewModel.lampTestIsAvailable

        Image
        {
            source: Images.path + "UpArrowWhite.svg"
            anchors.horizontalCenter: parent.horizontalCenter
            visible: ( lampTestViewModel.lampTestInProgress === false )
        }

        Rectangle
        {
            anchors.horizontalCenter: parent.horizontalCenter
            height: 40
            width: 60
            color: Colours.white

            StandardText
            {
                anchors.centerIn: parent
                text: lampTestViewModel.lampTestTime
                color: Colours.black
                font.pointSize: 16
            }
        }

        Image
        {
            source: Images.path + "DownArrowWhite.svg"
            anchors.horizontalCenter: parent.horizontalCenter
            visible: ( lampTestViewModel.lampTestInProgress === false )
        }
    }


    StandardText
    {
        id: notAvailableID
        anchors.top: lampTestTitleTextID.bottom
        anchors.topMargin: 20
        anchors.horizontalCenter: parent.horizontalCenter
        width: rootID.width - 50
        //PENDING:-NVIS: (AlexM). Text is placeholder. Will be updated with the final wordings.
        text: "Lamp test is not available when Night Vision Mode is enabled."
        wrapMode: Text.WordWrap
        visible: !digitEntryBoxID.visible
    }
}

