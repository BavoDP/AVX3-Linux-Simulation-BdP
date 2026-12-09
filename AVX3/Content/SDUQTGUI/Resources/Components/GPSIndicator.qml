import QtQuick 2.5
import SDUGUITypes 1.0
import "../CustomStyles"

Item
{
    id: rootID
    property int state

    height: 30
    width: 30

    Image
    {
        id: gpsIconID
        anchors.fill: rootID
        fillMode: Image.PreserveAspectFit
    }
    StandardText
    {
        id: gpsTextID
        anchors.left: gpsIconID.right
        anchors.bottom: gpsIconID.bottom
        anchors.leftMargin: 1
        text: ""
        font.pointSize: 10
    }

    states:
    [
        State
        {
            name: "noFix"
            when: rootID.state === SDUGUITypes.GPSState.NoFix
            PropertyChanges
            {
                target: gpsTextID
                text: "X"
            }
            PropertyChanges
            {
                target: gpsIconID
                source: Images.path + "GPS0.svg"
            }
        },

        State
        {
            name: "okFix"
            when: rootID.state === SDUGUITypes.GPSState.OKFix
            PropertyChanges
            {
                target: gpsTextID
                text: "3d"
            }
            PropertyChanges
            {
                target: gpsIconID
                source: Images.path + "GPS1.svg"
            }
        },

        State
        {
            name: "goodFix"
            when: rootID.state === SDUGUITypes.GPSState.GoodFix
            PropertyChanges
            {
                target: gpsTextID
                text: "3D"
            }
            PropertyChanges
            {
                target: gpsIconID
                source: Images.path + "GPS2.svg"
            }
        },

        State
        {
            name: "notRelevant"
            when: rootID.state === SDUGUITypes.GPSState.NotRelevant
            PropertyChanges
            {
                target: rootID
                opacity: 0
            }
        }
    ]

    Behavior on opacity
    {
        FadeInOutAnimation { targetID: rootID; duration: 100 }
    }
}
