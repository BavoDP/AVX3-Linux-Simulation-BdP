/// Class to manage the Remote Backup Control Feedback Screen
///

// Includes
#include "RemoteBackupControlFeedbackScreen.h"
#include "MembershipManager.h"
#include "SDUDisplay.h"
#include "OperatingConditionManager.h"
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "GUI/PropulsionLineModel.h"
#include "GUI/MainArea/HomeScreens/InControlFeedbackScreen.h"

#include "DisplayModelManager.h"
#include "HamRTime/Math/Math.h"
#include "HamRTime/Math/Average.h"
#include "HJDataUtilities/Convert.h"
#include "Utilities.h"

// Defines & Macros
using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Models;
using namespace HamJet::RTE::Math;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::Data::Utilities;

using HamJet::Models::SystemModels::AVX3::Source;
using HamJet::Models::SystemModels::AVX3::SystemModel;
using HamJet::Models::SystemModels::AVX3::PropulsionLine;

using ControlOption = RemoteBackupControlFeedbackViewModel::ReverseThrustControlOption;
using BackupLocation = RemoteBackupControlFeedbackViewModel::BackupLocation;
// Types

// External Functions & Data

// Global data

// Local data


constexpr auto SteeringZero = Convert::ConstantTo<HJTypes::PercentageBipolar>( 0.0 );
constexpr auto SteeringChangeThreshold = Convert::ConstantTo<HJTypes::PercentageBipolar>( 0.2 );
ChangeFilter<HJTypes::PercentageBipolar> RemoteBackupControlFeedbackScreen::_steeringPort( SteeringZero, SteeringChangeThreshold );
ChangeFilter<HJTypes::PercentageBipolar> RemoteBackupControlFeedbackScreen::_steeringCentre( SteeringZero, SteeringChangeThreshold );
ChangeFilter<HJTypes::PercentageBipolar> RemoteBackupControlFeedbackScreen::_steeringStbd( SteeringZero, SteeringChangeThreshold );

RemoteBackupControlFeedbackViewModel RemoteBackupControlFeedbackScreen::_remoteBackupControlFeedbackViewModel( "feedbackBackupControl" );
ControlOption RemoteBackupControlFeedbackScreen::_reverseThrustControlOption( ControlOption::ThrottleControl );
BackupLocation RemoteBackupControlFeedbackScreen::_backupLocation( BackupLocation::NoneInBackup );

bool RemoteBackupControlFeedbackScreen::_inBackupControlGearboxSelect = false;
bool RemoteBackupControlFeedbackScreen::_restoreBackupFunctions = false;
bool RemoteBackupControlFeedbackScreen::_steeringInOpenLoop = false;
bool RemoteBackupControlFeedbackScreen::_reverseInOpenLoop = false;
bool RemoteBackupControlFeedbackScreen::_nightVisionModeIsAvailable = false;
bool RemoteBackupControlFeedbackScreen::_inControl = false;
HJTypes::IncDec RemoteBackupControlFeedbackScreen::_indicationOpenLoopSteeringFeedback( HJTypes::IncDec::None );
HJTypes::IncDec RemoteBackupControlFeedbackScreen::_indicationOpenLoopReverseFeedback( HJTypes::IncDec::None );
HamJet::RTE::Timing::ExpiryTimer RemoteBackupControlFeedbackScreen::_steeringFeedbackPulseAnimationTimer;
HamJet::RTE::Timing::ExpiryTimer RemoteBackupControlFeedbackScreen::_reverseFeedbackPulseAnimationTimer;

const BackupScreenBase::ButtonFunctions RemoteBackupControlFeedbackScreen::_ButtonsFunctionFeedbackRPMControl
{
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton0, BackupFunction::OnOffBackup ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton1, BackupFunction::ToGearboxNVISControl ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton2, BackupFunction::SteeringDecrement ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton3, BackupFunction::SteeringIncrement ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton4, BackupFunction::ToReverseControl ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::NavUpButton, BackupFunction::RPMIncrement ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::NavSelectButton, BackupFunction::Idle ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::NavDownButton, BackupFunction::RPMDecrement )
};

