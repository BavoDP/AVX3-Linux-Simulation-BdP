import QtQuick 2.5
import "../CustomStyles"
import "../Components"

Item
{
    id: rootID
    anchors.fill: parent
    property QtObject propulsionLineViewModel
    property QtObject commonFeedbackViewModel

    // Make the spacing to evenly space the visible propulsionLines:
    readonly property int propulsionLineWidth: 50
    readonly property int evenSpacing: ( rootID.width - ( propulsionLineWidth * propulsionLineViewModel.count ) ) / ( propulsionLineViewModel.count + 1 )
    // As this margin is applied to both top and bottom, the height "lost" to margins is 2* this value.
    // The Message is 45 high, and the RPM bar is 30 high. This margin is chosen to make the Propulsion-Lines not change too
    // much when the message pops up, while making sure there's still enough space when there's an RPM bar in the way.
    // Ideally most of the space required for these elements will be taken up out of the margins, rather than the size of the
    // Propulsion-Lines. Care should be taken when changing this to ensure that the worst-cases still fit.
    readonly property int verticalMargin: propulsionLineViewModel.showMessage ? 2
                                        : commonFeedbackViewModel.showRPM ? 10 : 24
    readonly property int messageTopMargin: 4

    RPMBar
    {
        id: rpmRegionID
        commonFeedbackViewModel: rootID.commonFeedbackViewModel
        invertVessel: rootID.propulsionLineViewModel.invertVessel

        anchors.top: rootID.top
        anchors.left: rootID.left
        anchors.right: rootID.right
    }

    Rectangle
    {
        id: messageID
        // Use the Indicator Alarm and Indicator Alarm Text Colors:
        // This message will be White on Red normally, but when in NVIS it will switch to Black on Green for extra visibility
        color: Colours.indicatorAlarmColourBarRed
        anchors.top: rpmRegionID.bottom
        anchors.left: rootID.left
        anchors.right: rootID.right
        // Same as Indicator Area height and radius for the Alarm Colour bar (and same margin, so these line up exactly)
        height: propulsionLineViewModel.showMessage ? 45 : 0
        radius: 1
        visible: propulsionLineViewModel.showMessage
        anchors.topMargin: messageTopMargin

        StandardText
        {
            id: messageTextID
            font.pointSize: 17
            minimumPointSize: 10
            fontSizeMode: Text.Fit
            font.bold: true
            color: Colours.indicatorAlarmText
            anchors.fill: parent
            text: propulsionLineViewModel.message
            verticalAlignment: Text.AlignVCenter
        }
    }

    Row
    {
        id: rowID
        anchors.left: rootID.left
        anchors.right: rootID.right
        anchors.top: messageID.bottom
        anchors.bottom: rootID.bottom
        anchors.topMargin: rootID.verticalMargin
        anchors.bottomMargin: rootID.verticalMargin
        anchors.leftMargin: rootID.evenSpacing
        anchors.rightMargin: rootID.evenSpacing
        spacing: rootID.evenSpacing

        Repeater
        {
            id: propulsionLineRepeaterID
            model: propulsionLineViewModel.propulsionLineMode.length
            PropulsionLine {
                anchors.top: parent.top
                anchors.bottom: parent.bottom
                width: rootID.propulsionLineWidth
                mode: rootID.propulsionLineViewModel.propulsionLineMode[index]
                engineLocal: rootID.propulsionLineViewModel.engineLocal[index]
                electricMachineLocal: rootID.propulsionLineViewModel.electricMachineLocal[index]
                hybridFault: rootID.propulsionLineViewModel.hybridFault[index]
                jetFighterStatus: rootID.propulsionLineViewModel.jetFighterStatus[index]
                role: rootID.propulsionLineViewModel.role[index]
                nextMode: rootID.propulsionLineViewModel.nextMode[index]
                invert: rootID.propulsionLineViewModel.invertVessel
                jetImageScaling: propulsionLineViewModel.showMessage ? 0.8 : 1
            }
        }
    }
}
