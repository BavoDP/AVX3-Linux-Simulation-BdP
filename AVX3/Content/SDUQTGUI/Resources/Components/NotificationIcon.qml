import QtQuick 2.5
import "../CustomStyles"

Row
{
    id:rootID
    property alias icon: iconID.source
    property alias text: iconTextID.text
    property bool useFixedIconSize
    property double fixedIconSize: 50

    anchors.left: parent.left
    anchors.right: parent.right
    anchors.leftMargin: 30
    anchors.rightMargin: 30

    spacing: 10

    Image
    {
        id: iconID
        anchors.verticalCenter: rootID.verticalCenter
        width: rootID.useFixedIconSize ? fixedIconSize : undefined
        height: rootID.useFixedIconSize ? fixedIconSize : undefined
        fillMode: Image.PreserveAspectFit
    }

    Text
    {
        id: iconTextID
        anchors.top: rootID.top
        anchors.bottom: rootID.bottom
        width: rootID.width - iconID.width

        FontLoader { id: fontID; source:"qrc:/Fonts/Exo-Regular.ttf"}
        font.pointSize: 16
        minimumPointSize: 8
        fontSizeMode: Text.Fit
        font.family: fontID.name
        font.styleName: "Regular"
        horizontalAlignment: Text.AlignLeft
        verticalAlignment: Text.AlignVCenter
        color: Colours.white
        wrapMode: Text.WordWrap
    }
}

