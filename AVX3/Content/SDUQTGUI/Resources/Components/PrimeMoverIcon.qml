import QtQuick 2.5
import SDUGUITypes 1.0
import "../CustomStyles"
import "../Components"

Row
{
    id: rootID
    property string imageSource
    property bool shutdown : false
    property bool inLocal: false
    property int jetFighterStatus: SDUGUITypes.JETfighterStatus.NotFitted
    property bool invert: false
    property double maxHeight
    readonly property bool isVisible: ( shutdown || inLocal ||
                                        jetFighterStatus === SDUGUITypes.JETfighterStatus.Priming ||
                                        jetFighterStatus === SDUGUITypes.JETfighterStatus.Active )

    height: isVisible ? maxHeight : 0
    width: childrenRect.width
    rotation: invert ? 180 : 0

    spacing: 3

    Behavior on height
    {
        FadeInOutAnimation { targetID: rootID }
    }

    Image
    {
        id: indicatorImageID
        source: rootID.imageSource
        height: parent.height
        anchors.bottom: parent.bottom
        fillMode: Image.PreserveAspectFit

        SequentialAnimation
        {
            id: indicatorImageAnimationID
            loops: Animation.Infinite
            running: false
            OpacityAnimator { target: indicatorImageID; from: 0.0; to: 1.0; duration: 1000; easing.type: Easing.InOutQuad }
            OpacityAnimator { target: indicatorImageID; from: 1.0; to: 0.0; duration: 1000; easing.type: Easing.InOutQuad }
        }
    }
    Image
    {
        id: shutdownArrowID
        source: Images.path + "ShutdownArrow.svg"
        height: rootID.shutdown ? parent.height : 0
        anchors.bottom: parent.bottom
        fillMode: Image.PreserveAspectFit
        opacity: rootID.shutdown ? 1 : 0
        Behavior on opacity
        {
            FadeInOutAnimation { targetID: shutdownArrowID }
        }
        Behavior on height
        {
            FadeInOutAnimation { targetID: shutdownArrowID }
        }
    }
    Image
    {
        id: inLocalIconID
        source: Images.path + "InLocalIcon.svg"
        height: rootID.inLocal ? parent.height : 0
        anchors.bottom: parent.bottom
        fillMode: Image.PreserveAspectFit
        opacity: rootID.inLocal ? 1 : 0
        Behavior on opacity
        {
            FadeInOutAnimation { targetID: inLocalIconID }
        }
        Behavior on height
        {
            FadeInOutAnimation { targetID: inLocalIconID }
        }
    }

    states:
    [
        State
        {
            name: "fifiActive"
            when: rootID.jetFighterStatus === SDUGUITypes.JETfighterStatus.Active
            PropertyChanges { target: indicatorImageID; opacity: 1.0; }
        },

        State
        {
            name: "fifiPriming"
            when: rootID.jetFighterStatus === SDUGUITypes.JETfighterStatus.Priming
            PropertyChanges { target: indicatorImageAnimationID; running: true; }
        }
    ]
}