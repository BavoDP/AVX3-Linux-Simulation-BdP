/// Class to manage the Active Fault List Screen
/// Displays a list of nodes that have faults
///

#pragma once

// Includes
#include "GUI/SingleStringItemListScreen.h"
#include "HJTypes/Types.h"
#include "AVX3Types/Types.h"
#include "GUI/LocalSystemFaultTrackerConfiguration.h"


// Types

namespace AVX3
{
    static constexpr uint_fast8_t ActiveFaultListScreenCapacity = LocalSystemFaultTrackerConfiguration::MaximumUnitsToTrack;

    class ActiveFaultListScreen : public SingleStringItemListScreen
    {
    public:
        ActiveFaultListScreen() = delete;
        explicit ActiveFaultListScreen( const char* ptitle );

        int32_t AddItem( const char* pitem, HamJet::Types::HJTypes::GUID28 unitGUID, HamJet::Types::AVX3Types::UnitType unitType );

        void Populate() override;

        bool HandleNavSelect() override;

        /// @see Screen::EnterFromTop()
        ///
        void EnterFromTop() override;

    private:

        /// Notify other classes that this menu has selected the next screen
        ///
        /// @attribute Trigger(ActiveFaultListExitToUnitFaultList, Function)
        ///
        void ActiveFaultListExitToUnitFaultList( HamJet::Types::HJTypes::GUID28 unitGUID, HamJet::Types::AVX3Types::UnitType unitType );

        HamJet::Types::HJTypes::GUID28 _unitGUID[ActiveFaultListScreenCapacity];
        HamJet::Types::AVX3Types::UnitType _unitType[ActiveFaultListScreenCapacity];

        // item buffer passed into the ListScreen base class for its storage
        HamJet::RTE::Collections::FixedSizeArray<TextBuffer, ActiveFaultListScreenCapacity> _itemBuffer;
    };

}

// Global data

// Macros

// Functions
