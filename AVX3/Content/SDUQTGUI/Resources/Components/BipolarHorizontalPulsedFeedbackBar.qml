import QtQuick 2.5
import SDUGUITypes 1.0
import "../CustomStyles"

Rectangle
{
    id: rootID

    property color innerColor
    property int value: 0
    property int incDecFeedback: SDUGUITypes.IncDec.None
    property bool showRedBorder: false
    property bool pulseEnabled: false
    property bool invertVessel: false

    readonly property alias feedbackIsValid: rootID.valueIsValid
    readonly property bool valueIsValid: ( value >= -100 && value <= 100 )

    width: 200
    height: 20
    border.color: showRedBorder ? Colours.red : Colours.lightGrey
    border.width: 2

    color: Colours.transparent
    // Setting radius like this means there will be an inner radius on the outer rectangle
    // matching the radius of the inner rectangle :)
    radius: border.width + positivePulsedInnerID.radius

    readonly property int innerHeight: ( height - ( border.width * 2 ) )
    // Note: divide the innerWidth into 2 so there is a positive and negative side.
    readonly property int innerWidth: ( ( width / 2 ) - border.width )

    Rectangle
    {
        id: positiveOutOfRangeID
        anchors.verticalCenter: rootID.verticalCenter
        anchors.right: rootID.right
        anchors.rightMargin: rootID.border.width
        width: 6
        height: rootID.innerHeight
        radius: 1
        color: Colours.blue
        opacity: 0.0

        SequentialAnimation
        {
            id: positiveOutOfRangeAnimationID
            loops: Animation.Infinite
            // Start the animation only when needed so that the appearance is consistent
            running: false

            OpacityAnimator { target: positiveOutOfRangeID; from: 0; to: 1; duration: 1000; easing.type: Easing.InOutQuad }
            OpacityAnimator { target: positiveOutOfRangeID; from: 1; to: 0; duration: 1000; easing.type: Easing.InOutQuad }
        }
    }

    Rectangle
    {
        id: positiveInnerID
        readonly property int value: rootID.valueIsValid ? rootID.value : 0
        anchors.verticalCenter: rootID.verticalCenter
        anchors.left: rootID.horizontalCenter
        width: visible ? ( rootID.innerWidth * value ) / 100 : 0
        height: rootID.innerHeight
        radius: 1
        color: rootID.innerColor
        // Visible when not pulsing
        visible: ( ( value > 0 ) && !( positivePulsedInnerID.visible || negativePulsedInnerID.visible ) )

        Behavior on width
        {
            PropertyAnimation { duration: 100 ; easing.type: Easing.InOutQuad }
        }
    }

    Rectangle
    {
        id: positivePulsedInnerID
        readonly property int value: rootID.valueIsValid ? ( rootID.value ) : 0
        anchors.verticalCenter: rootID.verticalCenter
        anchors.left: rootID.horizontalCenter
        height: rootID.innerHeight
        radius: 1
        color: invertVessel ? Colours.portRed : Colours.stbdGreen
        visible: ( pulseEnabled && ( incDecFeedback == SDUGUITypes.IncDec.Increment ) )

        SequentialAnimation
        {
            id: animationPositiveInnerID
            loops: 1
            running: incDecFeedback == SDUGUITypes.IncDec.Increment

            PropertyAnimation { target: positivePulsedInnerID; property: "width"; to: 0; duration: 300; easing.type: Easing.InOutQuad }
            PropertyAnimation { target: positivePulsedInnerID; property: "width"; to: rootID.innerWidth; duration: 400; easing.type: Easing.InOutQuad }
            PropertyAnimation { target: positivePulsedInnerID; property: "width"; to: 0; duration: 300; easing.type: Easing.InOutQuad }
        }
    }

    Rectangle
    {
        id: negativeOutOfRangeID
        anchors.verticalCenter: rootID.verticalCenter
        anchors.left: rootID.left
        anchors.leftMargin: rootID.border.width
        width: 6
        height: rootID.innerHeight
        radius: 1
        color: Colours.blue
        opacity: 0.0

        SequentialAnimation
        {
            id: negativeOutOfRangeAnimationID
            loops: Animation.Infinite
            // Start the animation only when needed so that the appearance is consistent
            running: false

            OpacityAnimator { target: negativeOutOfRangeID; from: 0; to: 1; duration: 1000; easing.type: Easing.InOutQuad }
            OpacityAnimator { target: negativeOutOfRangeID; from: 1; to: 0; duration: 1000; easing.type: Easing.InOutQuad }
        }
    }

    Rectangle
    {
        id: negativeInnerID
        readonly property int value: rootID.valueIsValid ? ( rootID.value ) : 0
        anchors.verticalCenter: rootID.verticalCenter
        anchors.right: rootID.horizontalCenter
        width: visible ? ( rootID.innerWidth * -1 * value ) / 100 : 0
        height: rootID.innerHeight
        radius: positiveInnerID.radius
        color: rootID.innerColor
        // Visible when not pulsing
        visible: ( ( value < 0 ) && !( positivePulsedInnerID.visible || negativePulsedInnerID.visible ) )

        Behavior on width
        {
            PropertyAnimation { duration: 100; easing.type: Easing.InOutQuad }
        }
    }

    Rectangle
    {
        id: negativePulsedInnerID
        readonly property int value: rootID.valueIsValid ? ( rootID.value ) : 0
        anchors.verticalCenter: rootID.verticalCenter
        anchors.right: rootID.horizontalCenter
        height: rootID.innerHeight
        radius: positivePulsedInnerID.radius
        color: invertVessel ? Colours.stbdGreen : Colours.portRed
        visible: ( pulseEnabled && ( incDecFeedback == SDUGUITypes.IncDec.Decrement ) )

        SequentialAnimation
        {
            id: animationNegativeInnerID
            loops: 1
            running: incDecFeedback == SDUGUITypes.IncDec.Decrement

            PropertyAnimation { target: positivePulsedInnerID; property: "width"; to: 0; duration: 300; easing.type: Easing.InOutQuad }
            PropertyAnimation { target: negativePulsedInnerID; property: "width"; to: rootID.innerWidth; duration: 400; easing.type: Easing.InOutQuad }
            PropertyAnimation { target: negativePulsedInnerID; property: "width"; to: 0; duration: 300; easing.type: Easing.InOutQuad }
        }
    }

    states:
    [
        State
        {
            name: "valueIsInRange"
            when: rootID.valueIsValid
            PropertyChanges { target: negativeOutOfRangeAnimationID; running: false }
            PropertyChanges { target: positiveOutOfRangeAnimationID; running: false }
            PropertyChanges { target: negativeOutOfRangeID; opacity: 0.0 }
            PropertyChanges { target: positiveOutOfRangeID; opacity: 0.0 }
        },

        State
        {
            name: "valueNotInRange"
            when: (  !rootID.valueIsValid && ( incDecFeedback == SDUGUITypes.IncDec.None ) )
            PropertyChanges { target: negativeOutOfRangeAnimationID; running: true }
            PropertyChanges { target: positiveOutOfRangeAnimationID; running: true }
        }
    ]

    Rectangle
    {
        id: barID
        anchors.verticalCenter: rootID.verticalCenter
        anchors.horizontalCenter: rootID.horizontalCenter
        width: rootID.border.width
        height: rootID.innerHeight
        color: rootID.border.color
    }
}
