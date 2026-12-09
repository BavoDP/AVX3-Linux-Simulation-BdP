import QtQuick 2.5
import QtQuick.Controls 2.2
import SDUGUITypes 1.0
import "../CustomStyles"

Rectangle
{
    id: rootID
    property QtObject selectionViewModel
    property bool scrollEnabled: true

    readonly property int itemsPerPage: 5
    readonly property int itemHeight: 24
    readonly property int itemLeftMargin: 10
    readonly property int itemRightMargin: 10

    color:
    {
        // Duplicated in Views/MainMenuScreen.qml
        switch( selectionViewModel.background )
        {
        case SDUGUITypes.MenuBackground.Red:
            return Colours.menuRed
        case SDUGUITypes.MenuBackground.Blue:
            return Colours.menuBlue
        case SDUGUITypes.MenuBackground.DarkBlue:
            return Colours.menuDarkBlue
        case SDUGUITypes.MenuBackground.LightBlue:
            return Colours.menuLightBlue
        case SDUGUITypes.MenuBackground.HJBlue:
            return Colours.hjBlue
        case SDUGUITypes.MenuBackground.DarkPurpleBlue:
            return Colours.menuDarkPurpleBlue
        default:
            return Colours.white
        }
    }

    anchors.fill: parent

    TitleText
    {
        id: titleTextID
        text: selectionViewModel.title
        font.pointSize: 16
    }

    Rectangle
    {
        id: statusBackgroundID
        anchors.top: titleTextID.top
        anchors.bottom: titleTextID.bottom
        anchors.right: rootID.right
        anchors.rightMargin: scrollID.width + rootID.itemRightMargin
        width: 120
        radius: 20

        color: Colours.transparent
        border.color: Colours.white
        border.width: 1
        visible: selectionViewModel.showStatus

        Rectangle
        {
            id: highlightID
            color: Colours.blue
            visible: selectionViewModel.pulseStatus
            anchors.fill: parent
            radius: parent.radius
            border.width: parent.border.width
            border.color: parent.border.color

            SequentialAnimation
            {
                running: selectionViewModel.pulseStatus
                loops: Animation.Infinite

                OpacityAnimator{
                    target: highlightID
                    from: 0
                    to: 1
                    duration: 1000
                    easing.type: Easing.InOutQuad
                }
                OpacityAnimator{
                    target: highlightID
                    from: 1
                    to: 0
                    duration: 1000
                    easing.type: Easing.InOutQuad
                }
            }
        }

        MenuItemText
        {
            anchors.centerIn: parent
            text: selectionViewModel.statusText
            color: Colours.white
        }

    }

    Item
    {
        anchors.top: titleTextID.bottom
        anchors.bottom: rootID.bottom
        anchors.left: rootID.left
        anchors.right: rootID.right
        anchors.margins: 10
        // Clip to the bounds so items leaving the list view go away nicely
        clip: true
        ListView
        {
            id: textListID
            // fill the parent but make sure to leave a margin so the highlight doesn't lose its border at the sides.
            anchors.fill: parent
            anchors.margins: 5
            // Even spacing of textItems:
            spacing: ( ( textListID.height -  ( rootID.itemsPerPage * rootID.itemHeight ) ) / ( rootID.itemsPerPage - 1) )

            // Allow the view to cache one item above and below
            cacheBuffer: rootID.itemHeight
            // Align per pixel as we are scrolling text, not an image
            pixelAligned: true

            currentIndex: selectionViewModel.cursor

            model: selectionViewModel.textListCount

            delegate: Rectangle
            {
                id: textListItemID
                x: textListID.x + rootID.itemLeftMargin
                height: rootID.itemHeight
                width: textListID.width - scrollID.width - rootID.itemRightMargin
                color: Colours.transparent

                Rectangle
                {
                    anchors.top: textListItemID.top
                    anchors.bottom: textListItemID.bottom
                    x: textListID.x - rootID.itemLeftMargin
                    width: textListItemID.width - rootID.itemLeftMargin - rootID.itemRightMargin
                    color: Colours.transparent
                }

                MenuItemText
                {
                    text: selectionViewModel.textList[index]
                    // Make the currently selected item a little larger
                    scale: ( rootID.scrollEnabled && index === textListID.currentIndex ) ? 1.05 : 1.0
                    color: ( selectionViewModel.textEnabled && !selectionViewModel.textEnabled[index] ) ? Colours.lightGrey : Colours.white
                    Behavior on scale
                    {
                        SmoothMovementAnimation { }
                    }
                }
            }

            highlight: Rectangle
            {
                id: cursorID
                height: rootID.itemHeight + textListID.spacing
                width: textListID.currentItem == null ? 0 : textListID.currentItem.width
                y: (textListID.currentItem == null ? 0 : textListID.currentItem.y) + ( rootID.itemHeight / 2 ) - ( height / 2 );
                color: Colours.transparent
                border.color: Colours.white
                visible: ( rootID.scrollEnabled &&  ( selectionViewModel.textListCount > 0 ) )

                // Note this animation also applies to the actual items when they move
                Behavior on y
                {
                    SmoothMovementAnimation { }
                }
            }

            highlightFollowsCurrentItem: false
            highlightRangeMode: ListView.ApplyRange
            preferredHighlightBegin: ( textListID.height / 2 ) - ( rootID.itemHeight / 2 ) - ( textListID.spacing / 2 )
            preferredHighlightEnd: ( textListID.height / 2 ) + ( rootID.itemHeight / 2 ) + ( textListID.spacing / 2 )

            ScrollIndicator.vertical: ScrollIndicator
            {
                id: scrollID
                width: 20
                visible: (  rootID.scrollEnabled &&  ( selectionViewModel.textListCount > rootID.itemsPerPage ) )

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

