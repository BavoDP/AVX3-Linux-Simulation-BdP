import QtQuick 2.5
import "../CustomStyles"
import "../Components"

Column
{
    id: rootID
    property alias text0: text0ID.text
    property alias text1: text1ID.text

    // These properties are not used, but ALL Notification Views are expected to have them.
    // Define dummy ones to avoid error messages in the SDU Logs...
    property string icon0
    property string icon1
    property string icon0Text
    property string icon1Text
    property bool useFixedIconSize0
    property bool useFixedIconSize1


    NotificationText
    {
        id: text0ID
        height: ( rootID.height - separatorID.height ) / 2
    }

    NotificationSeparator
    {
        id: separatorID
    }

    NotificationText
    {
        id: text1ID
        anchors.left: rootID.left
        anchors.right: rootID.right
        height: ( rootID.height - separatorID.height ) / 2
    }
}
