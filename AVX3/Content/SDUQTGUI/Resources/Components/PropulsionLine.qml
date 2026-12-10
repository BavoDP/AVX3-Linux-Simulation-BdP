import QtQuick 2.5
import SDUGUITypes 1.0
import "../CustomStyles"
import "../Components"

Column
{
    id: rootID
    property int mode
    property bool invert
    property bool engineLocal
    property bool electricMachineLocal
    property bool hybridFault
    property int jetFighterStatus
    property double jetImageScaling
    property int role
    property int nextMode

    readonly property int itemSpacing: 4
    readonly property int maxItemCount: 3
    // Evenly divide the space remaining, after taking out the spacing. Note that this has the effect of adding a vertical margin
    // equal to the item spacing provided by the column.
    readonly property double itemHeight: ( statusID.height - ( ( 1 + maxItemCount ) * itemSpacing ) ) / maxItemCount
    // width and height are forced by the parent Screen...

    visible: ( rootID.mode != SDUGUITypes.PropulsionLineMode.NotFitted )
    rotation: invert ? 180 : 0

    // Current Mode Area
    Rectangle
    {
        id: statusID
        height: ( rootID.height - jetID.height ) * 2 / 3
        width: rootID.width
        color: Colours.black
        border.width: 3
        radius: 3

        Column
        {
            id: indicatorsItemID
            anchors.verticalCenter: statusID.verticalCenter
            width: statusID.width
            spacing: rootID.itemSpacing

            IndicationText
            {
                id: statusTextID
                anchors.horizontalCenter: indicatorsItemID.horizontalCenter
                verticalAlignment: Text.AlignVCenter
                // Yes, we're rotating again here - we flip the parent Column
                // to get the jet the right way round, then flip the status text
                // and image again so that they're the right way up
                rotation: invert ? 180 : 0
                height: rootID.itemHeight
                visible: false
                font.bold: true
                font.pointSize: 14

                Behavior on height
                {
                    FadeInOutAnimation { targetID: statusTextID }
                }
            }

            PrimeMoverIcon
            {
                maxHeight: rootID.itemHeight
                anchors.horizontalCenter: indicatorsItemID.horizontalCenter

                imageSource: Images.path + "EngineIcon.svg"
                shutdown: rootID.mode === SDUGUITypes.PropulsionLineMode.ThrottleShutdown
                inLocal: rootID.engineLocal
                invert: rootID.invert
            }

            PrimeMoverIcon
            {
                maxHeight: rootID.itemHeight
                anchors.horizontalCenter: indicatorsItemID.horizontalCenter

                imageSource: Images.path + "ElectricMachineIconVertical.svg"
                shutdown: rootID.hybridFault
                inLocal: rootID.electricMachineLocal
                invert: rootID.invert
            }

            PrimeMoverIcon
            {
                maxHeight: rootID.itemHeight
                anchors.horizontalCenter: indicatorsItemID.horizontalCenter

                imageSource: Images.path + "JETfighter.svg"
                jetFighterStatus: rootID.jetFighterStatus
                invert: rootID.invert
            }
        }

        states: [
            State
            {
                name: "notRelevant"
                when: ( rootID.mode === SDUGUITypes.PropulsionLineMode.Initial ) ||
                      ( rootID.mode === SDUGUITypes.PropulsionLineMode.Remote )
                PropertyChanges { target: statusID; border.color: Colours.grey }
                // PENDING: Trunk: Re-base: From Trunk??? See #10054...
                //// This *shouldn't* be necessary, but if we don't explicitly set the height
                //// back to zero here then sometimes it stays at the height from one of the "relevant" states -
                //// see http://hamctl/trac/ticket/10054
                //PropertyChanges { target: statusTextID; text: "  "; height: 0 }
            },

            State
            {
                name: "unknown"
                when: rootID.mode === SDUGUITypes.PropulsionLineMode.Unknown
                // PENDING: Awaiting definition of what should be displayed in this case
                PropertyChanges { target: statusID; border.color: Colours.grey }
                // PENDING: Trunk: Re-base: From Trunk??? See #10054...
                //// This *shouldn't* be necessary, but if we don't explicitly set the height
                //// back to zero here then sometimes it stays at the height from one of the "relevant" states -
                //// see http://hamctl/trac/ticket/10054
                //PropertyChanges { target: statusTextID; text: "  "; height: 0 }
            },

            State
            {
                name: "throttleShutdown"
                when: rootID.mode === SDUGUITypes.PropulsionLineMode.ThrottleShutdown
                PropertyChanges { target: statusID; border.color: Colours.orange }
                // PENDING: Trunk: Re-base: From Trunk??? See #10054...
                //// This *shouldn't* be necessary, but if we don't explicitly set the height
                //// back to zero here then sometimes it stays at the height from one of the "relevant" states -
                //// see http://hamctl/trac/ticket/10054
                //PropertyChanges { target: statusTextID; text: "  "; height: 0 }
            },

            State
            {
                name: "local"
                when: rootID.mode === SDUGUITypes.PropulsionLineMode.Local
                PropertyChanges { target: statusID; border.color: Colours.red }
                PropertyChanges { target: statusTextID; text: "LC"; visible: true }
            },

            State
            {
                name: "backup"
                when: rootID.mode === SDUGUITypes.PropulsionLineMode.Backup
                PropertyChanges { target: statusID; border.color: Colours.red }
                PropertyChanges { target: statusTextID; text: "BU"; visible: true }
            },

            State
            {
                name: "direct1"
                when: rootID.mode === SDUGUITypes.PropulsionLineMode.Direct1
                PropertyChanges { target: statusID; border.color: Colours.blue }
                PropertyChanges { target: statusTextID; text: "DP1"; visible: true }
            },

            State
            {
                name: "direct2"
                when: rootID.mode === SDUGUITypes.PropulsionLineMode.Direct2
                PropertyChanges { target: statusID; border.color: Colours.blue }
                PropertyChanges { target: statusTextID; text: "DP2"; visible: true }
            },

            State
            {
                name: "direct3"
                when: rootID.mode === SDUGUITypes.PropulsionLineMode.Direct3
                PropertyChanges { target: statusID; border.color: Colours.blue }
                PropertyChanges { target: statusTextID; text: "DP3"; visible: true }
            }
        ]
    }

    // Next Mode Area
    Rectangle
    {
        id: nextModeRectangleID
        height: ( rootID.height - jetID.height ) / 3
        width: rootID.width
        color: Colours.black

        // Left border (we are using Rectangle to create the left border line)
        Rectangle
        {
            anchors.left: nextModeRectangleID.left
            color: Colours.grey
            width: 2
            anchors.top: nextModeRectangleID.top
            anchors.topMargin: -2
            anchors.bottom: nextModeRectangleID.bottom
        }
        // Right border (we are using Rectangle to create the right border line)
        Rectangle
        {
            anchors.right: nextModeRectangleID.right
            color: Colours.grey
            width: 2
            anchors.top: nextModeRectangleID.top
            anchors.topMargin: -2
            anchors.bottom: nextModeRectangleID.bottom
        }
        IndicationText
        {
            id: nextModeTextID
            anchors.fill: parent
            verticalAlignment: Text.AlignVCenter
            // Yes, we're rotating again here - we flip the parent Column
            // to get the jet the right way round, then flip the status text
            // and image again so that they're the right way up
            rotation: invert ? 180 : 0
            visible: false
            font.pointSize: 11

            // Next Mode Display's
            states: [
                State
                {
                    name: "throttleShutdown"
                    when: rootID.nextMode === SDUGUITypes.PropulsionLineMode.ThrottleShutdown
                    PropertyChanges { target: nextModeTextID;  visible: false  }
                },

                State
                {
                    name: "nextlocal"
                    when: rootID.nextMode === SDUGUITypes.PropulsionLineMode.Local
                    PropertyChanges { target: nextModeTextID; text: "LC"; visible: true }
                },

                State
                {
                    name: "nextbackup"
                    when: rootID.nextMode === SDUGUITypes.PropulsionLineMode.Backup
                    PropertyChanges { target: nextModeTextID; text: "BU"; visible: true }
                },

                State
                {
                    name: "nextdirect1"
                    when: rootID.nextMode === SDUGUITypes.PropulsionLineMode.Direct1
                    PropertyChanges { target: nextModeTextID; text: "DP1"; visible: true }
                },

                State
                {
                    name: "nextdirect2"
                    when: rootID.nextMode === SDUGUITypes.PropulsionLineMode.Direct2
                    PropertyChanges { target: nextModeTextID; text: "DP2"; visible: true }
                },

                State
                {
                    name: "nextdirect3"
                    when: rootID.nextMode === SDUGUITypes.PropulsionLineMode.Direct3
                    PropertyChanges { target: nextModeTextID; text: "DP3"; visible: true }
                }
            ]
        }
        PrimeMoverIcon
        {
            maxHeight: rootID.itemHeight
            anchors.verticalCenter: nextModeRectangleID.verticalCenter
            anchors.horizontalCenter: nextModeRectangleID.horizontalCenter

            imageSource: Images.path + "EngineIcon.svg"
            shutdown: rootID.nextMode === SDUGUITypes.PropulsionLineMode.ThrottleShutdown
            invert: rootID.invert
        }
    }
    Image
    {
        id: jetID
        // NOTE: All Images must have the same width and height for the scaling to be consistent.
        // Make sure the SVGs all have the same Drawing Width + Height in the Document Properties.
        width: rootID.width * rootID.jetImageScaling
        source:
        {
            switch ( role )
            {
                case SDUGUITypes.JetRole.Boost:
                    return Images.path + "JetTopViewBoost.svg";

                case SDUGUITypes.JetRole.SteeringBoost:
                    return Images.path + "JetTopViewSteeringBoost.svg";

                case SDUGUITypes.JetRole.Normal:
                default:
                    return Images.path + "JetTopView.svg";
            }
        }
        fillMode: Image.PreserveAspectFit
        anchors.horizontalCenter: parent.horizontalCenter
    }
}