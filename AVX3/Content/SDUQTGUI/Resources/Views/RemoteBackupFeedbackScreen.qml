import QtQuick 2.5
import SDUGUITypes 1.0
import "../CustomStyles"
import "../Components"

Item
{
    id: rootID

    property QtObject backupControlFeedbackViewModel
    property QtObject backupStandardFeedbackViewModel

    readonly property int labelSpacing: 3
    readonly property int throttleIdleBarValue: 10
    readonly property int betweenGroupSpacing: ( backupStandardFeedbackViewModel.showCentre ) ? 56 : 60
    readonly property int betweenLeverSpacing: ( backupStandardFeedbackViewModel.showCentre ) ? 12 : 15

    readonly property int singleJet: ( ( backupStandardFeedbackViewModel.showCentre == true ) &&
                                       ( backupStandardFeedbackViewModel.showLeft == false ) &&
                                       ( backupStandardFeedbackViewModel.showRight == false ) )

    readonly property bool vesselIsInverted: ( backupStandardFeedbackViewModel.invertVessel == 1 )

    readonly property bool inThrottleCtrl: ( backupControlFeedbackViewModel.reverseThrustControlOption === SDUGUITypes.ReverseThrustControlOption.ThrottleControl )
    readonly property bool inReverseCtrl: ( backupControlFeedbackViewModel.reverseThrustControlOption === SDUGUITypes.ReverseThrustControlOption.ReverseControl )
    readonly property bool allJetInBackup: ( backupControlFeedbackViewModel.backupLocation === SDUGUITypes.BackupLocation.All )
    readonly property bool portJetInBackup: ( allJetInBackup || ( backupControlFeedbackViewModel.backupLocation === SDUGUITypes.BackupLocation.Port ) )
    readonly property bool stbdJetInBackup: ( allJetInBackup || ( backupControlFeedbackViewModel.backupLocation === SDUGUITypes.BackupLocation.Starboard ) )
    readonly property bool leftJetInBackup: ( rootID.vesselIsInverted ? stbdJetInBackup : portJetInBackup )
    readonly property bool rightJetInBackup: ( rootID.vesselIsInverted ? portJetInBackup : stbdJetInBackup )

    function getTitle()
    {
        if ( allJetInBackup )
        {
            return "Backup"
        }
        else if ( portJetInBackup )
        {
            return "Backup Port Jet"
        }
        else if ( stbdJetInBackup )
        {
            return "Backup Starboard Jet"
        }
        else
        {
            return "Bad Request :)"
        }
    }

    function showDualSteeringBar()
    {
        // Show dual steering bar feedback when:
        //  1. Twin jet vessel and one jet in backup
        //  2. Twin jet vessel with both jet in backup and one of the jet has Out of Range steering feedback.
        //
        // Show single steering bar feedback when:
        //  1. Single jet vessels.
        //  2. Twin jet vessel with both port and stbd steering feedback are valid.
        //  3. Twin jet vessel with both port and stbd steering feedback has Out of Range feedback.

        if ( rootID.singleJet )
        {
            // Single jet always shows single steering bar feedback.
            return false
        }

        // Twin jets
        if ( allJetInBackup )
        {
            return ( steeringPortID.feedbackIsValid != steeringStbdID.feedbackIsValid )
        }
        else if ( portJetInBackup || stbdJetInBackup )
        {
            return true
        }
        else
        {
            // must never be here
        }

        return false;
    }

    Rectangle
    {
        id: titleHeaderID
        anchors.top: rootID.top
        anchors.left: rootID.left
        anchors.right: rootID.right
        anchors.rightMargin: 4
        border.color: Colours.red
        implicitHeight: 45
        color: Colours.red

        TitleText
        {
            anchors.centerIn: titleHeaderID
            text: getTitle()
        }
    }

    Column
    {
        id: steeringBarsID
        anchors.horizontalCenter: titleHeaderID.horizontalCenter
        anchors.top: titleHeaderID.bottom
        anchors.topMargin: showDualSteeringBar() ? 5 : 15
        spacing: 2

        BipolarHorizontalPulsedFeedbackBar
        {
            id: steeringPortID
            visible: showDualSteeringBar()
            width: leverAreaID.width

            value: backupControlFeedbackViewModel.steeringPort
            invertVessel: rootID.vesselIsInverted
            incDecFeedback: backupControlFeedbackViewModel.steeringIncDecFeedback
            // In dual steering bar, top bar will always be Port steering
            showRedBorder: portJetInBackup
            pulseEnabled: portJetInBackup && backupControlFeedbackViewModel.steeringInOpenLoop
            // When the Vessel is inverted (ie Aft Facing Station) the feedback direction doesn't change, but the colour does.
            // http://hamctl/trac/ticket/6905
            // ( ( +value && !invert ) || ( -value && invert ) ) === ( +value == !invert )
            innerColor: ( ( value > 0 ) == ( !rootID.vesselIsInverted ) ) ? Colours.stbdGreen : Colours.portRed
        }

        BipolarHorizontalPulsedFeedbackBar
        {
            id: steeringStbdID
            visible: showDualSteeringBar()
            width: leverAreaID.width

            value: backupControlFeedbackViewModel.steeringStbd
            invertVessel: rootID.vesselIsInverted
            incDecFeedback: backupControlFeedbackViewModel.steeringIncDecFeedback
            // In dual steering bar, bottom bar will always be Stbd steering
            showRedBorder: stbdJetInBackup
            pulseEnabled: stbdJetInBackup && backupControlFeedbackViewModel.steeringInOpenLoop
            // When the Vessel is inverted (ie Aft Facing Station) the feedback direction doesn't change, but the colour does.
            // http://hamctl/trac/ticket/6905
            // ( ( +value && !invert ) || ( -value && invert ) ) === ( +value == !invert )
            innerColor: ( ( value > 0 ) == ( !rootID.vesselIsInverted ) ) ? Colours.stbdGreen : Colours.portRed
        }

        BipolarHorizontalPulsedFeedbackBar
        {
            id: steeringAllID
            visible: !showDualSteeringBar()
            width: leverAreaID.width

            value: backupStandardFeedbackViewModel.steering
            invertVessel: rootID.vesselIsInverted
            incDecFeedback: backupControlFeedbackViewModel.steeringIncDecFeedback
            // Showing the single steering bar, all jets must be in backup.
            showRedBorder: true
            pulseEnabled: backupControlFeedbackViewModel.steeringInOpenLoop
            // When the Vessel is inverted (ie Aft Facing Station) the feedback direction doesn't change, but the colour does.
            // http://hamctl/trac/ticket/6905
            // ( ( +value && !invert ) || ( -value && invert ) ) === ( +value == !invert )
            innerColor: ( ( value > 0 ) == ( !rootID.vesselIsInverted ) ) ? Colours.stbdGreen : Colours.portRed
        }
    }

    Rectangle
    {
        id: steeringLabelID
        anchors.verticalCenter: steeringBarsID.verticalCenter
        anchors.left: rootID.left

        width: ( titleHeaderID.width - leverAreaID.width ) / 2
        height: steeringBarsID.height
        color: Colours.transparent

        StandardText
        {
            id: steeringLabelTextID
            anchors.verticalCenter: steeringLabelID.verticalCenter
            anchors.right: steeringLabelID.right
            anchors.rightMargin: 8
            font.pointSize: 12
            text: "Steering"
        }
    }

    Rectangle
    {
        id: steeringPlineLabelID
        anchors.verticalCenter: steeringBarsID.verticalCenter
        anchors.right: rootID.right
        anchors.rightMargin: titleHeaderID.rightMargin
        anchors.left: steeringBarsID.right

        width: ( titleHeaderID.width - leverAreaID.width ) / 2
        height: steeringBarsID.height
        color: Colours.transparent

        Column
        {
             id: steeringPortLabelID
             anchors.top: steeringPlineLabelID.top
             anchors.left: steeringPlineLabelID.left
             anchors.leftMargin: 8
             spacing: steeringBarsID.spacing

             StandardText
             {
                 visible: steeringPortID.visible
                 font.pointSize: 12
                 text: "Port"
             }

             StandardText
             {
                 visible: steeringStbdID.visible
                 font.pointSize: 12
                 text: "Stbd"
             }
        }
    }

    Item
    {
        id: leverAreaID
        anchors.top: steeringBarsID.bottom
        anchors.topMargin: 5
        anchors.bottom: rootID.bottom
        anchors.horizontalCenter: titleHeaderID.horizontalCenter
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
                when: ( backupStandardFeedbackViewModel.swapReverseThrottleFeedback == false )
                PropertyChanges { target: reverseLeverGroupID; anchors.right: undefined }
                PropertyChanges { target: reverseLeverGroupID; anchors.left: leverAreaID.left }
                PropertyChanges { target: throttleLeverGroupID; anchors.left: undefined }
                PropertyChanges { target: throttleLeverGroupID; anchors.right: leverAreaID.right }
            },

            State
            {
                name: "reverseThrottleSwapped"
                when: ( backupStandardFeedbackViewModel.swapReverseThrottleFeedback == true )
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
                    when: ( ( rootID.singleJet == true ) && ( backupStandardFeedbackViewModel.swapReverseThrottleFeedback == true ) )
                    PropertyChanges { target: reverseLeverRowID; anchors.left: undefined }
                    PropertyChanges { target: reverseLeverRowID; anchors.right: reverseLeverGroupID.right }
                },

                State
                {
                    name: "singleJetReverseThrottleNormal"
                    when: ( ( rootID.singleJet == true ) && ( backupStandardFeedbackViewModel.swapReverseThrottleFeedback == false ) )
                    PropertyChanges { target: reverseLeverRowID; anchors.right: undefined }
                    PropertyChanges { target: reverseLeverRowID; anchors.left: reverseLeverGroupID.left }
                }
            ]

            Row
            {
                id: reverseLeverRowID
                spacing: rootID.betweenLeverSpacing

                BipolarVerticalPulsedFeedbackBar
                {
                    id: reverseLeftID
                    value: backupStandardFeedbackViewModel.reverseLeft
                    innerColor: Colours.blue
                    visible: backupStandardFeedbackViewModel.showLeft
                    showRedBorder: leftJetInBackup
                    pulseEnabled: leftJetInBackup && backupControlFeedbackViewModel.reverseInOpenLoop
                    incDecFeedback: backupControlFeedbackViewModel.reverseIncDecFeedback
                    highlightBorder: backupControlFeedbackViewModel.inControl && leftJetInBackup && inReverseCtrl
                }

                BipolarVerticalPulsedFeedbackBar
                {
                    id: reverseCentreID
                    value: backupStandardFeedbackViewModel.reverseCentre
                    innerColor: ( backupStandardFeedbackViewModel.highlightCentreReverse ) ? Colours.lightBlue : Colours.blue
                    visible: backupStandardFeedbackViewModel.showCentre
                    showRedBorder: allJetInBackup
                    pulseEnabled: allJetInBackup && backupControlFeedbackViewModel.reverseInOpenLoop
                    incDecFeedback: backupControlFeedbackViewModel.reverseIncDecFeedback
                    highlightBorder: backupControlFeedbackViewModel.inControl && ( allJetInBackup ) && inReverseCtrl
                }

                BipolarVerticalPulsedFeedbackBar
                {
                    id: reverseRightID
                    value: backupStandardFeedbackViewModel.reverseRight
                    innerColor: Colours.blue
                    visible: backupStandardFeedbackViewModel.showRight
                    pulseEnabled: rightJetInBackup && backupControlFeedbackViewModel.reverseInOpenLoop
                    showRedBorder: rightJetInBackup
                    incDecFeedback: backupControlFeedbackViewModel.reverseIncDecFeedback
                    highlightBorder: backupControlFeedbackViewModel.inControl && rightJetInBackup && inReverseCtrl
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
                    when: ( ( rootID.singleJet == true ) && ( backupStandardFeedbackViewModel.swapReverseThrottleFeedback == true ) )
                    PropertyChanges { target: throttleLeverRowID; anchors.right: undefined }
                    PropertyChanges { target: throttleLeverRowID; anchors.left: throttleLeverGroupID.left }
                },

                State
                {
                    name: "singleJetReverseThrottleNormal"
                    when: ( ( rootID.singleJet == true ) && ( backupStandardFeedbackViewModel.swapReverseThrottleFeedback == false ) )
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
                    value: backupStandardFeedbackViewModel.throttleLeft
                    barValue: rootID.throttleIdleBarValue
                    innerColor: Colours.white
                    visible: backupStandardFeedbackViewModel.showLeft

                    showRedBorder: leftJetInBackup
                    highlightBorder: backupControlFeedbackViewModel.inControl && leftJetInBackup && inThrottleCtrl
                }

                VerticalFeedbackBar
                {
                    id: throttleCentreID
                    value: backupStandardFeedbackViewModel.throttleCentre
                    barValue: rootID.throttleIdleBarValue
                    innerColor: Colours.white
                    visible: backupStandardFeedbackViewModel.showCentre

                    showRedBorder: true
                    highlightBorder: backupControlFeedbackViewModel.inControl && ( allJetInBackup || rootID.singleJet == true ) && inThrottleCtrl
                }

                VerticalFeedbackBar
                {
                    id: throttleRightID
                    value: backupStandardFeedbackViewModel.throttleRight
                    barValue: rootID.throttleIdleBarValue
                    innerColor: Colours.white
                    visible: backupStandardFeedbackViewModel.showRight

                    showRedBorder: rightJetInBackup
                    highlightBorder: backupControlFeedbackViewModel.inControl && rightJetInBackup && inThrottleCtrl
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