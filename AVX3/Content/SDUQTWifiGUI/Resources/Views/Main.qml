import QtQuick 2.5
import QtQuick.Window 2.2
import "../CustomStyles"
import "../Components"

Window
{
    visible: true
    width: 480
    height: 273
    title: "SDUQTWifiGUI"
    color: Colours.menuBlue

	StandardText
	{
		id: titleTextID
		text: "Something went wrong\nContact your Service Agent"
		anchors.top: parent.top
		anchors.topMargin: 20
        anchors.horizontalCenter: parent.horizontalCenter
		width: 220
	}
	StandardText
	{
		id: emotionID
		text: ":("
		anchors.left: titleTextID.right
		anchors.verticalCenter: titleTextID.verticalCenter
		font.pointSize: 20
	}
    Grid
    {
        property QtObject scene
        anchors.horizontalCenter: parent.horizontalCenter
		anchors.verticalCenter: parent.verticalCenter
		width: parent.width * 2 / 3
        rows: 3
        columns: 2
        rowSpacing: 20
        columnSpacing: 20

        StandardText
        {
            text: "ESSID:"
        }

        StandardText
        {
            text: scene.essid
        }

        StandardText
        {
            text: "Passkey:"
        }

        StandardText
        {
            text: scene.passkey
        }

        StandardText
        {
            text: "Time:"
        }

        StandardText
        {
            text: scene.time
        }
    }
}
