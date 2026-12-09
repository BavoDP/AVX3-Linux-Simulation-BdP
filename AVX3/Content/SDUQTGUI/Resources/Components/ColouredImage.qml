import QtQuick 2.5
import "../CustomStyles"

Item
{
    id: rootID
    // The image source must be specially prepared to be a "stencil" for what you actually want.
    // ie: transparent where you want filled, and the BG colour (usually Black) where you don't
    // This is a bit of overhead but without OpenGL it's the best we can do for now...
    // To convert a normal white on transparent background image, open it in GIMP, create a new layer filled with Black,
    // set it below the actual image so you get a white image on a black background. Then merge
    // the layers down, then use Color To Alpha to convert the white part of the image to transparent.
    //
    // For SVG: There may be better ways to do this but the one I've found that works with Qt is:
    // Take your existing path string and prepend it with a rectangle the size of your image, eg for 26*53: "M0 0h26v53h-26z ...".
    // Then set fill="black" fill-rule="evenodd". This will fill the rectangle with black, but leave the subpath transparent.
    property string source: ""
    property color color: Colours.red
    property double customOpacity: 1.0
    property bool blink: false
    property bool enableColourAnimation: true

    Behavior on customOpacity
    {
        SmoothOpacityAnimation {}
    }

    Rectangle
    {
        id: backgroundID
        anchors.centerIn: parent
        // Aspect ratio scaling results a vertical bar to the right side of the image.
        // To remove this, 2-pixel buffer zone has been created around the edge of the rectangle.
        width: imageID.paintedWidth - 2
        height: imageID.paintedHeight - 2
        color: rootID.color
        opacity: rootID.customOpacity

        Behavior on color
        {
            enabled: rootID.enableColourAnimation
            ColorAnimation{ duration: 500 }
        }

        SequentialAnimation
        {
            id: blinkAnimationID
            running: false
            loops: Animation.Infinite

            OpacityAnimator {
                target: backgroundID
                from: 0
                to: 1
                duration: 1000
                easing.type: Easing.InOutQuad
            }
            OpacityAnimator {
                target: backgroundID
                from: 1
                to: 0
                duration: 1000
                easing.type: Easing.InOutQuad
            }
        }

        states: [
            State {
                name: "Solid"
                when: !rootID.blink

                PropertyChanges
                {
                    target: backgroundID
                    opacity: rootID.customOpacity
                }
            },
            State {
                name: "Blinking"
                when: rootID.blink

                PropertyChanges
                {
                    target: blinkAnimationID
                    running: true
                }
            }
        ]
    }
    Image
    {
        id: imageID
        anchors.fill: parent
        source: rootID.source
        sourceSize.width: parent.width
        sourceSize.height: parent.height
        fillMode: Image.PreserveAspectFit
        opacity: 1.0
        mipmap: true
    }
}
