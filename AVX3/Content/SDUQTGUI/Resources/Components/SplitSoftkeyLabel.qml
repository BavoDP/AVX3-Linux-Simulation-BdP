import QtQuick 2.5
import SDUGUITypes 1.0
import "../CustomStyles"

Item
{
    id: rootID
    property int state
    property color textColour

    property bool engaging: false
    property bool active: false
    property bool unavailable: false

    FontLoader { id: roboto; source:"qrc:/Fonts/Exo-Regular.ttf"}

    Text
    {
        id: labelID

        anchors.fill: rootID
        font.pointSize: 25
        font.family: roboto.name
        font.styleName: "Regular"
        font.bold: true
        color: rootID.textColour
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
    }

    Text
    {
        style: Text.Outline;
        styleColor: Colours.white
        anchors.fill: rootID
        font.pointSize: 22
        font.family: roboto.name
        font.styleName: "Regular"
        font.bold: true
        color: Colours.red
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        text: "X"
        visible: rootID.unavailable
    }

    states: [
        State
        {
            name: "notFitted"
            when: rootID.state === SDUGUITypes.SoftkeyState.NotFitted
        },

        // Electric (E):
        State
        {
            name: "hybridElectricInactive"
            when: rootID.state === SDUGUITypes.SoftkeyState.HybridElectricInactive
            PropertyChanges { target: labelID; text: "E" }
        },

        State
        {
            name: "hybridElectricUnavailable"
            when: rootID.state === SDUGUITypes.SoftkeyState.HybridElectricUnavailable
            PropertyChanges { target: labelID; text: "E" }
            PropertyChanges { target: rootID; unavailable: true }
        },

        State
        {
            name: "hybridElectricEngaging"
            when: rootID.state === SDUGUITypes.SoftkeyState.HybridElectricEngaging
            PropertyChanges { target: labelID; text: "E" }
            PropertyChanges { target: rootID; engaging: true }
        },

        State
        {
            name: "hybridElectricActive"
            when: rootID.state === SDUGUITypes.SoftkeyState.HybridElectricActive
            PropertyChanges { target: labelID; text: "E" }
            PropertyChanges { target: rootID; active: true }
        },

        State
        {
            name: "hybridElectricLocked"
            when: rootID.state === SDUGUITypes.SoftkeyState.HybridElectricLocked
            PropertyChanges { target: labelID; text: "E" }
            PropertyChanges { target: rootID; active: true }
        },

        // Boost (H)
        State
        {
            name: "hybridBoostInactive"
            when: rootID.state === SDUGUITypes.SoftkeyState.HybridBoostInactive
            PropertyChanges { target: labelID; text: "H" }
        },

        State
        {
            name: "hybridBoostUnavailable"
            when: rootID.state === SDUGUITypes.SoftkeyState.HybridBoostUnavailable
            PropertyChanges { target: labelID; text: "H" }
            PropertyChanges { target: rootID; unavailable: true }
        },

        State
        {
            name: "hybridBoostEngaging"
            when: rootID.state === SDUGUITypes.SoftkeyState.HybridBoostEngaging
            PropertyChanges { target: labelID; text: "H" }
            PropertyChanges { target: rootID; engaging: true }
        },

        State
        {
            name: "hybridBoostActive"
            when: rootID.state === SDUGUITypes.SoftkeyState.HybridBoostActive
            PropertyChanges { target: labelID; text: "H" }
            PropertyChanges { target: rootID; active: true }
        },

        State
        {
            name: "hybridBoostLocked"
            when: rootID.state === SDUGUITypes.SoftkeyState.HybridBoostLocked
            PropertyChanges { target: labelID; text: "H" }
            PropertyChanges { target: rootID; active: true }
        },

        // Diesel (D)
        State
        {
            name: "hybridDieselInactive"
            when: rootID.state === SDUGUITypes.SoftkeyState.HybridDieselInactive
            PropertyChanges { target: labelID; text: "D" }
        },

        State
        {
            name: "hybridDieselUnavailable"
            when: rootID.state === SDUGUITypes.SoftkeyState.HybridDieselUnavailable
            PropertyChanges { target: labelID; text: "D" }
            PropertyChanges { target: rootID; unavailable: true }
        },

        State
        {
            name: "hybridDieselEngaging"
            when: rootID.state === SDUGUITypes.SoftkeyState.HybridDieselEngaging
            PropertyChanges { target: labelID; text: "D" }
            PropertyChanges { target: rootID; engaging: true }
        },

        State
        {
            name: "hybridDieselActive"
            when: rootID.state === SDUGUITypes.SoftkeyState.HybridDieselActive
            PropertyChanges { target: labelID; text: "D" }
            PropertyChanges { target: rootID; active: true }
        },

        State
        {
            name: "hybridDieselLocked"
            when: rootID.state === SDUGUITypes.SoftkeyState.HybridDieselLocked
            PropertyChanges { target: labelID; text: "D" }
            PropertyChanges { target: rootID; active: true }
        },

        // Generation (G)
        State
        {
            name: "hybridGenerationInactive"
            when: rootID.state === SDUGUITypes.SoftkeyState.HybridGenerationInactive
            PropertyChanges { target: labelID; text: "G" }
        },

        State
        {
            name: "hybridGenerationUnavailable"
            when: rootID.state === SDUGUITypes.SoftkeyState.HybridGenerationUnavailable
            PropertyChanges { target: labelID; text: "G" }
            PropertyChanges { target: rootID; unavailable: true }
        },

        State
        {
            name: "hybridGenerationEngaging"
            when: rootID.state === SDUGUITypes.SoftkeyState.HybridGenerationEngaging
            PropertyChanges { target: labelID; text: "G" }
            PropertyChanges { target: rootID; engaging: true }
        },

        State
        {
            name: "hybridGenerationActive"
            when: rootID.state === SDUGUITypes.SoftkeyState.HybridGenerationActive
            PropertyChanges { target: labelID; text: "G" }
            PropertyChanges { target: rootID; active: true }
        },

        State
        {
            name: "hybridGenerationLocked"
            when: rootID.state === SDUGUITypes.SoftkeyState.HybridGenerationLocked
            PropertyChanges { target: labelID; text: "G" }
            PropertyChanges { target: rootID; active: true }
        }
    ]
}
