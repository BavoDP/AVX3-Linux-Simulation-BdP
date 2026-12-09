import QtQuick 2.5
import "../CustomStyles"

Text
{
    id: rootID
    anchors.left: parent.left
    anchors.right: parent.right
    anchors.leftMargin: 30
    anchors.rightMargin: 30

    FontLoader { id: fontID; source:"qrc:/Fonts/Exo-Regular.ttf"}
    font.pointSize: 16
    minimumPointSize: 8
    fontSizeMode: Text.Fit
    font.family: fontID.name
    font.styleName: "Regular"
    horizontalAlignment: Text.AlignHCenter
    verticalAlignment: Text.AlignVCenter
    color: Colours.white
    wrapMode: Text.WordWrap
}
