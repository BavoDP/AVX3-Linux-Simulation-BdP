/// Static class to manage the ThreeAxis InControl Feedback Screen in the MainScreen area
///

// Includes
#include "ThreeAxisInControlFeedbackScreen.h"
#include "SDUDisplayAdjustmentsBackup.h"

#include "MembershipManager.h"
#include "DisplayModelManager.h"

#include "GUI/ThreeAxisControlSetModel.h"
#include "GUI/AdvancedControllerModel.h"

#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "AVX3SystemModel/Layout/Area/ControlStation.h"
#include "AVX3Types/Types.h"
#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/Convert.h"
#include "HJTypes/Types.h"

// Defines & Macros
using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types;
using namespace HamJet::Models;
using HamJet::Models::SystemModels::AVX3::Source;
using HamJet::Models::SystemModels::AVX3::SystemModel;
using HamJet::Models::SystemModels::AVX3::PropulsionLine;
using namespace HamJet::RTE::Math;

/// PENDING: SW02-01-18 Change this to feedback instead of input.
using HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet;

// Types

// External Functions & Data

// Global data

// Local data
ThreeAxisControlSetViewModel ThreeAxisInControlFeedbackScreen::_threeAxisControlSetViewModel( "threeaxisfeedback" );
AdvancedControlsStatusViewModel ThreeAxisInControlFeedbackScreen::_advancedControlsStatusViewModel( "threeaxisfeedback" );
VesselViewModel ThreeAxisInControlFeedbackScreen::_vesselViewModel( "threeaxisfeedback" );
ThreeAxisControlSet* ThreeAxisInControlFeedbackScreen::_pthreeAxisInControlSet;
bool ThreeAxisInControlFeedbackScreen::_isSingleJetSystem = false;

HJTypes::ControlMode ThreeAxisInControlFeedbackScreen::_controlMode = HJTypes::ControlMode::Thrust;
HJTypes::ControlAction ThreeAxisInControlFeedbackScreen::_controlAction = HJTypes::ControlAction::Manoeuvring;


// Constant data

// Local Functions

// Class Implementation

void ThreeAxisInControlFeedbackScreen::Refresh()
{
    // Refresh all
    _threeAxisControlSetViewModel.Refresh();
    _advancedControlsStatusViewModel.Refresh();
    _vesselViewModel.Refresh();
}

void ThreeAxisInControlFeedbackScreen::HandleSystemModelUpdated()
{
    // Reset all stored system model pointers, these are now invalid
    _pthreeAxisInControlSet = nullptr;

    _controlMode = HJTypes::ControlMode::Thrust;
    _controlAction = HJTypes::ControlAction::Manoeuvring;

    // Update the display with the new invalid pointer
    UpdateFeedback();

    // Set System is SingleJet
    SystemModel& systemModel = DisplayModelManager::Instance().SystemModel();
    _isSingleJetSystem = ( systemModel.PropulsionLines().Count() == 1 );
}

void ThreeAxisInControlFeedbackScreen::HandleInControlSetUpdated( SystemModels::AVX3::RemoteController& remoteController,
        const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    if ( MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) )
    {
        SystemModels::AVX3::ThreeAxisControlSet* priorInControlSet = _pthreeAxisInControlSet;

        _pthreeAxisInControlSet = SystemModels::AVX3::Caster::Cast<SystemModels::AVX3::ThreeAxisControlSet>
                                                                                                ( remoteController.RemoteControlSetInControl() );

        if (priorInControlSet != _pthreeAxisInControlSet)
        {
            UpdateFeedback();
        }
    }
}

void ThreeAxisInControlFeedbackScreen::HandleControlModeAndActionUpdated( SystemModels::AVX3::RemoteController& remoteController,
        const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only interested in Updates (ignore Expiries)
    if ( !eventFlags.LatchedSourceUpdated )
    {
        return;
    }
    _controlMode = remoteController.ControlMode().Value( HJTypes::ControlMode::Thrust );
    _controlAction = remoteController.ControlAction().Value( HJTypes::ControlAction::Manoeuvring );
}


