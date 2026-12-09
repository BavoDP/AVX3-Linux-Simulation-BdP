import QtQuick 2.5
import "../CustomStyles"

Item
{
    id: rootID
    property QtObject notParticipatingViewModel

    anchors.fill: parent

    Image
    {
        anchors.fill: rootID
        anchors.centerIn: rootID
        fillMode: Image.PreserveAspectFit
        source: "qrc:/" + notParticipatingViewModel.splashScreenImagePath + ".svg"
    }
}
