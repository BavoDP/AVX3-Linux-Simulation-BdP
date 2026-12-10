/// The Screen for the Missing Unit List
/// Used by the operator to view information about Missing Units,
/// which may result in a Unit Replacement being added to the Replacement Confirmation List.
///

// Includes
#include "MissingUnitListScreen.h"

using namespace AVX3;

// Class Implementation
MissingUnitListScreen::MissingUnitListScreen() :
    _missingUnitListViewModel( "missing_units", BaseListViewModel::Mode::TitleFixed, 0, false )
{}

void MissingUnitListScreen::Refresh()
{
    UnitReplacementStatusManager::SetRequest( UnitReplacementStatusManager::RequestType::MissingUnits );
    if ( UnitReplacementStatusManager::MissingUnitCount() == 0 )
    {
        _missingUnitListViewModel.SetText( 0, "No missing units detected" );
        _missingUnitListViewModel.SetItemCount( 1 );
    }
    else
    {
        uint32_t count = UnitReplacementStatusManager::MissingUnitCount();
        for ( uint32_t i = 0; i < count; i++ )
        {
            const UnitReplacementDescription& description = UnitReplacementStatusManager::MissingUnitDescription( i );
            _missingUnitListViewModel.SetText( i, description.Value() );
        }
        _missingUnitListViewModel.SetItemCount( count );
    }
    // Refresh the ViewModels in this Screen
    _missingUnitListViewModel.Refresh();
}

void MissingUnitListScreen::EnterFromTop()
{
    _missingUnitListViewModel.SetCursor( 0 );
}

void MissingUnitListScreen::HandleNavUp()
{
    _missingUnitListViewModel.CursorUp();
}

void MissingUnitListScreen::HandleNavSelect()
{
    // Nothing to do
}

void MissingUnitListScreen::HandleNavDown()
{
    _missingUnitListViewModel.CursorDown();
}
