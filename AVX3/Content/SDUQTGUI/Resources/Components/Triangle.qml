import QtQuick 2.5

Canvas
{
    id: rootID
    antialiasing: true

    property color color
    property color borderColor: color
    property int borderWidth: 1
    property int direction: pointingUp
    readonly property int pointingUp: 0
    readonly property int pointingLeft: 1
    readonly property int pointingRight: 2

    onColorChanged:
    {
        requestPaint();
    }

    onBorderColorChanged:
    {
        requestPaint();
    }

    onDirectionChanged:
    {
        requestPaint();
    }

    onPaint:
    {
        var ctx = getContext("2d");
        ctx.save();
        ctx.clearRect(0, 0, rootID.width, rootID.height);

        ctx.strokeStyle = rootID.borderColor;
        ctx.fillStyle = rootID.color

        ctx.lineWidth = rootID.borderWidth
        ctx.globalAlpha = 1.0
        ctx.lineJoin = "miter";
        ctx.beginPath();

        // draw the triangle
        if ( rootID.direction === rootID.pointingUp )
        {
            // (bottom left -> bottom right -> top -> close)
            ctx.moveTo(0, rootID.height );
            ctx.lineTo(rootID.width, rootID.height);
            ctx.lineTo(rootID.width / 2, 0);
        }
        else if ( rootID.direction === rootID.pointingLeft )
        {
            // (top right -> bottom right -> middle left -> close)
            ctx.moveTo(rootID.width, 0 );
            ctx.lineTo(rootID.width, rootID.height);
            ctx.lineTo(0, rootID.height / 2);
        }
        else if ( rootID.direction === rootID.pointingRight )
        {
            // (top left -> bottom left -> middle right -> close)
            ctx.moveTo(0, 0 );
            ctx.lineTo(0, rootID.height);
            ctx.lineTo(rootID.width, rootID.height / 2);
        }

        ctx.closePath();

        ctx.fill();
        ctx.stroke();

        ctx.restore();
    }
}
