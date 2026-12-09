/// Static class to manage the Heading And Velocity Screen in the MainScreen area
///

// Includes
#include "HeadingAndVelocityScreen.h"
#include "SDUDisplayAdjustmentsBackup.h"
#include "DisplayModelManager.h"
#include "GUI/AdvancedControllerModel.h"


// Defines & Macros
using namespace AVX3;
using namespace HamJet::Types;

// Types

// External Functions & Data

// Global data

// Local data
HeadingAndVelocityViewModel HeadingAndVelocityScreen::_screenViewModel( "headingandvelocity" );
VesselViewModel HeadingAndVelocityScreen::_vesselViewModel( "headingandvelocity" );

HJTypes::ControlMode HeadingAndVelocityScreen::_controlMode = HJTypes::ControlMode::Thrust;
HJTypes::ControlAction HeadingAndVelocityScreen::_controlAction = HJTypes::ControlAction::Manoeuvring;


// Constant data

// Local Functions

// Class Implementation

void HeadingAndVelocityScreen::Refresh()
{
    // Refresh all
    _screenViewModel.Refresh();
    _vesselViewModel.Refresh();
}

void HeadingAndVelocityScreen::HandleControlModeAndActionUpdated( HamJet::Models::SystemModels::AVX3::RemoteController & remoteController,
                                                                  const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only interested in Updates (ignore Expiries)
    if ( !eventFlags.LatchedSourceUpdated )
    {
        return;
    }
    _controlMode = remoteController.ControlMode().Value( HJTypes::ControlMode::Thrust );
    _controlAction = remoteController.ControlAction().Value( HJTypes::ControlAction::Manoeuvring );
}

void HeadingAndVelocityScreen::Update()
{
    _screenViewModel.SetControlModeAndAction( _controlMode, _controlAction );
    _screenViewModel.SetGPSState( AdvancedControllerModel::FixStatus( DisplayModelManager::Instance().SystemModel() ) );
    _screenViewModel.SetHeading( AdvancedControllerModel::Heading( DisplayModelManager::Instance().SystemModel() ) );
    _screenViewModel.SetHeadingError( AdvancedControllerModel::YawError( DisplayModelManager::Instance().SystemModel() ) );
    _screenViewModel.SetVelocity( AdvancedControllerModel::Velocity( DisplayModelManager::Instance().SystemModel() ) );
}