void ThreeAxisInControlFeedbackScreen::UpdateFeedback()
{
    /// PENDING: SW02-01-18 Change this to feedback instead of input.
    /// PENDING: Holding inputs in order to fake feedback for thrust hold. To be removed.
    static HJTypes::SignalBipolar yaw = 0;
    static HJTypes::SignalBipolar surge = 0;
    static HJTypes::SignalBipolar sway = 0;
    if ( _controlAction == HJTypes::ControlAction::Manoeuvring )
    {
        yaw = ThreeAxisControlSetModel::GetYawInput( _pthreeAxisInControlSet );
        surge = ThreeAxisControlSetModel::GetSurgeInput( _pthreeAxisInControlSet );
        // On Single-Jet Three-Axis configurations, Sway is ignored
        sway = _isSingleJetSystem ? HJTypes::SignalBipolar( 0 ) : ThreeAxisControlSetModel::GetSwayInput( _pthreeAxisInControlSet );
    }

    // Adjustments are guaranteed to be InRange - no need to check
    HJTypes::PercentageShort gain = SDUDisplayAdjustmentsBackup::Gain();
    if ( _pthreeAxisInControlSet != nullptr )
    {
        auto override = _pthreeAxisInControlSet->ThreeAxisGainOverride().Value( HJTypes::PercentageShort::NotFitted );
        gain = HamJet::Types::IsInRange( override ) ? override
                                                    : gain;
    }
    /// PENDING: Applied gain to 'feedback' for demo. Need to be removed.
    /// Magic number here to show the arrow for gain = 0%. To be removed anyway...
    HJTypes::SignalBipolar gainAppliedSurge = surge;
    HJTypes::SignalBipolar gainAppliedSway = sway;
    if ( IsInRange( surge ) )
    {
        gainAppliedSurge = ( surge * ( gain + 25 ) / ( HJTypes::PercentageShort::Maximum + 25 ) );
    }
    if ( IsInRange( sway ) && !_isSingleJetSystem )
    {
        gainAppliedSway = ( sway * ( gain + 25 ) / ( HJTypes::PercentageShort::Maximum + 25 ) );
    }

    // Set the input states. Note that the ViewModel will handle the scaling to what the GUI expects.
    // NOTE that Gain isn't applied to 'Yaw'.
    _threeAxisControlSetViewModel.SetSurge( gainAppliedSurge );
    _threeAxisControlSetViewModel.SetSway( gainAppliedSway );
    _threeAxisControlSetViewModel.SetYaw( yaw );

    _advancedControlsStatusViewModel.SetGain( gain );
    _advancedControlsStatusViewModel.SetControlModeAndAction( _controlMode, _controlAction );

    // The GPS status is only fitted when in one of the Advanced Controls modes
    HJTypes::PositionFixStatus gpsStatus = HJTypes::PositionFixStatus::NotFitted;
    if ( ( _controlMode == HJTypes::ControlMode::Velocity ) ||
            ( _controlMode == HJTypes::ControlMode::VirtualAnchor ) ||
            ( _controlMode == HJTypes::ControlMode::StationKeeping ) ||
            ( _controlMode == HJTypes::ControlMode::HeadingAndVelocity ) ||
            ( _controlMode == HJTypes::ControlMode::HeadingAndSurgeThrust ) ||
            ( _controlMode == HJTypes::ControlMode::YawThrustAndVelocity ) ||
            ( _controlMode == HJTypes::ControlMode::AdvancedControlExternal ) )
    {
        // PENDING: Highlander::GetInstance and SystemModelManager::SystemModel can never return nullptr.
        // These will soon be made references, so for now just dereference without checking.
        gpsStatus = AdvancedControllerModel::FixStatus( DisplayModelManager::GetInstance()->SystemModel() );
    }
    _advancedControlsStatusViewModel.SetGPSState( gpsStatus );
}