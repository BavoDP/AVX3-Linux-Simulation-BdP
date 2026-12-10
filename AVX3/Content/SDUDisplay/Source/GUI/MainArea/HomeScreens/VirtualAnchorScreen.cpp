/// Static class to manage the Virtual Anchor Screen in the MainScreen area
///

// Includes
#include "VirtualAnchorScreen.h"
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
VirtualAnchorViewModel VirtualAnchorScreen::_virtualAnchorViewModel( "anchor" );
VesselViewModel VirtualAnchorScreen::_vesselViewModel( "anchor" );

HJTypes::ControlMode VirtualAnchorScreen::_controlMode = HJTypes::ControlMode::Thrust;
HJTypes::ControlAction VirtualAnchorScreen::_controlAction = HJTypes::ControlAction::Manoeuvring;


// Constant data

// Local Functions

// Class Implementation

void VirtualAnchorScreen::Refresh()
{
    // Refresh all
    _virtualAnchorViewModel.Refresh();
    _vesselViewModel.Refresh();
}

void VirtualAnchorScreen::HandleControlModeAndActionUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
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

void VirtualAnchorScreen::Update()
{
    HJTypes::PositionFixStatus gpsStatus = AdvancedControllerModel::FixStatus( DisplayModelManager::Instance().SystemModel() );
    HJTypes::DistanceLowBipolar surgeError = AdvancedControllerModel::SurgeError( DisplayModelManager::Instance().SystemModel() );
    HJTypes::DistanceLowBipolar swayError = AdvancedControllerModel::SwayError( DisplayModelManager::Instance().SystemModel() );
    HJTypes::AngleDegreesBipolarShortish yawDelta = AdvancedControllerModel::YawDelta( DisplayModelManager::Instance().SystemModel() );

    _virtualAnchorViewModel.SetGain( AdvancedControllerModel::DetermineGain( SDUDisplayAdjustmentsBackup::Gain() ) );
    _virtualAnchorViewModel.SetControlModeAndAction( _controlMode, _controlAction );
    _virtualAnchorViewModel.SetGPSState( gpsStatus );
    _virtualAnchorViewModel.SetDistanceError( surgeError, swayError );
    _virtualAnchorViewModel.SetYawDelta( yawDelta );
}