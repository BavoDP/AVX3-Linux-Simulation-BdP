/// Class to manage the Jet Setup Summary Screen in the MainScreen area
///

// Includes
#include "JetSetupSummaryScreen.h"
#include "JetSetupController.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;


// Class Implementation

JetSetupSummaryScreen::JetSetupSummaryScreen() :
    _pjetMeasurement(nullptr)
{
}

void JetSetupSummaryScreen::Refresh()
{
    // Refresh the ViewModels in this Screen
    _jetSetupSummaryViewModel.Refresh();
}

void JetSetupSummaryScreen::EnterFromTop()
{
    _jetSetupSummaryViewModel.SetCursor( 0 );
    Refresh();
}

void JetSetupSummaryScreen::Configure( const SettingsModel::JetMeasurement& jetMeasurement )
{
    // NOTE: Axis is an "Axis Count" in summary
    // PENDING BstJ:(WLF:) This 'Axis Count' thing only works 'cos Boost Jets have Steering but no Reverse, and "Steering" is first in the list...
    // If we ever need to support Jets with Reverse but no Steering this will need considerable re-factoring... So let's hope we never do...
    _jetSetupSummaryViewModel.SetCount( static_cast<uint8_t>( jetMeasurement.Axis ) );

    JetSetupController::SetStage( jetMeasurement.Location, JetAxis::Steering );
    // Request Steering measurements (if we can...)
    if ( !JetSetupController::RequestJetAxisMeasurements( JetAxis::Steering ) )
    {
        // Unable to request Steering measurements - try Reverse measurements
        (void)JetSetupController::RequestJetAxisMeasurements( JetAxis::Reverse );
    }
}

void JetSetupSummaryScreen::HandleNavUp()
{
    _jetSetupSummaryViewModel.CursorUp();
}

void JetSetupSummaryScreen::HandleNavSelect()
{
}

void JetSetupSummaryScreen::HandleNavDown()
{
    _jetSetupSummaryViewModel.CursorDown();
}
