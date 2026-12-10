import QtQuick 2.5
import "../CustomStyles"

Text
{
    anchors.centerIn: parent
    FontLoader { id: fontID; source:"qrc:/Fonts/Exo-Regular.ttf"}
    font.pointSize: 20
    font.family: fontID.name
    font.styleName: "Regular"
    font.bold: true
    color: Colours.white
    elide: Text.ElideRight
}
