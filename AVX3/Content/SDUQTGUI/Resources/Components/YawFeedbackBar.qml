import QtQuick 2.5
import "../CustomStyles"

Canvas
{
    id: rootID
    antialiasing: true
    height: 50
    width: 150

    property color borderColor: Colours.lightGrey
    property color innerColor: Colours.blue
    property color dotColor: Colours.white
    property int value: 0

    readonly property bool valueIsValid: ( value >= -100 && value <= 100 )

    readonly property int radius: 90
    readonly property int innerWidth: 10
    readonly property int borderThickness: 2
    readonly property int innerMargin: ( borderThickness / 2 ) + 2
    // Hand tuned for the little borders at the side of the bar
    readonly property int edgeXMargin: 26
    readonly property int edgeYMargin: 16

    onBorderColorChanged:
    {
        requestPaint();
    }

    onInnerColorChanged:
    {
        requestPaint();
    }

    onValueChanged:
    {
       requestPaint();
    }

    Behavior on value
    {
        SmoothMovementAnimation {}
    }

    onPaint:
    {
        var ctx = getContext("2d");
        ctx.save();
        ctx.clearRect(0, 0, rootID.width, rootID.height);

        var centreX = width / 2;
        // 1.5*PI is 270 degrees, which is the top of an arc in the canvas.
        // 1.25*PI is 45 degrees less, 1.75*PI is 45 degrees more.
        var zeroPoint = Math.PI * 1.5;
        var span = Math.PI * 0.22;
        // Reduced for the actual indicator to ensure it doesn't go over the end borders
        var reducedSpan = Math.PI * 0.21;

        // Draw the inner arcs depending on the value
        if (rootID.valueIsValid)
        {
            ctx.beginPath();
            var valueInRadians = reducedSpan * value / 100;
            var endPoint = zeroPoint + valueInRadians;
            var isPositive = rootID.value >= 0;
            // If positive draw clockwise then anti-clockwise. If negative draw anti-clockwise then clockwise
            ctx.arc(centreX, rootID.borderThickness + rootID.radius + innerMargin, rootID.radius, zeroPoint, endPoint, !isPositive);
            ctx.arc(centreX, rootID.borderThickness + rootID.radius + innerMargin, rootID.radius - innerWidth, endPoint, zeroPoint, isPositive);

            ctx.closePath();
            ctx.fillStyle = rootID.innerColor;
            ctx.fill();
        }

        // Draw the Outline arc and edges
        ctx.beginPath();
        ctx.lineTo(rootID.edgeXMargin,  height - rootID.edgeYMargin);
        ctx.arc(centreX, rootID.borderThickness + rootID.radius, rootID.radius, zeroPoint - span, zeroPoint + span, false);
        ctx.lineTo(width - rootID.edgeXMargin, height - rootID.edgeYMargin);

        ctx.strokeStyle = rootID.borderColor;
        ctx.lineWidth = borderThickness;
        ctx.stroke();

        // Draw the centre dot
        ctx.beginPath();
        ctx.arc(centreX, rootID.borderThickness + innerMargin + ( innerWidth / 2 ), ( ( innerWidth ) / 2 ), 0, Math.PI * 2, false);
        ctx.fillStyle = rootID.dotColor;
        ctx.fill();

        ctx.lineWidth = ( innerWidth / 2 ) - innerMargin;
        ctx.strokeStyle = Colours.black
        ctx.stroke();

        ctx.restore();

    }
}

