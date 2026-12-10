import QtQuick 2.5
import SDUGUITypes 1.0
import "../CustomStyles"
import "../Components"

Rectangle
{
    id: rootID
    property QtObject mainMenuViewModel

    readonly property int tabVerticalSpacing: 2
    readonly property int tabHorizontalSpacing: 2
    readonly property int tabRadius: 5

    anchors.fill: parent

    function getTabColour( background )
    {
        // Duplicated in Components/TextPage.qml
        switch( background )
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

    Row
    {
        id: tabRowID
        anchors.fill: rootID
        Item
        {
            id: tabContentID
            anchors.top: tabRowID.top
            anchors.bottom: tabRowID.bottom
            width: 5 * rootID.width / 6

            TextPage
            {
                id: tabID
                textPageViewModel: mainMenuViewModel.submenu[mainMenuViewModel.currentIndex]
                scrollEnabled: false
            }
        }

        Rectangle
        {
            id: tabColumnBackgroundID
            anchors.top: tabRowID.top
            anchors.bottom: tabRowID.bottom
            width: rootID.width - tabContentID.width
            color: Colours.darkGrey

            Column
            {
                id: tabColumnID
                anchors.fill: tabColumnBackgroundID

                spacing: rootID.tabVerticalSpacing

                Repeater
                {
                    id: tabRepeaterID
                    model: mainMenuViewModel.submenu.length

                    Rectangle
                    {
                        id: tabID
                        readonly property bool isSelected: ( index === mainMenuViewModel.currentIndex )
                        readonly property bool isTop: ( index === 0 )
                        readonly property bool isBottom: ( index === ( tabRepeaterID.count - 1 ) )
                        property QtObject submenuViewModel: mainMenuViewModel.submenu[index]

                        anchors.left: tabColumnID.left
                        anchors.right: tabColumnID.right

                        anchors.leftMargin: isSelected ? 0
                                                       : rootID.tabHorizontalSpacing

                        anchors.rightMargin: isSelected ? 0
                                                        : rootID.tabHorizontalSpacing

                        // The selected tab takes up just under half of the space,
                        // with the rest of the space evenly distributed
                        readonly property int availableHeight: tabColumnID.height - ( rootID.tabVerticalSpacing * ( tabRepeaterID.count - 1 ) )
                        height: isSelected ? ( 4 * availableHeight / 12 )
                                           : ( 8 * availableHeight / 12 ) / ( tabRepeaterID.count - 1 )

                        color: rootID.getTabColour( submenuViewModel.background )
                        opacity: ( submenuViewModel.isAdjustment && !mainMenuViewModel.enableAdjustments ) ? 0.2
                                                                                                           : 1.0

                        radius: rootID.tabRadius

                        Image
                        {
                            anchors.centerIn: parent
                            source: Images.path + submenuViewModel.icon
                            // Shrink when not selected:
                            height: !isSelected ? sourceSize.height * 0.7 : sourceSize.height
                            width: !isSelected ? sourceSize.width * 0.7 : sourceSize.width
                            antialiasing: true

                            Behavior on height
                            {
                                SmoothMovementAnimation {}
                            }
                            Behavior on width
                            {
                                SmoothMovementAnimation {}
                            }
                        }

                        Behavior on height
                        {
                            SmoothMovementAnimation {}
                        }

                        Rectangle
                        {
                            // On the selected tab: mask off the top surface,
                            // except for the right radius if it's the top tab
                            id: selectedTabTopRadiusMaskID
                            anchors.top: tabID.top
                            anchors.left: tabID.left
                            anchors.right: tabID.right
                            anchors.rightMargin: tabID.isTop ? 0
                                                                : tabID.radius

                            height: tabID.radius
                            color: tabID.color
                            visible: tabID.isSelected
                            opacity: tabID.opacity
                        }

                        Rectangle
                        {
                            // On the selected tab: mask off the bottom surface,
                            // except for the right radius if it's the bottom tab
                            id: selectedTabBottomRadiusMaskID
                            anchors.bottom: tabID.bottom
                            anchors.left: tabID.left
                            anchors.right: tabID.right
                            anchors.rightMargin: tabID.isBottom ? 0
                                                                : tabID.radius

                            height: tabID.radius
                            color: tabID.color
                            visible: tabID.isSelected
                            opacity: tabID.opacity
                        }
                    }
                }
            }
        }
    }
}
