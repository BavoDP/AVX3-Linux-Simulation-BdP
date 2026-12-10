#include "SelectionListScreen.h"

using namespace AVX3;
using namespace AVX3::SettingsModel;

SelectionListScreen::SelectionListScreen() :
    _pselectionList(nullptr)
{ }

void SelectionListScreen::Configure( SelectionList& selectionSetting )
{
    _pselectionList = &selectionSetting;
    _selectionViewModel.SetTitleText( selectionSetting.Name );

    // The maximum count is checked at the SelectionList level.
    _selectionViewModel.SetItemCount( static_cast<uint8_t>( selectionSetting.ItemCount() ) );

    for ( uint8_t idx = 0; idx < selectionSetting.ItemCount(); idx++ )
    {
        _selectionViewModel.SetText( idx, selectionSetting.Item( idx ) );
    }

    // Set the cursor to the currently selected item.
    int32_t cursor = _pselectionList->CursorPositionOnEntry();
    if ( cursor >= 0 && cursor < static_cast<int32_t>( _selectionViewModel.ItemCount() ) )
    {
        _selectionViewModel.SetCursor( cursor );
    }
    else
    {
        // Set to the first available item. If no items are available, set to the first.
        bool found = false;
        for ( uint32_t i = 0; !found && ( i < _selectionViewModel.ItemCount() ); i++ )
        {
            if ( _pselectionList->ItemIsEnabled( i ) )
            {
                _selectionViewModel.SetCursor( i );
                found = true;
            }
        }
        if ( !found )
        {
            _selectionViewModel.SetCursor( 0 );
        }
    }
}

void SelectionListScreen::Refresh()
{
    _pselectionList->Refresh();
    _selectionViewModel.SetStatusText( _pselectionList->Status() );

    for ( uint32_t idx = 0; idx < _selectionViewModel.ItemCount(); idx++ )
    {
        _selectionViewModel.SetItemEnabled( idx, _pselectionList->ItemIsEnabled( idx ) );
    }

    // Query the Setting whether this takes time to lock-in, and whether to show the current selection at the top of the page.
    _selectionViewModel.SetPulseStatus( _pselectionList->PulseStatus() );
    _selectionViewModel.SetShowStatus( _pselectionList->ShowStatus() );

    _selectionViewModel.Refresh();
}

void SelectionListScreen::EnterFromTop()
{
    // Nothing to do.
}

void SelectionListScreen::HandleNavUp()
{
    // Find the next cursor position that is enabled.
    for ( int32_t cursorNext = ( static_cast<int32_t>( _selectionViewModel.Cursor() ) - 1 );
          cursorNext >= 0;
          cursorNext-- )
    {
        if ( _pselectionList->ItemIsEnabled( cursorNext ) )
        {
            _selectionViewModel.SetCursor( cursorNext );
            break;
        }
    }
}

void SelectionListScreen::HandleNavSelect()
{
    if ( _pselectionList != nullptr )
    {
        _pselectionList->SelectItem( _selectionViewModel.Cursor() );
    }
}

void SelectionListScreen::HandleNavDown()
{
    // Find the next cursor position that is enabled.
    for ( uint8_t cursorNext = ( _selectionViewModel.Cursor() + 1 );
          cursorNext < _selectionViewModel.ItemCount();
          cursorNext++ )
    {
        if ( _pselectionList->ItemIsEnabled( cursorNext ) )
        {
            _selectionViewModel.SetCursor( cursorNext );
            break;
        }
    }
}
