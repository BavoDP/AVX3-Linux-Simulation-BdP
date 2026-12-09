import QtQuick 2.5
import "../CustomStyles"

Rectangle
{
    id: rootID
    property bool isExpanded: false
    property bool middleIsAvailable: false

    property url topIconSource
    property url middleIconSource
    property url bottomIconSource

    property string plusText
    property string minusText

    property bool showIconOnly: false

    color: Colours.transparent
    implicitWidth: 44
    // Set to invisible on startup as the startup screen (HomeNotParticipating)
    // does not have it. This means that the FadeInOutAnimation won't have a chance
    // to set it invisible on startup, which will cause it to appear (with width 0)
    // when transitioning to a menu screen directly from HomeNotParticipating.
    visible: false
    width: isExpanded ? implicitWidth : 0

    Behavior on width
    {
        FadeInOutAnimation
        {
            targetID: rootID
            duration: 5
        }
    }

    Rectangle
    {
        id: menuBarLineID
        visible: !rootID.showIconOnly
        width: 1
        anchors.left: rootID.left
        anchors.top: rootID.top
        anchors.bottom: rootID.bottom
        color: Colours.lightBlue
    }

    Column
    {
        id: iconColumnID
        anchors.top: rootID.top
        anchors.bottom: rootID.bottom
        anchors.left: menuBarLineID.visible ? menuBarLineID.right : rootID.left
        anchors.right: rootID.right
        // When showing all icons, no top margin is needed.
        // Hand tuned margins to match the button location:
        anchors.topMargin: showIconOnly ? 0 : 35
        anchors.bottomMargin: showIconOnly ? 0 : 92
        // Reduce spacing when showing just icon
        spacing: showIconOnly ? 5 : ( height / 3 )

        Column
        {
            id: topIconID
            visible: rootID.visible
            anchors.horizontalCenter: iconColumnID.horizontalCenter
            Image
            {
                anchors.horizontalCenter: topIconID.horizontalCenter
                source: rootID.topIconSource
            }

            StandardText
            {
                visible: !showIconOnly
                anchors.horizontalCenter: topIconID.horizontalCenter
                // Ensure it takes up the same height even if it's empty
                text: ( rootID.plusText.length > 0 ) ? rootID.plusText
                                                     : " "
            }
        }

        Image
        {
            anchors.horizontalCenter: iconColumnID.horizontalCenter
            source: rootID.middleIconSource
            visible: rootID.visible

            opacity: rootID.middleIsAvailable ? 1 : 0
            Behavior on opacity
            {
                SmoothOpacityAnimator {}
            }
        }

        Column
        {
            id: bottomIconID
            visible: rootID.visible
            anchors.horizontalCenter: iconColumnID.horizontalCenter
            StandardText
            {
                visible: !showIconOnly
                anchors.horizontalCenter: bottomIconID.horizontalCenter
                // Ensure it takes up the same height even if it's empty
                text: ( rootID.minusText.length > 0 ) ? rootID.minusText
                                                      : " "
            }

            Image
            {
                anchors.horizontalCenter: bottomIconID.horizontalCenter
                source: rootID.bottomIconSource
            }
        }
    }
}
