import QtQuick 2.5
import SDUGUITypes 1.0
import "../CustomStyles"
import "../Components"

Rectangle
{
    id: rootID
    property QtObject notificationViewModel

    border.color: notificationHeaderID.color
    border.width: 2
    radius: 1
    color: Colours.transparent

    Column
    {
        id: notificationID
        anchors.fill: rootID
        anchors.margins: 2

        Rectangle
        {
            id: notificationHeaderID
            anchors.left: notificationID.left
            anchors.right: notificationID.right
            implicitHeight: 40
            color: Colours.red

            NotificationTitleText
            {
                id: headerTextID;
            }

            states:
            [
                State
                {
                    name: "information"
                    // Information Notifications have no header
                    when: ( ( notificationViewModel.isAlert === false ) || ( notificationViewModel.level === SDUGUITypes.NotificationLevel.None ) )
                    PropertyChanges
                    {
                        target: notificationHeaderID
                        height: 0
                        color: Colours.black
                    }
                    PropertyChanges
                    {
                        target: headerTextID
                        text: ""
                    }
                },

                State
                {
                    name: "warning"
                    when: ( ( notificationViewModel.isAlert === true ) && ( notificationViewModel.level === SDUGUITypes.NotificationLevel.AlertWarning ) )
                    PropertyChanges
                    {
                        target: notificationHeaderID
                        height: implicitHeight
                        color: Colours.orange
                    }
                    PropertyChanges
                    {
                        target: headerTextID
                        text: "WARNING"
                    }
                },

                State
                {
                    name: "alarm"
                    when: ( ( notificationViewModel.isAlert === true ) && ( notificationViewModel.level === SDUGUITypes.NotificationLevel.AlertAlarm ) )
                    PropertyChanges
                    {
                        target: notificationHeaderID
                        height: implicitHeight
                        color: Colours.red
                    }
                    PropertyChanges
                    {
                        target: headerTextID
                        text: ( notificationViewModel.alarmCount > 1 )
                            ? "%1 ALARMS".arg( notificationViewModel.alarmCount )
                            : "ALARM"
                    }
                }
            ]
        }

        Item
        {
            id: notificationContentID
            anchors.left: notificationID.left
            anchors.right: notificationID.right
            height: notificationID.height - notificationHeaderID.height

            Loader
            {
                anchors.fill: notificationContentID
                anchors.margins: 10
                id: notificationContentLoaderID
            }

            Binding
            {
                id: text0BindingID
                target: notificationContentLoaderID.item;
                property: "text0"
                value: notificationViewModel.titleText0
            }

            Binding
            {
                id: text1BindingID
                target: notificationContentLoaderID.item;
                property: "text1"
                value: notificationViewModel.titleText1
            }

            Binding
            {
                id: icon0BindingID
                target: notificationContentLoaderID.item;
                property: "icon0"
                value: Images.path + notificationViewModel.icon0
            }

            Binding
            {
                id: icon1BindingID
                target: notificationContentLoaderID.item;
                property: "icon1"
                value: Images.path + notificationViewModel.icon1
            }

            Binding
            {
                id: icon0TextBindingID
                target: notificationContentLoaderID.item;
                property: "icon0Text"
                value: notificationViewModel.icon0Text
            }

            Binding
            {
                id: icon1TextBindingID
                target: notificationContentLoaderID.item;
                property: "icon1Text"
                value: notificationViewModel.icon1Text
            }

            Binding
            {
                id: useFixedIconSize0BindingID
                target: notificationContentLoaderID.item;
                property: "useFixedIconSize0"
                value: notificationViewModel.useFixedIconSize0
            }

            Binding
            {
                id: useFixedIconSize1BindingID
                target: notificationContentLoaderID.item;
                property: "useFixedIconSize1"
                value: notificationViewModel.useFixedIconSize1
            }

            states:
            [
                State
                {
                    name: "singleText"
                    when: ( notificationViewModel.layout === SDUGUITypes.NotificationLayout.SingleText )
                    PropertyChanges
                    {
                        target: notificationContentLoaderID;
                        source: "qrc:/Views/NotificationSingleText.qml"
                    }
                },

                State
                {
                    name: "doubleText"
                    when: ( notificationViewModel.layout === SDUGUITypes.NotificationLayout.DoubleText )
                    PropertyChanges
                    {
                        target: notificationContentLoaderID;
                        source: "qrc:/Views/NotificationDoubleText.qml"
                    }
                },

                State
                {
                    name: "textAndIcon"
                    when: ( notificationViewModel.layout === SDUGUITypes.NotificationLayout.TextAndIcon )
                    PropertyChanges
                    {
                        target: notificationContentLoaderID;
                        source: "qrc:/Views/NotificationTextAndIcon.qml"
                    }
                },

                State
                {
                    name: "doubleIcon"
                    when: ( notificationViewModel.layout === SDUGUITypes.NotificationLayout.DoubleIcon )
                    PropertyChanges
                    {
                        target: notificationContentLoaderID;
                        source: "qrc:/Views/NotificationDoubleIcon.qml"
                    }
                },

                State
                {
                    name: "textAndDoubleIcon"
                    when: ( notificationViewModel.layout === SDUGUITypes.NotificationLayout.TextAndDoubleIcon )
                    PropertyChanges
                    {
                        target: notificationContentLoaderID;
                        source: "qrc:/Views/NotificationTextAndDoubleIcon.qml"
                    }
                },

                State
                {
                    name: "singleIcon"
                    when: ( notificationViewModel.layout === SDUGUITypes.NotificationLayout.SingleIcon )
                    PropertyChanges
                    {
                        target: notificationContentLoaderID;
                        source: "qrc:/Views/NotificationSingleIcon.qml"
                    }
                },

                State
                {
                    name: "doubleTextAndIcon"
                    when: ( notificationViewModel.layout === SDUGUITypes.NotificationLayout.DoubleTextAndIcon )
                    PropertyChanges
                    {
                        target: notificationContentLoaderID;
                        source: "qrc:/Views/NotificationDoubleTextAndIcon.qml"
                    }
                }
            ]
        }
    }
}
