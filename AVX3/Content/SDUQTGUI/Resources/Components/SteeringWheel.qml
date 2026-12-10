import QtQuick 2.5
import SDUGUITypes 1.0
import "../CustomStyles"

Column
{
    id: rootID
    property alias text: labelID.text
    property int mode: SDUGUITypes.AlignmentMode.Normal

    property int inControlValue: 0
    property int targetValue: 0
    property int inputValue: 0
    property int alignment: SDUGUITypes.Alignment.NotAligned

    height: steeringWheelID.height + labelID.height + spacing
    width: steeringWheelID.width
    spacing: 5

    Item
    {
        id: steeringWheelID
        width: wheelImageID.sourceSize.width
        height: wheelImageID.sourceSize.height

        // These properties are tied directly to the SteeringWheel.svg image
        // Alter at your own risk!
        readonly property int zeroX: 99
        readonly property int zeroY: 10
        readonly property int ellipseXRadius: 115
        readonly property int ellipseYRadius: 45
        readonly property double radiansPerPercent: 0.95

        readonly property int helmRadius: 8

        function isValid( value )
        {
           return ( value >= -100 && value <= 100 );
        }

        function getX( value )
        {
            if ( isValid( value ) === false )
            {
                value = 0;
            }
            return ( zeroX - ( helmRadius ) + ( Math.sin( radiansPerPercent * value / 100 ) * ellipseXRadius ) );
        }

        function getY( value )
        {
            if ( isValid( value ) === false )
            {
                value = 0;
            }
            return ( zeroY + ellipseYRadius - ( helmRadius ) - ( Math.cos( radiansPerPercent * value / 100 ) * ellipseYRadius ) );
        }

        Image
        {
            id: wheelImageID
            source: Images.path + "SteeringWheel.svg"
        }

        Helm
        {
            id: inControlID
            type: 0
            radius: steeringWheelID.helmRadius
            x: steeringWheelID.getX( rootID.inControlValue )
            y: steeringWheelID.getY( rootID.inControlValue )
            visible: steeringWheelID.isValid( rootID.inControlValue )
        }

        Helm
        {
            id: targetID
            type: 1
            radius: steeringWheelID.helmRadius
            x: steeringWheelID.getX( rootID.targetValue )
            y: steeringWheelID.getY( rootID.targetValue )
            visible: steeringWheelID.isValid( rootID.targetValue )
        }

        Helm
        {
            id: inputID
            alignment: rootID.alignment
            type: 2
            radius: steeringWheelID.helmRadius
            x: steeringWheelID.getX( rootID.inputValue )
            y: steeringWheelID.getY( rootID.inputValue )
            visible: steeringWheelID.isValid( rootID.inputValue )
        }

        states:
        [
            State
            {
                name: "normal"
                when: ( rootID.mode === SDUGUITypes.AlignmentMode.Normal )
                PropertyChanges
                {
                    target: targetID
                    visible: false
                }
                PropertyChanges
                {
                    target: inputID
                    visible: false
                }
            },

            State
            {
                name: "steeringAlign"
                when: ( rootID.mode === SDUGUITypes.AlignmentMode.AutopilotAlign ) || ( rootID.mode === SDUGUITypes.AlignmentMode.ControlSetAlign )
                PropertyChanges
                {
                    target: inControlID
                    visible: false
                }
            },

            State
            {
                name: "leverAlign"
                when: ( rootID.mode === SDUGUITypes.AlignmentMode.ThrottleIdle )
                // Don't show anything:
                PropertyChanges
                {
                    target: targetID
                    visible: false
                }
                PropertyChanges
                {
                    target: inputID
                    visible: false
                }
                PropertyChanges
                {
                    target: inControlID
                    visible: false
                }
            }
        ]
    }

    StandardText
    {
        id: labelID
        anchors.horizontalCenter: rootID.horizontalCenter
        text: ""
    }
}
