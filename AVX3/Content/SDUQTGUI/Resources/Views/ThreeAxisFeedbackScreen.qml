import QtQuick 2.5
import SDUGUITypes 1.0
import "../CustomStyles"
import "../Components"

Item
{
    id: rootID
    property QtObject threeAxisFeedbackViewModel
    property QtObject commonFeedbackViewModel
    property QtObject batteryStatusViewModel

    readonly property bool hold: ( ( threeAxisFeedbackViewModel.mode == SDUGUITypes.ControlModeAndAction.ThrustHold ) ||
                                   ( threeAxisFeedbackViewModel.mode == SDUGUITypes.ControlModeAndAction.VelocityHold ) )
    readonly property color arrowColour: rootID.hold ? Colours.orange : Colours.blue

    anchors.fill: parent

    RPMBar
    {
        id: rpmRegionID
        commonFeedbackViewModel: rootID.commonFeedbackViewModel
        invertVessel: ( threeAxisFeedbackViewModel.invertVessel == 1 )

        anchors.top: rootID.top
        anchors.left: rootID.left
        anchors.right: rootID.right
    }

    ControlModeAndActionText
    {
        id: modeTextID
        anchors.top: rpmRegionID.bottom
        anchors.left: rootID.left
        anchors.right: rootID.right
        anchors.topMargin: 12
        state: threeAxisFeedbackViewModel.mode
    }

    GPSIndicator
    {
        id: gpsStatusID
        anchors.top: feedbackAreaID.top
        anchors.left: rootID.left
        anchors.topMargin: -5
        state: threeAxisFeedbackViewModel.gpsState
    }

    VerticalFeedbackBar
    {
        id: gainBarID
        anchors.right: rootID.right
        anchors.bottom: rootID.bottom
        anchors.rightMargin: 78
        anchors.bottomMargin: 26
        height: 86
        innerColor: Colours.white
        value: threeAxisFeedbackViewModel.gain
    }

    StandardText
    {
        id: gainTextID
        anchors.bottom: gainBarID.bottom
        anchors.left: gainBarID.right
        anchors.leftMargin: 6
        text: "Gain"
    }

    Item
    {
        id: feedbackAreaID
        anchors.top: modeTextID.bottom
        anchors.left: rootID.left
        anchors.right: gainBarID.left
        anchors.bottom: rootID.bottom
        anchors.margins: 10

        YawFeedbackBar
        {
            id: yawBarID
            anchors.horizontalCenter: feedbackAreaID.horizontalCenter
            anchors.bottom: feedbackAreaID.bottom
            anchors.bottomMargin: boatAndArrowID.height - 12
            // When the Vessel is inverted (ie Aft Facing Station) the feedback direction doesn't change, but the colour does.
            // http://hamctl/trac/ticket/6905
            // ( ( +value && !invert ) || ( -value && invert ) ) === ( +value == !invert )
            readonly property bool yawIsToStbd: ( ( value > 0 ) == ( threeAxisFeedbackViewModel.invertVessel == 0 ) )
            innerColor: rootID.hold ? Colours.orange
                                    : yawIsToStbd ? Colours.stbdGreen
                                                  : Colours.portRed
            value: threeAxisFeedbackViewModel.yaw
        }

        Item
        {
            id: boatAndArrowID
            anchors.horizontalCenter: feedbackAreaID.horizontalCenter
            anchors.bottom: feedbackAreaID.bottom
            anchors.bottomMargin: commonFeedbackViewModel.showRPM ? 2 :10
            height: boatImageID.height
            rotation: ( ( threeAxisFeedbackViewModel.invertVessel == 0 ) ? 0 : 180 )

            Image
            {
                id: boatImageID
                anchors.centerIn: boatAndArrowID
                source: Images.path + "ThreeAxisFeedbackVessel.svg"
            }

            Item
            {
                id: arrowID
                anchors.bottom: boatImageID.bottom
                anchors.bottomMargin: 17 * boatImageID.height / 32
                anchors.horizontalCenter: boatImageID.horizontalCenter
                // Don't show less than a half of the arrow head
                // Above that, scale the opacity linearly for a nice fade
                readonly property double arrowFractionVisible: Math.min( 1.0, ( ( ( arrowHeadID.height + arrowBodyID.height ) - ( centerID.height / 2 ) ) / arrowHeadID.height ) )
                opacity: ( arrowFractionVisible >= 0.5 ) ? Math.min( 1.0, ( arrowFractionVisible * 2 ) - 0.5 ) : 0.0

                Triangle
                {
                    id: arrowHeadID
                    // Make the sum of the widths of the arrowHead and the arrowBody even so that the horizontalCenters can be pixel-accurate
                    // ie both even or both odd
                    height: 19
                    width: 21
                    anchors.bottom: arrowBodyID.top
                    anchors.horizontalCenter: arrowBodyID.horizontalCenter
                    color: rootID.arrowColour
                    borderColor: Colours.black
                    borderWidth: 4
                }

                Rectangle
                {
                    id: arrowBodyID
                    // Make it so that the maximum arrow doesn't go too far (1.3 x boat height)
                    property double pixelsPerPercent: ( 1.3 * boatImageID.height / 2 ) / 100
                    // Make the sum of the widths of the arrowHead and the arrowBody even so that the horizontalCenters can be pixel-accurate
                    // ie both even or both odd
                    antialiasing: true
                    height: threeAxisFeedbackViewModel.magnitude * pixelsPerPercent
                    width: 13
                    anchors.bottom: arrowID.bottom
                    anchors.horizontalCenter: arrowID.horizontalCenter
                    color: rootID.arrowColour

                    border.color: Colours.black
                    border.width: 4

                    Behavior on height
                    {
                        SmoothMovementAnimation {}
                    }
                }

                Rectangle
                {
                    // Put an extra rectangle on-top of both the arrowBody and the arrowHead to cover up the border
                    id: arrowNeckID
                    // Give it some extra height so that when it's rotated we don't get a small seam showing
                    readonly property int extraHeight: 4
                    antialiasing: true
                    height: arrowBodyID.border.width + extraHeight
                    width: arrowBodyID.width - ( arrowBodyID.border.width * 2 )
                    anchors.bottom: arrowBodyID.bottom
                    // Apply the extra height 50-50 between the arrow head and the arrow body
                    anchors.bottomMargin: arrowBodyID.height - arrowBodyID.border.width - ( extraHeight / 2 )
                    anchors.horizontalCenter: arrowBodyID.horizontalCenter
                    color: rootID.arrowColour
                }

                transform: Rotation
                {
                    id: rotationID
                    angle: threeAxisFeedbackViewModel.angle
                    origin.x: arrowID.width / 2
                    origin.y: arrowID.height
                    Behavior on angle
                    {
                        SmoothRotationAnimation {}
                    }
                }
            }

            Rectangle
            {
                id: centerID
                anchors.horizontalCenter: arrowID.horizontalCenter
                anchors.verticalCenter: arrowID.bottom
                height: 20
                width: height
                radius: width / 2
                color: Colours.white
                border.color: Colours.black
                border.width: 5
            }
        }
    }

}
