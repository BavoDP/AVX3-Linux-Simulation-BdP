import QtQuick 2.5
import SDUGUITypes 1.0
import "../CustomStyles"

Rectangle
{
    function backgroundColour(state, highlighted)
    {
        if (!highlighted)
        {
            return Colours.softkeyBackgroundGrey;
        }
        else
        {
            switch (state)
            {
                case SDUGUITypes.SoftkeyState.HybridElectricInactive:
                case SDUGUITypes.SoftkeyState.HybridElectricUnavailable:
                case SDUGUITypes.SoftkeyState.HybridElectricEngaging:
                case SDUGUITypes.SoftkeyState.HybridElectricActive:
                case SDUGUITypes.SoftkeyState.HybridElectricLocked:
                    return Colours.hybridGreen;
                case SDUGUITypes.SoftkeyState.HybridBoostInactive:
                case SDUGUITypes.SoftkeyState.HybridBoostUnavailable:
                case SDUGUITypes.SoftkeyState.HybridBoostEngaging:
                case SDUGUITypes.SoftkeyState.HybridBoostActive:
                case SDUGUITypes.SoftkeyState.HybridBoostLocked:
                    return Colours.hybridDarkGreen;
                case SDUGUITypes.SoftkeyState.HybridDieselInactive:
                case SDUGUITypes.SoftkeyState.HybridDieselUnavailable:
                case SDUGUITypes.SoftkeyState.HybridDieselEngaging:
                case SDUGUITypes.SoftkeyState.HybridDieselActive:
                case SDUGUITypes.SoftkeyState.HybridDieselLocked:
                    return Colours.hybridOrange;
                case SDUGUITypes.SoftkeyState.HybridAutomaticActive:
                case SDUGUITypes.SoftkeyState.HybridAutomaticInactive:
                    return Colours.hybridDarkBlue;
                case SDUGUITypes.SoftkeyState.HybridGenerationInactive:
                case SDUGUITypes.SoftkeyState.HybridGenerationUnavailable:
                case SDUGUITypes.SoftkeyState.HybridGenerationEngaging:
                case SDUGUITypes.SoftkeyState.HybridGenerationActive:
                case SDUGUITypes.SoftkeyState.HybridGenerationLocked:
                    return Colours.hybridBlue;
                default:
                    return Colours.lightGrey;
            }
        }
    }

    function foregroundColour(state, highlighted)
    {
        // When highlighted, we show white on the background colour
        // When not highlighted but still active (such as when in Auto or transferring modes),
        // we show the representative colour on a grey background.
        if (highlighted)
        {
            return Colours.white;
        }
        else
        {
            switch (state)
            {
                // Locked:
                case SDUGUITypes.SoftkeyState.HybridElectricLocked:
                case SDUGUITypes.SoftkeyState.HybridBoostLocked:
                case SDUGUITypes.SoftkeyState.HybridDieselLocked:
                case SDUGUITypes.SoftkeyState.HybridGenerationLocked:
                    return Colours.orange;
                // Electric:
                case SDUGUITypes.SoftkeyState.HybridElectricEngaging:
                case SDUGUITypes.SoftkeyState.HybridElectricActive:
                    return Colours.hybridGreen;
                // Boost:
                case SDUGUITypes.SoftkeyState.HybridBoostEngaging:
                case SDUGUITypes.SoftkeyState.HybridBoostActive:
                    return Colours.hybridDarkGreen;
                // Generation:
                case SDUGUITypes.SoftkeyState.HybridGenerationEngaging:
                case SDUGUITypes.SoftkeyState.HybridGenerationActive:
                    return Colours.hybridBlue;
                // Diesel:
                case SDUGUITypes.SoftkeyState.HybridDieselEngaging:
                case SDUGUITypes.SoftkeyState.HybridDieselActive:
                    return Colours.hybridOrange;
                // Fallthrough:
                // Inactive or Unavailable:
                case SDUGUITypes.SoftkeyState.HybridElectricInactive:
                case SDUGUITypes.SoftkeyState.HybridElectricUnavailable:
                case SDUGUITypes.SoftkeyState.HybridBoostInactive:
                case SDUGUITypes.SoftkeyState.HybridBoostUnavailable:
                case SDUGUITypes.SoftkeyState.HybridDieselInactive:
                case SDUGUITypes.SoftkeyState.HybridDieselUnavailable:
                case SDUGUITypes.SoftkeyState.HybridGenerationInactive:
                case SDUGUITypes.SoftkeyState.HybridGenerationUnavailable:
                default:
                    return Colours.white;
            }
        }
    }

    function anyEngaging()
    {
        var softkeyLabels = splitSoftkeyID.children

        for( var i = 0; i < softkeyLabels.length; i++ )
        {
            if ( softkeyLabels[i].engaging )
            {
                return true;
            }
        }
        return false;
    }

    FontLoader { id: roboto; source:"qrc:/Fonts/Exo-Regular.ttf"}
    property QtObject softkeyViewModel
    id: rootID

    // We know that for Split Softkeys they're always the same function, even if they're in a different state, so just check the first one.
    color: backgroundColour( softkeyViewModel.softkeyStates[0], softkeyViewModel.highlighted )
    width: 92
    anchors.top: parent.top
    anchors.bottom: parent.bottom

    // We have a SoftkeyLabel, and below, a collection of SplitSoftkeyLabel(s). In practice only one or the other will
    // be visible, because they handle SoftkeyState(s) mutually exclusively. They have not been unified because it would
    // require adding an additional Text item, and an additional Image item for each SplitSoftkeyLabel, which would not
    // be used in the split case.

    SoftkeyLabel
    {
        anchors.fill: rootID
        state: rootID.softkeyViewModel.softkeyStates[0]
        shaftBrakeStatus: rootID.softkeyViewModel.shaftBrakeStatus
    }

    readonly property int labelWidth: 20
    readonly property int evenSpacing: ( width - ( labelWidth * softkeyViewModel.activeLabelCount ) ) / ( softkeyViewModel.activeLabelCount + 1 )

    Row
    {
        id: splitSoftkeyID

        anchors.fill: rootID
        anchors.leftMargin: rootID.evenSpacing
        anchors.rightMargin: rootID.evenSpacing
        spacing: rootID.evenSpacing

        Repeater
        {
            model: rootID.softkeyViewModel.activeLabelCount

            SplitSoftkeyLabel
            {
                anchors.top: splitSoftkeyID.top
                anchors.bottom: splitSoftkeyID.bottom
                width: rootID.labelWidth
                state: rootID.softkeyViewModel.softkeyStates[index]
                opacity: engaging ? animationSyncID.opacity : active ? 1.0 : 0.5
                textColour: rootID.foregroundColour( rootID.softkeyViewModel.softkeyStates[index], softkeyViewModel.highlighted )
            }

        }

        // Share the animation between the split softkeys so it's synchronised:
        // If just one side is engaging then it should start from the beginning,
        // but if the other side starts engaging it should just immediately match the other.
        // This item won't actually be drawn (it has neither colour nor size)
        // but its opacity value will be used by the Split Softkey Labels when required.
        Item
        {
            id: animationSyncID
            SequentialAnimation
            {
                loops: Animation.Infinite
                // Start the animation only when needed so that the appearance is consistent
                running: rootID.anyEngaging()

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
}
