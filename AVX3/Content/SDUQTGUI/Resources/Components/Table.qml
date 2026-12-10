import QtQuick 2.5
import QtQuick.Controls 2.2
import "../CustomStyles"

MouseArea
{
    id: rootID

    // ViewModel binding:
    property QtObject viewModel

    // View Customisation:
    // All mandatory, set them to work with your content
    // eg: titleTextList: ["Removed:", "Added:"]
    property var titleTextList
    property int itemHeight
    property int titleWidth
    property int itemWidth
    property alias delegate: textListID.delegate

    visible: ( viewModel.count > 0 )

    Row
    {
        anchors.fill: parent
        spacing: 0

        Column
        {
            id: listTitleID

            Repeater
            {
                model: rootID.titleTextList
                delegate: StandardText
                {
                    height: rootID.itemHeight
                    width: rootID.titleWidth
                    horizontalAlignment: Text.AlignLeft
                    text: modelData
                }
            }

            StandardText
            {
                height: rootID.itemHeight
                width: rootID.titleWidth
                horizontalAlignment: Text.AlignLeft
                text: (rootID.viewModel.cursor + 1).toFixed() + "/" + rootID.viewModel.count.toFixed()
                visible: rootID.viewModel.count > 1
            }
        }

        ListView
        {
            id: textListID

            width: rootID.itemWidth
            height: ( rootID.itemHeight * 2 ) + scrollID.height
            // Align per pixel as we are scrolling text, not an image
            pixelAligned: false
            clip: true

            orientation: Qt.Horizontal

            currentIndex: rootID.viewModel.cursor

            model: rootID.viewModel.count

            ScrollIndicator.horizontal: ScrollIndicator
            {
                id: scrollID
                height: 15
                visible: rootID.viewModel.count > 1

                contentItem: Rectangle
                {
                    id: thumbID
                    radius: 2
                    color: Colours.white
                }

                background: Rectangle
                {
                    // Setting radius like this means there will be an inner radius on the outer rectangle
                    // matching the radius of the inner rectangle :)
                    radius: border.width + thumbID.radius
                    border.color: Colours.white
                    color: Colours.transparent
                }
            }
        }
    }
}