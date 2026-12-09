/// Static class to manage all ViewModels in the Indicator Area
///

// Includes
#include "AVX3Types/Types.h"
#include "HJTypes/Utilities.h"

#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "AVX3SystemModel/Layout/Area/ControlStation.h"

#include "OperatingConditionManager.h"
#include "MembershipManager.h"
#include "DisplayModelManager.h"
#include "DisplayNotificationManager.h"
#include "SDUDisplay.h"
#include "Context.h"
#include "SDUDisplayParameters.h"

#include "IndicatorAreaManager.h"

// Defines & Macros
using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Models;
using HamJet::Models::SystemModels::AVX3::Source;
using HamJet::Models::SystemModels::AVX3::SystemModel;
using HamJet::Models::System::PropulsionLineMap;
using HamJet::Models::SystemModels::AVX3::PropulsionLine;

// Types

// External Functions & Data

// Global data

// Local data
IndicatorViewModel IndicatorAreaManager::_indicatorViewModel;

bool IndicatorAreaManager::_indicateAutopilotState = false;
// Constant data

// Local Functions

// Class Implementation

void IndicatorAreaManager::HandlePropulsionLineModeUpdated( SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                            const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // We assume that Updates only happen when Operational
    _DEBUG_ASSERT_( !eventFlags.LatchedSourceUpdated || OperatingConditionManager::IsOperational() );

    UpdatePropulsion();
}

void IndicatorAreaManager::HandleFFSStatusUpdated( SystemModels::AVX3::FFSController& ffsController,
                                                   const SystemModels::AVX3::SourceEvents& eventFlags )
{
    if ( !SDUDisplayParameters::FFSIsFittedToAnyPropulsionLine() )
    {
        _indicatorViewModel.SetFiFiStatus( SDUDisplayTypes::JETfighterStatus::NotFitted );
        return;
    }

    // This is only triggered from the Leader

    SDUDisplayTypes::JETfighterStatus fifiStatus = SDUDisplayTypes::JETfighterStatus::Inactive;
    for ( const auto& iterator : DisplayModelManager::Instance().SystemModel().PropulsionLines() )
    {
        if ( const auto* pffsController = iterator.Item().FFSController();
             pffsController != nullptr )
        {
            // Ticket #9767: JETfighter icon indicator is flashing when at least one FiFi is in Priming state.
            if ( const auto state = pffsController->State().Value( HJTypes::JETfighterState::Unknown );
                 HJTypes::Utilities::JETfighterIsActive( state ) )
            {
                fifiStatus = SDUDisplayTypes::JETfighterStatus::Active;
                // Keep checking the rest of the propulsion lines for `Priming`
            }
            else if ( state == HJTypes::JETfighterState::Priming )
            {
                // We got `Priming`. No need to check the rest of the loop.
                fifiStatus = SDUDisplayTypes::JETfighterStatus::Priming;
                break;
            }
            else
            {
                // keep the current fifiStatus.
            }
        }
    }

    _indicatorViewModel.SetFiFiStatus( fifiStatus );
}

void IndicatorAreaManager::HandleInControlSetUpdated( SystemModels::AVX3::RemoteController& remoteController,
                                                      const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    if ( !MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) )
    {
        return;
    }
    bool inControl = false;
    const char* pstationName = nullptr;

    if ( const auto inControlSet = remoteController.InControlSetContext().Latched();
         inControlSet.has_value() )
    {
        UpdateControlSetType( remoteController );

        inControl = Context::Matches( inControlSet.value() );

        // Map the ControlStationName enum to a string to copy
        if ( remoteController.ControlStationInControl() != nullptr )
        {
            HJTypes::ControlStationName name = remoteController.ControlStationInControl()->Name();
            pstationName = HJTypes::ToString( name );
        }
    }

    if ( pstationName == nullptr )
    {
        // Either nobody is in Control or we don't know the name of the InControl Station.
        pstationName = "Unknown";
    }

    _indicatorViewModel.SetControl( inControl );
    _indicatorViewModel.SetStationText( pstationName );
}

void IndicatorAreaManager::HandleControlTransferLockedUpdated( SystemModels::AVX3::RemoteController& remoteController,
                                                               const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    if ( !MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) )
    {
        return;
    }

    SDUDisplayTypes::LockState lockState = SDUDisplayTypes::LockState::NotLockable;

    if ( ( remoteController.ControlStationInControl() != nullptr ) && SDUDisplayParameters::IsLockable() )
    {
        if ( remoteController.ControlTransferLocked().Equals( true ) )
        {
            lockState = SDUDisplayTypes::LockState::Locked;
        }
        else
        {
            lockState = SDUDisplayTypes::LockState::Unlocked;
        }
    }

    _indicatorViewModel.SetLockState( lockState );
}

