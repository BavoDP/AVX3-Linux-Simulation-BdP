import QtQuick 2.5
import SDUGUITypes 1.0
import "../CustomStyles"
import "../Components"

Item
{
    function modeColour(mode)
    {
        switch (mode)
        {
            // Electric:
            case SDUGUITypes.HybridColourID.Green:
            case SDUGUITypes.HybridColourID.FlashingGreen:
                return Colours.hybridGreen;
            // Generation:
            case SDUGUITypes.HybridColourID.Blue:
            case SDUGUITypes.HybridColourID.FlashingBlue:
                return Colours.hybridBlue;
            // Boost:
            case SDUGUITypes.HybridColourID.DarkGreen:
            case SDUGUITypes.HybridColourID.FlashingDarkGreen:
                return Colours.hybridDarkGreen;
            // Diesel:
            case SDUGUITypes.HybridColourID.Orange:
            case SDUGUITypes.HybridColourID.FlashingOrange:
                return Colours.hybridOrange;
            // Extended Hybrid
            case SDUGUITypes.HybridColourID.Brown:
            case SDUGUITypes.HybridColourID.FlashingBrown:
                return Colours.hybridBrown;
            // Failsafe:
            case SDUGUITypes.HybridColourID.Fault:
            case SDUGUITypes.HybridColourID.FlashingFault:
               return Colours.hybridFault;
            // unhandled:
            default:
                return Colours.hybridBlack;
        }
    }
    function isEngaging(mode)
    {
        switch (mode)
        {
            case SDUGUITypes.HybridColourID.FlashingOrange:
            case SDUGUITypes.HybridColourID.FlashingGreen:
            case SDUGUITypes.HybridColourID.FlashingBlue:
            case SDUGUITypes.HybridColourID.FlashingDarkGreen:
            case SDUGUITypes.HybridColourID.FlashingFault:
                return true;
            default:
                return false;
        }
    }
    id: rootID

    // To fit an extra icon, only show the "RPM" label for single and twin jets.
    // It is still useful for those configurations, because it avoids the "contextless floating number"
    // phenomenon, and we have more than enough room for it anyway.
    readonly property bool showRPMUnitsLabel: rootID.commonFeedbackViewModel.pLineCount <= 2
    // This is a magic number that approximates the size of 4-digit RPM value and its RPM text on Exo-Regular font. Will be used for margins from an anchor.
    readonly property int rpmUnitsLabelSize: 50
    readonly property int rpmTextSize: 50
    readonly property int ztesIconSize: 18
    readonly property int spacing : 5
    readonly property int valueAndRPMTextSize: rpmTextSize + ( spacing * 2 ) + ztesIconSize + ( showRPMUnitsLabel ? rpmUnitsLabelSize : 0 )
    property QtObject commonFeedbackViewModel
    property bool invertVessel: false

    // "Even spacing", used between the RPM items, and for the left and right margins (hence the +1 in the denominator)
    readonly property int evenSpacing: ( rootID.width - ( valueAndRPMTextSize * commonFeedbackViewModel.pLineCount ) ) / ( commonFeedbackViewModel.pLineCount + 1 )
    // Due to integer division / finite pixel rendering, if we just use evenSpacing for the left margin,
    // the right margin may end up being too big, and this can be quite noticeable for 4 jet layouts
    // when the power mode bars are drawn. To keep things centred, we add half the remainder to the left margin.
    readonly property int evenSpacingRemainder: ( rootID.width - ( valueAndRPMTextSize * commonFeedbackViewModel.pLineCount ) ) % ( commonFeedbackViewModel.pLineCount + 1 )

    height: commonFeedbackViewModel.showRPM ? 30 : 0
    visible: commonFeedbackViewModel.showRPM

    function toRPMString( value )
    {
        return ( -8000 <= value ) && ( value <= 8000 ) ? value.toString() : "---"
    }

    Row
    {
        id: rowID
        anchors.top: rootID.top
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.leftMargin: rootID.evenSpacing + ( rootID.evenSpacingRemainder / 2 )
        spacing: rootID.evenSpacing
        layoutDirection: invertVessel ? Qt.RightToLeft : Qt.LeftToRight

        Repeater
        {
            id: rpmsRepeaterID
            model: rootID.commonFeedbackViewModel.pLineCount
            Item
            {
                id: textAreaID
                width: rootID.valueAndRPMTextSize
                height: rootID.height - 1

                Image
                {
                    id: ztesIconID
                    anchors.bottom: parent.bottom
                    anchors.bottomMargin: 4
                    anchors.right: textAreaID.right
                    width: rootID.ztesIconSize
                    fillMode: Image.PreserveAspectFit
                    source: Images.path + "ZTES.svg"

                    opacity: rootID.commonFeedbackViewModel.zeroThrustElectricStopIsActive[index] ? 1 : 0
                    Behavior on opacity
                    {
                        FadeInOutAnimation { targetID: ztesIconID }
                    }
                }

                Image
                {
                    id: powerLimitIconID
                    anchors.bottom: parent.bottom
                    anchors.bottomMargin: 4
                    anchors.right: textAreaID.right
                    width: rootID.ztesIconSize
                    fillMode: Image.PreserveAspectFit
                    source: Images.path + "PowerLimit.svg"

                    opacity: ( rootID.commonFeedbackViewModel.powerLimitIsActive[index] &&
                              !rootID.commonFeedbackViewModel.zeroThrustElectricStopIsActive[index] ) ? 1 : 0
                    Behavior on opacity
                    {
                        FadeInOutAnimation { targetID: powerLimitIconID }
                    }
                }

                StandardText
                {
                    id: rpmUnitsLabelID
                    anchors.verticalCenter: textAreaID.verticalCenter
                    anchors.right: ztesIconID.left
                    anchors.rightMargin: rootID.spacing
                    text: " RPM"
                    visible: showRPMUnitsLabel
                    width: showRPMUnitsLabel ? rpmUnitsLabelSize : 0
                }

                StandardText
                {
                    anchors.verticalCenter: textAreaID.verticalCenter
                    anchors.right: rpmUnitsLabelID.left
                    text: toRPMString( rootID.commonFeedbackViewModel.shaftSpeedRPMs[index] )
                }
            }
        }
    }
    Row
    {
        id: powerModeRowID
        anchors.bottom: parent.bottom
        anchors.left: parent.left
        anchors.right: parent.right
        // For the power mode indicators, we fix the width between them and then calculate the width
        // and margin to given even spacing lined up with the RPM items
        spacing: 6
        // This looks a little weird, but it's a simplification of
        // evenSpacing + ( evenSpacingRemainder / 2 ) - ( evenSpacing - spacing ) / 2
        // where (evenSpacing - spacing)/2 is how much the power mode rectangles overhang the RPM items
        property int marginSize: ( rootID.evenSpacing + rootID.evenSpacingRemainder + spacing ) / 2
        anchors.leftMargin: marginSize
        visible: rootID.commonFeedbackViewModel.showPowerMode
        layoutDirection: invertVessel ? Qt.RightToLeft : Qt.LeftToRight

        Repeater
        {
            id: powerModeRepeaterID
            model: rootID.commonFeedbackViewModel.pLineCount

            Rectangle
            {
                id: plineLineID
                anchors.bottom: parent.bottom
                color: rootID.modeColour( rootID.commonFeedbackViewModel.pLinePowerMode[index] )
                // This is:
                // ( total width - ( left margin + right margin + total spacing between the lines ) ) / number of lines
                width: ( rootID.width - ( powerModeRowID.marginSize * 2 ) - ( commonFeedbackViewModel.pLineCount - 1 ) * parent.spacing ) / ( commonFeedbackViewModel.pLineCount )
                height: 3
                radius: 8
                opacity: rootID.isEngaging( rootID.commonFeedbackViewModel.pLinePowerMode[index] ) ? animationSyncID.opacity : 1.0
            }
        }
    }

    // Share the animation between the circles (plineCircleID) so it's synchronised:
    // If just one side is engaging then it should start from the beginning,
    // but if the other side starts engaging it should just immediately match the other.
    // This item won't actually be drawn (it has neither colour nor size)
    // but its opacity value will be used by power mode line when required.
    Item
    {
        id: animationSyncID
        SequentialAnimation
        {
            id: animationID
            loops: Animation.Infinite
            running: true

            PropertyAnimation
            {
                target: animationSyncID
                property: "opacity"
                duration: 250
                from: 1.0
                to: 0.0
                easing.type: Easing.InOutQuad
            }
            PropertyAnimation
            {
                target: animationSyncID
                property: "opacity"
                duration: 250
                from: 0.0
                to: 1.0
                easing.type: Easing.InOutQuad
            }
        }
    }
}
