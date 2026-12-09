import QtQuick 2.5
import "../CustomStyles"
import "../Components"

Column
{
    id:rootID
    property alias text0: textID.text
    property alias icon0: icon0ID.icon
    property alias icon0Text: icon0ID.text
    property alias useFixedIconSize0: icon0ID.useFixedIconSize

    // These properties are not used, but ALL Notification Views are expected to have them.
    // Define dummy ones to avoid error messages in the SDU Logs...
    property string text1
    property string icon1
    property string icon1Text
    property bool useFixedIconSize1


    NotificationText
    {
        id: textID
        height: ( rootID.height - separatorID.height ) / 2
    }

    NotificationSeparator
    {
        id: separatorID
    }

    NotificationIcon
    {
        id: icon0ID
        height: ( rootID.height - separatorID.height ) / 2
    }
}
