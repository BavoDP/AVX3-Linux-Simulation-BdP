import QtQuick 2.5
import SDUGUITypes 1.0
import "../CustomStyles"

Item
{
    id: rootID
    // The below layout is for a left lever.
    // Set rightLever to true to mirror it.
    // Note this will also flip the anchors you give it in the parent,
    // so you'll want to anchor it the same as you would a left lever
    property bool isRightLever: false
    LayoutMirroring.enabled: isRightLever
    LayoutMirroring.childrenInherit: true

    property int type: SDUGUITypes.ControlType.InControl
    // When the type is input or target it may be aligned or not.
    property int alignment: SDUGUITypes.Alignment.NotAligned

    readonly property int targetMargin: 6
    width: inputID.width + targetID.width + targetMargin

    Rectangle
    {
        id: inputID
        anchors.left: rootID.left
        anchors.leftMargin: 2
        anchors.top: rootID.top
        anchors.bottom: rootID.bottom
        width: 28
        radius: 1
        color: Colours.blue
        Image
        {
            id: alignedWithDefaultID
            source: rootID.isRightLever ? Images.path + "LeverMarkLeftWhite.svg" : Images.path + "LeverMarkRightWhite.svg"
            anchors.top: inputID.top
            anchors.bottom: inputID.bottom
            anchors.right: inputID.right
            anchors.topMargin: 2
            anchors.bottomMargin: 2
            anchors.rightMargin: 2

            width: height

            visible: false
        }

        Image
        {
            id: alignedWithTargetID
            source: rootID.isRightLever ? Images.path + "LeverMarkLeftBlack.svg" : Images.path + "LeverMarkRightBlack.svg"
            anchors.top: inputID.top
            anchors.bottom: inputID.bottom
            anchors.right: inputID.right
            anchors.topMargin: 2
            anchors.bottomMargin: 2
            anchors.rightMargin: 2

            width: height

            visible: false
        }
    }

    Rectangle
    {
        id: targetID
        anchors.left: inputID.right
        anchors.top: inputID.top
        anchors.bottom: inputID.bottom
        anchors.leftMargin: rootID.targetMargin

        width: 12
        radius: 1
        color: inputID.color

        Image
        {
            source: rootID.isRightLever ? Images.path + "LeverMarkRightBlack.svg" : Images.path + "LeverMarkLeftBlack.svg"
            anchors.top: targetID.top
            anchors.bottom: targetID.bottom
            anchors.left: targetID.left
            anchors.topMargin: 2
            anchors.bottomMargin: 2

            antialiasing: true
        }
    }

    states:
    [
        State
        {
            name: "inControl"
            when: type === SDUGUITypes.ControlType.InControl
            // No property changes as this is the default type
        },

        State
        {
            name: "target"
            when: type === SDUGUITypes.ControlType.Target
            PropertyChanges
            {
                target: inputID
                visible: false
            }
            PropertyChanges
            {
                target: targetID
                color:
                {
                    switch ( rootID.alignment )
                    {
                    case SDUGUITypes.Alignment.NotAligned:
                        return inputID.color
                    case SDUGUITypes.Alignment.AlignedWithTarget:
                        return Colours.green
                    case SDUGUITypes.Alignment.AlignedWithDefault:
                        return inputID.color
                    default:
                        return inputID.color
                    }
                }
            }
        },

        State
        {
            name: "input"
            when: type === SDUGUITypes.ControlType.Input
            PropertyChanges
            {
                target: inputID
                color:
                {
                    switch ( rootID.alignment )
                    {
                    case SDUGUITypes.Alignment.NotAligned:
                        return Colours.orange
                    case SDUGUITypes.Alignment.AlignedWithTarget:
                    case SDUGUITypes.Alignment.AlignedWithDefault:
                    default:
                        return Colours.green
                    }
                }
            }
            PropertyChanges
            {
                target: targetID
                visible: false
            }
            PropertyChanges
            {
                target: alignedWithDefaultID
                visible: rootID.alignment === SDUGUITypes.Alignment.NotAligned || rootID.alignment === SDUGUITypes.Alignment.AlignedWithDefault
            }
            PropertyChanges
            {
                target: alignedWithTargetID
                visible: rootID.alignment === SDUGUITypes.Alignment.NotAligned || rootID.alignment === SDUGUITypes.Alignment.AlignedWithTarget
                anchors.right: rootID.alignment === SDUGUITypes.Alignment.NotAligned ? alignedWithDefaultID.horizontalCenter : inputID.right
            }
        }
    ]

    Behavior on y
    {
        SmoothYAnimator {}
    }
}

