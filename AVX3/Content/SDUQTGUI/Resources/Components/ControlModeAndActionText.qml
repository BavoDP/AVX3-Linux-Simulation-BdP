import QtQuick 2.5
import SDUGUITypes 1.0
import "../CustomStyles"
import "../Components"

StandardText
{
    id: rootID
    property int state

    height: implicitHeight
    text: ""
    font.pointSize: 14
    // PENDING: All text is waiting for final definition
    states:
    [
        State
        {
            name: "thrustManoeuvring"
            when: rootID.state === SDUGUITypes.ControlModeAndAction.ThrustManoeuvring
            PropertyChanges
            {
                target: rootID
                text: ""
            }
        },

        State
        {
            name: "thrustHold"
            when: rootID.state === SDUGUITypes.ControlModeAndAction.ThrustHold
            PropertyChanges
            {
                target: rootID
                text: "Thrust HOLD"
            }
        },

        State
        {
            name: "velocity"
            when: rootID.state === SDUGUITypes.ControlModeAndAction.Velocity
            PropertyChanges
            {
                target: rootID
                text: "Manoeuvring"
            }
        },

        State
        {
            name: "velocityHold"
            when: rootID.state === SDUGUITypes.ControlModeAndAction.VelocityHold
            PropertyChanges
            {
                target: rootID
                text: "Manoeuvre HOLD"
            }
        },

        State
        {
            name: "stationKeepingHold"
            when: rootID.state === SDUGUITypes.ControlModeAndAction.StationKeepingHold
            PropertyChanges
            {
                target: rootID
                text: "Station Keeping ON"
            }
        },

        State
        {
            name: "stationKeepingManoeuvring"
            when: rootID.state === SDUGUITypes.ControlModeAndAction.StationKeepingManoeuvring
            PropertyChanges
            {
                target: rootID
                text: "Manoeuvring"
            }
        },

        State
        {
            name: "virtualAnchorHold"
            when: rootID.state === SDUGUITypes.ControlModeAndAction.VirtualAnchorHold
            PropertyChanges
            {
                target: rootID
                text: "Virtual Anchor ON (15m)"
            }
        },

        State
        {
            name: "virtualAnchorManoeuvring"
            when: rootID.state === SDUGUITypes.ControlModeAndAction.VirtualAnchorManoeuvring
            PropertyChanges
            {
                target: rootID
                text: "Manoeuvring"
            }
        },

        State
        {
            name: "advancedControlExternalManoeuvring"
            when: rootID.state === SDUGUITypes.ControlModeAndAction.AdvancedControlExternalManoeuvring
            PropertyChanges
            {
                target: rootID
                text: "JETanchor Setup ON"
            }
        },

        State
        {
            name: "advancedControlExternalHold"
            when: rootID.state === SDUGUITypes.ControlModeAndAction.AdvancedControlExternalHold
            PropertyChanges
            {
                target: rootID
                text: "JETanchor Setup ON"
            }
        },

        State
        {
            name: "thrustExternalManoeuvring"
            when: rootID.state === SDUGUITypes.ControlModeAndAction.ThrustExternalManoeuvring
            PropertyChanges
            {
                target: rootID
                text: "Three Axis Setup ON"
            }
        },

        State
        {
            name: "thrustExternalHold"
            when: rootID.state === SDUGUITypes.ControlModeAndAction.ThrustExternalHold
            PropertyChanges
            {
                target: rootID
                text: "Three Axis Setup ON"
            }
        },

        State
        {
            name: "headingAndVelocityManoeuvring"
            when: rootID.state === SDUGUITypes.ControlModeAndAction.HeadingAndVelocityManoeuvring
            PropertyChanges
            {
                target: rootID
                text: "Heading And Velocity"
            }
        },

        State
        {
            name: "headingAndVelocityHold"
            when: rootID.state === SDUGUITypes.ControlModeAndAction.HeadingAndVelocityHold
            PropertyChanges
            {
                target: rootID
                text: "Heading And Velocity OFF"
            }
        }
    ]
}