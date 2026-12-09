import QtQuick 2.5
import "../CustomStyles"
import "../Components"

Item
{
    id: rootID
    property QtObject threeAxisInputViewModel

    anchors.fill: parent

    StandardText
    {
        id: titleTextID
        anchors.top: rootID.top
        anchors.left: rootID.left
        anchors.right: rootID.right
        height: implicitHeight

        text: "Controller Position"
    }

    Item
    {
        id: boatAreaID
        anchors.bottom: rootID.bottom
        anchors.left: rootID.left
        anchors.right: rootID.right
        // Tweak the height to get good margins on the top and bottom when at full mouseboat movement
        height: 170

        Rectangle
        {
            id: centerID
            property int centerX: x + width / 2
            property int centerY: y + height / 2
            anchors.centerIn: boatAreaID
            height: 16
            width: height
            radius: width / 2
            color: Colours.transparent
            border.color: Colours.lightGrey
            border.width: 5
        }

        Image
        {
            id: boatID
            // Make it so that except in extreme situations the centre dot stays inside the boat image
            property int percentPerPixel: 100 / ( width / 3 )
            // Make it so that 100% yaw is 45 degrees
            property int percentPerDegree: 100 / 45
            // The "center" of the boat image (the dot) is lower than the vertical center of the image
            property int originX: width / 2
            property int originY: height / 2 + 20

            readonly property int swayIsValid: ( threeAxisInputViewModel.sway >= -100 ) && ( threeAxisInputViewModel.sway <= 100 )
            readonly property int surgeIsValid: ( threeAxisInputViewModel.surge >= -100 ) && ( threeAxisInputViewModel.surge <= 100 )
            readonly property int yawIsValid: ( threeAxisInputViewModel.yaw >= -100 ) && ( threeAxisInputViewModel.yaw <= 100 )

            readonly property int surge: surgeIsValid ? threeAxisInputViewModel.surge : 0
            readonly property int sway: swayIsValid ? threeAxisInputViewModel.sway : 0
            readonly property int yaw: yawIsValid ? threeAxisInputViewModel.yaw : 0

            source: Images.path + "BoatInput.svg"
            x: centerID.centerX - originX + ( sway / percentPerPixel )
            y: centerID.centerY - originY + ( -1 * surge / percentPerPixel )
            transform: Rotation
            {
                id: rotationID
                angle: boatID.yaw / boatID.percentPerDegree
                origin.x: boatID.originX
                origin.y: boatID.originY
                Behavior on angle
                {
                    SmoothRotationAnimation {}
                }
            }

            Behavior on x
            {
                SmoothMovementAnimation {}
            }

            Behavior on y
            {
                SmoothMovementAnimation {}
            }
        }
    }
}