void IndicatorAreaManager::HandleControlModeAndActionUpdated( SystemModels::AVX3::RemoteController& remoteController,
                                                              const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    if ( !MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) )
    {
        return;
    }

    UpdateControlSetType( remoteController );
}

void IndicatorAreaManager::HandleAutopilotStateUpdated( SystemModels::AVX3::AutopilotController& autopilotController,
                                                        const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    if ( !MembershipManager::IsLastSeenLeader( *autopilotController.BoundUnit() ) )
    {
        return;
    }

    if ( eventFlags.LatchedSourceExpired || eventFlags.LatchedSourceInvalidated )
    {
        _indicateAutopilotState = false;
        // Update icon base on controller input type
        HandleInControlSetUpdated( *autopilotController.Parent(), eventFlags );
    }
    else if ( eventFlags.LatchedSourceUpdated )
    {
        switch ( autopilotController.AutopilotState().Value( HJTypes::AutopilotState::Error ) )
        {
        case HJTypes::AutopilotState::Engaged:
            _indicatorViewModel.SetInputType(IndicatorViewModel::InputTypeState::ApEngaged);
            _indicateAutopilotState = true;
            break;
        case HJTypes::AutopilotState::Disengaged:
            _indicatorViewModel.SetInputType(IndicatorViewModel::InputTypeState::ApDisengaged);
            _indicateAutopilotState = true;
            break;
        case HJTypes::AutopilotState::NoRequest:
            _indicateAutopilotState = false;
            break;
        case HJTypes::AutopilotState::Error:
        default:
            _indicateAutopilotState = false;
            break;
        }
        // This will update the input type icon base on controller input type
        // when autopilot state is not indicated.
        UpdateControlSetType( *(autopilotController.Parent()) );
    }
    else
    {
        // Unhandled 'status' Flag - do nothing
    }
}


void IndicatorAreaManager::HandleRemoteBackupControlUpdated( SystemModels::AVX3::RemoteDemandController& remoteDemandController,
                                                              const SystemModels::AVX3::SourceEvents& eventFlags )
{
    if ( !SDUDisplayParameters::SDUBackupIsFitted() )
    {
        return;
    }

    // Only follow our current Leader...
    if ( MembershipManager::IsLastSeenLeader( *remoteDemandController.BoundUnit() ) )
    {
        auto inBackup = false;
        for ( auto& iterator : DisplayModelManager::Instance().SystemModel().PropulsionLines() )
        {
            if ( remoteDemandController.RemoteBackupControllerIsActive( iterator.Item().BoundLocation() ).Value( false ) )
            {
                inBackup = true;
                break;
            }
        }

        _indicatorViewModel.SetBackup( inBackup );
    }
}

void IndicatorAreaManager::Tick()
{
    // Check for a change in Alarm state
    UpdateSystemAlarm();
    // Refresh the ViewModels in this Area
    _indicatorViewModel.Refresh();
}

void IndicatorAreaManager::UpdatePropulsion()
{
    // If any of the known PropulsionLines are in backup, local, or throttle shutdown,
    // the indicators must show so.
    bool inBackup = false;
    bool inLocal = false;
    bool inThrottleShutdown = false;
    bool emergencyDisengage = false;
    SystemModel& systemModel = DisplayModelManager::Instance().SystemModel();
    HJTypes::DirectPropulsionControlPriority highestDirectPropulsionInControlPriority = HJTypes::DirectPropulsionControlPriority::None;

    for ( const auto& iterator : systemModel.PropulsionLines() )
    {
        PropulsionLine& propulsionLine = iterator.Item();
        const AVX3Types::PropulsionLineMode mode = propulsionLine.Mode().Value( AVX3Types::PropulsionLineMode::Unknown );
        if ( mode == AVX3Types::PropulsionLineMode::Backup )
        {
            inBackup = true;
        }
        else if ( mode == AVX3Types::PropulsionLineMode::Local )
        {
            inLocal = true;
        }
        else if ( mode == AVX3Types::PropulsionLineMode::ThrottleShutdown )
        {
            inThrottleShutdown = true;
        }
        else if ( mode == AVX3Types::PropulsionLineMode::Direct )
        {
            auto dpPriority = propulsionLine.DirectPropulsionInControlPriority().Value( HJTypes::DirectPropulsionControlPriority::None );

            // The 'highest' priority is the lowest number
            if ( dpPriority < highestDirectPropulsionInControlPriority )
            {
                highestDirectPropulsionInControlPriority = dpPriority;
            }
        }
        else
        {
            // All OK on this PropulsionLine
            // PENDING: Do something for Unknown?
            // Currently it will just not display anything
        }

        if ( propulsionLine.IndicateEmergencyDisengageActive().Equals( true ) )
        {
            emergencyDisengage = true;
        }
    }

    // PENDING: the PCU-BIU backup does not co-exist with SDU-Based backup yet. Once that happens this should be updated.
    // SetBackup is done here when SDUBackupIsFitted is false.
    if ( !SDUDisplayParameters::SDUBackupIsFitted() )
    {
        _indicatorViewModel.SetBackup( inBackup );
    }

    _indicatorViewModel.SetLocalControl( inLocal );
    _indicatorViewModel.SetThrottleShutdown( inThrottleShutdown );
    _indicatorViewModel.SetEmergencyDisengage( emergencyDisengage );
    _indicatorViewModel.SetDirectPropulsionPriority( highestDirectPropulsionInControlPriority );
}

