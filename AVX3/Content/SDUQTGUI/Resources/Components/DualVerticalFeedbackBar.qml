import QtQuick 2.5
import "../CustomStyles"


Rectangle
{
    id: rootID

    property color innerColor
    property color subComponentColor
    property int barValue: 0
    property int valueLeft: 0
    property int valueRight: 0
    // Optional "sub-component" of the feedback, drawn overlayed on the
    // main bar growing downwards from the top, expressed as a percentage of the feedback value
    // This is taken to be a percentage of the total feedback, including that below the bar.
    // E.g when value=10 and subComponentPercentage=20, the top 20% of the
    // feedback bar will be drawn in subComponentColor. When value=0 and
    // subComponentPercentage=100, the area under the bar will be drawn in
    // subComponentColor
    property int subComponentPercentageLeft: 0
    property int subComponentPercentageRight: 0

    height: 100
    width: 50
    border.color: Colours.lightGrey
    border.width: 2
    color: Colours.transparent
    // Setting radius like this means there will be an inner radius on the outer rectangle
    // matching the radius of the inner rectangle :)
    radius: border.width + innerLeftID.radius

    readonly property int barCenter: ( height - ( border.width * 2 ) ) * barValue / 100
    readonly property int innerHeight: height - border.width - barCenter
    readonly property int innerWidth: ( width - ( border.width * 2 ) - innerMargin ) / 2
    readonly property int innerMargin: 2
    readonly property int innerRadius: 1

    readonly property bool valueLeftIsValid: valueLeft >= 0 && valueLeft <= 100
    readonly property bool valueRightIsValid: valueRight >= 0 && valueRight <= 100

    Rectangle
    {
        id: innerLeftID
        anchors.left: rootID.left
        anchors.bottom: barID.verticalCenter
        anchors.leftMargin: rootID.border.width
        width: rootID.innerWidth
        readonly property int value: rootID.valueLeftIsValid ? rootID.valueLeft : 0
        height: ( rootID.innerHeight * value ) / 100
        radius: rootID.innerRadius
        color: rootID.innerColor
        Behavior on height
        {
            SmoothMovementAnimation {}
        }
    }

    Rectangle
    {
        id: belowBarLeftID
        anchors.top: barID.verticalCenter
        anchors.left: rootID.left
        anchors.bottom: rootID.bottom
        anchors.bottomMargin: rootID.border.width
        anchors.leftMargin: rootID.border.width
        width: rootID.innerWidth
        color: rootID.innerColor
        radius: rootID.innerRadius
        visible: rootID.valueLeftIsValid
    }

    Rectangle
    {
        id: innerLeftSubComponentID
        anchors.left: rootID.left
        anchors.top: innerLeftID.top
        anchors.leftMargin: rootID.border.width
        width: rootID.innerWidth
        // PENDING / WARNING: Some of the logic from innerLeftID is duplicated here. We used to calculate all the component heights
        // up-top in rootID, but this lead to very odd and unexplained behaviour on the real SDU, in particular when setting
        // valueLeft or valueRight to 2 - see http://hamctl/trac/ticket/8325
        // If refactoring here, tread carefully and be sure to test carefully on the real SDU.
        readonly property int value: rootID.valueLeftIsValid ? rootID.valueLeft : 0
        readonly property int subComponentPercentage: ( rootID.subComponentPercentageLeft >= 0 && rootID.subComponentPercentageLeft <= 100 && rootID.valueLeftIsValid ) ? rootID.subComponentPercentageLeft : 0
        height: ( subComponentPercentage / 100 ) * ( ( rootID.innerHeight * value / 100 ) + rootID.barCenter - rootID.border.width )
        radius: rootID.innerRadius
        color: rootID.subComponentColor
        Behavior on height
        {
            SmoothMovementAnimation {}
        }
    }

    Rectangle
    {
        id: innerRightID
        anchors.left: innerLeftID.right
        anchors.bottom: barID.verticalCenter
        anchors.leftMargin: rootID.innerMargin
        width: rootID.innerWidth
        readonly property int value: rootID.valueRightIsValid ? rootID.valueRight : 0
        height: ( rootID.innerHeight * value ) / 100
        radius: rootID.innerRadius
        color: rootID.innerColor
        Behavior on height
        {
            SmoothMovementAnimation {}
        }
    }

    Rectangle
    {
        id: belowBarRightID
        anchors.left: belowBarLeftID.right
        anchors.bottom: rootID.bottom
        anchors.bottomMargin: rootID.border.width
        anchors.top: barID.verticalCenter
        anchors.leftMargin: rootID.innerMargin
        width: rootID.innerWidth
        color: rootID.innerColor
        radius: rootID.innerRadius
        visible: rootID.valueRightIsValid
    }

    Rectangle
    {
        id: innerRightSubComponentID
        anchors.left: innerLeftID.right
        anchors.top: innerRightID.top
        anchors.leftMargin: rootID.border.width
        width: rootID.innerWidth
        readonly property int value: rootID.valueRightIsValid ? rootID.valueRight : 0
        readonly property int subComponentPercentage: ( rootID.subComponentPercentageRight >= 0 && rootID.subComponentPercentageRight <= 100 && rootID.valueRightIsValid ) ? rootID.subComponentPercentageRight : 0
        height: ( subComponentPercentage / 100 ) * ( ( rootID.innerHeight * value / 100 ) + rootID.barCenter - rootID.border.width )
        radius: rootID.innerRadius
        color: rootID.subComponentColor
        Behavior on height
        {
            SmoothMovementAnimation {}
        }
    }

    Rectangle
    {
        id: barID
        anchors.horizontalCenter: rootID.horizontalCenter
        anchors.bottom: rootID.bottom
        anchors.bottomMargin: rootID.barCenter - ( height / 2 )
        width: rootID.width
        height: rootID.border.width
        color: rootID.border.color
    }
}

