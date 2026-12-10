import QtQuick 2.5
import "../CustomStyles"
import "../Components"

Rectangle {
    id: rootID
    property QtObject softkeyAreaViewModel

    color: Colours.darkGrey

    Row {
        anchors.fill: parent
        spacing:5

        Repeater
        {
            model: softkeyAreaViewModel.softkey.length
            Softkey {
                softkeyViewModel: softkeyAreaViewModel.softkey[index]
            }

        }
    }
}
