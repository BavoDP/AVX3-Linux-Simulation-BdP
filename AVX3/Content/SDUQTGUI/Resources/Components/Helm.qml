import QtQuick 2.5
import SDUGUITypes 1.0
import "../CustomStyles"

Rectangle
{
    id: rootID

    property int type: SDUGUITypes.ControlType.InControl
    // When the type is input it may be aligned or not.
    property int alignment: SDUGUITypes.Alignment.NotAligned

    radius: 1
    height: radius * 2
    width: radius * 2

    color: Colours.blue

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
                target: rootID
                color: Colours.transparent
                border.color: Colours.lightBlue
                border.width: 5
            }
        },

        State
        {
            name: "input"
            when: type === SDUGUITypes.ControlType.Input
            PropertyChanges
            {
                target: rootID
                // All alignments look the same on the helm, orange for not and green for OK
                color: rootID.alignment === SDUGUITypes.Alignment.NotAligned ? Colours.orange : Colours.green
                border.color: Colours.transparent
                border.width: 0
            }
        }
    ]

    Behavior on x
    {
        SmoothXAnimator {}
    }

    Behavior on y
    {
        SmoothYAnimator {}
    }
}
