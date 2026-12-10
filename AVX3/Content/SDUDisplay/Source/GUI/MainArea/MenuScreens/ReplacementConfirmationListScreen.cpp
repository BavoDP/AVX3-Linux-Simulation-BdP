/// The Screen for the Replacement Confirmation List
/// Used by the operator to view and select a Replacement (or Swap) to confirm.
///

// Includes
#include "ReplacementConfirmationListScreen.h"

using namespace AVX3;

// Class Implementation
ReplacementConfirmationListScreen::ReplacementConfirmationListScreen( ExitToReplacementHandler* pconfirmReplacement,
                                                                      ExitToReplacementHandler* pconfirmSwap ) :
    _confirmReplacement( *pconfirmReplacement ),
    _confirmSwap( *pconfirmSwap ),
    _replacementConfirmationListViewModel( "available_replacements", BaseListViewModel::Mode::TitleFixed, 0, false )
{}

void ReplacementConfirmationListScreen::Refresh()
{
    UnitReplacementStatusManager::SetRequest( UnitReplacementStatusManager::RequestType::Confirmations );

    if ( UnitReplacementStatusManager::AvailableConfirmationCount() == 0 )
    {
        _replacementConfirmationListViewModel.SetText( 0, "No available replacements" );
        _replacementConfirmationListViewModel.SetItemCount( 1 );
    }
    else
    {
        uint32_t count = UnitReplacementStatusManager::AvailableConfirmationCount();
        for ( uint32_t i = 0; i < count; i++ )
        {
            const UnitReplacementDescription& description = UnitReplacementStatusManager::ConfirmationDescription( i );
            _replacementConfirmationListViewModel.SetText( i, description.Value() );
        }
        _replacementConfirmationListViewModel.SetItemCount( count );
    }

    // Refresh the ViewModels in this Screen
    _replacementConfirmationListViewModel.Refresh();
}

void ReplacementConfirmationListScreen::EnterFromTop()
{
    _replacementConfirmationListViewModel.SetCursor( 0 );
}

void ReplacementConfirmationListScreen::HandleNavUp()
{
    _replacementConfirmationListViewModel.CursorUp();
}

void ReplacementConfirmationListScreen::HandleNavSelect()
{
    // Tell the MainArea to configure and show the UnitFaultListScreen for the unit displayed at the current cursor
    if ( UnitReplacementStatusManager::AvailableConfirmationCount() == 0 )
    {
        // No items in the List, Select does nothing
    }
    else
    {
        uint8_t index = _replacementConfirmationListViewModel.Cursor();
        auto confirmation = UnitReplacementStatusManager::Confirmation( index );
        if ( confirmation.IsValid )
        {
            if ( confirmation.IsSwap )
            {
                _confirmSwap( confirmation.BoundUnitGUID, confirmation.ReplacementUnitGUID );
            }
            else
            {
                _confirmReplacement( confirmation.BoundUnitGUID, confirmation.ReplacementUnitGUID );
            }
        }
    }
}

void ReplacementConfirmationListScreen::HandleNavDown()
{
    _replacementConfirmationListViewModel.CursorDown();
}
