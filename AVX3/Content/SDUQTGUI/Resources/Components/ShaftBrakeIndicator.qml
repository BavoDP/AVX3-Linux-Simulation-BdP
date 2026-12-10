import QtQuick 2.5
import SDUGUITypes 1.0
import "../CustomStyles"

Item
{
    id: rootID
    height: 20
    width: 28
    // We technically draw outside of our height by an extra 2 pixels, to handle the larger outer "brake" component
    // In theory this shouldn't cause any issues, as long as we're drawn before anything else that needs to be drawn in that
    // small area above and below us. However in practice it looks like it causes a small graphical glitch of 2 small black dots on the edge.
    // To deal with this, take the hit of using clip:true
    clip: true

    property color color: Colours.white

    // This applies to some masking rectangles, that must match the colour of the background:
    property color backgroundColor: Colours.softkeyBackgroundGrey
    property bool isError: false

    // We need a bolder font for the internal text. Use the boldest we have.
    // Caution: Using this font, especially in the same file as Exo-Regular, seems to Just Work in Windows,
    // but not on target. To get it working here, I had to put it in another file AND set the font.styleName: "Black" at the point of use.
    // Otherwise, it would re-use the Exo-Regular. This is probably because the family names are the same.
    // If using this font somewhere else, actually test it on a real SDU!
    FontLoader { id: fontID; source:"qrc:/Fonts/Exo-Black.ttf"}

    // This has been delicately reverse-engineered from the prior implementation, to be a pixel-perfect (well, maybe half a pixel off)
    // replication of what was there using the ShaftBrake.svg. Scaling an image, even an svg, down this small did not look good on target.
    // The outer "brake" component is a full circle with the ends masked off by extra rectangles:
    Rectangle
    {
        id: brakeID
        anchors.centerIn: rootID
        height: 24
        width: 24
        radius: 24
        color: Colours.transparent
        border.color: rootID.color
        border.width: 2
    }

    // Top masking rectangle:
    Rectangle
    {
        anchors.top: brakeID.top
        anchors.left: rootID.left
        anchors.right: rootID.right
        height: 5
        color: rootID.backgroundColor
    }

    // Bottom masking rectangle:
    Rectangle
    {
        anchors.bottom: brakeID.bottom
        anchors.left: rootID.left
        anchors.right: rootID.right
        height: 5
        color: rootID.backgroundColor
    }

    // The Inner circle is drawn after, and therefore over the top of the masking rectangles:
    Rectangle
    {
        anchors.centerIn: rootID
        height: 18
        width: 18
        radius: 18
        color: Colours.transparent
        border.color: rootID.color
        border.width: 2
    }

    // Inner text:
    Text
    {
        // CenterIn is convenient but with such small items, even half a pixel off is noticeable.
        // Manually tuned for the visual weight being centered, rather than the Text item itself.
        anchors.top: rootID.top
        anchors.left: rootID.left
        anchors.topMargin: 0
        // ! and ? have different visual weight, so this needs quite fine-grained tuning to look perfect:
        anchors.leftMargin: rootID.isError ? 10.5 : 12
        // Using `fc-query` on Exo-Black.ttf, the metadata is:
        // family: "Exo"(s) "Exo Black"(s)
        // style: "Black"(s) "Regular"(s)
        // To differentiate in Linux (but not Windows...) we need to specify both the family and the style.
        font.family: fontID.name
        font.styleName: "Black"
        font.pointSize: 10
        text: rootID.isError ? "?" : "!"
        color: rootID.color
    }
}
