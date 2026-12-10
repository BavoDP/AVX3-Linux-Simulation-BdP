/// Static class to manage the ThreeAxis NotInControl Input Screen in the MainScreen area
///

// Includes
#include "ThreeAxisNotInControlInputScreen.h"
#include "MembershipManager.h"
#include "Utilities.h"
#include "HJTypes/Types.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "AVX3SystemModel/Layout/Area/ControlStation.h"
#include "DisplayModelManager.h"
#include "AVX3SystemModel/Caster.h"
#include "GUI/ThreeAxisControlSetModel.h"

// Defines & Macros
using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Models;
using HamJet::Models::SystemModels::AVX3::Source;
using HamJet::Models::SystemModels::AVX3::SystemModel;
using HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet;

// Types

// External Functions & Data

// Global data

// Local data
ThreeAxisControlSetViewModel ThreeAxisNotInControlInputScreen::_threeAxisControlSetViewModel( "threeaxisinput" );
ThreeAxisControlSet* ThreeAxisNotInControlInputScreen::_pthreeAxisInControlSet;
bool ThreeAxisNotInControlInputScreen::_isSingleJetSystem = false;

// Constant data

// Local Functions

// Class Implementation

void ThreeAxisNotInControlInputScreen::Refresh()
{
    // Refresh all
    _threeAxisControlSetViewModel.Refresh();
}

void ThreeAxisNotInControlInputScreen::HandleSystemModelUpdated()
{
    // Reset all stored system model pointers, these are now invalid
    _pthreeAxisInControlSet = nullptr;

    // Update the display with the new invalid pointer
    UpdateInputs();

    // Set System is SingleJet
    SystemModel& systemModel = DisplayModelManager::Instance().SystemModel();
    _isSingleJetSystem = ( systemModel.PropulsionLines().Count() == 1 );
}

void ThreeAxisNotInControlInputScreen::HandleInControlSetUpdated( SystemModels::AVX3::RemoteController& remoteController,
        const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    if ( MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) )
    {
        SystemModels::AVX3::ThreeAxisControlSet* ppriorInControlSet = _pthreeAxisInControlSet;

        _pthreeAxisInControlSet = SystemModels::AVX3::Caster::Cast<SystemModels::AVX3::ThreeAxisControlSet>( remoteController.RemoteControlSetInControl());

        if (ppriorInControlSet != _pthreeAxisInControlSet)
        {
            UpdateInputs();
        }
    }
}

void ThreeAxisNotInControlInputScreen::UpdateInputs()
{
    HJTypes::SignalBipolar yaw = ThreeAxisControlSetModel::GetYawInput(_pthreeAxisInControlSet);
    HJTypes::SignalBipolar surge = ThreeAxisControlSetModel::GetSurgeInput(_pthreeAxisInControlSet);
    // On Single-Jet Three-Axis configurations, Sway is ignored
    HJTypes::SignalBipolar sway = _isSingleJetSystem ? HJTypes::SignalBipolar( 0 ) : ThreeAxisControlSetModel::GetSwayInput( _pthreeAxisInControlSet );

    // Set the input states. Note that the ViewModel will handle the scaling to what the GUI expects.
    _threeAxisControlSetViewModel.SetYaw( yaw );
    _threeAxisControlSetViewModel.SetSurge( surge );
    _threeAxisControlSetViewModel.SetSway( sway );
}