const BackupScreenBase::ButtonFunctions RemoteBackupControlFeedbackScreen::_ButtonsFunctionFeedbackREVControl
{
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton0, BackupFunction::OnOffBackup ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton1, BackupFunction::ToGearboxNVISControl ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton2, BackupFunction::SteeringDecrement ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton3, BackupFunction::SteeringIncrement ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton4, BackupFunction::ToThrottleControl ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::NavUpButton, BackupFunction::ReverseIncrement ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::NavSelectButton, BackupFunction::ZeroSpeed ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::NavDownButton, BackupFunction::ReverseDecrement )
};

const BackupScreenBase::ButtonFunctions RemoteBackupControlFeedbackScreen::_ButtonsFunctionFeedbackREVControlOpenLoop
{
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton0, BackupFunction::OnOffBackup ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton1, BackupFunction::ToGearboxNVISControl ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton2, BackupFunction::SteeringDecrement ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton3, BackupFunction::SteeringIncrement ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton4, BackupFunction::ToThrottleControl ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::NavUpButton, BackupFunction::ReverseIncrement ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::NavSelectButton, BackupFunction::None ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::NavDownButton, BackupFunction::ReverseDecrement )
};

const BackupScreenBase::ButtonFunctions RemoteBackupControlFeedbackScreen::_ButtonsFunctionFeedbackGearboxControl
{
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton0, BackupFunction::ExitGearboxControl ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton1, BackupFunction::None ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton2, BackupFunction::None ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton3, BackupFunction::None ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton4, BackupFunction::None ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::NavUpButton, BackupFunction::RPMIncrement ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::NavSelectButton, BackupFunction::Idle ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::NavDownButton, BackupFunction::RPMDecrement )
};

const BackupScreenBase::ButtonFunctions RemoteBackupControlFeedbackScreen::_ButtonsFunctionFeedbackGearboxControlNVISAvailable
{
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton0, BackupFunction::ExitGearboxControl ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton1, BackupFunction::None ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton2, BackupFunction::None ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton3, BackupFunction::ShortcutToNightVisionAdjustmentScreen ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::SoftButton4, BackupFunction::None ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::NavUpButton, BackupFunction::RPMIncrement ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::NavSelectButton, BackupFunction::Idle ),
    RemoteBackupButtonMonitor::RemoteBackupButton( DisplayButtonManager::Button::NavDownButton, BackupFunction::RPMDecrement )
};


// Class Implementation

void RemoteBackupControlFeedbackScreen::Refresh()
{
    InControlFeedbackScreen::Refresh();
    _remoteBackupControlFeedbackViewModel.Refresh();
}

void RemoteBackupControlFeedbackScreen::EnterFromTop()
{
    // PENDING:-NVIS: TODO: (AlexM) Verify this with Stefan.
    // It currently allows returning to Remote Backup screen from Night Vision Adjustment Screen. When the user intends to return
    // to Backup screen from Night Vision screen, it should get the exact Remote Backup screen and button function before it entered
    // Night Vision Adjustment screen (This is only possible in Backup screen when Remote Backup screen is in BackupControlGearboxSelect).
    if ( _restoreBackupFunctions && _inBackupControlGearboxSelect )
    {
        UpdateButtonFunctions( _nightVisionModeIsAvailable ? _ButtonsFunctionFeedbackGearboxControlNVISAvailable : _ButtonsFunctionFeedbackGearboxControl );
    }
    else
    {
        _steeringInOpenLoop = false;
        _reverseInOpenLoop = false;

        _reverseThrustControlOption = ControlOption::ThrottleControl;
        UpdateButtonFunctions( _ButtonsFunctionFeedbackRPMControl );
    }

    Refresh();
}

