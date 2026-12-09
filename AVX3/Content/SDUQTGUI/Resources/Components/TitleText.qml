import QtQuick 2.5
import "../CustomStyles"

Text
{
    anchors.top: parent.top
    anchors.left: parent.left
    anchors.topMargin: 20
    anchors.leftMargin: 30
    anchors.rightMargin: 30
    FontLoader { id: fontID; source:"qrc:/Fonts/Exo-Regular.ttf"}
    font.pointSize: 20
    font.family: fontID.name
    font.styleName: "Regular"
    font.bold: true
    horizontalAlignment: Text.AlignHCenter
    color: Colours.white
    elide: Text.ElideRight
}
