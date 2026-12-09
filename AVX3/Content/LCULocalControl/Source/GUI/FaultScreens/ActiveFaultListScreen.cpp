/// Class to manage the Active Fault List Screen
/// Displays a list of nodes that have faults
///

// Includes
#include "ActiveFaultListScreen.h"
#include "LocalDisplayManager.h"
#include "SystemFaultTracker.h"
#include "Utilities.h"

using namespace AVX3;


// Class Implementation

ActiveFaultListScreen::ActiveFaultListScreen( const char* ptitle ) : SingleStringItemListScreen( ptitle, true, Widgets::Red, _itemBuffer )
{
}

int32_t ActiveFaultListScreen::AddItem( const char* pitem, HamJet::Types::HJTypes::GUID28 unitGUID, HamJet::Types::AVX3Types::UnitType unitType )
{
    int index = SingleStringItemListScreen::AddItem( pitem );

    if ( index >= 0 )
    {
        _unitGUID[index] = unitGUID;
        _unitType[index] = unitType;
    }

    return index;
}

void ActiveFaultListScreen::EnterFromTop()
{
    ListScreen::EnterFromTop();
    // We re-checks faults and snapshot the active fault list here: when we enter the Active -> Unit -> Node faults hierarchy, and this is not
    // cleared again until we re-enter this screen.
    // The resulting( and desired ) behaviour is that faults latch, allowing the user to navigate around without the underlying fault
    // list even after the faults heal
    SystemFaultTracker::Reset();
}

void ActiveFaultListScreen::Populate()
{
    Clear();

    const SystemFaultTracker::FaultyNode* pfaultyUnitNode = nullptr;
    while ( ( pfaultyUnitNode = SystemFaultTracker::FirstNodeFromNextFaultyUnit( pfaultyUnitNode ) ) != nullptr )
    {
        const char* punitType = ToString( pfaultyUnitNode->UnitType );
        if ( punitType == nullptr )
        {
            _DEBUG_ASSERT_INFO_( false, "ActiveFaultListScreen::Populate - punitType is nullptr" );
            // Don't increment the alarm count
        }
        else
        {
            TextBuffer unitText;
            // Actual Unit Serial No. = 1YYDDDPPPNNN (as printed on the Label)
            // Which maps to GUID as  = 0YYDDDNNN
            // These are to be displayed as "1YYDDD...NNN" or "1" + {GUID / 1000} + "..." + {GUID % 1000}
            HamJet::RTE::Utilities::StringHelper::Format( unitText.Text, unitText.Size, "%s [%s]", punitType,
                                                          Utilities::ToFriendlySerialNumberString( pfaultyUnitNode->UnitGUID, 6 ) );

            int32_t index = AddItem( unitText.Text, pfaultyUnitNode->UnitGUID, pfaultyUnitNode->UnitType );
            if ( index < 0 )
            {
                // Don't process any more, we can't show them
                break;
            }
        }
    }
}

bool ActiveFaultListScreen::HandleNavSelect()
{
    if ( SelectedItem() )
    {
        HamJet::Types::HJTypes::GUID28 selectedUnitGUID = _unitGUID[SelectedItemIndex()];
        HamJet::Types::AVX3Types::UnitType selectedUnitType = _unitType[SelectedItemIndex()];

        // Fire our trigger - which will configure the UnitFaultList screen for the passed unit and display it
        ActiveFaultListExitToUnitFaultList( selectedUnitGUID, selectedUnitType );
    }

    return true;
}
