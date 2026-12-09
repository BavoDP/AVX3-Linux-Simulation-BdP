/// Class to manage the Adjustment List Screen in the MainScreen area
///

// Includes
#include "AdjustmentListScreen.h"

// Defines & Macros
using namespace AVX3;
using namespace AVX3::SettingsModel;

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation
AdjustmentListScreen::AdjustmentListScreen( ExitToAdjustmentHandler* pexitToAdjustment,
                                            ExitToSelectionListHandler* pexitToSelectionList ) :
    _exitToAdjustment( *pexitToAdjustment ),
    _exitToSelectionList( *pexitToSelectionList ),
    _adjustmentListViewModel( "adjustments", BaseListViewModel::Mode::FullControl, 0, false ),
    _pselectedSettingCategory( nullptr )
{}

void AdjustmentListScreen::Refresh()
{
    // Refresh the ViewModels in this Screen
    _adjustmentListViewModel.Refresh();
}

void AdjustmentListScreen::EnterFromTop()
{
    _adjustmentListViewModel.SetCursor( 0 );
    Refresh();
}

void AdjustmentListScreen::Configure( SettingCategory& selectedAdjustmentCategory )
{
    _pselectedSettingCategory = &selectedAdjustmentCategory;

    _adjustmentListViewModel.SetTitleText( selectedAdjustmentCategory.Name );
    uint32_t adjustmentListViewModelItemCount = 0;

    for ( uint32_t i = 0; i < selectedAdjustmentCategory.Count; i++ )
    {
        Setting* psetting = selectedAdjustmentCategory.GetSetting( i );
        if ( psetting == nullptr )
        {
            // This should never happen
            _DEBUG_ASSERT_( false );

            // Create a blank view model item, used to subtly point out to developers that something isn't correct
            _adjustmentListViewModel.SetText( adjustmentListViewModelItemCount++, "" );
        }
        else if ( psetting->IsFitted )
        {
            _adjustmentListViewModel.SetText( adjustmentListViewModelItemCount++, psetting->Name );
        }
        else
        {
            // Nothing to show, do nothing
        }
    }

    _adjustmentListViewModel.SetItemCount( adjustmentListViewModelItemCount );
}

void AdjustmentListScreen::HandleNavUp()
{
    _adjustmentListViewModel.CursorUp();
}

void AdjustmentListScreen::HandleNavSelect()
{
    // Tell the MainArea to configure and show the Adjustment Screen for the adjustment displayed at the current cursor
    if ( _adjustmentListViewModel.IsEmpty() || ( _pselectedSettingCategory == nullptr ) )
    {
        // No items in the List, Select does nothing
    }
    else
    {
        uint8_t index = _adjustmentListViewModel.Cursor();

        Setting* psetting = _pselectedSettingCategory->GetFittedSetting( index );

        if ( BaseAdjustment* pselectedSetting = Setting::Cast<BaseAdjustment>( psetting );  pselectedSetting != nullptr )
        {
            _exitToAdjustment( *pselectedSetting );
        }
        else if ( SelectionList* pselection = Setting::Cast<SelectionList>( psetting ); pselection != nullptr )
        {
            _exitToSelectionList( *pselection );
        }
        else
        {
            // This should never happen, don't allow the action if it does
            _DEBUG_ASSERT_( false );
        }
    }
}

void AdjustmentListScreen::HandleNavDown()
{
    _adjustmentListViewModel.CursorDown();
}
