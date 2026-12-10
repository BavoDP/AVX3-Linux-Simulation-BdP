/// The Screen for the Moved Unit List
/// Used by the operator to view information about Moved Units,
/// which may result in a Unit Swap being added to the Replacement Confirmation List.
///

// Includes
#include "MovedUnitListScreen.h"

using namespace AVX3;

// Class Implementation
MovedUnitListScreen::MovedUnitListScreen() :
    _movedUnitListViewModel( "moved_units", BaseListViewModel::Mode::TitleFixed, 0, false )
{}

void MovedUnitListScreen::Refresh()
{
    UnitReplacementStatusManager::SetRequest( UnitReplacementStatusManager::RequestType::MovedUnits );

    if ( UnitReplacementStatusManager::MovedUnitCount() == 0 )
    {
        _movedUnitListViewModel.SetText( 0, "No moved units detected" );
        _movedUnitListViewModel.SetItemCount( 1 );
    }
    else
    {
        uint32_t count = UnitReplacementStatusManager::MovedUnitCount();
        for ( uint32_t i = 0; i < count; i++ )
        {
            const UnitReplacementDescription& description = UnitReplacementStatusManager::MovedUnitDescription( i );
            _movedUnitListViewModel.SetText( i, description.Value() );
        }
        _movedUnitListViewModel.SetItemCount( count );
    }

    // Refresh the ViewModels in this Screen
    _movedUnitListViewModel.Refresh();
}

void MovedUnitListScreen::EnterFromTop()
{
    _movedUnitListViewModel.SetCursor( 0 );
}

void MovedUnitListScreen::HandleNavUp()
{
    _movedUnitListViewModel.CursorUp();
}

void MovedUnitListScreen::HandleNavSelect()
{
    // Nothing to do
}

void MovedUnitListScreen::HandleNavDown()
{
    _movedUnitListViewModel.CursorDown();
}