void RemoteBackupControlFeedbackScreen::HandleIndicationFeedbackUpdated( SystemModels::AVX3::PropulsionLine &propulsionLine,
                                                                         const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only update if Operational, message came from our P-line, and something may have changed
    if ( OperatingConditionManager::IsOperational() )
    {
        auto isValidTransition = []( HJTypes::IncDec prev, HJTypes::IncDec current ) -> bool
        {
            return ( prev == HJTypes::IncDec::None && current != HJTypes::IncDec::Invalid );
        };

        // The indication feedback is used to trigger pulse animation of steering and feedback.
        // The pulse animation in Open Loop works such that when it received Inc/Dec from IndicationFeedback, it triggers the start of pulse animation
        //  and should last for around 1000ms. Then it displays the actual feedback value in the screen.
        // Updating the _indicationOpenLoopXXXXFeedback is hold off when the timer is running to let the animation finish.

        if ( _steeringInOpenLoop )
        {
            auto priorIndication = _indicationOpenLoopSteeringFeedback;
            if ( !_steeringFeedbackPulseAnimationTimer.IsActive() )
            {
                _indicationOpenLoopSteeringFeedback = propulsionLine.IndicationOpenLoopSteeringFeedback().Value( HJTypes::IncDec::None );

                if ( priorIndication != _indicationOpenLoopSteeringFeedback &&
                     isValidTransition( priorIndication, _indicationOpenLoopSteeringFeedback ) )
                {
                    _steeringFeedbackPulseAnimationTimer.Start( _PulseAnimationTime );
                }
            }
        }
        else
        {
            _steeringFeedbackPulseAnimationTimer.Stop();
            _indicationOpenLoopSteeringFeedback = HJTypes::IncDec::None;
        }

        if ( _reverseInOpenLoop )
        {
            auto priorIndication = _indicationOpenLoopReverseFeedback;
            if ( !_reverseFeedbackPulseAnimationTimer.IsActive() )
            {
                _indicationOpenLoopReverseFeedback = propulsionLine.IndicationOpenLoopReverseFeedback().Value( HJTypes::IncDec::None );

                if ( priorIndication != _indicationOpenLoopReverseFeedback &&
                     isValidTransition( priorIndication, _indicationOpenLoopReverseFeedback ) )
                {
                    _reverseFeedbackPulseAnimationTimer.Start( _PulseAnimationTime );
                }
            }
        }
        else
        {
            _reverseFeedbackPulseAnimationTimer.Stop();
            _indicationOpenLoopReverseFeedback = HJTypes::IncDec::None;
        }
    }
}

void RemoteBackupControlFeedbackScreen::HandleInControlSetUpdated( SystemModels::AVX3::RemoteController& remoteController,
                                                                   const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    if ( MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) )
    {
        // Allow access until we know someone else is in control.
        bool inControl = false;
        if ( const auto inControlSet = remoteController.InControlSetContext().Latched();
             eventFlags.LatchedSourceUpdated && inControlSet.has_value() )
        {
            inControl = inControlSet.value().OperatingPositionMatches( SDUDisplay::Context().Local.AreaIndex,
                                                                       SDUDisplay::Context().LocalOperatingPosition.ControlStationIndex,
                                                                       SDUDisplay::Context().LocalOperatingPosition.OperatingPositionIndex );
        }

        if ( _inControl != inControl )
        {
            _inControl = inControl;
            UpdateFeedback();
        }
    }
}

void RemoteBackupControlFeedbackScreen::HandleVesselOpenLoopControlUpdated( bool steeringInOpenLoop, bool reverseInOpenLoop )
{
    _steeringInOpenLoop = steeringInOpenLoop;
    _reverseInOpenLoop = reverseInOpenLoop;
}

void RemoteBackupControlFeedbackScreen::HandleRemoteBackupIsActiveUpdated( bool portInBackup, bool stbdInBackup, bool centreInBackup )
{
    if ( ( portInBackup && stbdInBackup ) || centreInBackup )
    {
        _backupLocation = BackupLocation::All;
    }
    else if ( portInBackup || stbdInBackup )
    {
        _backupLocation = portInBackup ? BackupLocation::Port :BackupLocation::Starboard;
    }
    else
    {
        _backupLocation = BackupLocation::NoneInBackup;
    }
}

void RemoteBackupControlFeedbackScreen::HandleRemoteAvailabilityUpdated( SystemModels::AVX3::RemoteController& remoteController,
                                                                         const SystemModels::AVX3::SourceEvents& eventFlags )
{
    _nightVisionModeIsAvailable = remoteController.NightVisionModeIsAvailable().Value( false );
}

MenuScreen::ButtonPress RemoteBackupControlFeedbackScreen::GearboxControlSoftkey()
{
    return _inBackupControlGearboxSelect ? MenuScreen::ButtonPress::Softkey0 : MenuScreen::ButtonPress::Softkey1;
}

