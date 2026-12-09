/// Class to manage the Unit Fault List Screen
/// Displays a list of nodes (for a previously selected unit) that have faults
///

#pragma once

// Includes
#include "GUI/SingleStringItemListScreen.h"
#include "HJTypes/Types.h"
#include "AVX3Types/Types.h"
#include "AVX3SystemModel/SystemConstraints.h"
#include "GUI/LocalSystemFaultTrackerConfiguration.h"


// Types

namespace AVX3
{
    static constexpr uint32_t UnitFaultListScreenCapacity = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumNodesPerUnit;

    class UnitFaultListScreen : public SingleStringItemListScreen
    {
    public:
        UnitFaultListScreen( );

        void Configure( HamJet::Types::HJTypes::GUID28 unitGUID, HamJet::Types::AVX3Types::UnitType unitType );

        int32_t AddItem( const char* pitem,
                         HamJet::Types::AVX3Types::NodeType displayedNodeType,
                         HamJet::Types::HJTypes::NodeNumber displayedNodeNumber,
                         bool displayedNodeIsRedundant );

        void Populate() override;

        bool HandleNavSelect() override;

    private:
        /// Notify other classes that this menu has selected the next screen
        ///
        /// @attribute Trigger(UnitFaultListExitToNodeFaultList, Function)
        ///
        void UnitFaultListExitToNodeFaultList( HamJet::Types::HJTypes::GUID28 unitGUID,
                                               HamJet::Types::AVX3Types::NodeType nodeType,
                                               HamJet::Types::HJTypes::NodeNumber nodeNumber,
                                               bool nodeIsRedundant );

        char _title[MaxTitleSize];

        // Currently selected & displayed unit
        HamJet::Types::HJTypes::GUID28 _unitGUID;
        HamJet::Types::AVX3Types::UnitType _unitType;

        // Additional data for list items
        HamJet::Types::AVX3Types::NodeType _displayedNodeType[UnitFaultListScreenCapacity];
        HamJet::Types::HJTypes::NodeNumber _displayedNodeNumber[UnitFaultListScreenCapacity];
        bool _displayedNodeIsRedundant[UnitFaultListScreenCapacity];

        // item buffer passed into the ListScreen base class for its storage
        HamJet::RTE::Collections::FixedSizeArray<TextBuffer, UnitFaultListScreenCapacity> _itemBuffer;
    };

}

// Global data

// Macros

// Functions
