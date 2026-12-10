import QtQuick 2.5
import QtQuick.Controls 2.2
import "../CustomStyles"
import "../Components"

Rectangle
{
    id: rootID
    property QtObject diagnosticListViewModel

    anchors.fill: parent
    color: Colours.menuDarkPurpleBlue

    TitleText
    {
        id: titleID
        text: diagnosticListViewModel.title
    }

    Column
    {
        id: diagnosticListID
        anchors.top: titleID.bottom
        anchors.topMargin: 10
        anchors.left: titleID.left
        anchors.right: scrollIndicatorID.left
        visible: diagnosticListViewModel.count > 0

        Repeater
        {
            id: rowRepeaterID
            model: diagnosticListViewModel.count

            Grid
            {
                id: diagnosticItemID
                columns: 2

                // WARNING: When changing any of the width of the MenuItemText below, make sure its tested for the following:
                //  - Centre Starboard Boost 8008 RPM ( Information -> Vessel Summapry -> Impeller Speeds )
                //  - Gearbox Feedback  Auto-Neutral ( Information -> PropulsionLines -> Starboard Inner -> Engine and Gearbox )
                //  - Steering Demand 100% Port ( Information -> PropulsionLines -> Port Outer -> Steering and Reverse )
                // Please see review http://hamctl-reviewboard/reviews/r/7125/
                MenuItemText
                {
                    width: 205
                    horizontalAlignment: Text.AlignLeft
                    text: diagnosticListViewModel.labelList[index]
                }

                MenuItemText
                {
                    width: 115
                    horizontalAlignment: Text.AlignRight
                    text: diagnosticListViewModel.valueList[index]
                }
            }
        }
    }

    MenuItemText
    {
        // This is shown when the diagnostic list is empty.
        //  e.g. Steering and Reverse" for boost jet with JetRole::Boost ( Boost Jet with neither steering nozzle or reverse duct. )
        anchors.top: titleID.bottom
        anchors.topMargin: 10
        anchors.left: titleID.left
        anchors.right: scrollIndicatorID.left

        visible: diagnosticListViewModel.count == 0
        horizontalAlignment: Text.AlignLeft
        width: diagnosticListID.width

        text: "Not Fitted"
    }

    ScrollIndicator
    {
        id: scrollIndicatorID
        active: diagnosticListViewModel.pageCount > 0
        orientation: Qt.Vertical
        width: 20
        size: 1 / diagnosticListViewModel.pageCount
        position: diagnosticListViewModel.currentPageIndex / diagnosticListViewModel.pageCount
        anchors { top: titleID.bottom; right: rootID.right; bottom: rootID.bottom; margins: 10 }

        Behavior on position
        {
            SmoothMovementAnimation { }
        }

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

