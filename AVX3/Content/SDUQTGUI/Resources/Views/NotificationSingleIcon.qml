import QtQuick 2.5
import "../CustomStyles"
import "../Components"

NotificationIcon
{
    id:rootID
    property alias icon0: rootID.icon
    property alias icon0Text: rootID.text
    property alias useFixedIconSize0: rootID.useFixedIconSize

    // These properties are not used, but ALL Notification Views are expected to have them.
    // Define dummy ones to avoid error messages in the SDU Logs...
    property string text0
    property string text1
    property string icon1
    property string icon1Text
    property bool useFixedIconSize1
}
