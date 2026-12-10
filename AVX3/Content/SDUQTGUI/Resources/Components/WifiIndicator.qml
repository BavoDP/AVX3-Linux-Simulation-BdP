import QtQuick 2.5
import SDUGUITypes 1.0
import "../CustomStyles"

Rectangle
{
    id: rootID
    property int wifiState

    height: wifiIconID.height+1
    width: wifiIconID.width+1
    radius: (wifiIconID.height+1) / 4
    color: Colours.transparent
    visible: true
    Image
    {
        id: wifiIconID
        anchors.centerIn: rootID
        source: Images.path + "Wifi.svg"
        visible: rootID.visible
    }
    states:
    [
        State
        {
            name: "disabled"
            when: rootID.wifiState === SDUGUITypes.WifiState.Disabled
            PropertyChanges
            {
                target: rootID
                opacity: 0
            }
        },

        State
        {
            name: "wifiEnabledHere"
            when: rootID.wifiState === SDUGUITypes.WifiState.EnabledHere
            PropertyChanges
            {
                target: rootID
                opacity: 1
                color: Colours.menuBlue
            }
        },

        State
        {
            name: "wifiEnabledElsewhere"
            when: rootID.wifiState === SDUGUITypes.WifiState.EnabledElsewhere
            PropertyChanges
            {
                target: rootID
                opacity: 1
                color: Colours.lightGrey
            }
        }

    ]
    Behavior on opacity
    {
        SmoothOpacityAnimator {}
    }
}