void RemoteBackupControlFeedbackScreen::HandleSoftkey0()
{
    // Softkey0 button are either ExitToMainScreen or Exit from GearboxControl and back to either Backup Feedback Throttle or Reverse Control
    if ( _inBackupControlGearboxSelect )
    {
        _inBackupControlGearboxSelect = false;
        UpdateButtonFunctions( _reverseThrustControlOption == ControlOption::ThrottleControl ? _ButtonsFunctionFeedbackRPMControl
                                                                                             : ( _reverseInOpenLoop ? _ButtonsFunctionFeedbackREVControlOpenLoop
                                                                                                                    : _ButtonsFunctionFeedbackREVControl ) );

        Refresh();
    }
    else
    {
        // This button means exit to main home screen.
    }

    _restoreBackupFunctions = false;
}

void RemoteBackupControlFeedbackScreen::HandleSoftkey1()
{
    if ( !_inBackupControlGearboxSelect )
    {
        _inBackupControlGearboxSelect = true;

        UpdateButtonFunctions( _nightVisionModeIsAvailable ? _ButtonsFunctionFeedbackGearboxControlNVISAvailable : _ButtonsFunctionFeedbackGearboxControl );

        Refresh();
    }
}

void RemoteBackupControlFeedbackScreen::HandleSoftkey3()
{
    // The screen transitions to Night Vision Adjustment screen. Set _restoreBackupFunctions to keep existing settings
    //  which it will restore to when it goes back from Night Vision screen.
    _restoreBackupFunctions = true;

    // update the button function to hide the NVIS shortcut.
    UpdateButtonFunctions( _ButtonsFunctionFeedbackGearboxControl );

    Refresh();
}

void RemoteBackupControlFeedbackScreen::HandleSoftkey4()
{
    // Toggles the button function. Reverse -> Throttle or vise versa.
    ControlOption prevMode = _reverseThrustControlOption;
    _reverseThrustControlOption = ( prevMode == ControlOption::ReverseControl ) ? ControlOption::ThrottleControl : ControlOption::ReverseControl;

    if ( prevMode != _reverseThrustControlOption )
    {
        UpdateButtonFunctions( _reverseThrustControlOption == ControlOption::ThrottleControl ?
                                                            _ButtonsFunctionFeedbackRPMControl :
                                                            ( _reverseInOpenLoop ?
                                   _ButtonsFunctionFeedbackREVControlOpenLoop : _ButtonsFunctionFeedbackREVControl ) );

        Refresh();
    }
}

