/// Static class to manage the Set Point Tracking Screen in the MainScreen area
///

// Includes
#include "SetPointTrackingScreen.h"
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
SetPointTrackingViewModel SetPointTrackingScreen::_setPointTrackingViewModel( "setpoint" );
VesselViewModel SetPointTrackingScreen::_vesselViewModel( "setpoint" );

HJTypes::ControlMode SetPointTrackingScreen::_controlMode = HJTypes::ControlMode::Thrust;
HJTypes::ControlAction SetPointTrackingScreen::_controlAction = HJTypes::ControlAction::Manoeuvring;


// Constant data

// Local Functions

// Class Implementation

void SetPointTrackingScreen::Refresh()
{
    // Refresh all
    _setPointTrackingViewModel.Refresh();
    _vesselViewModel.Refresh();
}

void SetPointTrackingScreen::HandleControlModeAndActionUpdated( HamJet::Models::SystemModels::AVX3::RemoteController & remoteController,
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

void SetPointTrackingScreen::Update()
{
    HJTypes::PositionFixStatus gpsStatus = AdvancedControllerModel::FixStatus( DisplayModelManager::Instance().SystemModel() );
    HJTypes::DistanceLowBipolar surgeError = AdvancedControllerModel::SurgeError( DisplayModelManager::Instance().SystemModel() );
    HJTypes::DistanceLowBipolar swayError = AdvancedControllerModel::SwayError( DisplayModelManager::Instance().SystemModel() );
    HJTypes::AngleDegreesBipolarShortish yawError = AdvancedControllerModel::YawError( DisplayModelManager::Instance().SystemModel() );
    // Zoom the screen out when Manoeuvring
    SetPointTrackingZoom zoom = ( _controlAction == HJTypes::ControlAction::Manoeuvring ) ?
                                SetPointTrackingZoom::Coarse : SetPointTrackingZoom::Fine;

    _setPointTrackingViewModel.SetGain( AdvancedControllerModel::DetermineGain( SDUDisplayAdjustmentsBackup::Gain() ) );
    _setPointTrackingViewModel.SetControlModeAndAction( _controlMode, _controlAction );
    _setPointTrackingViewModel.SetGPSState( gpsStatus );
    _setPointTrackingViewModel.SetSurgeError( surgeError );
    _setPointTrackingViewModel.SetSwayError( swayError );
    _setPointTrackingViewModel.SetYawError( yawError );
    _setPointTrackingViewModel.SetZoom( zoom );
}