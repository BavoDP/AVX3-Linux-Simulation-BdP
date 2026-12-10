import QtQuick 2.5
import "../CustomStyles"
import "../Components"

NotificationText
{
    id:rootID
    property alias text0: rootID.text

    // These properties are not used, but ALL Notification Views are expected to have them.
    // Define dummy ones to avoid error messages in the SDU Logs...
    property string text1
    property string icon0
    property string icon1
    property string icon0Text
    property string icon1Text
    property bool useFixedIconSize0
    property bool useFixedIconSize1
}
