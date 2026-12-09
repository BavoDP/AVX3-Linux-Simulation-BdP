/// Managing the view model for Propulsion Line Status Screen
///

#pragma once

// Includes
#include "GUI/Widgets.h"
#include "GUI/MultiPageScreenViewModel.h"
#include "HJTypes/Types.h"


// Types

namespace AVX3
{

class PropulsionLineStatusViewModel : public MultiPageScreenViewModel
{
public:
    PropulsionLineStatusViewModel( Widgets::StatusItem& item1, Widgets::StatusItem& item2 );

    /// Update the Propulsion Line Status from the system model
    void Update();

    enum class StatusPage : uint32_t
    {
        PLineState = _FirstPage,
        ControlDemand,
        ControlFeedback,
        StatusPageCount
    };

private:

    // Holds the text model data for a status item
    struct StatusItemModelData
    {
        // Longest is "Auto-Neutral\0"
        static constexpr uint32_t ItemValueCount = 13;
        static constexpr uint32_t DefaultValueOffsetX = Widgets::StatusItem::SubItemValueOffsetXFromSubItemName;

        const char* pItemName;
        const char* pSubItemName1;
        char pSubItemValue1[ItemValueCount] = { '\0' };
        const ImageData::Metadata* pSubItem1Icon = nullptr;
        const char* pSubItemName2;
        char pSubItemValue2[ItemValueCount] = { '\0' };
        uint16_t SubItem1ValueOffsetFromName = DefaultValueOffsetX;
        uint16_t SubItem2ValueOffsetFromName = DefaultValueOffsetX;

        StatusItemModelData() = delete;
        StatusItemModelData( const char* pitemName,
                             const char* psubItemName1,
                             const char* psubItemName2 ) :
            pItemName( pitemName ),
            pSubItemName1( psubItemName1 ),
            pSubItemName2( psubItemName2 )
        { }
    };

    // Sets the text for the view item
    void PopulateViewItem( Widgets::StatusItem& viewItem, const StatusItemModelData& modelData )
    {
        viewItem.ItemName.pText = modelData.pItemName;
        viewItem.SubItem1Name.pText = modelData.pSubItemName1;
        viewItem.SubItem1Value.pText = modelData.pSubItemValue1;
        viewItem.SubItem1Value.X = viewItem.SubItem1Name.X + modelData.SubItem1ValueOffsetFromName;
        viewItem.psubItem1Icon = modelData.pSubItem1Icon;
        viewItem.SubItem2Name.pText = modelData.pSubItemName2;
        viewItem.SubItem2Value.pText = modelData.pSubItemValue2;
        viewItem.SubItem2Value.X = viewItem.SubItem2Name.X + modelData.SubItem2ValueOffsetFromName;
    }

    // View Items
    Widgets::StatusItem& _statusItem1;
    Widgets::StatusItem& _statusItem2;

    StatusItemModelData _propulsionLineState;
    StatusItemModelData _alarmStatus;
    StatusItemModelData _engineDemand;
    StatusItemModelData _gearboxDemand;
    StatusItemModelData _jetShaftFeedback;
    StatusItemModelData _jetAxisFeedback;
};

}
