/// Class to manage the Jet Setup Screen in the MainScreen area
///

// Includes
#include "JetSetupScreen.h"
#include "JetSetupController.h"
#include "SDUJetSetupController.h"

using namespace AVX3;


// Class Implementation

JetSetupScreen::JetSetupScreen( ExitHandler* pexit ) :
    _exit( *pexit )
{
}

void JetSetupScreen::Refresh()
{
    SDUJetSetupController::Tick();

    // Refresh the ViewModels in this Screen
    _jetSetupViewModel.Refresh();
}

void JetSetupScreen::EnterFromTop()
{
    SDUJetSetupController::EnterSetup();
    Refresh();
}

void JetSetupScreen::Configure( const SettingsModel::JetMeasurement& jetMeasurement )
{
    JetSetupController::SetStage( jetMeasurement.Location, jetMeasurement.Axis );
    _jetSetupViewModel.SetMidPointText( jetMeasurement.Axis == HamJet::Types::HJTypes::JetAxis::Steering ? _SteeringMidPointText
                                                                                                         : _ReverseMidPointText );
}

void JetSetupScreen::HandleNavUp()
{
}

void JetSetupScreen::HandleNavSelect()
{
    if ( ( JetSetupController::State() == JetSetupController::JetSetupStageState::EnteringSetup ) ||
         ( JetSetupController::State() == JetSetupController::JetSetupStageState::Finish ) )
    {
        _exit();
    }
    else if ( JetSetupController::State() == JetSetupController::JetSetupStageState::Ready )
    {
        JetSetupController::StartJetSetup();
    }
    else
    {
        JetSetupController::CancelJetSetup();
    }
}

void JetSetupScreen::HandleNavDown()
{
}
