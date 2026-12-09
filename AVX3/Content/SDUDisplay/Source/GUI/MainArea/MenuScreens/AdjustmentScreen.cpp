/// Class to manage the Adjustment Screen in the MainScreen area
///

// Includes
#include "AdjustmentScreen.h"

// Defines & Macros
using namespace AVX3;

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation
AdjustmentScreen::AdjustmentScreen() :
    _pselectedAdjustment( nullptr )
{}

void AdjustmentScreen::Refresh()
{
    // Update the value of the Adjustment here as it may change at any time.
    if ( _pselectedAdjustment != nullptr )
    {
        _adjustmentViewModel.SetValue( _pselectedAdjustment->Value() );
        _adjustmentViewModel.SetText( _pselectedAdjustment->Text() );
    }

    // Refresh the ViewModels in this Screen
    _adjustmentViewModel.Refresh();
}

void AdjustmentScreen::EnterFromTop()
{
    // Nothing to do.
}

void AdjustmentScreen::Configure( SettingsModel::BaseAdjustment& selectedAdjustment )
{
    _pselectedAdjustment = &selectedAdjustment;

    _adjustmentViewModel.SetTitle( selectedAdjustment.Name );
    _adjustmentViewModel.SetType( selectedAdjustment.AdjustmentType() );
    _adjustmentViewModel.SetValue( selectedAdjustment.Value() );
    _adjustmentViewModel.SetText( selectedAdjustment.Text() );
    _adjustmentViewModel.SetArrowText( selectedAdjustment.PlusText,
                                       selectedAdjustment.MinusText );
}

void AdjustmentScreen::HandleNavUp()
{
    _DEBUG_ASSERT_( _pselectedAdjustment != nullptr );
    if ( _pselectedAdjustment != nullptr )
    {
        _pselectedAdjustment->Plus();
    }
}

void AdjustmentScreen::HandleNavSelect()
{
    // Nothing to do.
}

void AdjustmentScreen::HandleNavDown()
{
    _DEBUG_ASSERT_( _pselectedAdjustment != nullptr );
    if ( _pselectedAdjustment != nullptr )
    {
        _pselectedAdjustment->Minus();
    }
}