void RemoteBackupControlFeedbackScreen::UpdateFeedback()
{
    // The backup control feedback screen shows is shown per jet. Therefore the steering should show the PortSide and the Starboard side.
    //
    constexpr uint32_t maximumPropulsionLinesPerSide = SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines / 2;
    using SteeringAverage = IntegerAverage<HJTypes::PercentageBipolar, HJTypes::PercentageBipolar::BaseT, maximumPropulsionLinesPerSide>;

    SteeringAverage portSteeringAverage( HJTypes::PercentageBipolar::Error );
    // Yes - that's right - this will be an Average of *1* - but that's an easy way to handle Non-Steering Boost Jets...
    SteeringAverage centreSteeringAverage( HJTypes::PercentageBipolar::Error );
    SteeringAverage stbdSteeringAverage( HJTypes::PercentageBipolar::Error );

    SystemModel& systemModel = DisplayModelManager::Instance().SystemModel();
    for ( const auto& iterator : systemModel.PropulsionLines() )
    {
        PropulsionLine& propulsionLine = iterator.Item();
        HJTypes::PropulsionLineLocation location = propulsionLine.BoundLocation();
        switch ( location )
        {
        case HJTypes::PropulsionLineLocation::PortOuter:
        case HJTypes::PropulsionLineLocation::PortInner:
        case HJTypes::PropulsionLineLocation::CentrePort:
            // NOTE that if the Feedback is 'Not Fitted', it will not be added to the Average ('Not Fitted' is Valid but out-of-range)
            portSteeringAverage.Add( PropulsionLineModel::GetSteeringFeedback( propulsionLine ), &IsInRange );
            break;

        case HJTypes::PropulsionLineLocation::Centre:
            // NOTE that if the Feedback is 'Not Fitted', it will not be added to the Average ('Not Fitted' is Valid but out-of-range)
            centreSteeringAverage.Add( PropulsionLineModel::GetSteeringFeedback( propulsionLine ), &IsInRange );
            // PENDING BstJ:(WLF:) We need a "Centre Steering Feedback Is Fitted" so we can grey-out the bar - set it to true
            // if the Steering Feedback is "Not Fitted"...
            break;

        case HJTypes::PropulsionLineLocation::CentreStarboard:
        case HJTypes::PropulsionLineLocation::StarboardInner:
        case HJTypes::PropulsionLineLocation::StarboardOuter:
            // NOTE that if the Feedback is 'Not Fitted', it will not be added to the Average ('Not Fitted' is Valid but out-of-range)
            stbdSteeringAverage.Add( PropulsionLineModel::GetSteeringFeedback( propulsionLine ), &IsInRange );
            break;

        case HJTypes::PropulsionLineLocation::Unknown:
        default:
            break;
        }
    }

    // Update the values
    _steeringPort.Update( portSteeringAverage.Value() );
    _steeringCentre.Update( centreSteeringAverage.Value() );
    _steeringStbd.Update( stbdSteeringAverage.Value() );

    // Update the View Models
    _remoteBackupControlFeedbackViewModel.SetSteeringPort( _steeringPort );
    _remoteBackupControlFeedbackViewModel.SetSteeringCentre( _steeringCentre );
    _remoteBackupControlFeedbackViewModel.SetSteeringStbd( _steeringStbd );
    _remoteBackupControlFeedbackViewModel.SetInControl( _inControl );
    _remoteBackupControlFeedbackViewModel.SetReverseThrustControlOption( ( _inBackupControlGearboxSelect ? ControlOption::ThrottleControl : _reverseThrustControlOption ) );
    _remoteBackupControlFeedbackViewModel.SetSteeringIncDecFeedback( _indicationOpenLoopSteeringFeedback );
    _remoteBackupControlFeedbackViewModel.SetReverseIncDecFeedback( _indicationOpenLoopReverseFeedback );
    _remoteBackupControlFeedbackViewModel.SetBackupLocation( _backupLocation );
    _remoteBackupControlFeedbackViewModel.SetSteeringInOpenLoop( _steeringInOpenLoop );
    _remoteBackupControlFeedbackViewModel.SetReverseInOpenLoop( _reverseInOpenLoop );
}

DisplayButtonManager::Function RemoteBackupControlFeedbackScreen::ToDisplayButtonFunction( BackupFunction backupFunction )
{
    switch ( backupFunction )
    {
    case BackupFunction::OnOffBackup:
        return DisplayButtonManager::Function::RemoteBackupExitToHomeScreen;

    case BackupFunction::Idle:
    case BackupFunction::ZeroSpeed:
        return DisplayButtonManager::Function::RemoteBackupNavSelectButton;

    case BackupFunction::RPMIncrement:
    case BackupFunction::ReverseIncrement:
        return DisplayButtonManager::Function::RemoteBackupNavUpButton;

    case BackupFunction::RPMDecrement:
    case BackupFunction::ReverseDecrement:
        return DisplayButtonManager::Function::RemoteBackupNavDownButton;

    case BackupFunction::SteeringIncrement:
        return DisplayButtonManager::Function::RemoteBackupSteeringIncrement;

    case BackupFunction::SteeringDecrement:
        return DisplayButtonManager::Function::RemoteBackupSteeringDecrement;

    case BackupFunction::ToGearboxNVISControl:
        return _nightVisionModeIsAvailable ? DisplayButtonManager::Function::RemoteBackupToGearboxNVISSelect
                                           : DisplayButtonManager::Function::RemoteBackupToGearboxSelect;

    case BackupFunction::ToThrottleControl:
        return DisplayButtonManager::Function::RemoteBackupSwitchToRPMControl;

    case BackupFunction::ToReverseControl:
        return DisplayButtonManager::Function::RemoteBackupSwitchToRevControl;

    case BackupFunction::ExitGearboxControl:
        return DisplayButtonManager::Function::RemoteBackupExitGearboxSelect;

    case BackupFunction::ShortcutToNightVisionAdjustmentScreen:
        return DisplayButtonManager::Function::NightVisionAdjustmentShortcut;

    case BackupFunction::None:
    default:
        break;
    }

    return DisplayButtonManager::Function::None;
}
