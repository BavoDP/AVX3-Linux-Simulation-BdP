/// The Screen for the Unexpected Unit List
/// Used by the operator to view information about Unexpected Units,
/// which may result in a Unit Replacement being added to the Replacement Confirmation List.
///

// Includes
#include "UnexpectedUnitListScreen.h"

using namespace AVX3;

// Class Implementation
UnexpectedUnitListScreen::UnexpectedUnitListScreen() :
    _unexpectedUnitListViewModel( "unexpected_units", BaseListViewModel::Mode::TitleFixed, 0, false )
{}

void UnexpectedUnitListScreen::Refresh()
{
    UnitReplacementStatusManager::SetRequest( UnitReplacementStatusManager::RequestType::UnexpectedUnits );

    if ( UnitReplacementStatusManager::UnexpectedUnitCount() == 0 )
    {
        _unexpectedUnitListViewModel.SetText( 0, "No unexpected units detected" );
        _unexpectedUnitListViewModel.SetItemCount( 1 );
    }
    else
    {
        uint32_t count = UnitReplacementStatusManager::UnexpectedUnitCount();
        for ( uint32_t i = 0; i < count; i++ )
        {
            const UnitReplacementDescription& description = UnitReplacementStatusManager::UnexpectedUnitDescription( i );
            _unexpectedUnitListViewModel.SetText( i, description.Value() );
        }
        _unexpectedUnitListViewModel.SetItemCount( count );
    }

    // Refresh the ViewModels in this Screen
    _unexpectedUnitListViewModel.Refresh();
}

void UnexpectedUnitListScreen::EnterFromTop()
{
    _unexpectedUnitListViewModel.SetCursor( 0 );
}

void UnexpectedUnitListScreen::HandleNavUp()
{
    _unexpectedUnitListViewModel.CursorUp();
}

void UnexpectedUnitListScreen::HandleNavSelect()
{
    // Nothing to do
}

void UnexpectedUnitListScreen::HandleNavDown()
{
    _unexpectedUnitListViewModel.CursorDown();
}
