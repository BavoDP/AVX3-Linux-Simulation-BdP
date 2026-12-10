import QtQuick 2.5
import "../CustomStyles"
import "../Components"

Rectangle
{
    property QtObject passcodeViewModel
    id: rootID
    anchors.fill: parent
    color: Colours.menuBlue

    TitleText
    {
        text: passcodeViewModel.title
    }

    Item
    {
        // Wrap the digit entry row and cursors in an item with width and height of the digits row
        // and anchor it to the centre of the rootID.
        // The up and down cursors will be outside of the bounds of this item, but will inherit
        // the central anchors so will be in the same coordinate space as the row
        // (ie upCursorID.x = digitRepeaterID.itemAt(n).x will result in the same x)
        id: digitEntryBoxID
        anchors.verticalCenter: rootID.verticalCenter
        anchors.horizontalCenter: rootID.horizontalCenter
        width: digitsRow.width
        height: digitsRow.height

        Image
        {
            id: upCursorID
            anchors.bottom: digitsRow.top
            anchors.bottomMargin: 5
            x:
            {
                if ( digitRepeaterID.count > 0 )
                {
                    var selectedDigit = digitRepeaterID.itemAt(passcodeViewModel.cursor)
                    return (selectedDigit.x ) + ( selectedDigit.width / 2 ) - ( width / 2 )
                }
                else
                {
                    return 0
                }
            }
            visible: digitRepeaterID.count > 0
            Behavior on x
            {
                NumberAnimation { duration: 100 }
            }
            source: Images.path + "UpArrowWhite.svg"
        }

        Row
        {
            id: digitsRow
            spacing: 35
            Repeater
            {
                id: digitRepeaterID
                model: passcodeViewModel.digitCount
                delegate: Rectangle
                {
                    height: 40
                    width: 40
                    color: Colours.white

                    StandardText
                    {
                        anchors.centerIn: parent
                        text: passcodeViewModel.digit[index]
                        color: Colours.black
                        visible: passcodeViewModel.digit[index] < 10
                        font.pointSize: 16
                    }

                    Image
                    {
                        anchors.centerIn: parent
                        visible: passcodeViewModel.digit[index] === 11
                        source: Images.path + "BackspaceArrowBlack.svg"
                    }
                }
            }
        }

        Image
        {
            id: downCursorID
            anchors.top: digitsRow.bottom
            anchors.topMargin: 5
            x: upCursorID.x
            visible: upCursorID.visible
            source: Images.path + "DownArrowWhite.svg"
        }
    }

    StandardText
    {
        anchors.bottom: rootID.bottom
        anchors.bottomMargin: 20
        anchors.horizontalCenter: rootID.horizontalCenter
        text: passcodeViewModel.promptText
        visible: passcodeViewModel.showPrompt
    }
}
