import QtQuick 2.5
import "../CustomStyles"
import "../Components"

Column
{
    id: rootID
    property alias text0: text0ID.text
    property alias icon0: icon0ID.icon
    property alias icon1: icon1ID.icon
    property alias icon0Text: icon0ID.text
    property alias icon1Text: icon1ID.text
    property alias useFixedIconSize0: icon0ID.useFixedIconSize
    property alias useFixedIconSize1: icon1ID.useFixedIconSize

    // These properties are not used, but ALL Notification Views are expected to have them.
    // Define dummy ones to avoid error messages in the SDU Logs...
    property string text1


    NotificationText
    {
        id: text0ID
        height: (rootID.height - separator0.height - separator1.height ) /3
    }

    NotificationSeparator
    {
        id: separator0
    }

    NotificationIcon
    {
        id: icon0ID
        height: (rootID.height - separator0.height - separator1.height ) /3
        // A little smaller because otherwise it's quite tight
        fixedIconSize: 40
    }

    NotificationSeparator
    {
        id: separator1
    }

    NotificationIcon
    {
        id: icon1ID
        height: (rootID.height - separator0.height - separator1.height ) /3
        // A little smaller because otherwise it's quite tight
        fixedIconSize: 40
    }
}
