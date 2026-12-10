import QtQuick 2.5
import SDUGUITypes 1.0
import "../CustomStyles"
import "../Components"

Rectangle
{
    id: rootID
    property QtObject adjustmentViewModel

    readonly property color adjustmentColour: Colours.white

    anchors.fill: parent
    color: Colours.menuDarkBlue

    TitleText
    {
        id: titleTextID
        anchors.right: menuBarID.left
        text: adjustmentViewModel.title
    }

    Item
    {
        id: adjustmentAreaID
        anchors.top: titleTextID.bottom
        anchors.right: menuBarID.left
        anchors.bottom: rootID.bottom
        anchors.left: rootID.left
        anchors.topMargin: 10
        anchors.rightMargin: 20
        anchors.bottomMargin: 10
        anchors.leftMargin: 10

        VerticalAdjustment
        {
            anchors.centerIn: adjustmentAreaID
            visible: ( adjustmentViewModel.type === SDUGUITypes.AdjustmentType.Vertical )
            value: adjustmentViewModel.value
        }

        BipolarVerticalAdjustment
        {
            anchors.centerIn: adjustmentAreaID
            visible: ( adjustmentViewModel.type === SDUGUITypes.AdjustmentType.BipolarVertical )
            value: adjustmentViewModel.value
        }

        BipolarHorizontalAdjustment
        {
            anchors.centerIn: adjustmentAreaID
            visible: ( adjustmentViewModel.type === SDUGUITypes.AdjustmentType.BipolarHorizontal )
            value: adjustmentViewModel.value
        }

        EnableDisableAdjustment
        {
            anchors.centerIn: adjustmentAreaID
            visible: ( adjustmentViewModel.type === SDUGUITypes.AdjustmentType.EnableDisable )
            value: adjustmentViewModel.value
        }

        IntegerAdjustment
        {
            anchors.centerIn: adjustmentAreaID
            visible: ( adjustmentViewModel.type === SDUGUITypes.AdjustmentType.Integer )
            value: adjustmentViewModel.value
            text: adjustmentViewModel.text
        }

        VirtualAnchorThrowLengthAdjustment
        {
            anchors.centerIn: adjustmentAreaID
            visible: ( adjustmentViewModel.type === SDUGUITypes.AdjustmentType.VirtualAnchorThrowLength )
            value: adjustmentViewModel.value
        }

        PropulsionLinePowerModeLockAdjustment
        {
            anchors.centerIn: adjustmentAreaID
            visible: ( adjustmentViewModel.type === SDUGUITypes.AdjustmentType.PropulsionLinePowerModeLock )
            text: adjustmentViewModel.text
        }
    }

    MenuBar
    {
        id: menuBarID
        anchors.top: rootID.top
        anchors.right: rootID.right
        anchors.bottom: rootID.bottom
        anchors.bottomMargin: 5
        anchors.topMargin: 5
        visible: true
        isExpanded: true
        middleIsAvailable: false

        // Special for this screen: make it a little bit wider to fit "Ahead/Astern"
        implicitWidth: 50

        topIconSource: Images.path + "UpArrowWhite.svg"
        middleIconSource: Images.path + "MenuIcon.svg"
        bottomIconSource: Images.path + "DownArrowWhite.svg"
        plusText: adjustmentViewModel.plusText
        minusText: adjustmentViewModel.minusText
    }
}

