import QtQuick 2.5
import SDUGUITypes 1.0
import "../CustomStyles"

Rectangle
{
    id: rootID

    property color innerColor
    property int value: 0
    property int incDecFeedback: SDUGUITypes.IncDec.None
    property bool highlightBorder: false
    property bool showRedBorder: false
    property bool pulseEnabled: false
    property bool barIsVisible: true

    readonly property bool valueIsValid: ( value >= -100 && value <= 100 )

    height: 100
    width: 25
    border.color: showRedBorder ? Colours.red : Colours.lightGrey

    border.width: 2
    color: Colours.transparent
    // Setting radius like this means there will be an inner radius on the outer rectangle
    // matching the radius of the inner rectangle :)
    radius: border.width + positiveInnerID.radius

    // Note: divide the innerHeight into 2 so there is a positive and negative side.
    readonly property int innerHeight: ( ( height / 2 ) - border.width )
    readonly property int innerWidth: ( width - ( border.width * 2 ) )

    Rectangle
    {
        id: positiveOutOfRangeID
        anchors.horizontalCenter: rootID.horizontalCenter
        anchors.top: rootID.top
        anchors.topMargin: rootID.border.width
        width: rootID.innerWidth
        height: 6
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
        property int value: rootID.valueIsValid ? rootID.value : 0
        anchors.horizontalCenter: rootID.horizontalCenter
        anchors.bottom: rootID.verticalCenter
        width: rootID.innerWidth
        height: visible ? ( rootID.innerHeight * value ) / 100 : 0
        radius: 1
        color: rootID.innerColor
        // Visible when not pulsing
        visible: ( ( value > 0 ) && !( positivePulsedInnerID.visible || negativePulsedInnerID.visible ) )

        Behavior on height
        {
            PropertyAnimation { duration: 100; easing.type: Easing.InOutQuad }
        }
    }

    Rectangle
    {
        id: positivePulsedInnerID
        readonly property int value: rootID.valueIsValid ? rootID.value : 0
        anchors.horizontalCenter: rootID.horizontalCenter
        anchors.bottom: rootID.verticalCenter
        width: rootID.innerWidth
        radius: 1
        color: rootID.innerColor
        visible: ( pulseEnabled && incDecFeedback == SDUGUITypes.IncDec.Increment )

        SequentialAnimation
        {
            id: animationPositiveInnerID
            loops: 1
            running: incDecFeedback == SDUGUITypes.IncDec.Increment

            PropertyAnimation { target: positivePulsedInnerID; property: "height"; to: 0; duration: 300; easing.type: Easing.InOutQuad }
            PropertyAnimation { target: positivePulsedInnerID; property: "height"; to: rootID.innerHeight; duration: 400; easing.type: Easing.InOutQuad }
            PropertyAnimation { target: positivePulsedInnerID; property: "height"; to: 0; duration: 300; easing.type: Easing.InOutQuad }
        }
    }

    Rectangle
    {
        id: negativeOutOfRangeID
        anchors.horizontalCenter: rootID.horizontalCenter
        anchors.bottom: rootID.bottom
        anchors.bottomMargin: rootID.border.width
        width: rootID.innerWidth
        height: 6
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
        property int value: rootID.valueIsValid ? rootID.value : 0
        anchors.horizontalCenter: rootID.horizontalCenter
        anchors.top: rootID.verticalCenter
        width: rootID.innerWidth
        height: visible ? ( rootID.innerHeight * -1 * value ) / 100 : 0
        radius: positiveInnerID.radius
        color: rootID.innerColor
        // Visible when not pulsing
        visible: ( ( value < 0 ) && !( positivePulsedInnerID.visible || negativePulsedInnerID.visible ) )

        Behavior on height
        {
            PropertyAnimation { duration: 100; easing.type: Easing.InOutQuad }
        }
    }

    Rectangle
    {
        id: negativePulsedInnerID
        readonly property int value: rootID.valueIsValid ? ( rootID.value ) : 0
        anchors.horizontalCenter: rootID.horizontalCenter
        anchors.top: rootID.verticalCenter
        width: rootID.innerWidth
        radius: positiveInnerID.radius
        color:rootID.innerColor
        visible: ( pulseEnabled && ( incDecFeedback == SDUGUITypes.IncDec.Decrement ) )

        SequentialAnimation
        {
            id: animationNegativeInnerID
            loops: 1
            running: incDecFeedback == SDUGUITypes.IncDec.Decrement

            PropertyAnimation { target: negativePulsedInnerID; property: "height"; to: 0; duration: 300; easing.type: Easing.InOutQuad }
            PropertyAnimation { target: negativePulsedInnerID; property: "height"; to: rootID.innerHeight; duration: 400; easing.type: Easing.InOutQuad }
            PropertyAnimation { target: negativePulsedInnerID; property: "height"; to: 0; duration: 300; easing.type: Easing.InOutQuad }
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
            when: ( !rootID.valueIsValid )
            PropertyChanges { target: negativeOutOfRangeAnimationID; running: true }
            PropertyChanges { target: positiveOutOfRangeAnimationID; running: true }
        }
    ]

    Rectangle
    {
        id: barID
        anchors.horizontalCenter: rootID.horizontalCenter
        anchors.verticalCenter: rootID.verticalCenter
        width: rootID.innerWidth
        height: rootID.border.width
        color: rootID.border.color
        visible: barIsVisible
    }

    Rectangle
    {
        id: borderSelectID
        anchors.horizontalCenter: rootID.horizontalCenter
        anchors.verticalCenter: rootID.verticalCenter
        width: rootID.width + 6
        height: rootID.height + 6
        border.color: Colours.red
        border.width: 4
        radius: 2

        color: Colours.transparent
        visible: highlightBorder
    }
}

