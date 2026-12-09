import QtQuick 2.5
import QtQuick.Window 2.2
import "../CustomStyles"
import "../Components"

//  +---------+-+--------------------------+
//  |    I    | |                          |
//  |    n    | |                          |
//  |    d    | |                          |
//  |    i    | |                          |
//  |    c    | |                          |
//  |    a    | |         MAIN Area        |
//  |    t    | |                          |
//  |    o    | |                          |
//  |    r    | |                          |
//  |   Area  | |                          |
//  +-----------+--------------------------+
//  |               Softkey Area           |
//  |                                      |
//  +--------------------------------------+

Window
{
    id: rootID
    readonly property int sduTopMargin: 4
    visible: true
    width: 480
    height: 273
    title: "SDUQtGUI"
    color: Colours.black
    flags: main.frameless ? Qt.FramelessWindowHint : Qt.Window

    Binding
    {
        target: Colours
        property: "nightVisionColourModeIsEnabled"

        value: main.inNightVisionColour
    }

    Binding
    {
        target: Images
        property: "path"
        value: main.inNightVisionColour ? "qrc:/Images/NVIS/" : "qrc:/Images/"
    }

    IndicatorArea
    {
        id: indicatorAreaID
        width: 90
        height: 232
        anchors.top: parent.top
        anchors.topMargin: sduTopMargin
        indicatorAreaViewModel: indicatorArea
        batteryStatusViewModel: mainArea.aggregatedBatteryStatus
        shoreChargingViewModel: mainArea.shoreCharging
        opacity: 0.0
        visible: main.inSupportExternalProgramming === false
    }

    SoftkeyArea
    {
        id: softkeyAreaID
        anchors.right: parent.right
        anchors.left: parent.left
        anchors.bottom: parent.bottom
        anchors.top: indicatorAreaID.bottom
        softkeyAreaViewModel: softkeyArea
        opacity: 0.0
        visible: main.inSupportExternalProgramming === false
    }

    MainArea
    {
        id: mainAreaID
        anchors.left: mainArea.widescreen ? parent.left : indicatorAreaID.right
        anchors.leftMargin: mainArea.widescreen ? 0 : 5
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.bottom: softkeyAreaID.top
        anchors.bottomMargin: 5
        mainAreaViewModel: mainArea
        visible: main.inSupportExternalProgramming === false
    }

    ExternalSoftwareUpdateScreen
    {
        id: externalSoftwareUpdateScreenID
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.bottom: parent.bottom
        wifiSettingsViewModel: mainArea.wifiSettings
        visible: main.inSupportExternalProgramming === true
    }

    // Startup animations:
    OpacityAnimator
    {
        id: indicatorStartupAnimationID
        target: indicatorAreaID
        to: 1.0
        duration: 5
        running: false
    }
    OpacityAnimator
    {
        id: softkeyStartupAnimationID
        target: softkeyAreaID
        to: 1.0
        duration: 5
        running: false
    }

    Timer
    {
        interval: 500
        running: true
        onTriggered:
        {
            indicatorStartupAnimationID.running = true;
            softkeyStartupAnimationID.running = true;
        }
    }

    // Frame-rate counter
    // Approach taken from https://gist.github.com/torarnv/2856d255936bbb24d29a
    // which uses a dummy infinite NumberAnimation to count frames.
    // Animations with no interval always run at the native frame rate, so the onFrameObserverChanged frame counter
    // should correspond with the actual frame timing.
    // It then uses a timer to draw the FPS once per second.
    Rectangle
    {
        anchors.top: parent.top
        anchors.right: parent.right
        anchors.topMargin: 5
        anchors.rightMargin: 8
        width: 24
        height: 18
        opacity: 0.7
        radius: 5
        // If !main.enableFPSCounter, the fpsProbe will be de-activated and will report -1.
        // If it is enabled, this prevents it from displaying anything until after the first sample has been performed.
        visible: fpsProbe.fps >= 0
        color:
        {
            if (fpsProbe.fps < 30)
            {
                return "red";
            }
            if (fpsProbe.fps < 45)
            {
                return "orange"
            }
            else
            {
                return "transparent"
            }
        }

        StandardText
        {
            anchors.fill: parent
            text: fpsProbe.fps
            verticalAlignment: Text.AlignVCenter
        }

        Timer
        {
            id: fpsProbe

            property int fps: -1
            property int frames: 0

            property double previousTime: 0

            repeat: true
            interval: 1000
            running: main.enableFPSCounter

            onTriggered:
            {
                if (!previousTime)
                {
                    previousTime = new Date().getTime();
                }

                var currentTime = new Date().getTime();

                fps = frames / ((currentTime - previousTime) / 1000);
                frames = 0;

                previousTime = currentTime;
            }

            property real frameObserver
            NumberAnimation on frameObserver
            {
                from: 0; to: 1;
                loops: Animation.Infinite;
                duration: 1000
            }

            onFrameObserverChanged:
            {
                frames++;
                update();
            }
        }
    }
}
