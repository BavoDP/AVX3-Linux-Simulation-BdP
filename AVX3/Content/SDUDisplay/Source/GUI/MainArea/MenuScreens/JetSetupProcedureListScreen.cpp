/// Class to manage the Jet Setup Procedure List Screen in the MainScreen area
///

// Includes
#include "JetSetupProcedureListScreen.h"
#include "AVX3Types/Types.h"
#include "SettingsModel.h"

// Defines & Macros
using namespace AVX3;
using namespace HamJet::Types::AVX3Types;
using namespace AVX3::SettingsModel;

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation
JetSetupProcedureListScreen::JetSetupProcedureListScreen( ExitToMeasurementHandler* pexitToMeasurement ) :
    _exitToMeasurement( *pexitToMeasurement ),
    _procedureListViewModel( "jetsetup_procedure", BaseListViewModel::Mode::FullControl, 0, false )
{}

void JetSetupProcedureListScreen::Refresh()
{
    // Refresh the ViewModels in this Screen
    _procedureListViewModel.Refresh();
}

void JetSetupProcedureListScreen::EnterFromTop()
{
    _procedureListViewModel.SetCursor( 0 );
}

void JetSetupProcedureListScreen::Configure( HamJet::Types::HJTypes::PropulsionLineLocation location,
                                             SettingCategory& selectedMeasurementProcedure )
{
    _pselectedMeasurementProcedure = &selectedMeasurementProcedure;
    _procedureListViewModel.SetTitleText( selectedMeasurementProcedure.Name );
    uint32_t procedureListViewModelItemCount = 0;

    for ( uint32_t i = 0; i < selectedMeasurementProcedure.Count; i++ )
    {
        JetMeasurement* pmeasurement = Setting::Cast<JetMeasurement>( selectedMeasurementProcedure.GetSetting( i ) );
        if ( pmeasurement == nullptr )
        {
            // This should never happen
            _DEBUG_ASSERT_( false );

            // Create a blank view model item, used to subtly point out to developers that something isn't correct
            _procedureListViewModel.SetText( procedureListViewModelItemCount++, "" );
        }
        else if ( pmeasurement->IsFitted )
        {
            _procedureListViewModel.SetText( procedureListViewModelItemCount++, pmeasurement->Name );
        }
        else
        {
            // Nothing to show, do nothing
        }
    }

    _procedureListViewModel.SetItemCount( procedureListViewModelItemCount );
}

void JetSetupProcedureListScreen::HandleNavUp()
{
    _procedureListViewModel.CursorUp();
}

void JetSetupProcedureListScreen::HandleNavSelect()
{
    // Tell the MainArea to configure and show the Measurement Screen for the measurement displayed at the current cursor
    if ( _procedureListViewModel.IsEmpty() || ( _pselectedMeasurementProcedure == nullptr ) )
    {
        // No items in the List, Select does nothing
    }
    else
    {
        uint8_t index = _procedureListViewModel.Cursor();
        JetMeasurement* pselectedMeasurement = Setting::Cast<JetMeasurement>( _pselectedMeasurementProcedure->GetSetting( index ) );
        if ( pselectedMeasurement == nullptr )
        {
            // This should never happen, don't allow the action if it does
            _DEBUG_ASSERT_( false );
        }
        else
        {
            _exitToMeasurement( pselectedMeasurement );
        }
    }
}

void JetSetupProcedureListScreen::HandleNavDown()
{
    _procedureListViewModel.CursorDown();
}
