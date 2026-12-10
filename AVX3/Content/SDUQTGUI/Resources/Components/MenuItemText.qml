import QtQuick 2.5
import "../CustomStyles"

Text
{
    FontLoader { id: fontID; source:"qrc:/Fonts/Exo-Regular.ttf"}
    font.pointSize: 14
    font.family: fontID.name
    font.styleName: "Regular"
    horizontalAlignment: Text.AlignHCenter
    verticalAlignment: Text.AlignVCenter
    color: Colours.white
    wrapMode: Text.WordWrap
}
