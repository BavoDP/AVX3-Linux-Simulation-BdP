/// Class to manage the Propulsion Adjustment List Screen in the MainScreen area
///

// Includes
#include "PropulsionAdjustmentListScreen.h"
#include "AVX3Types/Types.h"
#include "HJTypes/Utilities.h"
#include "SettingsModel.h"

using namespace AVX3;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;
using namespace AVX3::SettingsModel;


// Class Implementation

PropulsionAdjustmentListScreen::PropulsionAdjustmentListScreen( ExitToAdjustmentHandler* pexitToAdjustment ) :
    _exitToAdjustment( *pexitToAdjustment ),
    _adjustmentListViewModel( "propulsion_adjustments", BaseListViewModel::Mode::FullControl, 0, false )
{ }

void PropulsionAdjustmentListScreen::Refresh()
{
    // Refresh the ViewModels in this Screen
    _adjustmentListViewModel.Refresh();
}

void PropulsionAdjustmentListScreen::EnterFromTop()
{
    _adjustmentListViewModel.SetCursor( 0 );
}

void PropulsionAdjustmentListScreen::Configure( HJTypes::PropulsionLineLocation location, HJTypes::JetRole role,
                                                SettingCategory& selectedAdjustmentCategory )
{
    _pselectedAdjustmentCategory = &selectedAdjustmentCategory;

    _adjustmentListViewModel.SetTitleText( HJTypes::Utilities::ToString( location, role ) );

    _adjustmentListViewModel.SetTitleText( selectedAdjustmentCategory.Name );
    uint32_t fittedAdjustmentCount = 0;

    BaseAdjustment* padjustment = nullptr;
    for ( uint32_t i = 0; i < selectedAdjustmentCategory.Count; i++ )
    {
        padjustment = Setting::Cast<BaseAdjustment>(selectedAdjustmentCategory.GetSetting( i ));
        if ( padjustment == nullptr )
        {
            // This should never happen
            _DEBUG_ASSERT_( false );
            _adjustmentListViewModel.SetText( i, "" );
        }
        else if ( padjustment->IsFitted )
        {
            _adjustmentListViewModel.SetText( fittedAdjustmentCount, padjustment->Name );
            fittedAdjustmentCount++;
        }
        else
        {
            // Not Visible, do nothing
        }
    }

    _adjustmentListViewModel.SetItemCount( fittedAdjustmentCount );
}

void PropulsionAdjustmentListScreen::HandleNavUp()
{
    _adjustmentListViewModel.CursorUp();
}

void PropulsionAdjustmentListScreen::HandleNavSelect()
{
    // Tell the MainArea to configure and show the Adjustment Screen for the adjustment displayed at the current cursor
    if ( _adjustmentListViewModel.IsEmpty() || ( _pselectedAdjustmentCategory == nullptr ) )
    {
        // No items in the List, Select does nothing
    }
    else
    {
        uint8_t index = _adjustmentListViewModel.Cursor();
        BaseAdjustment* pselectedAdjustment = Setting::Cast<BaseAdjustment>( _pselectedAdjustmentCategory->GetFittedSetting( index ) );

        if ( pselectedAdjustment == nullptr )
        {
            // This should never happen, don't allow the action if it does
            _DEBUG_ASSERT_( false );
        }
        else
        {
            _exitToAdjustment( *pselectedAdjustment );
        }
    }
}

void PropulsionAdjustmentListScreen::HandleNavDown()
{
    _adjustmentListViewModel.CursorDown();
}
