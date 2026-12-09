import QtQuick 2.5
import "../CustomStyles"
import "../Components"

Item
{
    id: rootID
    property QtObject standardFeedbackViewModel
    property QtObject commonFeedbackViewModel
    readonly property int labelSpacing: rootID.commonFeedbackViewModel.showRPM ? 5 : 10
    readonly property int throttleIdleBarValue: 10
    readonly property int betweenGroupSpacing: ( standardFeedbackViewModel.showInners ) ? 48
                                                                                        : ( standardFeedbackViewModel.showCentre ) ? 56
                                                                                                                                   : 60
    readonly property int betweenLeverSpacing: ( standardFeedbackViewModel.showInners ) ? 8
                                                                                        : ( standardFeedbackViewModel.showCentre ) ? 12
                                                                                                                                   : 20

    readonly property int singleJet: ( ( standardFeedbackViewModel.showCentre == true ) &&
                                       ( standardFeedbackViewModel.showLeft == false ) &&
                                       ( standardFeedbackViewModel.showRight == false ) )

    anchors.fill: parent
    RPMBar
    {
        id: rpmRegionID
        commonFeedbackViewModel: rootID.commonFeedbackViewModel
        invertVessel: ( standardFeedbackViewModel.invertVessel == 1 )
        anchors.top: rootID.top
        anchors.left: rootID.left
        anchors.right: rootID.right
    }
    Column
    {
        id: steeringGroupID
        anchors.horizontalCenter: rootID.horizontalCenter
        anchors.top: rootID.commonFeedbackViewModel.showRPM ? rpmRegionID.bottom : rootID.top
        height: 50
        spacing: rootID.labelSpacing

        StandardText
        {
            anchors.horizontalCenter: steeringGroupID.horizontalCenter
            text: "Steering"
        }

        BipolarHorizontalFeedbackBar
        {
            id: steeringID
            anchors.horizontalCenter: steeringGroupID.horizontalCenter
            width: leverAreaID.width

            value: standardFeedbackViewModel.steering
            // When the Vessel is inverted (ie Aft Facing Station) the feedback direction doesn't change, but the colour does.
            // http://hamctl/trac/ticket/6905
            // ( ( +value && !invert ) || ( -value && invert ) ) === ( +value == !invert )
            innerColor: ( ( value > 0 ) == ( standardFeedbackViewModel.invertVessel == 0 ) ) ? Colours.stbdGreen : Colours.portRed
        }
    }

    Item
    {
        id: leverAreaID
        anchors.top: steeringGroupID.bottom
        anchors.horizontalCenter: rootID.horizontalCenter
        anchors.bottom: rootID.bottom
        width: reverseLeverGroupID.width + throttleLeverGroupID.width + rootID.betweenGroupSpacing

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
                PropertyChanges { target: reverseLeverGroupID; anchors.right: undefined }
                PropertyChanges { target: reverseLeverGroupID; anchors.left: leverAreaID.left }
                PropertyChanges { target: throttleLeverGroupID; anchors.left: undefined }
                PropertyChanges { target: throttleLeverGroupID; anchors.right: leverAreaID.right }
            },

            State
            {
                name: "reverseThrottleSwapped"
                when: ( standardFeedbackViewModel.swapReverseThrottleFeedback == true )
                PropertyChanges { target: reverseLeverGroupID; anchors.left: undefined }
                PropertyChanges { target: reverseLeverGroupID; anchors.right: leverAreaID.right }
                PropertyChanges { target: throttleLeverGroupID; anchors.right: undefined }
                PropertyChanges { target: throttleLeverGroupID; anchors.left: leverAreaID.left }
            }
        ]

        Column
        {
            id: reverseLeverGroupID
            anchors.verticalCenter: leverAreaID.verticalCenter
            spacing: rootID.labelSpacing

            // What we're doing with these states is moving the feedback bar to the left or right edge
            // if there's only one ( centre ) jet
            states:
            [
                State
                {
                    name: "singleJetReverseThrottleSwapped"
                    when: ( ( rootID.singleJet == true ) && ( standardFeedbackViewModel.swapReverseThrottleFeedback == true ) )
                    PropertyChanges { target: reverseLeverRowID; anchors.left: undefined }
                    PropertyChanges { target: reverseLeverRowID; anchors.right: reverseLeverGroupID.right }
                },

                State
                {
                    name: "singleJetReverseThrottleNormal"
                    when: ( ( rootID.singleJet == true ) && ( standardFeedbackViewModel.swapReverseThrottleFeedback == false ) )
                    PropertyChanges { target: reverseLeverRowID; anchors.right: undefined }
                    PropertyChanges { target: reverseLeverRowID; anchors.left: reverseLeverGroupID.left }
                }
            ]

            Row
            {
                id: reverseLeverRowID
                spacing: rootID.betweenLeverSpacing
                BipolarVerticalFeedbackBar
                {
                    id: reverseLeftID
                    value: standardFeedbackViewModel.reverseLeft
                    innerColor: Colours.blue
                    visible: standardFeedbackViewModel.showLeft
                }
                BipolarVerticalFeedbackBar
                {
                    id: reverseLeftInnerID
                    value: standardFeedbackViewModel.reverseLeftInner
                    // This is ALWAYS a Boost Jet if we're showing it...
                    innerColor: Colours.lightBlue
                    visible: standardFeedbackViewModel.showLeft && standardFeedbackViewModel.showInners
                }

                BipolarVerticalFeedbackBar
                {
                    id: reverseCentreID
                    value: standardFeedbackViewModel.reverseCentre
                    innerColor: ( standardFeedbackViewModel.highlightCentreReverse ) ? Colours.lightBlue : Colours.blue
                    visible: standardFeedbackViewModel.showCentre
                }

                BipolarVerticalFeedbackBar
                {
                    id: reverseRightInnerID
                    value: standardFeedbackViewModel.reverseRightInner
                    // This is ALWAYS a Boost Jet if we're showing it...
                    innerColor: Colours.lightBlue
                    visible: standardFeedbackViewModel.showRight && standardFeedbackViewModel.showInners
                }
                BipolarVerticalFeedbackBar
                {
                    id: reverseRightID
                    value: standardFeedbackViewModel.reverseRight
                    innerColor: Colours.blue
                    visible: standardFeedbackViewModel.showRight
                }
            }

            StandardText
            {
                anchors.horizontalCenter: ( rootID.singleJet == true ) ? reverseLeverRowID.horizontalCenter : reverseLeverGroupID.horizontalCenter
                text: "Reverse"
            }
        }

        Column
        {
            id: throttleLeverGroupID
            anchors.verticalCenter: leverAreaID.verticalCenter
            spacing: rootID.labelSpacing

            // What we're doing with these states is moving the feedback bar to the left or right edge
            // if there's only one ( centre ) jet
            states:
            [
                State
                {
                    name: "singleJetReverseThrottleSwapped"
                    when: ( ( rootID.singleJet == true ) && ( standardFeedbackViewModel.swapReverseThrottleFeedback == true ) )
                    PropertyChanges { target: throttleLeverRowID; anchors.right: undefined }
                    PropertyChanges { target: throttleLeverRowID; anchors.left: throttleLeverGroupID.left }
                },

                State
                {
                    name: "singleJetReverseThrottleNormal"
                    when: ( ( rootID.singleJet == true ) && ( standardFeedbackViewModel.swapReverseThrottleFeedback == false ) )
                    PropertyChanges { target: throttleLeverRowID; anchors.left: undefined }
                    PropertyChanges { target: throttleLeverRowID; anchors.right: throttleLeverGroupID.right }
                }
            ]

            Row
            {
                id: throttleLeverRowID
                spacing: rootID.betweenLeverSpacing
                VerticalFeedbackBar
                {
                    id: throttleLeftID
                    value: standardFeedbackViewModel.throttleLeft
                    barValue: rootID.throttleIdleBarValue
                    showOrangeBorder: standardFeedbackViewModel.fifiActivatedLeft
                    highlightBorder: standardFeedbackViewModel.fifiActivatedLeft
                    innerColor: standardFeedbackViewModel.fifiActivatedLeft ? Colours.orange : Colours.white
                    visible: standardFeedbackViewModel.showLeft
                }
                VerticalFeedbackBar
                {
                    id: throttleLeftInnerID
                    value: standardFeedbackViewModel.throttleLeftInner
                    barValue: rootID.throttleIdleBarValue
                    showOrangeBorder: standardFeedbackViewModel.fifiActivatedLeftInner
                    highlightBorder: standardFeedbackViewModel.fifiActivatedLeftInner
                    innerColor: standardFeedbackViewModel.fifiActivatedLeftInner ? Colours.orange : Colours.white
                    visible: standardFeedbackViewModel.showLeft && standardFeedbackViewModel.showInners
                }

                VerticalFeedbackBar
                {
                    id: throttleCentreID
                    value: standardFeedbackViewModel.throttleCentre
                    barValue: rootID.throttleIdleBarValue
                    showOrangeBorder: standardFeedbackViewModel.fifiActivatedCentre
                    highlightBorder: standardFeedbackViewModel.fifiActivatedCentre
                    innerColor: standardFeedbackViewModel.fifiActivatedCentre ? Colours.orange : Colours.white
                    visible: standardFeedbackViewModel.showCentre
                }

                VerticalFeedbackBar
                {
                    id: throttleRightInnerID
                    value: standardFeedbackViewModel.throttleRightInner
                    barValue: rootID.throttleIdleBarValue
                    showOrangeBorder: standardFeedbackViewModel.fifiActivatedRightInner
                    highlightBorder: standardFeedbackViewModel.fifiActivatedRightInner
                    innerColor: standardFeedbackViewModel.fifiActivatedRightInner ? Colours.orange : Colours.white
                    visible: standardFeedbackViewModel.showRight && standardFeedbackViewModel.showInners
                }
                VerticalFeedbackBar
                {
                    id: throttleRightID
                    value: standardFeedbackViewModel.throttleRight
                    barValue: rootID.throttleIdleBarValue
                    showOrangeBorder: standardFeedbackViewModel.fifiActivatedRight
                    highlightBorder: standardFeedbackViewModel.fifiActivatedRight
                    innerColor: standardFeedbackViewModel.fifiActivatedRight ? Colours.orange : Colours.white
                    visible: standardFeedbackViewModel.showRight
                }
            }

            StandardText
            {
                anchors.horizontalCenter: ( rootID.singleJet == true ) ? throttleLeverRowID.horizontalCenter : throttleLeverGroupID.horizontalCenter
                text: "RPM"
            }
        }
    }

}

