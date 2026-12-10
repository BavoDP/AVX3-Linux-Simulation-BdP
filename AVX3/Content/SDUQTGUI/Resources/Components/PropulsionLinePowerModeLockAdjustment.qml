import QtQuick 2.5
import "../CustomStyles"
import "../Components"

Item
{
    id: rootID

    property string text

    Row
    {
        id: adjustmentRowID
        anchors.verticalCenter: rootID.verticalCenter
        spacing: 5

        Image
        {
            source: Images.path + "UpArrowWhite.svg"
            anchors.verticalCenter: adjustmentRowID.verticalCenter
        }

        Rectangle
        {
            anchors.verticalCenter: adjustmentRowID.verticalCenter
            border.color: Colours.lightGrey
            border.width: 2
            color: Colours.transparent
            radius: 3

            height: 40
            width: 120

            StandardText
            {
                anchors.fill: parent
                font.pointSize: 14
                verticalAlignment: Text.AlignVCenter

                text: rootID.text
            }
        }

        Image
        {
            source: Images.path + "DownArrowWhite.svg"
            anchors.verticalCenter: adjustmentRowID.verticalCenter
        }
    }

}
