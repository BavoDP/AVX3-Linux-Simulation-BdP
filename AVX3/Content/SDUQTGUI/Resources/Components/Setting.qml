import QtQuick 2.5
import SDUGUITypes 1.0
import "../CustomStyles"

Rectangle
{
    property alias text : settingTextID.text
    property int state

    id: rootID
    height: settingTextID.height

    StandardText
    {
        id: settingTextID
    }

    states:
    [
        State
        {
            name: "notSelected"
            when: state === SDUGUITypes.SettingState.NotSelected
            PropertyChanges { target: rootID; color: Colours.transparent }
            PropertyChanges { target: settingTextID; color: Colours.white }
        },

        State
        {
            name: "selected"
            when: state === SDUGUITypes.SettingState.Selected
            PropertyChanges { target: rootID; color: Colours.grey }
            PropertyChanges { target: settingTextID; color: Colours.white }
        },

        State
        {
            name: "editing"
            when: state === SDUGUITypes.SettingState.Editing
            PropertyChanges { target: rootID; color: Colours.white }
            PropertyChanges { target: settingTextID; color: Colours.black }
        }

    ]
}
