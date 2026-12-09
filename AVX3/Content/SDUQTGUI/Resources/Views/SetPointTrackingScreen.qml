import QtQuick 2.5
import SDUGUITypes 1.0

import "../CustomStyles"
import "../Components"

Item
{
    id: rootID
    anchors.fill: parent

    property QtObject setPointTrackingViewModel
    property QtObject commonFeedbackViewModel
    property QtObject batteryStatusViewModel

    readonly property double vesselLengthInMeters: 10
    readonly property double pixelsPerMeter: seaID.radius / setPointTrackingViewModel.seaRadius

    // Derived properties
    // Calculated here rather than in C++ despite the performance loss in an attempt to avoid strange timing and animation issues
    readonly property double distance: Math.sqrt( Math.pow( setPointTrackingViewModel.surge, 2 ) + Math.pow( setPointTrackingViewModel.sway, 2 ) )
    readonly property bool isOutOfBounds: ( rootID.distance >= setPointTrackingViewModel.seaRadius )
    readonly property double projectedSurge: ( setPointTrackingViewModel.surge * setPointTrackingViewModel.seaRadius / rootID.distance )
    readonly property double projectedSway: ( setPointTrackingViewModel.sway * setPointTrackingViewModel.seaRadius / rootID.distance )
    readonly property double tangentAngle: ( Math.atan2( setPointTrackingViewModel.surge, setPointTrackingViewModel.sway ) * 180 / Math.PI )
    // setPointTrackingViewModel.angle is the angle from the real boat to the shadow boat
    // The "Δ angle" should be the angle from the shadow boat to the real boat, so that a turn to starboard
    // is reported as +ve.
    readonly property double deltaAngle: ( -1 * setPointTrackingViewModel.angle )

    // Don't show anything more than 1km, even though the protocol supports larger
    readonly property double maximumDistance: 1000
    // We expect angles in the range of -180 to +180
    readonly property double maximumAngle: 180
    readonly property bool distancesAreValid: ( ( setPointTrackingViewModel.surge <= maximumDistance &&
                                                 setPointTrackingViewModel.surge >= -1 * maximumDistance ) &&
                                               ( setPointTrackingViewModel.sway <= maximumDistance &&
                                                setPointTrackingViewModel.sway >= -1 * maximumDistance ) &&
                                               ( rootID.distance <= maximumDistance &&
                                                rootID.distance >= -1 * maximumDistance ) )
    readonly property bool angleIsValid: ( setPointTrackingViewModel.angle <= maximumAngle &&
                                          setPointTrackingViewModel.angle >= -1 * maximumAngle )

    RPMBar
    {
        id: rpmRegionID
        commonFeedbackViewModel: rootID.commonFeedbackViewModel
        invertVessel: ( setPointTrackingViewModel.invertVessel == 1 )

        anchors.top: rootID.top
        anchors.left: rootID.left
        anchors.right: rootID.right
    }

    ControlModeAndActionText
    {
        id: modeTextID
        anchors.top: rootID.commonFeedbackViewModel.showRPM ? rpmRegionID.bottom : rootID.top
        anchors.left: rootID.left
        anchors.right: rootID.right
        anchors.topMargin: 12
        state: setPointTrackingViewModel.mode
    }

    GPSIndicator
    {
        id: gpsStatusID
        anchors.top: setPointTrackingAreaID.top
        anchors.left: rootID.left
        state: setPointTrackingViewModel.gpsState
    }

    VerticalFeedbackBar
    {
        id: gainBarID
        anchors.right: rootID.right
        anchors.bottom: rootID.bottom
        anchors.rightMargin: 82
        anchors.bottomMargin: rpmRegionID.visible ? 10 : 26
        height: 86
        innerColor: Colours.white
        value: setPointTrackingViewModel.gain
    }

    StandardText
    {
        id: gainTextID
        anchors.bottom: gainBarID.bottom
        anchors.left: gainBarID.right
        anchors.leftMargin: 6
        text: "Gain"
    }

    Column
    {
        id: statisticsColumnID
        anchors.left: gainBarID.left
        anchors.top: modeTextID.bottom
        anchors.right: rootID.right
        anchors.topMargin: rpmRegionID.visible ? 5 : 10
        // Only show the delta when Manoeuvring
        opacity: ( ( setPointTrackingViewModel.mode === SDUGUITypes.ControlModeAndAction.StationKeepingManoeuvring ) ||
                   ( setPointTrackingViewModel.mode === SDUGUITypes.ControlModeAndAction.VirtualAnchorManoeuvring ) ) ?
                   1 : 0

        StandardText
        {
            id: statisticsColumnAngleID
            anchors.left: statisticsColumnID.left
            anchors.right: statisticsColumnID.right
            font.pointSize: 14
            // Use Rich Text to allow the use of the <small> tag
            textFormat: Text.RichText
            horizontalAlignment: Text.AlignLeft
            // Get the Δ symbol by googling "delta symbol", and ° with "degree symbol"
            text: rootID.angleIsValid ?
                      "<small>Δ</small> %1°".arg( rootID.deltaAngle.toFixed(0)) :
                      "<small>Δ</small> ?°"
        }

        StandardText
        {
            anchors.left: statisticsColumnID.left
            anchors.right: statisticsColumnID.right
            font.pointSize: 14
            // Use Rich Text to allow the use of the <small> tag
            textFormat: Text.RichText
            horizontalAlignment: Text.AlignLeft
            // Get the Δ symbol by googling "delta symbol"
            text: rootID.distancesAreValid ?
                      "<small>Δ</small> %1m".arg(rootID.distance.toFixed(0) ) :
                      "<small>Δ</small> ?m"
        }
    }

    Item
    {
        id: setPointTrackingAreaID
        anchors.left: rootID.left
        anchors.top: modeTextID.bottom
        anchors.bottom: rootID.bottom
        anchors.topMargin: rpmRegionID.visible ? 5 : 15
        anchors.bottomMargin: rpmRegionID.visible ? 10 : 15
        anchors.leftMargin: 41

        Rectangle
        {
            id: seaID
            anchors.top: setPointTrackingAreaID.top
            anchors.bottom: setPointTrackingAreaID.bottom
            anchors.left: setPointTrackingAreaID.left
            width: height
            radius: width / 2
            color: Colours.darkBlue
            rotation: ( ( setPointTrackingViewModel.invertVessel == 0) ? 0 : 180 )

            // Note: this clips to the rectangle so the shadow boat doesn't inadvertently
            // cover the text or the stats, it doesn't deal with the boat going outside the radius
            // of the sea. That is handled by having the shadow boat colour the same as the background.
            clip: true

            Image
            {
                id: shadowBoatID
                readonly property int centerX: ( width / 2 )
                readonly property int centerY: ( height / 2 )
                readonly property int originX: seaID.x + seaID.radius - centerX
                readonly property int originY: seaID.y + seaID.radius - centerY

                readonly property int actualX: ( setPointTrackingViewModel.sway * rootID.pixelsPerMeter )
                readonly property int actualY: ( setPointTrackingViewModel.surge * rootID.pixelsPerMeter )

                // A note on Behaviour enable conditions:
                // When the enable is evaluated is up to Qt, which may be before or after the change
                // that would trigger the behaviour. For the shadowBoat, we don't want to animate
                // transitions from Out of Bounds to the Center.
                // Checking against Out of Bounds means that if it is evaluated first, the animation will not happen.
                // Checking against the magnitude of the distance means that if it is evaluated second, the animation will not happen.
                // If we are in bounds and not near the center (ie, visible to the user), animations will still happen.
                readonly property bool enableAnimations: ( rootID.distance > 1 ) && ( rootID.isOutOfBounds === false )

                height: rootID.vesselLengthInMeters * rootID.pixelsPerMeter
                source: Images.path + "VesselBlack.svg"
                fillMode: Image.PreserveAspectFit

                // mipmap introduces blur on down-scaled images, which is good for this one
                // as it's one solid colour
                mipmap: true
                // antialiasing to preserve quality when rotated
                antialiasing: true

                x: originX + actualX
                y: originY + actualY

                visible: rootID.distancesAreValid && rootID.angleIsValid

                transform: Rotation
                {
                    origin.x: shadowBoatID.centerX
                    origin.y: shadowBoatID.centerY
                    angle: setPointTrackingViewModel.angle
                    Behavior on angle
                    {
                        enabled: shadowBoatID.enableAnimations
                        SmoothRotationAnimation {}
                    }
                }

                Behavior on x
                {
                    enabled: shadowBoatID.enableAnimations
                    SmoothMovementAnimation {}
                }
                Behavior on y
                {
                    enabled: shadowBoatID.enableAnimations
                    SmoothMovementAnimation {}
                }
            }

            Image
            {
                id: boatID
                anchors.centerIn: seaID
                height: rootID.vesselLengthInMeters * rootID.pixelsPerMeter
                source: Images.path + "VesselWhite.svg"
                fillMode: Image.PreserveAspectFit

                // mipmap introduces blur on down-scaled images, which is bad for this one
                // as it contains detail
                mipmap: false
                // antialiasing is not necessary as this image is never rotated
                antialiasing: false
            }
        }

        Image
        {
            id: outOfBoundsArrowID
            readonly property int centerX: ( width / 2 )
            readonly property int centerY: ( height / 2 )
            readonly property int originX: seaID.x + seaID.radius - centerX
            readonly property int originY: seaID.y + seaID.radius - centerY
            // Alter this scale to push the arrow further away from the edge of the circle.
            // 1.0 will align the centre of the image with the edge
            readonly property double outOfBoundsDistanceScale: 1.07

            // A note on Behaviour enable conditions:
            // When the enable is evaluated is up to Qt, which may be before or after the change
            // that would trigger the behaviour. For the arrow, we don't want to animate
            // transitions from visible to invisible on snapping back to center (as the angle and position may glitch)
            // Checking against Out of Bounds seems to work OK here.
            readonly property bool enableAnimations: rootID.isOutOfBounds

            width: seaID.height / 4
            source: Images.path + "EdgeArrowYellow.svg"
            fillMode: Image.PreserveAspectFit

            // mipmap introduces blur on down-scaled images, which is good for this one
            // as it's one solid colour
            mipmap: true
            // antialiasing to preserve quality when rotated
            antialiasing: true

            x: ( setPointTrackingViewModel.invertVessel == 0 )
               ? originX + ( ( rootID.projectedSway ) * rootID.pixelsPerMeter * outOfBoundsDistanceScale)
               : originX + ( ( rootID.projectedSway * -1 ) * rootID.pixelsPerMeter * outOfBoundsDistanceScale)
            y: ( setPointTrackingViewModel.invertVessel == 0 )
               ? originY + ( ( rootID.projectedSurge ) * rootID.pixelsPerMeter * outOfBoundsDistanceScale)
               : originY + ( ( rootID.projectedSurge * -1 ) * rootID.pixelsPerMeter * outOfBoundsDistanceScale)

            opacity: rootID.isOutOfBounds ? 1.0 : 0.0

            Behavior on opacity
            {
                enabled: outOfBoundsArrowID.enableAnimations
                SmoothOpacityAnimator {}
            }

            transform: Rotation
            {
                origin.x: outOfBoundsArrowID.centerX
                origin.y: outOfBoundsArrowID.centerY
                angle: ( ( setPointTrackingViewModel.invertVessel == 0 ) ? ( 90 + tangentAngle ) : ( tangentAngle - 90 ) )
                Behavior on angle
                {
                    enabled: outOfBoundsArrowID.enableAnimations
                    SmoothRotationAnimation {}
                }
            }

            Behavior on x
            {
                enabled: outOfBoundsArrowID.enableAnimations
                SmoothMovementAnimation {}
            }
            Behavior on y
            {
                enabled: outOfBoundsArrowID.enableAnimations
                SmoothMovementAnimation {}
            }
        }

        StandardText
        {
            id: scaleTextID
            anchors.bottom: seaID.bottom
            anchors.horizontalCenter: seaID.horizontalCenter
            text: "15m"
            color: Colours.white
            opacity: 0.5
        }
    }

}
