import QtQuick 2.5
import SDUGUITypes 1.0
import "../CustomStyles"

Column
{
    id: rootID
    property alias text: labelID.text
    property int mode: SDUGUITypes.AlignmentMode.Normal

    property int inControlValue0: 0
    property int inControlValue1: 0
    property int targetValue0: 0
    property int targetValue1: 0
    property int inputValue0: 0
    property int inputValue1: 0
    property bool bipolar0: false
    property bool bipolar1: false

    property int alignment0: SDUGUITypes.Alignment.NotAligned
    property int alignment1: SDUGUITypes.Alignment.NotAligned

    property bool isLeftSide: false
    property int leverType: SDUGUITypes.LeverType.Unknown
    property int mixedLeverOrientation: SDUGUITypes.MixedLeverOrientation.Unknown

    height: dualLeverID.height + labelID.height
    width: dualLeverID.width
    spacing: 10

    Item
    {
        id: dualLeverID

        width: leverImageID.sourceSize.width
        height: leverImageID.sourceSize.height

        // Shrink the space slightly so the levers don't go too far
        readonly property int usableMargin: 7
        readonly property int usableHeight: height - ( 2 * usableMargin )
        readonly property int usableY: y + usableMargin

        readonly property int leverHeight: 10

        function isValid( value, bipolar )
        {
            if ( bipolar )
            {
                return ( value >= -100 && value <= 100 );
            }
            else
            {
                return ( value >= 0 && value <= 100 );
            }
        }

        function getY( value, bipolar)
        {
            if ( isValid( value, bipolar ) === false )
            {
                value = 0;
            }

            if ( bipolar )
            {
                return ( usableY - ( leverHeight / 2 ) + ( ( 100 - value ) * usableHeight / 200 ) );
            }
            else
            {
                return ( usableY - ( leverHeight / 2 ) + ( ( 100 - value ) * usableHeight / 100 ) );
            }
        }

        Image
        {
            id: leverImageID
            source:
            {
                switch ( leverType )
                {
                    case SDUGUITypes.LeverType.Separate:
                        return bipolar0 ? Images.path + "LeverBodyReverse.svg" : Images.path + "LeverBodyThrottle.svg"

                    case SDUGUITypes.LeverType.Combined:
                        return Images.path + "LeverBodyCombined.svg"

                    case SDUGUITypes.LeverType.Mixed:
                    {
                        switch ( mixedLeverOrientation )
                        {
                         case SDUGUITypes.MixedLeverOrientation.ThrottleLeft:
                             return Images.path + "LeverBodyMTTL.svg"
                         case SDUGUITypes.MixedLeverOrientation.DualThrottleLeft:
                             return Images.path + "LeverBodyMTTL.svg"
                         case SDUGUITypes.MixedLeverOrientation.ThrottleRight:
                             return Images.path + "LeverBodyMTTR.svg"
                         case SDUGUITypes.MixedLeverOrientation.DualThrottleRight:
                             return Images.path + "LeverBodyMTTR.svg"
                         case SDUGUITypes.MixedLeverOrientation.ThrottleInner:
                             return isLeftSide ? Images.path + "LeverBodyMTTR.svg" : Images.path + "LeverBodyMTTL.svg"
                         case SDUGUITypes.MixedLeverOrientation.ThrottleOuter:
                             return isLeftSide ? Images.path + "LeverBodyMTTL.svg" : Images.path + "LeverBodyMTTR.svg"
                         case SDUGUITypes.MixedLeverOrientation.Unknown:
                         default:
                             return "";
                        }
                    }

                    case SDUGUITypes.LeverType.Unknown:
                    default:
                        return "";
                }
            }
        }

        Lever
        {
            id: inControl0ID
            type: SDUGUITypes.ControlType.InControl
            anchors.left: dualLeverID.left
            height: dualLeverID.leverHeight
            y: dualLeverID.getY( rootID.inControlValue0, rootID.bipolar0 )
            visible: dualLeverID.isValid( rootID.inControlValue0, rootID.bipolar0 )
        }

        Lever
        {
            id: inControl1ID
            isRightLever: true
            type: SDUGUITypes.ControlType.InControl
            anchors.left: dualLeverID.left
            height: dualLeverID.leverHeight
            y: dualLeverID.getY( rootID.inControlValue1, rootID.bipolar1 )
            visible: dualLeverID.isValid( rootID.inControlValue1, rootID.bipolar1 )
        }

        Lever
        {
            id: target0ID
            type: SDUGUITypes.ControlType.Target
            anchors.left: dualLeverID.left
            height: dualLeverID.leverHeight
            alignment: rootID.alignment0
            y: dualLeverID.getY( rootID.targetValue0, rootID.bipolar0 )
            visible: dualLeverID.isValid( rootID.targetValue0, rootID.bipolar0 )
        }

        Lever
        {
            id: target1ID
            isRightLever: true
            type: SDUGUITypes.ControlType.Target
            anchors.left: dualLeverID.left
            height: dualLeverID.leverHeight
            alignment: rootID.alignment1
            y: dualLeverID.getY( rootID.targetValue1, rootID.bipolar1 )
            visible: dualLeverID.isValid( rootID.targetValue1, rootID.bipolar1 )
        }

        Lever
        {
            id: input0ID
            type: SDUGUITypes.ControlType.Input
            anchors.left: dualLeverID.left
            height: dualLeverID.leverHeight
            alignment: rootID.alignment0
            y: dualLeverID.getY( rootID.inputValue0, rootID.bipolar0 )
            visible: dualLeverID.isValid( rootID.inputValue0, rootID.bipolar0 )
        }

        Lever
        {
            id: input1ID
            isRightLever: true
            type: SDUGUITypes.ControlType.Input
            anchors.left: dualLeverID.left
            height: dualLeverID.leverHeight
            alignment: rootID.alignment1
            y: dualLeverID.getY( rootID.inputValue1, rootID.bipolar1 )
            visible: dualLeverID.isValid( rootID.inputValue1, rootID.bipolar1 )
        }

        states:
        [
            State
            {
                name: "normal"
                when: ( rootID.mode === SDUGUITypes.AlignmentMode.Normal )
                PropertyChanges
                {
                    target: target0ID
                    visible: false
                }
                PropertyChanges
                {
                    target: target1ID
                    visible: false
                }
                PropertyChanges
                {
                    target: input0ID
                    visible: false
                }
                PropertyChanges
                {
                    target: input1ID
                    visible: false
                }
            },

            State
            {
                name: "steeringAlign"
                when: ( rootID.mode === SDUGUITypes.AlignmentMode.AutopilotAlign )
                // Don't show anything
                PropertyChanges
                {
                    target: target0ID
                    visible: false
                }
                PropertyChanges
                {
                    target: target1ID
                    visible: false
                }
                PropertyChanges
                {
                    target: input0ID
                    visible: false
                }
                PropertyChanges
                {
                    target: input1ID
                    visible: false
                }
                PropertyChanges
                {
                    target: inControl0ID
                    visible: false
                }
                PropertyChanges
                {
                    target: inControl1ID
                    visible: false
                }
            },

            State
            {
                name: "leverAlign"
                when: ( rootID.mode === SDUGUITypes.AlignmentMode.ControlSetAlign ) || ( rootID.mode === SDUGUITypes.AlignmentMode.ThrottleIdle )
                PropertyChanges
                {
                    target: inControl0ID
                    visible: false
                }
                PropertyChanges
                {
                    target: inControl1ID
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

