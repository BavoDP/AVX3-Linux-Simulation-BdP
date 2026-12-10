import QtQuick 2.5
import "../CustomStyles"
import "../Components"

Item
{
    id: rootID
    property QtObject standardFeedbackViewModel
    property QtObject commonFeedbackViewModel
    property list<QtObject> batteryStatusViewModelList
    readonly property int labelSpacing: 5
    readonly property int throttleIdleBarValue: 10
    readonly property int betweenReverseRPMSpacing: 40
    readonly property int betweenLeversBatterySpacing: 40

    anchors.fill: parent
    anchors.topMargin: 2

    RPMBar
    {
        id: rpmRegionID
        commonFeedbackViewModel: rootID.commonFeedbackViewModel
        invertVessel: ( standardFeedbackViewModel.invertVessel == 1 )

        anchors.top: rootID.top
        anchors.left: rootID.left
        anchors.right: rootID.right
    }

    Item
    {
        id: wrapperID
        width: reverseID.width + betweenReverseRPMSpacing + throttleID.width +
               ( (dualBatteryStatusID.visible) ? ( betweenLeversBatterySpacing + dualBatteryStatusID.width ) : 0 ) +
               ( (batteryStatusID.visible) ? ( betweenLeversBatterySpacing + batteryStatusID.width ) : 0 )

        // If we're not showing the rpmRegion, it will have zero height so this will be equivalent to rootID.top
        anchors.top: rpmRegionID.bottom
        anchors.topMargin: 8
        anchors.bottom: parent.bottom
        anchors.horizontalCenter: rootID.horizontalCenter

        StandardText
        {
            id: steeringLabelID
            anchors.horizontalCenter: steeringID.horizontalCenter
            anchors.top: parent.top
            text: "Steering"
        }

        BipolarHorizontalFeedbackBar
        {
            id: steeringID
            border.color: Colours.hybridTeal
            anchors.left: parent.left
            anchors.top: steeringLabelID.bottom
            anchors.topMargin: rootID.labelSpacing
            // Steering bar spans and aligns with the outer edges of the throttle and reverse bars
            width: reverseID.width + betweenReverseRPMSpacing + throttleID.width

            value: standardFeedbackViewModel.steering
            // When the Vessel is inverted (ie Aft Facing Station) the feedback direction doesn't change, but the colour does.
            // http://hamctl/trac/ticket/6905
            // ( ( +value && !invert ) || ( -value && invert ) ) === ( +value == !invert )
            innerColor: ( ( value > 0 ) == ( standardFeedbackViewModel.invertVessel == 0 ) ) ? Colours.stbdGreen : Colours.portRed
        }

        DualBipolarVerticalFeedbackBar
        {
            id: reverseID
            border.color: Colours.hybridTeal
            anchors.top: steeringID.bottom
            anchors.topMargin: rootID.labelSpacing
            valueLeft: standardFeedbackViewModel.reverseLeft
            valueRight: standardFeedbackViewModel.reverseRight
            innerColor: Colours.blue
        }

        StandardText
        {
            id: reverseLabelID
            anchors.top: reverseID.bottom
            anchors.topMargin: rootID.labelSpacing
            anchors.horizontalCenter: reverseID.horizontalCenter
            text: "Reverse"
        }

        // PENDING - Add support for more than two jets
        DualVerticalFeedbackBar
        {
            id: throttleID
            border.color: Colours.hybridTeal
            anchors.top: steeringID.bottom
            anchors.topMargin: rootID.labelSpacing
            valueLeft: standardFeedbackViewModel.throttleLeft
            valueRight: standardFeedbackViewModel.throttleRight
            barValue: rootID.throttleIdleBarValue
            innerColor: Colours.white
            subComponentColor: Colours.hybridGreen
            subComponentPercentageLeft: standardFeedbackViewModel.electricThrottleContibutionLeft
            subComponentPercentageRight: standardFeedbackViewModel.electricThrottleContibutionRight
        }

        StandardText
        {
            id: throttleLabelID
            anchors.top: throttleID.bottom
            anchors.topMargin: rootID.labelSpacing
            anchors.horizontalCenter: throttleID.horizontalCenter
            text: "RPM"
        }

        // Have to implement the Reverse Throttle swapping as states rather
        // than just binding the left/right properties as if both left and right anchors are
        // simultaneously set to leverAreasID's left & right the leverAreaID's width becomes
        // circularly dependent and QT gives up, so we have to set one anchor to undefined before setting
        // the other.
        states:
        [
            State
            {
                name: "reverseThrottleNormal"
                when: ( standardFeedbackViewModel.swapReverseThrottleFeedback == false )
                // Steering bar spans and aligns with the outer edges of the throttle and reverse bars
                // Its width is set to provide a margin between reverse and throttle bars
                PropertyChanges { target: reverseID; anchors.right: undefined }
                PropertyChanges { target: reverseID; anchors.left: wrapperID.left }
                PropertyChanges { target: throttleID; anchors.left: undefined }
                PropertyChanges { target: throttleID; anchors.right: steeringID.right }
            },

            State
            {
                name: "reverseThrottleSwapped"
                when: ( standardFeedbackViewModel.swapReverseThrottleFeedback == true )
                // Steering bar spans and aligns with the outer edges of the throttle and reverse bars
                // Its width is set to provide a margin between reverse and throttle bars
                PropertyChanges { target: throttleID; anchors.right: undefined }
                PropertyChanges { target: throttleID; anchors.left: wrapperID.left }
                PropertyChanges { target: reverseID; anchors.left: undefined }
                PropertyChanges { target: reverseID; anchors.right: steeringID.right }
            }
        ]

        DualBatteryStatusIndicator
        {
            id: dualBatteryStatusID
            anchors.left: steeringID.right
            anchors.bottom: throttleLabelID.bottom
            anchors.leftMargin: rootID.betweenLeversBatterySpacing
            portBatteryStatusViewModel: rootID.batteryStatusViewModelList[0]
            stbdBatteryStatusViewModel: rootID.batteryStatusViewModelList[1]
            visible: rootID.batteryStatusViewModelList[0].isFitted && rootID.batteryStatusViewModelList[1].isFitted
        }

        BatteryStatusIndicator
        {
            id: batteryStatusID
            anchors.left: steeringID.right
            anchors.bottom: throttleID.bottom
            anchors.leftMargin: rootID.betweenLeversBatterySpacing
            batteryStatusViewModel: rootID.batteryStatusViewModelList[0]
            visible: rootID.batteryStatusViewModelList[0].isFitted && !rootID.batteryStatusViewModelList[1].isFitted
        }
    }

}