void IndicatorAreaManager::UpdateSystemAlarm()
{
    IndicatorViewModel::AlarmState alarm = IndicatorViewModel::AlarmState::NoAlarm;
    NotificationData::NotificationLevel level = DisplayNotificationManager::HighestActiveLevel();

    if ( level == NotificationData::NotificationLevel::Warning )
    {
            alarm = IndicatorViewModel::AlarmState::Warning;
    }
    else if ( level == NotificationData::NotificationLevel::Alarm )
    {
        // Set alarm to Alarm level no matter what the PropulsionLine Alarm
        alarm = IndicatorViewModel::AlarmState::Alarm;
    }
    else
    {
        // No change
    }
    _indicatorViewModel.SetAlarm( alarm );
}

void AVX3::IndicatorAreaManager::UpdateControlSetType( SystemModels::AVX3::RemoteController& remoteController )
{

    if ( const auto inControlSet = remoteController.InControlSetContext().Latched();
         inControlSet.has_value() && !_indicateAutopilotState )
    {
        if ( ( inControlSet.value().Type() == HJTypes::ControlSetType::Standard ) ||
             ( inControlSet.value().Type() == HJTypes::ControlSetType::Targeted ) )
        {
            // Note that we also use the Wheel for indicating 'Targeted' Control Set in-control
            _indicatorViewModel.SetInputType( IndicatorViewModel::InputTypeState::Wheel );
        }
        else if ( inControlSet.value().Type() == HJTypes::ControlSetType::ThreeAxis )
        {
            switch ( remoteController.ControlMode().Value( HJTypes::ControlMode::Invalid ) )
            {
            case HJTypes::ControlMode::Thrust:
            case HJTypes::ControlMode::Velocity:
                if ( remoteController.ControlAction().Equals( HJTypes::ControlAction::Holding ) )
                {
                    _indicatorViewModel.SetInputType( IndicatorViewModel::InputTypeState::BoatWithPulse );
                }
                else
                {
                    // Treat non-Holding and non functional Control Action as just the Boat
                    _indicatorViewModel.SetInputType( IndicatorViewModel::InputTypeState::Boat );
                }
                break;
            case HJTypes::ControlMode::VirtualAnchor:
                _indicatorViewModel.SetInputType( IndicatorViewModel::InputTypeState::Anchor );
                break;
            case HJTypes::ControlMode::StationKeeping:
                _indicatorViewModel.SetInputType( IndicatorViewModel::InputTypeState::BoatWithArrow );
                break;
            case HJTypes::ControlMode::HeadingAndVelocity:
                _indicatorViewModel.SetInputType( IndicatorViewModel::InputTypeState::BoatWithForwardArrow );
                break;
            case HJTypes::ControlMode::HeadingAndSurgeThrust:
            case HJTypes::ControlMode::YawThrustAndVelocity:
                // Shouldn't happen... yet - but just to cover the case...
                _indicatorViewModel.SetInputType( IndicatorViewModel::InputTypeState::BoatWithPulse );
                break;
            default:
                // Three Axis Control Input Type but Unknown Mode
                _indicatorViewModel.SetInputType( IndicatorViewModel::InputTypeState::Unknown );
                break;
            }
        }
        else if ( inControlSet.value().Type() == HJTypes::ControlSetType::Navigation )
        {
            if ( remoteController.ControlMode().Value( HJTypes::ControlMode::Invalid ) == HJTypes::ControlMode::HeadingAndVelocity )
            {
                _indicatorViewModel.SetInputType( IndicatorViewModel::InputTypeState::BoatWithForwardArrow );
            }
            else
            {
                _indicatorViewModel.SetInputType( IndicatorViewModel::InputTypeState::BoatWithPulse );
            }
        }
        else
        {
            // Unknown Control Input Type
            _indicatorViewModel.SetInputType( IndicatorViewModel::InputTypeState::Unknown );
        }
    }
}
