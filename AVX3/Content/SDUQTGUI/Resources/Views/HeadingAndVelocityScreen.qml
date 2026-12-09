import QtQuick 2.5
import QtQuick.Shapes 1.15
import SDUGUITypes 1.0

import "../CustomStyles"
import "../Components"

Item
{
    id: rootID
    anchors.fill: parent

    property QtObject headingAndVelocityViewModel

    readonly property double vesselLengthInMeters: 10
    readonly property double pixelsPerMeter: seaID.radius / headingAndVelocityViewModel.seaRadius

    // Derived properties
    readonly property double speedKnots: ( headingAndVelocityViewModel.velocity * 1.944 )

    // The HamJet Type supports -65.50m/s to 65.50 m/s - Don't show anything more than that (which is ~127 knots - Nice boat!)
    readonly property double maximumVelocity: 65.5
    // We expect Headings in the range of 0 to +360
    readonly property double maximumHeading: 360
    readonly property bool velocityIsValid: ( headingAndVelocityViewModel.velocity <= maximumVelocity &&
                                              headingAndVelocityViewModel.velocity >= -1 * maximumVelocity )
    readonly property bool headingIsValid: ( headingAndVelocityViewModel.heading <= maximumHeading &&
                                             headingAndVelocityViewModel.heading >= 0 )

    function speedKnotsString()
    {
        var speedInKnots = rootID.speedKnots;

        // Do the rounding first so any further rounding in toFixed() will
        // not mess up with the format we want.
        //
        // For single integer digit number, round to one decimal place.
        // For others, round to integer.
        //
        // NOTE: Math.round also fixes the issue where -0.003 being displayed as "-0.0".
        //       -0.003 is rounded to 0.0.
        var roundingFactor = ( ( -10 < speedInKnots ) && ( speedInKnots < 10 ) ) ? 10 : 1;
        speedInKnots = Math.round( speedInKnots * roundingFactor ) / roundingFactor;

        if ( ( speedInKnots > -10 ) && ( speedInKnots < 10 ) )
        {
            // Single integer digit number, display to one decimal place.
            return speedInKnots.toFixed( 1 );
        }
        else
        {
            return speedInKnots.toFixed( 0 );
        }
    }

    function headingString()
    {
        var heading = Math.round( headingAndVelocityViewModel.heading );

        // 360 is 0
        if ( heading == 360 )
        {
            heading = 0;
        }

        return heading.toString();
    }

    ControlModeAndActionText
    {
        id: modeTextID
        anchors.top: rootID.top
        anchors.left: rootID.left
        anchors.right: rootID.right
        anchors.topMargin: 12
        state: headingAndVelocityViewModel.mode
    }

    GPSIndicator
    {
        id: gpsStatusID
        anchors.top: headingAndVelocityAreaID.top
        anchors.left: rootID.left
        state: headingAndVelocityViewModel.gpsState
    }

    Column
    {
        id: feedbackColumnID

        anchors.verticalCenter: headingAndVelocityAreaID.verticalCenter
        anchors.right: rootID.right
        anchors.rightMargin: 10

        width: 100
        spacing: 20

        Row
        {
            id: headingValueAndUnitID
            anchors.left: feedbackColumnID.left
            anchors.right: feedbackColumnID.right
            // Lay items from right to left so that the unit always stays in the same place
            layoutDirection: Qt.RightToLeft

            StandardText
            {
                id: feedbackHeadingSuperscriptTextID
                anchors.bottom: feedbackHeadingTextID.bottom
                anchors.bottomMargin: 13
                width: 1 * parent.width / 3
                font.pointSize: 14
                font.bold: true
                textFormat: Text.RichText
                horizontalAlignment: Text.AlignLeft
                text: "°<sup>T</<sup>"
            }

            StandardText
            {
                id: feedbackHeadingTextID
                width: 2 * parent.width / 3
                font.pointSize: 28
                textFormat: Text.RichText
                horizontalAlignment: Text.AlignRight
                text: rootID.headingIsValid ? rootID.headingString()
                                            : "?"
            }
        }

        Row
        {
            id: velocityValueAndUnitID
            anchors.left: feedbackColumnID.left
            anchors.right: feedbackColumnID.right
            // Lay items from right to left so that the unit always stays in the same place
            layoutDirection: Qt.RightToLeft

            StandardText
            {
                id: feedbackSpeedKnotsTextUnitID
                anchors.bottom: feedbackSpeedKnotsTextID.bottom
                anchors.bottomMargin: 3
                width: 1 * parent.width / 3
                font.pointSize: 18
                horizontalAlignment: Text.AlignLeft
                text: "kn"
            }

            StandardText
            {
                id: feedbackSpeedKnotsTextID
                width: 2 * parent.width / 3
                font.pointSize: 28
                textFormat: Text.RichText
                horizontalAlignment: Text.AlignRight
                text: rootID.velocityIsValid ? rootID.speedKnotsString()
                                             : "?"
            }

        }
    }

    Item
    {
        id: headingAndVelocityAreaID
        anchors.left: rootID.left
        anchors.top: modeTextID.bottom
        anchors.bottom: rootID.bottom
        anchors.topMargin: 15
        anchors.bottomMargin: 15
        anchors.leftMargin: 41

        Rectangle
        {
            id: seaID

            anchors.top: headingAndVelocityAreaID.top
            anchors.bottom: headingAndVelocityAreaID.bottom
            anchors.left: headingAndVelocityAreaID.left
            width: height
            radius: width / 2
            color: Colours.darkBlue
            rotation: ( ( headingAndVelocityViewModel.invertVessel == 0) ? 0 : 180 )

            Image
            {
                id: compassRoseID
                anchors.centerIn: seaID
                height: ( seaID.height + 26 )
                source: Images.path + "CompassRose.svg"
                fillMode: Image.PreserveAspectFit

               transform: Rotation
               {
                   // The compass rose rotates at the direction of heading error approaces zero.
                   //   i.e when the heading error is 45°, the shadow boat image rotates clockwise immediately pointing to 'East', as the heading
                   //   error value get smaller or corrected, the shadowboat rotates counter clockwise. While in this progress, the compass rose
                   //   also rotate counter clockwise. The final position is that the top is 'East' and the shadow boat aligns with boat image.

                   // Compass rose rotates in opposite direction as its heading as explained above.
                   angle: ( 360 - headingAndVelocityViewModel.heading )
                   origin.x: ( seaID.width + 26 ) / 2
                   origin.y: ( seaID.height + 26 ) / 2

                   Behavior on angle
                   {
                       SmoothRotationAnimation {}
                   }
               }

                // mipmap introduces blur on down-scaled images, which is bad for this one as it contains detail
                mipmap: false
                // antialiasing is not necessary as this image is never rotated
                antialiasing: false
            }

            Image
            {
                id: shadowBoatID
                readonly property int centerX: ( width / 2 )
                readonly property int centerY: ( height / 2 )

                anchors.centerIn: seaID
                height: rootID.vesselLengthInMeters * rootID.pixelsPerMeter
                source: Images.path + "VesselBlack.svg"
                fillMode: Image.PreserveAspectFit

                transform: Rotation
                {
                    angle: headingAndVelocityViewModel.headingError

                    origin.x: shadowBoatID.centerX
                    origin.y: shadowBoatID.centerY
                    Behavior on angle
                    {
                        SmoothRotationAnimation {}
                    }
                }

                // mipmap introduces blur on down-scaled images, which is bad for this one as it contains detail
                mipmap: false
                // antialiasing is not necessary as this image is never rotated
                antialiasing: false
            }

            Image
            {
                id: boatID
                anchors.centerIn: seaID
                height: rootID.vesselLengthInMeters * rootID.pixelsPerMeter
                source: Images.path + "VesselWhite.svg"
                fillMode: Image.PreserveAspectFit

                // mipmap introduces blur on down-scaled images, which is bad for this one as it contains detail
                mipmap: false
                // antialiasing is not necessary as this image is never rotated
                antialiasing: false
            }

        }
    }
}
