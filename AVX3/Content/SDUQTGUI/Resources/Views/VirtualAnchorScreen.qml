import QtQuick 2.5
import SDUGUITypes 1.0

import "../CustomStyles"
import "../Components"

Item
{
    id: rootID
    anchors.fill: parent

    property QtObject virtualAnchorViewModel
    property QtObject commonFeedbackViewModel
    property QtObject batteryStatusViewModel

    readonly property double anchorRadiusInMeters: 15
    property double seaRadiusInMeters: 35

    readonly property double vesselLengthInMeters: 15
    readonly property double pixelsPerMeter: seaID.radius / seaRadiusInMeters

    // Don't show anything more than 1km, even though the protocol supports larger
    readonly property double maximumDistance: 1000
    // We expect angles in the range of -180 to +180
    readonly property double maximumAngle: 180
    readonly property bool distanceIsValid: ( ( virtualAnchorViewModel.distance <= maximumDistance &&
                                                 virtualAnchorViewModel.distance >= -1 * maximumDistance ) )
    readonly property bool angleIsValid: ( virtualAnchorViewModel.angle <= maximumAngle &&
                                          virtualAnchorViewModel.angle >= -1 * maximumAngle )
    RPMBar
    {
        id: rpmRegionID
        commonFeedbackViewModel: rootID.commonFeedbackViewModel
        invertVessel: ( virtualAnchorViewModel.invertVessel == 1 )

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
        state: virtualAnchorViewModel.mode
    }

    GPSIndicator
    {
        id: gpsStatusID
        anchors.top: virtualAnchorAreaID.top
        anchors.left: rootID.left
        state: virtualAnchorViewModel.gpsState
    }

    VerticalFeedbackBar
    {
        id: gainBarID
        anchors.right: rootID.right
        anchors.bottom: rootID.bottom
        anchors.rightMargin: 78
        anchors.bottomMargin: rpmRegionID.visible ? 10 : 26
        height: 86
        innerColor: Colours.white
        value: virtualAnchorViewModel.gain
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
        id: virtualAnchorAreaID
        anchors.left: rootID.left
        anchors.top: modeTextID.bottom
        anchors.bottom: rootID.bottom
        anchors.topMargin: rpmRegionID.visible ? 5 : 15
        anchors.bottomMargin: rpmRegionID.visible ? 10 : 15
        anchors.leftMargin: 41

        Rectangle
        {
            id: seaID
            anchors.top: virtualAnchorAreaID.top
            anchors.bottom: virtualAnchorAreaID.bottom
            anchors.left: virtualAnchorAreaID.left
            width: height
            radius: width / 2
            color: Colours.darkBlue
            // Note: this clips to the rectangle, not the circle
            // This is ok as the white boat (boatID) can only leave
            // the "sea" from the bottom edge.
            clip: true

            Item
            {
                id: boatAndAnchorID
                rotation: ( ( virtualAnchorViewModel.invertVessel == 0) ? 0 : 180 )
                anchors.centerIn: seaID

                Rectangle
                {
                    id: anchorRadiusID
                    anchors.centerIn: boatAndAnchorID
                    height: radius * 2
                    width: height
                    radius: rootID.anchorRadiusInMeters * rootID.pixelsPerMeter
                    color: Colours.transparent
                    border.color: Colours.white
                    opacity: 0.5
                }

                Image
                {
                    id: shadowBoatID
                    anchors.top: boatAndAnchorID.verticalCenter
                    anchors.topMargin: anchorRadiusID.radius
                    anchors.horizontalCenter: boatAndAnchorID.horizontalCenter
                    height: rootID.vesselLengthInMeters * rootID.pixelsPerMeter
                    source: Images.path + "VesselBlack.svg"
                    fillMode: Image.PreserveAspectFit
                    // mipmap introduces blur on down-scaled images, which is good for this one
                    // as it's one solid colour
                    mipmap: true
                    // antialiasing to preserve quality when rotated
                    antialiasing: true

                    visible: rootID.angleIsValid

                    transform: Rotation
                    {
                        origin.x: shadowBoatID.width / 2
                        origin.y: -anchorRadiusID.radius
                        angle: virtualAnchorViewModel.angle
                        Behavior on angle
                        {
                            SmoothRotationAnimation {}
                        }
                    }
                }

                Rectangle
                {
                    id: chainID
                    anchors.top: boatAndAnchorID.verticalCenter
                    anchors.bottom: boatID.verticalCenter
                    anchors.horizontalCenter: boatAndAnchorID.horizontalCenter
                    width: 1
                    color: Colours.white
                    visible: rootID.distanceIsValid
                }

                Image
                {
                    id: boatID
                    anchors.top: anchorRadiusID.bottom
                    anchors.topMargin: virtualAnchorViewModel.distance * rootID.pixelsPerMeter
                    anchors.horizontalCenter: boatAndAnchorID.horizontalCenter
                    height: rootID.vesselLengthInMeters * rootID.pixelsPerMeter
                    source: Images.path + "VesselWhite.svg"
                    fillMode: Image.PreserveAspectFit

                    // mipmap introduces blur on down-scaled images, which is bad for this one
                    // as it contains detail
                    mipmap: false
                    // antialiasing is not necessary as this image is never rotated
                    antialiasing: false

                    visible: rootID.distanceIsValid

                    Behavior on y
                    {
                        SmoothMovementAnimation {}
                    }
                }
            }

            StandardText
            {
                id: scaleTextID
                anchors.bottom: seaID.verticalCenter
                anchors.bottomMargin: ( ( virtualAnchorViewModel.invertVessel == 0) ? rootID.anchorRadiusInMeters * rootID.pixelsPerMeter :
                                                                                      -1 * (rootID.anchorRadiusInMeters * rootID.pixelsPerMeter + height) )
                anchors.horizontalCenter: seaID.horizontalCenter
                text: "15 m"
                color: Colours.white
                opacity: 0.5
            }

            Image
            {
                id: anchorID
                anchors.centerIn: seaID
                anchors.horizontalCenterOffset: ( virtualAnchorViewModel.invertVessel == 0) ? 0 : 1
                height: 15
                width: height
                source: Images.path + "Anchor.svg"
                fillMode: Image.PreserveAspectFit
                // mipmap introduces blur on down-scaled images, which is good for this one
                // as it's one solid colour
                mipmap: true
                // antialiasing is not necessary as this image is never rotated
                antialiasing: false
            }

        }
    }

}
