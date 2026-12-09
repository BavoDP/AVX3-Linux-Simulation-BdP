/// RemoteActionMonitor implementation.
///

// Includes
#include "RemoteActionMonitor.h"
#include "Transfer.h"
#include "RemoteSourceTracker.h"
#include "RemoteDemandTarget.h"
#include "FireFightingIndex.h"

#include "NotificationContract.h"
#include "SystemModelManager.h"
#include "TransferRules.h"
#include "VesselControlParameters.h"

#include "AVX3SystemModel/SystemModel.h"
#include "AVX3SystemTracking/NodeTracker.h"
#include "AVX3SystemModel/Caster.h"
#include "SystemModelBase/PropulsionLineMap.h"

#include "HamRTime/Math/Math.h"

#include "HJDataUtilities/Enum.h"
#include "HJDataUtilities/Convert.h"
#include "HJDataUtilities/BitArithmetic.h"
#include "HJDataUtilities/DataHelpers.h"
#include "Utilities.h"
#include "HJTypes/Utilities.h"


using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Models::System;
using namespace HamJet::RTE::Math;
using namespace HamJet::Data::Utilities;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::RTE;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types;


// Local Functions
namespace
{

RemoteErrorController::RemoteErrorListSource* FindLocalNodeErrorList()
{
    Node* pnode = NodeTracker::Find( NodeTracker::LocalAddress, NodeTracker::LocalNetworkPortReference );
    auto* pvcuControlNode = Caster::Cast<VesselControlUnit::VCUControlNode>( pnode );
    RemoteController* premoteController = ( pvcuControlNode != nullptr ) ? pvcuControlNode->Unit().RemoteController() : nullptr;
    RemoteErrorController* perrorController = ( premoteController != nullptr ) ? premoteController->RemoteErrorController() : nullptr;
    return ( perrorController != nullptr ) ? &( perrorController->RemoteErrorList() ) : nullptr;
}

// PENDING - the "deactivateNotifications" parameter is unused... should it be used?
void ProcessPrecedingPropulsionLineModeNotifications( SystemModel& systemModel,
                                                      PropulsionLine& propulsionLine,
                                                      bool& anyPropulsionLineInMode,
                                                      AVX3Types::PropulsionLineMode mode,
                                                      AVX3::DelayedActionNotification( &deactivateNotifications )[SystemConstraints::MaximumRemoteControlSets] )
{
    if ( propulsionLine.Mode().Equals( mode ) )
    {
        // We *know* that at least one PLine is in the given mode
        anyPropulsionLineInMode = true;
    }
    else if ( anyPropulsionLineInMode )
    {
        // Check to see if any PLine is in the given mode
        anyPropulsionLineInMode = false;
        for ( const auto& iterator : systemModel.PropulsionLines() )
        {
            anyPropulsionLineInMode |= ( iterator.Item().Mode().Equals( mode ) );
        }
    }
    else
    {
        // Neither this PropulsionLine, nor any others are in the given mode
    }
}

bool ErrorListContainsDPError( PropulsionErrorController& listOwner )
{
    const auto dpErrorMatch = []( const ErrorListItem& item ) -> bool
    {
        // This is the list of DP Errors that will supersede a "DP Deactivated" Notification
        static constexpr auto DPErrors = { AVX3Types::PropulsionLineErrorID::DPxDeniedByRemoteOverride,
                                           AVX3Types::PropulsionLineErrorID::DPxDeniedEmergencyDisengage,
                                           AVX3Types::PropulsionLineErrorID::DPxDeniedEngineLocal,
                                           AVX3Types::PropulsionLineErrorID::DPxDeniedGearboxNotInDrive,
                                           AVX3Types::PropulsionLineErrorID::DPxDeniedNoGearboxControl,
                                           AVX3Types::PropulsionLineErrorID::DPxDeniedNoEngineControl,
                                           AVX3Types::PropulsionLineErrorID::DPxDeniedNoJetControl,
                                           AVX3Types::PropulsionLineErrorID::DPxDeniedInvalidDemand,
                                           AVX3Types::PropulsionLineErrorID::NoDPxControl };
        for ( auto error : DPErrors )
        {
            if ( item.ID == (uint8_t)error )
            {
                return true;
            }
        }
        return false;
    };
    return listOwner.PropulsionLineErrorList().Value().Find( dpErrorMatch );
}

}
// Anonymous namespace


namespace AVX3
{
    // Types
    using StandardControlSetCheckFunction = Function<bool, StandardControlSet&>;

    // Local data
    const AVX3Types::RemoteErrorID RemoteActionMonitor::_AlarmJETanchorFaultErrorList[] =
    {
        AVX3Types::RemoteErrorID::AdvancedControlsGPSLossOfComms,
        AVX3Types::RemoteErrorID::AdvancedControlsGPSPowerFault,
        AVX3Types::RemoteErrorID::AdvancedControlsMotionSensorFault,
        AVX3Types::RemoteErrorID::DisallowedGPSSoftwareVersion,
        AVX3Types::RemoteErrorID::AdvancedControlsMeasurements
    };

    /// Autopilot notifications
    ActionNotification RemoteActionMonitor::_autopilotEngagedNotification;
    ActionNotification RemoteActionMonitor::_autopilotWarnEngagedNotification;
    ActionNotification RemoteActionMonitor::_autopilotDisengagedNotification;
    ActionNotification RemoteActionMonitor::_autopilotEngagementDeniedNotification;
    ActionNotification RemoteActionMonitor::_autopilotEngagementDeniedAlignmentNotification;
    ActionNotification RemoteActionMonitor::_autopilotReEngageNotification;
    DelayedActionNotification RemoteActionMonitor::_dynamicAutopilotAlignNotification;

    /// Transfer notifications - STATION-Based (NOTE - includes allowance for External Control Stations)
    ActionNotification RemoteActionMonitor::_controlTransferredNotification[SystemConstraints::MaximumTotalControlStations];
    ActionNotification RemoteActionMonitor::_controlTransferDeniedNotification;
    ActionNotification RemoteActionMonitor::_controlTransferDeniedNeedsNeutralIdleNotification[SystemConstraints::MaximumTotalControlStations];
    ActionNotification RemoteActionMonitor::_controlTransferDeniedNeedsNeutralCentredNotification[SystemConstraints::MaximumTotalControlStations];
    ActionNotification RemoteActionMonitor::_controlTransferLockedNotification[SystemConstraints::MaximumTotalControlStations];
    ActionNotification RemoteActionMonitor::_controlTransferUnlockedNotification[SystemConstraints::MaximumTotalControlStations];
    ActionNotification RemoteActionMonitor::_controlTransferDeniedNeedsUnlockNotification[SystemConstraints::MaximumTotalControlStations];
    /// Alignment notifications - CONTROL-SET Based (NOTE - NO allowance required for External Control Sets - they don't use Alignment)
    DelayedActionNotification RemoteActionMonitor::_dynamicZeroSpeedIdleNotification[SystemConstraints::MaximumStandardControlSets];
    DelayedActionNotification RemoteActionMonitor::_dynamicAlignNotification[SystemConstraints::MaximumStandardControlSets];
    DelayedActionNotification RemoteActionMonitor::_recentreControllerNotification[SystemConstraints::MaximumThreeAxisControlSets];

    /// Control Mode notifications
    ActionNotification RemoteActionMonitor::_controlModeAndActionActivatedNotification[
        Enum::Value( RemoteNotificationController::ControlModeAndActionCount )];
    ActionNotification RemoteActionMonitor::_controlModeAndActionDeactivatedNotification[
        Enum::Value( RemoteNotificationController::ControlModeAndActionCount )];
    GlobalControlStationIndex RemoteActionMonitor::_controlModeAndActionDeactivatedTriggeredStation = GlobalControlStationIndexNone;
    ActionNotification RemoteActionMonitor::_controlModeAndActionChangeDeniedNotification[
        Enum::Value( RemoteNotificationController::ControlModeAndActionCount )];
    GlobalControlStationIndex RemoteActionMonitor::_controlModeAndActionChangeDeniedTriggeredStation = GlobalControlStationIndexNone;

    /// JETanchor notifications
    ActionNotification RemoteActionMonitor::_unavailableJETanchorFunctionNotification[
        Enum::Value( RemoteNotificationController::ControlModeAndActionCount )];
    RemoteNotificationController::JETanchorNotification RemoteActionMonitor::_enabledJETanchorFaultNotification =
        RemoteNotificationController::JETanchorNotification::Invalid;
    RemoteNotificationController::JETanchorNotification RemoteActionMonitor::_enabledPoorGPSFaultNotification =
        RemoteNotificationController::JETanchorNotification::Invalid;
    ActionNotification RemoteActionMonitor::_virtualAnchorSwingNotification;

    /// Throttle shutdown Notification
    DelayedActionNotification RemoteActionMonitor::_dynamicThrottleShutdownNotification[_NotificationInputTargetCount];

    /// Backup notifications
    // "If a constexpr static data member (since C++11) is odr-used,
    //  a definition at namespace scope is still required, but it cannot have an initializer.
    //  This definition is deprecated for constexpr data members (since C++17)."
    constexpr HJTypes::SignalBipolar RemoteActionMonitor::_CheckBackupControlMovementThreshold;
    // Note: When we Activate this Notification (in BOTH places), we immediately and indefinitely Disable it, to cause it to be a "one shot" Notification.
    // We also Disable it when any Propulsion-Line enters Backup, so that if they check backup before moving a Control Input we will never Notify it.
    DelayedActionNotification RemoteActionMonitor::_checkBackupControlNotification;
    DelayedActionNotification RemoteActionMonitor::_deactivateBackupNotification[SystemConstraints::MaximumRemoteControlSets];

    /// Local notifications
    DelayedActionNotification RemoteActionMonitor::_deactivateLocalNotification[SystemConstraints::MaximumRemoteControlSets];

    /// Uncontrollable P-Line notifications
    DelayedActionNotification RemoteActionMonitor::_nonControllablePLineNotification[SystemConstraints::MaximumRemoteControlSets];

    /// Emergency Disengage notification
    ActionNotification RemoteActionMonitor::_emergencyDisengageNotification;

    /// Gearbox Control Unavailable notifications
    RemoteActionMonitor::GearboxControlUnavailable RemoteActionMonitor::_gearboxControlUnavailable{};

    /// Jet Fighter Denied notifications
    RemoteActionMonitor::JETfighterDeniedNotification RemoteActionMonitor::_jetFighterDenied{};

    bool RemoteActionMonitor::_anyPropulsionLineInBackup = false;
    bool RemoteActionMonitor::_anyPropulsionLineInLocal = false;
    bool RemoteActionMonitor::_mismatchedPropulsionLineModePrecedence = false;
    bool RemoteActionMonitor::_emergencyDisengageActive = false;
    HJTypes::SignalBipolar RemoteActionMonitor::_initialStandardControlInputs[_NotificationInputTargetCount] =
    {
       HJTypes::SignalBipolar::Error, HJTypes::SignalBipolar::Error, HJTypes::SignalBipolar::Error, HJTypes::SignalBipolar::Error
    };
    HJTypes::SignalBipolar RemoteActionMonitor::_initialThreeAxisControlInputs[3] =
    {
        HJTypes::SignalBipolar::Error, HJTypes::SignalBipolar::Error, HJTypes::SignalBipolar::Error
    };



    // Class Implementation

    void RemoteActionMonitor::ControlTransferred( RemoteControlSet* pcontrolSet )
    {
        _DEBUG_ASSERT_( pcontrolSet != nullptr );
        if ( pcontrolSet != nullptr )
        {
            // Reset (all necessary) control set initial values
            for ( auto& input : _initialStandardControlInputs )
            {
                input = HJTypes::SignalBipolar::Error;
            }
            for ( auto& input : _initialThreeAxisControlInputs )
            {
                input = HJTypes::SignalBipolar::Error;
            }

            // Activate / De-activate the Station-Based "Control Transferred" Notifications...
            for ( GlobalControlStationIndex i = 0; i < SystemConstraints::MaximumControlStations; i++ )
            {
                if ( pcontrolSet->ParentOperatingPosition()->ParentControlStation()->GlobalIndex() == i )
                {
                    (void)_controlTransferredNotification[i].Activate( NotificationContract::MinimumConfirmationSendTime );
                }
                else
                {
                    _controlTransferredNotification[i].Supersede();
                }
                _controlTransferDeniedNeedsUnlockNotification[i].Supersede();
                _controlTransferDeniedNeedsNeutralIdleNotification[i].Supersede();
                _controlTransferDeniedNeedsNeutralCentredNotification[i].Supersede();
            }

            // Activate / De-activate the REMOTE Control-Set-Based "Deactivate Backup" Notifications...
            SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
            uint_fast8_t globalIndexOffset = pcontrolSet->Type() == HJTypes::ControlSetType::ThreeAxis ? systemModel.StandardControlSets().Count()
                : 0;
            // For each of the Confirm/Instruct Notifications...
            for ( uint_fast8_t i = 0; i < SystemConstraints::MaximumRemoteControlSets; i++ )
            {
                // ... Is it the one for this Control Set?
                if ( ( pcontrolSet->GlobalIndex() + globalIndexOffset ) == i )
                {
                    // Trigger the relevant P-Line deactivation notification if required
                    //
                    // Stagger the start for the confirmation expiry time so that the ControlTransferred confirmation
                    // has finished showing before the guide to deactivate backup comes up
                    //
                    // These notifications are mutually exclusive
                    if ( _mismatchedPropulsionLineModePrecedence )
                    {
                        (void)_nonControllablePLineNotification[i].Activate( NotificationContract::MinimumConfirmationSendTime,
                                                                             NotificationContract::ConfirmationExpiryTime );

                        _deactivateBackupNotification[i].Supersede();
                        _deactivateLocalNotification[i].Supersede();
                    }
                    else if ( _anyPropulsionLineInLocal )
                    {
                        (void)_deactivateLocalNotification[i].Activate( NotificationContract::MinimumConfirmationSendTime,
                                                                        NotificationContract::ConfirmationExpiryTime );

                        _deactivateBackupNotification[i].Supersede();
                        _nonControllablePLineNotification[i].Supersede();
                    }
                    else if ( _anyPropulsionLineInBackup )
                    {
                        (void)_deactivateBackupNotification[i].Activate( NotificationContract::MinimumConfirmationSendTime,
                                                                         NotificationContract::ConfirmationExpiryTime );

                        _deactivateLocalNotification[i].Supersede();
                        _nonControllablePLineNotification[i].Supersede();
                    }
                    else
                    {
                        // Make sure they're OFF
                        _deactivateBackupNotification[i].Supersede();
                        _deactivateLocalNotification[i].Supersede();
                        _nonControllablePLineNotification[i].Supersede();
                    }
                }
                else
                {
                    // Make sure they're OFF
                    _deactivateBackupNotification[i].Supersede();
                    _deactivateLocalNotification[i].Supersede();
                    _nonControllablePLineNotification[i].Supersede();
                }
            }

            // Clean-Up all related Notifications...
            _controlTransferDeniedNotification.Supersede();
            for ( auto& notification : _dynamicZeroSpeedIdleNotification )
            {
                notification.Supersede();
            }
            for ( auto& notification : _dynamicAlignNotification )
            {
                notification.Supersede();
            }
            for ( auto& notification : _recentreControllerNotification )
            {
                notification.Supersede();
            }
        }
    }

    void RemoteActionMonitor::ControlReasserted( RemoteControlSet* pcontrolSet )
    {
        _DEBUG_ASSERT_( pcontrolSet != nullptr );
        if ( pcontrolSet != nullptr )
        {
            SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
            uint_fast8_t globalIndexOffset = pcontrolSet->Type() == HJTypes::ControlSetType::ThreeAxis ? systemModel.StandardControlSets().Count()
                : 0;

            // For each of the Confirm/Instruct Notifications...
            for ( uint_fast8_t i = 0; i < SystemConstraints::MaximumRemoteControlSets; i++ )
            {
                // ... Is it the one for this Control Set?
                if ( ( pcontrolSet->GlobalIndex() + globalIndexOffset ) == i )
                {
                    // We want to re-trigger the relevant notification, even if it's running
                    // These notifications are mutually exclusive
                    if ( _mismatchedPropulsionLineModePrecedence )
                    {
                        (void)_nonControllablePLineNotification[i].Activate( NotificationContract::MinimumConfirmationSendTime, 0 );
                    }
                    else if ( _anyPropulsionLineInLocal )
                    {
                        (void)_deactivateLocalNotification[i].Activate( NotificationContract::MinimumConfirmationSendTime, 0 );
                    }
                    else if ( _anyPropulsionLineInBackup )
                    {
                        (void)_deactivateBackupNotification[i].Activate( NotificationContract::MinimumConfirmationSendTime, 0 );
                    }
                    else
                    {
                        // Make sure they're OFF
                        _deactivateBackupNotification[i].Supersede();
                        _deactivateLocalNotification[i].Supersede();
                        _nonControllablePLineNotification[i].Supersede();
                    }
                }
                else
                {
                    // // No - make sure they're OFF
                    _deactivateBackupNotification[i].Supersede();
                    _deactivateLocalNotification[i].Supersede();
                    _nonControllablePLineNotification[i].Supersede();
                }
            }
        }
    }

    void RemoteActionMonitor::ControlTransferLocked( RemoteControlSet* pcontrolSet, bool locked )
    {
        _DEBUG_ASSERT_( pcontrolSet != nullptr );
        if ( pcontrolSet != nullptr )
        {
            ActionNotification* pnotificationToBeActive = locked ? _controlTransferLockedNotification :
                _controlTransferUnlockedNotification;
            ActionNotification* pnotificationToBeSuperseded = locked ? _controlTransferUnlockedNotification :
                _controlTransferLockedNotification;

            for ( GlobalControlStationIndex i = 0; i < SystemConstraints::MaximumControlStations; i++ )
            {
                if ( pcontrolSet->ParentOperatingPosition()->ParentControlStation()->GlobalIndex() == i )
                {
                    (void)pnotificationToBeActive[i].Activate( NotificationContract::MinimumConfirmationSendTime );
                }
                else
                {
                    pnotificationToBeActive[i].Supersede();
                }
                pnotificationToBeSuperseded[i].Supersede();
                _controlTransferDeniedNeedsUnlockNotification[i].Supersede();
            }
        }
    }

    void RemoteActionMonitor::ControlTransferDeniedNeutralIdle( RemoteControlSet* pcontrolSet, bool allStations )
    {
        _DEBUG_ASSERT_( pcontrolSet != nullptr );
        // pcontrolSet is the control set requesting the transfer.
        if ( pcontrolSet != nullptr )
        {
            for ( GlobalControlStationIndex i = 0; i < SystemConstraints::MaximumControlStations; i++ )
            {
                auto& applicableNotification = ( pcontrolSet->Type() == HJTypes::ControlSetType::Standard ) ? _controlTransferDeniedNeedsNeutralIdleNotification[i]
                    : _controlTransferDeniedNeedsNeutralCentredNotification[i];
                auto& otherNotification = ( pcontrolSet->Type() != HJTypes::ControlSetType::Standard ) ? _controlTransferDeniedNeedsNeutralIdleNotification[i]
                    : _controlTransferDeniedNeedsNeutralCentredNotification[i];

                if ( pcontrolSet->ParentOperatingPosition()->ParentControlStation()->GlobalIndex() == i || allStations )
                {
                    (void)applicableNotification.Activate( NotificationContract::MinimumConfirmationSendTime );
                }
                else
                {
                    applicableNotification.Supersede();
                }
                otherNotification.Supersede();
                _controlTransferredNotification[i].Supersede();
                _controlTransferLockedNotification[i].Supersede();
                _controlTransferUnlockedNotification[i].Supersede();
                _controlTransferDeniedNeedsUnlockNotification[i].Supersede();
            }
            _controlTransferDeniedNotification.Supersede();
            for ( auto& notification : _dynamicAlignNotification )
            {
                notification.Supersede();
            }
            for ( auto& notification : _dynamicZeroSpeedIdleNotification )
            {
                notification.Supersede();
            }
            for ( auto& notification : _recentreControllerNotification )
            {
                notification.Supersede();
            }
        }
    }

    void RemoteActionMonitor::ControlModeAndActionActivated( RemoteNotificationController::ControlModeAndActionNotification controlModeAndAction )
    {
        for ( auto i = RemoteNotificationController::ControlModeAndActionNotification::First;
              i < RemoteNotificationController::ControlModeAndActionCount; Enum::Increment( i ) )
        {
            const auto index = Enum::Value( i );
            if ( i == controlModeAndAction )
            {
                (void)_controlModeAndActionActivatedNotification[index].Activate( NotificationContract::MinimumWarningSendTime );
            }
            else
            {
                _controlModeAndActionActivatedNotification[index].Supersede();
            }

            _controlModeAndActionDeactivatedNotification[index].Supersede();
            _controlModeAndActionChangeDeniedNotification[index].Supersede();
        }
    }

    void RemoteActionMonitor::ControlModeAndActionDeactivated( RemoteNotificationController::ControlModeAndActionNotification controlModeAndAction )
    {
        for ( auto i = RemoteNotificationController::ControlModeAndActionNotification::First;
              i < RemoteNotificationController::ControlModeAndActionCount; Enum::Increment( i ) )
        {
            const auto index = Enum::Value( i );
            if ( i == controlModeAndAction )
            {
                (void)_controlModeAndActionDeactivatedNotification[index].Activate( NotificationContract::MinimumWarningSendTime );
            }
            else
            {
                _controlModeAndActionDeactivatedNotification[index].Supersede();
            }

            _controlModeAndActionActivatedNotification[index].Supersede();
            _controlModeAndActionChangeDeniedNotification[index].Supersede();
        }

        //WLF:-This PENDING from Nigel was already here... Have I fixed it???
        // PENDING: NCF: THIS DOESN'T ALWAYS WORK ON MULTI AREA LAYOUTS! TRY IT ON A RIG NEAR YOU!!

        _controlModeAndActionDeactivatedTriggeredStation = SystemConstraints::MaximumControlStations;
        // Get the trigger Station (same as the In-control Station)
        RemoteControlSet* pinControlSet = Transfer::ControlSetInControl();
        if ( pinControlSet != nullptr )
        {
            _controlModeAndActionDeactivatedTriggeredStation = pinControlSet->ParentOperatingPosition()->ParentControlStation()->GlobalIndex();
        }
    }

    void RemoteActionMonitor::ControlModeAndActionChangeDenied( RemoteNotificationController::ControlModeAndActionNotification controlModeAndAction,
                                                                RemoteControlSet* pcontrolSet )
    {
        _DEBUG_ASSERT_( pcontrolSet != nullptr );
        if ( pcontrolSet != nullptr )
        {
            for ( auto i = RemoteNotificationController::ControlModeAndActionNotification::First;
                  i < RemoteNotificationController::ControlModeAndActionCount; Enum::Increment( i ) )
            {
                const auto index = Enum::Value( i );
                if ( i == controlModeAndAction )
                {
                    (void)_controlModeAndActionChangeDeniedNotification[index].Activate( NotificationContract::MinimumConfirmationSendTime );
                }
                else
                {
                    _controlModeAndActionChangeDeniedNotification[index].Supersede();
                }

                _controlModeAndActionActivatedNotification[index].Supersede();
                _controlModeAndActionDeactivatedNotification[index].Supersede();
            }

            _controlModeAndActionChangeDeniedTriggeredStation = pcontrolSet->ParentOperatingPosition()->ParentControlStation()->GlobalIndex();
        }
    }

    void RemoteActionMonitor::JETanchorRefusedFunctionNotAvailable( RemoteNotificationController::ControlModeAndActionNotification
                                                                    controlModeAndAction )
    {
        for ( auto i = RemoteNotificationController::ControlModeAndActionNotification::First;
              i < RemoteNotificationController::ControlModeAndActionCount; Enum::Increment( i ) )
        {
            const auto index = Enum::Value( i );
            if ( i == controlModeAndAction )
            {
                (void)_unavailableJETanchorFunctionNotification[index].Activate( NotificationContract::MinimumConfirmationSendTime );
            }
            else
            {
                _unavailableJETanchorFunctionNotification[index].Supersede();
            }
        }
    }

    void RemoteActionMonitor::ControlTransferDeniedAlign( StandardControlSet* pcontrolSet )
    {
        _DEBUG_ASSERT_INFO_( pcontrolSet != nullptr, "This should never happen - If it does we have work to do..." );
        if ( pcontrolSet != nullptr )
        {
            uint32_t triggeringIndex = pcontrolSet->GlobalIndex();

            for ( uint32_t i = 0; i < SystemConstraints::MaximumStandardControlSets; i++ )
            {
                if ( triggeringIndex == i )
                {
                    DelayedActionNotification& notification = _dynamicAlignNotification[i];
                    if ( notification.IsActive() )
                    {
                        // If running, only re-trigger the guidance
                        (void)notification.Activate( NotificationContract::MinimumGuidanceSendTime, 0 );
                    }
                    else if ( ( !_controlTransferDeniedNotification.IsActive() ) || _controlTransferDeniedNotification.IsSuperseded() )
                    {
                        // Otherwise set the warning and the guidance
                        (void)_controlTransferDeniedNotification.Activate( NotificationContract::DynamicGuidanceStaggerTime );
                        (void)notification.Activate( NotificationContract::MinimumGuidanceSendTime,
                                                     NotificationContract::DynamicGuidanceStaggerTime );
                    }
                    else
                    {
                        // Do nothing
                    }
                }
                else
                {
                    _dynamicAlignNotification[i].Supersede();
                }
                _dynamicZeroSpeedIdleNotification[i].Supersede();
            }
            for ( auto& notification : _controlTransferDeniedNeedsNeutralIdleNotification )
            {
                notification.Supersede();
            }
            for ( auto& notification : _controlTransferDeniedNeedsNeutralCentredNotification )
            {
                notification.Supersede();
            }
            for ( auto& notification : _recentreControllerNotification )
            {
                notification.Supersede();
            }
            for ( auto& notification : _controlTransferredNotification )
            {
                notification.Supersede();
            }
        }
    }

    void RemoteActionMonitor::ControlTransferDeniedZeroSpeedIdle( StandardControlSet* pcontrolSet )
    {
        _DEBUG_ASSERT_INFO_( pcontrolSet != nullptr, "This should never happen - If it does we have work to do..." );
        if ( pcontrolSet != nullptr )
        {
            uint32_t triggeringIndex = pcontrolSet->GlobalIndex();

            for ( uint32_t i = 0; i < SystemConstraints::MaximumStandardControlSets; i++ )
            {
                if ( triggeringIndex == i )
                {
                    DelayedActionNotification& notification = _dynamicZeroSpeedIdleNotification[i];
                    if ( notification.IsActive() )
                    {
                        // If running, only re-trigger the guidance
                        (void)notification.Activate( NotificationContract::MinimumGuidanceSendTime, 0 );
                    }
                    else if ( ( !_controlTransferDeniedNotification.IsActive() ) || _controlTransferDeniedNotification.IsSuperseded() )
                    {
                        // Otherwise set the warning and the guidance
                        (void)_controlTransferDeniedNotification.Activate( NotificationContract::DynamicGuidanceStaggerTime );
                        (void)notification.Activate( NotificationContract::MinimumGuidanceSendTime,
                                                     NotificationContract::DynamicGuidanceStaggerTime );
                    }
                    else
                    {
                        // Do nothing
                    }
                }
                else
                {
                    _dynamicZeroSpeedIdleNotification[i].Supersede();
                }
                _dynamicAlignNotification[i].Supersede();
            }
            for ( auto& notification : _recentreControllerNotification )
            {
                notification.Supersede();
            }
            for ( auto& notification : _controlTransferDeniedNeedsNeutralIdleNotification )
            {
                notification.Supersede();
            }
            for ( auto& notification : _controlTransferDeniedNeedsNeutralCentredNotification )
            {
                notification.Supersede();
            }
            for ( auto& notification : _controlTransferredNotification )
            {
                notification.Supersede();
            }
        }
    }

    void RemoteActionMonitor::ControlTransferDeniedRecentre( ThreeAxisControlSet* pcontrolSet )
    {
        _DEBUG_ASSERT_INFO_( pcontrolSet != nullptr, "This should never happen - If it does we have work to do..." );
        if ( pcontrolSet != nullptr )
        {
            uint32_t triggeringIndex = pcontrolSet->GlobalIndex();

            for ( uint32_t i = 0; i < SystemConstraints::MaximumThreeAxisControlSets; i++ )
            {
                if ( triggeringIndex == i )
                {
                    DelayedActionNotification& notification = _recentreControllerNotification[i];
                    if ( notification.IsActive() )
                    {
                        // If running, only re-trigger the guidance
                        (void)notification.Activate( NotificationContract::MinimumGuidanceSendTime, 0 );
                    }
                    else if ( ( !_controlTransferDeniedNotification.IsActive() ) || _controlTransferDeniedNotification.IsSuperseded() )
                    {
                        // Otherwise set the warning and the guidance
                        (void)_controlTransferDeniedNotification.Activate( NotificationContract::DynamicGuidanceStaggerTime );
                        (void)notification.Activate( NotificationContract::MinimumGuidanceSendTime,
                                                     NotificationContract::DynamicGuidanceStaggerTime );
                    }
                    else
                    {
                        // Do nothing
                    }
                }
                else
                {
                    _recentreControllerNotification[i].Supersede();
                }
            }
            for ( auto& notification : _dynamicAlignNotification )
            {
                notification.Supersede();
            }
            for ( auto& notification : _dynamicZeroSpeedIdleNotification )
            {
                notification.Supersede();
            }
            for ( auto& notification : _controlTransferDeniedNeedsNeutralIdleNotification )
            {
                notification.Supersede();
            }
            for ( auto& notification : _controlTransferDeniedNeedsNeutralCentredNotification )
            {
                notification.Supersede();
            }
            for ( auto& notification : _controlTransferredNotification )
            {
                notification.Supersede();
            }
        }
    }

    void RemoteActionMonitor::ControlTransferDeniedUnAlignable()
    {
        if ( !_controlTransferDeniedNotification.IsActive() || _controlTransferDeniedNotification.IsSuperseded() )
        {
            // Just set the warning - with NO guidance...
            (void)_controlTransferDeniedNotification.Activate( NotificationContract::MinimumWarningSendTime );
        }
        // Supersede ALL others...
        for ( auto& notification : _dynamicAlignNotification )
        {
            notification.Supersede();
        }
        for ( auto& notification : _dynamicZeroSpeedIdleNotification )
        {
            notification.Supersede();
        }
        for ( auto& notification : _recentreControllerNotification )
        {
            notification.Supersede();
        }
        for ( auto& notification : _controlTransferDeniedNeedsNeutralIdleNotification )
        {
            notification.Supersede();
        }
        for ( auto& notification : _controlTransferDeniedNeedsNeutralCentredNotification )
        {
            notification.Supersede();
        }
        for ( auto& notification : _controlTransferredNotification )
        {
            notification.Supersede();
        }
    }

    void RemoteActionMonitor::ControlTransferDeniedNeedsUnlock( RemoteControlSet* pcontrolSet )
    {
        _DEBUG_ASSERT_( pcontrolSet != nullptr );
        // pcontrolSet is the control set requesting the transfer.
        if ( pcontrolSet != nullptr )
        {
            for ( GlobalControlStationIndex i = 0; i < SystemConstraints::MaximumControlStations; i++ )
            {
                if ( pcontrolSet->ParentOperatingPosition()->ParentControlStation()->GlobalIndex() == i )
                {
                    (void)_controlTransferDeniedNeedsUnlockNotification[i].Activate( NotificationContract::MinimumConfirmationSendTime );
                }
                else
                {
                    _controlTransferDeniedNeedsUnlockNotification[i].Supersede();
                }
                _controlTransferDeniedNeedsNeutralIdleNotification[i].Supersede();
                _controlTransferDeniedNeedsNeutralCentredNotification[i].Supersede();
                _controlTransferredNotification[i].Supersede();
                _controlTransferLockedNotification[i].Supersede();
                _controlTransferUnlockedNotification[i].Supersede();
            }
            _controlTransferDeniedNotification.Supersede();
            for ( auto& notification : _dynamicAlignNotification )
            {
                notification.Supersede();
            }
            for ( auto& notification : _dynamicZeroSpeedIdleNotification )
            {
                notification.Supersede();
            }
            for ( auto& notification : _recentreControllerNotification )
            {
                notification.Supersede();
            }
        }
    }

    void RemoteActionMonitor::AutopilotEngaged()
    {
        (void)_autopilotEngagedNotification.Activate( NotificationContract::MinimumConfirmationSendTime );
        // Superseded other AP related notifications
        _autopilotDisengagedNotification.Supersede();
        _autopilotEngagementDeniedNotification.Supersede();
        _autopilotEngagementDeniedAlignmentNotification.Supersede();
        _dynamicAutopilotAlignNotification.Supersede();
        _autopilotReEngageNotification.Supersede();
    }

    void RemoteActionMonitor::AutopilotWarnEngaged()
    {
        (void)_autopilotWarnEngagedNotification.Activate( NotificationContract::MinimumConfirmationSendTime );
        // Nothing to supersede
    }

    void RemoteActionMonitor::AutopilotDisengaged()
    {
        (void)_autopilotDisengagedNotification.Activate( NotificationContract::MinimumConfirmationSendTime );
        // Superseded other AP related notifications
        _autopilotEngagedNotification.Supersede();
        _autopilotEngagementDeniedNotification.Supersede();
        _autopilotEngagementDeniedAlignmentNotification.Supersede();
        _dynamicAutopilotAlignNotification.Supersede();
    }

    void RemoteActionMonitor::AutopilotEngagementDenied()
    {
        (void)_autopilotEngagementDeniedNotification.Activate( NotificationContract::MinimumConfirmationSendTime );
        // Superseded other AP related notifications
        _autopilotDisengagedNotification.Supersede();
        _autopilotReEngageNotification.Supersede();
        _autopilotEngagementDeniedAlignmentNotification.Supersede();
        _dynamicAutopilotAlignNotification.Supersede();

    }

    void RemoteActionMonitor::AutopilotEngagementDeniedAlignment()
    {
        (void)_autopilotEngagementDeniedAlignmentNotification.Activate( NotificationContract::DynamicGuidanceStaggerTime );
        (void)_dynamicAutopilotAlignNotification.Activate( NotificationContract::MinimumGuidanceSendTime,
                                                           NotificationContract::DynamicGuidanceStaggerTime );
        // Superseded other AP related notifications
        _autopilotDisengagedNotification.Supersede();
        _autopilotReEngageNotification.Supersede();
    }

    void RemoteActionMonitor::AutopilotStillDisengaged()
    {
        (void)_autopilotReEngageNotification.Activate( NotificationContract::MinimumConfirmationSendTime );
        // Nothing to supersede
    }

    void RemoteActionMonitor::AutopilotRequestOff()
    {
        _autopilotReEngageNotification.Supersede();
    }

    void RemoteActionMonitor::JETfighterStateUpdated( HJTypes::JETfighterState state, HJTypes::PropulsionLineLocation location )
    {
        auto supersedeFiFiStateNotification = []( HJTypes::PropulsionLineLocation plineIndex ) -> void
        {
            _ffsJETfighterPrimingNotification[plineIndex].Supersede();
            _ffsJETfighterActiveNotification[plineIndex].Supersede();
            _ffsJETfighterPumpStationActiveNotification[plineIndex].Supersede();
            _ffsJETfighterDeactivatedNotification[plineIndex].Supersede();
        };

        switch ( state )
        {
        case HJTypes::JETfighterState::Priming:
            supersedeFiFiStateNotification( location );
            _ffsJETfighterPrimingNotification[location].Activate( NotificationContract::MinimumWarningSendTime );
            break;
        case HJTypes::JETfighterState::Active:
            supersedeFiFiStateNotification( location );
            _ffsJETfighterActiveNotification[location].Activate( NotificationContract::MinimumWarningSendTime );
            break;
        case HJTypes::JETfighterState::PumpStationMode:
            supersedeFiFiStateNotification( location );
            _ffsJETfighterPumpStationActiveNotification[location].Activate( NotificationContract::MinimumWarningSendTime );
            break;
        case HJTypes::JETfighterState::ThrottleShutdown:
            supersedeFiFiStateNotification( location );
            _ffsJETfighterDeactivatedNotification[location].Activate( NotificationContract::MinimumWarningSendTime );
            break;
        case HJTypes::JETfighterState::Available:
            // The only path to Available is thru ThrottleShutdown, which already sets the DeactivatedNotification.
        case HJTypes::JETfighterState::Unknown:
        case HJTypes::JETfighterState::Unavailable:
        case HJTypes::JETfighterState::NotFitted:
        default:
            // No new notification. Just let the existing notification finish.
            break;
        }
    }

    void RemoteActionMonitor::JETfighterRequestIsDenied( HJTypes::JETfighterRequestDeniedReason reasonDenied, HJTypes::PropulsionLineLocation location )
    {
        // It is assumed that location has been validated
        _DEBUG_ASSERT_( IsValid( location ) );

        switch ( reasonDenied )
        {
        case HJTypes::JETfighterRequestDeniedReason::NotSupportedOperatingPosition:
            _jetFighterDenied.OperatingPosition[location].Activate( NotificationContract::MinimumWarningSendTime );
            break;
        case HJTypes::JETfighterRequestDeniedReason::ThrottleTooHigh:
            _jetFighterDenied.ThrottleTooHigh[location].Activate( NotificationContract::MinimumWarningSendTime );
            break;
        case HJTypes::JETfighterRequestDeniedReason::GearboxEngaged:
            _jetFighterDenied.GearboxEngaged[location].Activate( NotificationContract::MinimumWarningSendTime );
            break;
        case HJTypes::JETfighterRequestDeniedReason::ThreeAxisInControl:
            _jetFighterDenied.ThreeAxisInControl[location].Activate( NotificationContract::MinimumWarningSendTime );
            break;
        case HJTypes::JETfighterRequestDeniedReason::OtherCriteriaNotMet:
            _jetFighterDenied.CriteriaNotMet[location].Activate( NotificationContract::MinimumWarningSendTime );
            break;
        case HJTypes::JETfighterRequestDeniedReason::None:
        case HJTypes::JETfighterRequestDeniedReason::Error:
        default:
            break;
        }
    }

    void RemoteActionMonitor::ActiveDPPriorityUpdated( const PropulsionLine& propulsionLine,
                                                       HJTypes::DirectPropulsionControlPriority dpPriorityPrevious,
                                                       HJTypes::DirectPropulsionControlPriority dpPriorityNow )
    {
        // DP MUST be fitted if we're getting called...
        // We can assume the caller has already validated the Bound Location...
        auto& notification = _dpDeactivatedNotification[propulsionLine.BoundLocation()];
        const auto mode = propulsionLine.Mode().Value( AVX3Types::PropulsionLineMode::Unknown );

        if ( ( mode == AVX3Types::PropulsionLineMode::Remote ) ||
             ( mode == AVX3Types::PropulsionLineMode::ThrottleShutdown ) )
        {
            if ( ( dpPriorityPrevious != HJTypes::DirectPropulsionControlPriority::None ) &&
                 ( dpPriorityNow == HJTypes::DirectPropulsionControlPriority::None ) )
            {
                // PENDING: DP: WLF: It would be nice if we could use the 'previous' Priority to signal which DP was deactivated, but
                // that gets quite complex with the Sub-Codes and Cycler's in Action Notifications...
                // Have exited DP to Remote or Throttle Shutdown
                notification.Activate( NotificationContract::MinimumWarningSendTime );

                if ( ErrorListContainsDPError( *propulsionLine.PropulsionErrorController() ) )
                {
                    notification.Supersede();
                }
            }
        }
        else
        {
            notification.Supersede();
        }
    }


    //
    // IsPresent functions
    //
    bool RemoteActionMonitor::AlarmJETanchorFaultIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                            bool& isAckRequired, bool& hasRetriggered )
    {
        static auto cycle = RemoteNotificationController::JETanchorNotification::First;

        HJTypes::ControlMode cycleMode = HJTypes::ControlMode::Invalid;
        HJTypes::ControlAction cycleAction = HJTypes::ControlAction::Invalid;
        (void)RemoteNotificationController::FromJETanchorNotification( cycle, cycleMode, cycleAction );

        isActive = false;
        subCodeKey = NotificationSubCode::CreateKey( cycleMode, cycleAction );
        isSuperseded = false;
        isAckRequired = true;
        hasRetriggered = false;

        if ( cycle < RemoteNotificationController::JETanchorNotificationCount )
        {
            if ( cycle == _enabledJETanchorFaultNotification )
            {
                for ( uint_fast8_t i = 0; i < SystemConstraints::MaximumAdvancedControllers && !isActive; i++ )
                {
                    bool surgeIsDysfunctional, swayIsDysfunctional, yawIsDysfunctional;

                    // CheckXFunctionality functions auto increment the index, hence need to hold individual indexes.
                    uint32_t surgeAdvancedControllerIndex, swayAdvancedControllerIndex, yawAdvancedControllerIndex;
                    surgeAdvancedControllerIndex = swayAdvancedControllerIndex = yawAdvancedControllerIndex = i;

                    (void)RemoteSourceTracker::CheckRemoteAdvancedControlSurgeInputFunctionality( surgeIsDysfunctional,
                                                                                                  surgeAdvancedControllerIndex );
                    (void)RemoteSourceTracker::CheckRemoteAdvancedControlSwayInputFunctionality( swayIsDysfunctional,
                                                                                                 swayAdvancedControllerIndex );
                    (void)RemoteSourceTracker::CheckRemoteAdvancedControlYawInputFunctionality( yawIsDysfunctional,
                                                                                                yawAdvancedControllerIndex );

                    isActive = surgeIsDysfunctional || swayIsDysfunctional || yawIsDysfunctional;
                }

                // Check Advanced Controls Errors
                RemoteErrorController::RemoteErrorListSource* premoteErrorListSource = FindLocalNodeErrorList();

                if ( ( premoteErrorListSource != nullptr ) && !isActive )
                {
                    const List<ErrorListItem>& remoteErrorList = premoteErrorListSource->Value();

                    for ( uint_fast8_t i = 0; ( i < remoteErrorList.Count() ) && !isActive; i++ )
                    {
                        const ErrorListItem* perror = remoteErrorList.Item( i );

                        if ( perror != nullptr )
                        {
                            for ( auto errorID : _AlarmJETanchorFaultErrorList )
                            {
                                isActive |= ( perror->ID == (uint8_t)errorID );
                            }
                        }
                    }
                }

                if ( !isActive )
                {
                    _enabledJETanchorFaultNotification = RemoteNotificationController::JETanchorNotification::Invalid;
                }
            }

            Enum::Increment( cycle );
        }

        bool moreToDo = ( cycle < RemoteNotificationController::JETanchorNotificationCount );
        if ( !moreToDo )
        {
            cycle = RemoteNotificationController::JETanchorNotification::First;
        }
        return moreToDo;

    }

    bool RemoteActionMonitor::AlarmJETanchorPoorGPSQualityIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                     bool& isAckRequired, bool& hasRetriggered )
    {
        static auto cycle = RemoteNotificationController::JETanchorNotification::First;

        HJTypes::ControlMode cycleMode = HJTypes::ControlMode::Invalid;
        HJTypes::ControlAction cycleAction = HJTypes::ControlAction::Invalid;
        (void)RemoteNotificationController::FromJETanchorNotification( cycle, cycleMode, cycleAction );

        isActive = false;
        subCodeKey = NotificationSubCode::CreateKey( cycleMode, cycleAction );
        isSuperseded = false;
        isAckRequired = true;
        hasRetriggered = false;

        if ( cycle < RemoteNotificationController::JETanchorNotificationCount )
        {
            if ( cycle == _enabledPoorGPSFaultNotification )
            {
                RemoteErrorController::RemoteErrorListSource* premoteErrorListSource = FindLocalNodeErrorList();

                if ( premoteErrorListSource != nullptr )
                {
                    const List<ErrorListItem>& remoteErrorList = premoteErrorListSource->Value();

                    for ( uint_fast8_t i = 0; ( i < remoteErrorList.Count() ) && !isActive; i++ )
                    {
                        const ErrorListItem* perror = remoteErrorList.Item( i );

                        if ( perror != nullptr )
                        {
                            isActive = ( perror->ID == (uint8_t)AVX3Types::RemoteErrorID::AdvancedControlsGPSDegraded );
                        }
                    }
                }

                if ( !isActive )
                {
                    _enabledPoorGPSFaultNotification = RemoteNotificationController::JETanchorNotification::Invalid;
                }

                if ( _enabledJETanchorFaultNotification != RemoteNotificationController::JETanchorNotification::Invalid )
                {
                    // This notification is superseded by the JETanchorFaultNotification.
                    // Here we can't depend on RemoteErrorID because the alarm might not be displayed even if there is active error.
                    isSuperseded = true;
                }
            }

            Enum::Increment( cycle );
        }

        bool moreToDo = ( cycle < RemoteNotificationController::JETanchorNotificationCount );
        if ( !moreToDo )
        {
            cycle = RemoteNotificationController::JETanchorNotification::First;
        }
        return moreToDo;
    }

    bool RemoteActionMonitor::DynamicAutopilotAlignIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                              bool& isAckRequired, bool& hasRetriggered )
    {
        static uint32_t controlSetCycle = 0;

        subCodeKey = Notification::SubCodeKeyType::Invalid;
        RemoteControlSetCheck check = StandardControlSetIsInControl( controlSetCycle );
        if ( check.HasChecked() )
        {
            if ( check.Result() )
            {
                _dynamicAutopilotAlignNotification.Notify( isActive, isSuperseded, isAckRequired, hasRetriggered );
            }
            else
            {
                // No notification for not in control stations
            }
            subCodeKey = NotificationSubCode::CreateKey( check.AreaIndex,
                                                      check.ControlStationIndex,
                                                      check.OperatingPositionIndex,
                                                      check.ControlSetType,
                                                      check.ControlSetIndex );
        }
        return check.MoreToCheck();
    }

    bool RemoteActionMonitor::WarnAutopilotEngagementDeniedAlignmentIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                                               bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
    {
        _autopilotEngagementDeniedAlignmentNotification.Notify( isActive, isSuperseded, isAckRequired, hasRetriggered );
        // No more to check
        return false;
    }

    bool RemoteActionMonitor::DynamicControlSetAlignIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                               bool& isAckRequired, bool& hasRetriggered )
    {
        static uint_fast8_t cycle = 0;

        if ( !SystemModelManager::Exists() )
        {
            // Can't continue without a System Model - bung oot noo!
            return false;
        }

        subCodeKey = Notification::SubCodeKeyType::Invalid;
        SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
        if ( cycle < systemModel.StandardControlSets().Count() )
        {
            StandardControlSet& controlSet = systemModel.StandardControlSets().Item( cycle );
            uint_fast8_t globalIndex = controlSet.GlobalIndex();

            subCodeKey = NotificationSubCode::CreateKey( controlSet.ParentOperatingPosition()->ParentControlStation()->ParentArea()->Index(),
                                                      controlSet.ParentOperatingPosition()->ParentControlStation()->Index(),
                                                      controlSet.ParentOperatingPosition()->Index(),
                                                      HJTypes::ControlSetType::Standard,
                                                      controlSet.Index() );

            _dynamicAlignNotification[globalIndex].Notify( isActive, isSuperseded, isAckRequired, hasRetriggered );

            // Need to mask the notification for the first few seconds to let the warning shown (unless superseded)
            if ( ( isActive ) &&
                 ( !isSuperseded ) &&
                 ( _dynamicAlignNotification[globalIndex].Timer.Remaining() > NotificationContract::MinimumGuidanceSendTime ) )
            {
                isActive = false;
            }
            cycle++;
        }
        bool moreToDo = ( cycle < systemModel.StandardControlSets().Count() );
        if ( !moreToDo )
        {
            cycle = 0;
        }
        return moreToDo;
    }

    bool RemoteActionMonitor::DynamicZeroSpeedIdleAlignIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                  bool& isAckRequired, bool& hasRetriggered )
    {
        static uint_fast8_t cycle = 0;

        if ( !SystemModelManager::Exists() )
        {
            // Can't continue without a System Model - bung oot noo!
            return false;
        }

        subCodeKey = Notification::SubCodeKeyType::Invalid;
        SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
        if ( cycle < systemModel.StandardControlSets().Count() )
        {
            StandardControlSet& controlSet = systemModel.StandardControlSets().Item( cycle );
            uint_fast8_t globalIndex = controlSet.GlobalIndex();

            subCodeKey = NotificationSubCode::CreateKey( controlSet.ParentOperatingPosition()->ParentControlStation()->ParentArea()->Index(),
                                                      controlSet.ParentOperatingPosition()->ParentControlStation()->Index(),
                                                      controlSet.ParentOperatingPosition()->Index(),
                                                      HJTypes::ControlSetType::Standard,
                                                      controlSet.Index() );

            _dynamicZeroSpeedIdleNotification[globalIndex].Notify( isActive, isSuperseded, isAckRequired, hasRetriggered );

            // Need to mask the notification for the first few seconds to let the warning shown (unless superseded)
            if ( ( isActive ) &&
                 ( !isSuperseded ) &&
                 ( _dynamicZeroSpeedIdleNotification[globalIndex].Timer.Remaining() > NotificationContract::MinimumGuidanceSendTime ) )
            {
                isActive = false;
            }
            cycle++;
        }
        bool moreToDo = ( cycle < systemModel.StandardControlSets().Count() );
        if ( !moreToDo )
        {
            cycle = 0;
        }
        return moreToDo;
    }

    bool RemoteActionMonitor::DynamicThrottleShutdownIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                bool& isAckRequired, bool& hasRetriggered )
    {
        static uint_fast8_t inputTargetIndex = 0;
        static uint_fast8_t cycle = 0;

        if ( !SystemModelManager::Exists() )
        {
            // Can't continue without a System Model - bung oot noo!
            return false;
        }

        subCodeKey = Notification::SubCodeKeyType::Invalid;
        SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
        auto& standardControlSets = systemModel.StandardControlSets();

        if ( ( inputTargetIndex < _NotificationInputTargetCount ) && ( cycle < standardControlSets.Count() ) )
        {
            StandardControlSet& controlSet = standardControlSets.Item( cycle );
            HJTypes::InputTarget inputTarget = HJTypes::InputTarget( inputTargetIndex );

            subCodeKey = NotificationSubCode::CreateKey( controlSet.ParentOperatingPosition()->ParentControlStation()->ParentArea()->Index(),
                                                      controlSet.ParentOperatingPosition()->ParentControlStation()->Index(),
                                                      controlSet.ParentOperatingPosition()->Index(),
                                                      HJTypes::ControlSetType::Standard,
                                                      controlSet.Index(),
                                                      inputTarget );

            if ( controlSet.IsInControl() && ( controlSet.HasDualInputs() ) )
            {
                if ( controlSet.HasFunctionalThrottleInput( inputTarget ) )
                {
                    _dynamicThrottleShutdownNotification[inputTargetIndex].Notify( isActive, isSuperseded, isAckRequired, hasRetriggered );
                }
            }
            inputTargetIndex++;
            if ( inputTargetIndex >= _NotificationInputTargetCount )
            {
                inputTargetIndex = 0;
                cycle++;
            }
        }
        bool moreToDo = ( cycle < standardControlSets.Count() );
        if ( !moreToDo )
        {
            inputTargetIndex = 0;
            cycle = 0;
        }
        return moreToDo;
    }

    bool RemoteActionMonitor::ConfirmAndInstructToEngageAutopilotIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                            bool& isAckRequired, bool& hasRetriggered )
    {
        _autopilotReEngageNotification.Notify( isActive, isSuperseded, isAckRequired, hasRetriggered );
        return false;
    }

    bool RemoteActionMonitor::ConfirmTransferSuccessIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                               bool& isAckRequired, bool& hasRetriggered )
    {
        static ControlStationCycler cycler;
        return cycler.Cycle( _controlTransferredNotification, isActive, subCodeKey, isSuperseded, isAckRequired, hasRetriggered );
    }

    bool RemoteActionMonitor::ConfirmAutopilotEngagedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                bool& isAckRequired, bool& hasRetriggered )
    {
        _autopilotEngagedNotification.Notify( isActive, isSuperseded, isAckRequired, hasRetriggered );
        return false;
    }

    bool RemoteActionMonitor::WarnTransferDeniedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                           bool& isAckRequired, bool& hasRetriggered )
    {
        _controlTransferDeniedNotification.Notify( isActive, isSuperseded, isAckRequired, hasRetriggered );
        return false;
    }

    bool RemoteActionMonitor::WarnTransferDeniedNeedsUnlockIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                      bool& isAckRequired, bool& hasRetriggered )
    {
        static ControlStationCycler cycler;
        return cycler.Cycle( _controlTransferDeniedNeedsUnlockNotification, isActive, subCodeKey, isSuperseded, isAckRequired, hasRetriggered );
    }

    bool RemoteActionMonitor::WarnTransferDeniedNeedsNeutralIdleIsPresent( bool& isActive,
                                                                           Notification::SubCodeKeyType& subCodeKey,
                                                                           bool& isSuperseded, bool& isAckRequired,
                                                                           bool& hasRetriggered )
    {
        static uint_fast8_t cycle = 0;

        if ( !SystemModelManager::Exists() )
        {
            // Can't continue without a System Model - bung oot noo!
            return false;
        }

        subCodeKey = Notification::SubCodeKeyType::Invalid;
        SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
        auto& stations = systemModel.ControlStations();
        if ( cycle < stations.Count() )
        {
            ControlStation& station = stations.Item( cycle );
            GlobalControlStationIndex globalIndex = station.GlobalIndex();

            if ( globalIndex < SystemConstraints::MaximumControlStations )
            {
                subCodeKey = NotificationSubCode::CreateKey( station.ParentArea()->Index(),
                                                          station.Index(),
                                                          HJTypes::OperatingPositionIndex::None,
                                                          HJTypes::ControlSetType::None,
                                                          HJTypes::ControlSetIndex::None );

                _controlTransferDeniedNeedsNeutralIdleNotification[globalIndex].Notify( isActive, isSuperseded, isAckRequired, hasRetriggered );
            }
            else
            {
                // Index out of range
                _DEBUG_ASSERT_( false );
            }
            cycle++;
        }
        bool moreToDo = ( cycle < stations.Count() );
        if ( !moreToDo )
        {
            cycle = 0;
        }
        return moreToDo;
    }

    bool RemoteActionMonitor::WarnTransferDeniedNeedsNeutralCentredIsPresent( bool& isActive,
                                                                              Notification::SubCodeKeyType& subCodeKey,
                                                                              bool& isSuperseded, bool& isAckRequired,
                                                                              bool& hasRetriggered )
    {
        static uint_fast8_t cycle = 0;

        if ( !SystemModelManager::Exists() )
        {
            // Can't continue without a System Model - bung oot noo!
            return false;
        }

        subCodeKey = Notification::SubCodeKeyType::Invalid;
        SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
        auto& stations = systemModel.ControlStations();
        if ( cycle < stations.Count() )
        {
            ControlStation& station = stations.Item( cycle );
            GlobalControlStationIndex globalIndex = station.GlobalIndex();

            if ( globalIndex < SystemConstraints::MaximumControlStations )
            {
                subCodeKey = NotificationSubCode::CreateKey( station.ParentArea()->Index(),
                                                          station.Index(),
                                                          HJTypes::OperatingPositionIndex::None,
                                                          HJTypes::ControlSetType::None,
                                                          HJTypes::ControlSetIndex::None );

                _controlTransferDeniedNeedsNeutralCentredNotification[globalIndex].Notify( isActive, isSuperseded, isAckRequired, hasRetriggered );
            }
            else
            {
                // Index out of range
                _DEBUG_ASSERT_( false );
            }
            cycle++;
        }
        bool moreToDo = ( cycle < stations.Count() );
        if ( !moreToDo )
        {
            cycle = 0;
        }
        return moreToDo;
    }

    bool RemoteActionMonitor::WarnControlTransferLockedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                  bool& isAckRequired, bool& hasRetriggered )
    {
        static ControlStationCycler cycler;
        return cycler.Cycle( _controlTransferLockedNotification, isActive, subCodeKey, isSuperseded, isAckRequired, hasRetriggered );
    }

    bool RemoteActionMonitor::WarnControlTransferUnlockedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                    bool& isAckRequired, bool& hasRetriggered )
    {
        static ControlStationCycler cycler;
        return cycler.Cycle( _controlTransferUnlockedNotification, isActive, subCodeKey, isSuperseded, isAckRequired, hasRetriggered );
    }

    bool RemoteActionMonitor::WarnAutopilotDisengagedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                bool& isAckRequired, bool& hasRetriggered )
    {
        _autopilotDisengagedNotification.Notify( isActive, isSuperseded, isAckRequired, hasRetriggered );

        return false;
    }

    bool RemoteActionMonitor::WarnAutopilotEngagedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                             bool& isAckRequired, bool& hasRetriggered )
    {
        _autopilotWarnEngagedNotification.Notify( isActive, isSuperseded, isAckRequired, hasRetriggered );
        return false;
    }

    bool RemoteActionMonitor::WarnAutopilotEngagementDeniedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                      bool& isAckRequired, bool& hasRetriggered )
    {
        _autopilotEngagementDeniedNotification.Notify( isActive, isSuperseded, isAckRequired, hasRetriggered );
        return false;
    }

    bool RemoteActionMonitor::WarnEmergencyAllJetsDisengagedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                       bool& isAckRequired, bool& hasRetriggered )
    {
        _emergencyDisengageNotification.Notify( isActive, isSuperseded, isAckRequired, hasRetriggered );
        return false;
    }

    bool RemoteActionMonitor::ConfirmAndInstructToDeactivateBackupIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                             bool& isAckRequired, bool& hasRetriggered )
    {
        static RemoteControlSetCycler cycler;
        return cycler.Cycle( _deactivateBackupNotification, isActive, subCodeKey, isSuperseded, isAckRequired, hasRetriggered );
    }

    bool RemoteActionMonitor::GuideToRecentreControllerIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                  bool& isAckRequired, bool& hasRetriggered )
    {
        static uint_fast8_t cycle = 0;

        if ( !SystemModelManager::Exists() )
        {
            // Can't continue without a System Model - bung oot noo!
            return false;
        }

        subCodeKey = Notification::SubCodeKeyType::Invalid;
        SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
        auto& threeAxisControlSets = systemModel.ThreeAxisControlSets();
        if ( cycle < threeAxisControlSets.Count() )
        {
            ThreeAxisControlSet& controlSet = threeAxisControlSets.Item( cycle );
            uint_fast8_t globalIndex = controlSet.GlobalIndex();
            if ( globalIndex < SystemConstraints::MaximumThreeAxisControlSets )
            {
                subCodeKey = NotificationSubCode::CreateKey( controlSet.ParentOperatingPosition()->ParentControlStation()->ParentArea()->Index(),
                                                          controlSet.ParentOperatingPosition()->ParentControlStation()->Index(),
                                                          controlSet.ParentOperatingPosition()->Index(),
                                                          HJTypes::ControlSetType::ThreeAxis,
                                                          controlSet.Index() );

                _recentreControllerNotification[globalIndex].Notify( isActive, isSuperseded, isAckRequired, hasRetriggered );

                // Need to mask the notification for the first few seconds to let the warning shown (unless superseded)
                if ( ( isActive ) &&
                     ( !isSuperseded ) &&
                     ( _recentreControllerNotification[globalIndex].Timer.Remaining() > NotificationContract::MinimumGuidanceSendTime ) )
                {
                    isActive = false;
                }
            }
            else
            {
                // Index out of range
                _DEBUG_ASSERT_( false );
            }
            cycle++;
        }
        bool moreToDo = ( cycle < threeAxisControlSets.Count() );
        if ( !moreToDo )
        {
            cycle = 0;
        }
        return moreToDo;
    }

    bool RemoteActionMonitor::ConfirmBackflushEngagedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                bool& isAckRequired, bool& hasRetriggered )
    {
        static PropulsionLineCycler cycler;
        return cycler.Cycle( _backflushEngagedNotification, isActive, subCodeKey, isSuperseded, isAckRequired, hasRetriggered );
    }

    bool RemoteActionMonitor::WarnControlModeAndActionActivatedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                                          bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
    {
        static auto cycle = RemoteNotificationController::ControlModeAndActionNotification::First;

        if ( cycle < RemoteNotificationController::ControlModeAndActionCount )
        {
            HJTypes::ControlMode mode = HJTypes::ControlMode::Invalid;
            HJTypes::ControlAction action = HJTypes::ControlAction::Invalid;

            if ( RemoteNotificationController::FromControlModeAndActionNotification( cycle, mode, action ) )
            {
                subCodeKey = NotificationSubCode::CreateKey( mode, action );

                _controlModeAndActionActivatedNotification[Enum::Value( cycle )].Notify( isActive, isSuperseded, isAckRequired, hasRetriggered );
            }

            Enum::Increment( cycle );
        }

        bool moreToDo = ( cycle < RemoteNotificationController::ControlModeAndActionCount );
        if ( !moreToDo )
        {
            cycle = RemoteNotificationController::ControlModeAndActionNotification::First;
        }
        return moreToDo;
    }

    bool RemoteActionMonitor::WarnControlModeAndActionDeactivatedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                                            bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
    {
        static auto cycle = RemoteNotificationController::ControlModeAndActionNotification::First;

        if ( cycle < RemoteNotificationController::ControlModeAndActionCount )
        {
            if ( _controlModeAndActionDeactivatedTriggeredStation < SystemConstraints::MaximumControlStations )
            {
                auto& systemModel = SystemModelManager::Instance().SystemModel();
                ControlStation& station = systemModel.ControlStations().Item( _controlModeAndActionDeactivatedTriggeredStation );
                HJTypes::ControlMode mode = HJTypes::ControlMode::Invalid;
                HJTypes::ControlAction action = HJTypes::ControlAction::Invalid;
                if ( RemoteNotificationController::FromControlModeAndActionNotification( cycle, mode, action ) )
                {
                    // PENDING:(WLF:) This used to include indexes all the way down to the Control Set. Is that actually necessary???
                    // At the triggering point we do actually know the Control Set, so we can do it if we need to...
                    subCodeKey = NotificationSubCode::CreateKey( station.ParentArea()->Index(),
                                                              station.Index(),
                                                              HJTypes::OperatingPositionIndex::None,
                                                              // NOTE: Assumes Three-Axis Control Set - is this necessary? And if so we can
                                                              // actually guarantee that further up the chain...
                                                              HJTypes::ControlSetType::ThreeAxis,
                                                              HJTypes::ControlSetIndex::None,
                                                              mode,
                                                              action );

                    _controlModeAndActionDeactivatedNotification[Enum::Value( cycle )].Notify( isActive, isSuperseded, isAckRequired, hasRetriggered );
                }
            }
            Enum::Increment( cycle );
        }

        bool moreToDo = ( cycle < RemoteNotificationController::ControlModeAndActionCount );
        if ( !moreToDo )
        {
            cycle = RemoteNotificationController::ControlModeAndActionNotification::First;
        }
        return moreToDo;
    }

    bool RemoteActionMonitor::WarnControlModeAndActionChangeDeniedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                                             bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
    {
        static auto cycle = RemoteNotificationController::ControlModeAndActionNotification::First;

        if ( cycle < RemoteNotificationController::ControlModeAndActionCount )
        {
            if ( _controlModeAndActionChangeDeniedTriggeredStation < SystemConstraints::MaximumControlStations )
            {
                auto& systemModel = SystemModelManager::Instance().SystemModel();
                ControlStation& station = systemModel.ControlStations().Item( _controlModeAndActionChangeDeniedTriggeredStation );
                HJTypes::ControlMode mode = HJTypes::ControlMode::Invalid;
                HJTypes::ControlAction action = HJTypes::ControlAction::Invalid;

                if ( RemoteNotificationController::FromControlModeAndActionNotification( cycle, mode, action ) )
                {
                    // PENDING:(WLF:) This used to include indexes all the way down to the Control Set. Is that actually necessary???
                    // At the triggering point we do actually know the Control Set, so we can do it if we need to...
                    subCodeKey = NotificationSubCode::CreateKey( station.ParentArea()->Index(),
                                                              station.Index(),
                                                              HJTypes::OperatingPositionIndex::None,
                                                              // NOTE: Assumes Three-Axis Control Set - is this necessary? And if so we can
                                                              // actually guarantee that further up the chain...
                                                              HJTypes::ControlSetType::ThreeAxis,
                                                              HJTypes::ControlSetIndex::None,
                                                              mode,
                                                              action );

                    _controlModeAndActionChangeDeniedNotification[Enum::Value( cycle )].Notify( isActive, isSuperseded, isAckRequired, hasRetriggered );
                }
            }
            Enum::Increment( cycle );
        }

        bool moreToDo = ( cycle < RemoteNotificationController::ControlModeAndActionCount );
        if ( !moreToDo )
        {
            cycle = RemoteNotificationController::ControlModeAndActionNotification::First;
        }
        return moreToDo;
    }

    bool RemoteActionMonitor::WarnJETanchorFunctionNotAvailableIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                                          bool& isSuperseded, bool& isAckRequired, bool& hasRetriggered )
    {
        static auto cycle = RemoteNotificationController::ControlModeAndActionNotification::First;

        if ( cycle < RemoteNotificationController::ControlModeAndActionCount )
        {
            HJTypes::ControlMode mode = HJTypes::ControlMode::Invalid;
            HJTypes::ControlAction action = HJTypes::ControlAction::Invalid;

            if ( RemoteNotificationController::FromControlModeAndActionNotification( cycle, mode, action ) )
            {
                subCodeKey = NotificationSubCode::CreateKey( mode, action );

                _unavailableJETanchorFunctionNotification[Enum::Value( cycle )].Notify( isActive, isSuperseded, isAckRequired, hasRetriggered );
            }

            Enum::Increment( cycle );
        }

        bool moreToDo = ( cycle < RemoteNotificationController::ControlModeAndActionCount );
        if ( !moreToDo )
        {
            cycle = RemoteNotificationController::ControlModeAndActionNotification::First;
        }
        return moreToDo;
    }

    bool RemoteActionMonitor::WarnVirtualAnchorSwingIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                               bool& isAckRequired, bool& hasRetriggered )
    {
        _virtualAnchorSwingNotification.Notify( isActive, isSuperseded, isAckRequired, hasRetriggered );
        // No more to check
        return false;
    }

    bool RemoteActionMonitor::WarnGearShiftInhibitedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                               bool& isAckRequired, bool& hasRetriggered )
    {
        static PropulsionLineCycler cycler;
        return cycler.Cycle( _gearShiftInhibitedNotification, isActive, subCodeKey, isSuperseded, isAckRequired, hasRetriggered );
    }

    bool RemoteActionMonitor::WarnDriveEngagementInhibitedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
        bool& isAckRequired, bool& hasRetriggered )
    {
        static PropulsionLineCycler cycler;
        return cycler.Cycle( _driveEngagementInhibitedNotification, isActive, subCodeKey, isSuperseded, isAckRequired, hasRetriggered );
    }

    bool RemoteActionMonitor::WarnDriveDisengagementInhibitedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
        bool& isAckRequired, bool& hasRetriggered )
    {
        static PropulsionLineCycler cycler;
        return cycler.Cycle( _driveDisengagementInhibitedNotification, isActive, subCodeKey, isSuperseded, isAckRequired, hasRetriggered );
    }

    bool RemoteActionMonitor::WarnThrottleShutdownIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                             bool& isAckRequired, bool& hasRetriggered )
    {
        static PropulsionLineCycler cycler;
        return cycler.Cycle( _throttleShutdownNotification, isActive, subCodeKey, isSuperseded, isAckRequired, hasRetriggered );
    }

    bool RemoteActionMonitor::ConfirmCheckBackupControlIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                  bool& isAckRequired, bool& hasRetriggered )
    {
        _checkBackupControlNotification.Notify( isActive, isSuperseded, isAckRequired, hasRetriggered );
        return false;
    }

    bool RemoteActionMonitor::ConfirmAndInstructToDeactivateLocalIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                            bool& isAckRequired, bool& hasRetriggered )
    {
        static RemoteControlSetCycler cycler;
        return cycler.Cycle( _deactivateLocalNotification, isActive, subCodeKey, isSuperseded, isAckRequired, hasRetriggered );
    }

    bool RemoteActionMonitor::ConfirmAndInstructPlinesNotRemoteControllableIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey,
                                                                                      bool& isSuperseded, bool& isAckRequired,
                                                                                      bool& hasRetriggered )
    {
        static RemoteControlSetCycler cycler;
        return cycler.Cycle( _nonControllablePLineNotification, isActive, subCodeKey, isSuperseded, isAckRequired, hasRetriggered );
    }

    bool RemoteActionMonitor::WarnElectricMachineForcedNeutralIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                         bool& isAckRequired, bool& hasRetriggered )
    {
        static PropulsionLineCycler cycler;
        return cycler.Cycle( _electricMachineForcedNeutralNotification, isActive, subCodeKey, isSuperseded, isAckRequired, hasRetriggered );
    }

    bool RemoteActionMonitor::WarnBackflushUnavailableIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                 bool& isAckRequired, bool& hasRetriggered )
    {
        static PropulsionLineCycler cycler;
        return cycler.Cycle( _backflushUnavailableNotificiation, isActive, subCodeKey, isSuperseded, isAckRequired, hasRetriggered );
    }

    bool RemoteActionMonitor::WarnGearboxControlUnavailableNotInRemoteIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                                 bool& isAckRequired, bool& hasRetriggered )
    {
        static PropulsionLineCycler cycler;
        return cycler.Cycle( _gearboxControlUnavailable.NotInRemoteNotification, isActive, subCodeKey, isSuperseded, isAckRequired, hasRetriggered );
    }

    bool RemoteActionMonitor::WarnGearboxControlUnavailableEngineInLocalIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                                   bool& isAckRequired, bool& hasRetriggered )
    {
        static PropulsionLineCycler cycler;
        return cycler.Cycle( _gearboxControlUnavailable.EngineInLocalNotification, isActive, subCodeKey, isSuperseded, isAckRequired, hasRetriggered );
    }

    bool RemoteActionMonitor::WarnGearboxControlUnavailableNotInDieselIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                                 bool& isAckRequired, bool& hasRetriggered )
    {
        static PropulsionLineCycler cycler;
        return cycler.Cycle( _gearboxControlUnavailable.NotInDieselNotification, isActive, subCodeKey, isSuperseded, isAckRequired, hasRetriggered );
    }

    bool RemoteActionMonitor::WarnGearboxControlUnavailableElectricMachineInLocalIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                                            bool& isAckRequired, bool& hasRetriggered )
    {
        static PropulsionLineCycler cycler;
        return cycler.Cycle( _gearboxControlUnavailable.ElectricMachineInLocalNotification, isActive, subCodeKey, isSuperseded, isAckRequired, hasRetriggered );
    }

    bool RemoteActionMonitor::WarnShaftBrakeActivatedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                 bool& isAckRequired, bool& hasRetriggered )
    {
        static PropulsionLineCycler cycler;
        return cycler.Cycle( _shaftBrakeActivatedNotificiation, isActive, subCodeKey, isSuperseded, isAckRequired, hasRetriggered );
    }

    bool RemoteActionMonitor::WarnShaftBrakeInhibitedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                 bool& isAckRequired, bool& hasRetriggered )
    {
        static PropulsionLineCycler cycler;
        return cycler.Cycle( _shaftBrakeInhibitedNotificiation, isActive, subCodeKey, isSuperseded, isAckRequired, hasRetriggered );
    }

    bool RemoteActionMonitor::WarnGearboxControlUnavailableShaftBrakeEngagedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                                 bool& isAckRequired, bool& hasRetriggered )
    {
        static PropulsionLineCycler cycler;
        return cycler.Cycle( _gearboxControlUnavailable.ShaftBrakeEngagedNotification, isActive, subCodeKey, isSuperseded, isAckRequired, hasRetriggered );
    }

    bool RemoteActionMonitor::WarnGearboxControlUnavailableNoElectricMachineControlNotificationIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                                                          bool& isAckRequired, bool& hasRetriggered )
    {
        static PropulsionLineCycler cycler;
        return cycler.Cycle( _gearboxControlUnavailable.NoElectricMachineControlNotification, isActive, subCodeKey, isSuperseded, isAckRequired, hasRetriggered );
    }
    bool RemoteActionMonitor::WarnAutomaticGearboxActivationDeniedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                             bool& isAckRequired, bool& hasRetriggered )
    {
        static PropulsionLineCycler cycler;
        return cycler.Cycle( _gearboxControlUnavailable.AutomaticGearboxActivationDenied, isActive, subCodeKey, isSuperseded, isAckRequired, hasRetriggered );
    }

    bool RemoteActionMonitor::WarnGearChangeDeniedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                             bool& isAckRequired, bool& hasRetriggered )
    {
        static PropulsionLineCycler cycler;
        return cycler.Cycle( _gearboxControlUnavailable.GearChangeDenied, isActive, subCodeKey, isSuperseded, isAckRequired, hasRetriggered );
    }

    bool RemoteActionMonitor::WarnJETfighterPrimingIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                              bool& isAckRequired, bool& hasRetriggered )
    {
        static PropulsionLineCycler cycler;
        return cycler.Cycle( _ffsJETfighterPrimingNotification, isActive, subCodeKey, isSuperseded, isAckRequired, hasRetriggered );
    }

    bool RemoteActionMonitor::WarnJETfighterActiveIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                             bool& isAckRequired, bool& hasRetriggered )
    {
        static PropulsionLineCycler cycler;
        return cycler.Cycle( _ffsJETfighterActiveNotification, isActive, subCodeKey, isSuperseded, isAckRequired, hasRetriggered );
    }

    bool RemoteActionMonitor::WarnJETfighterPumpStationActiveIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                        bool& isAckRequired, bool& hasRetriggered )
    {
        static PropulsionLineCycler cycler;
        return cycler.Cycle( _ffsJETfighterPumpStationActiveNotification, isActive, subCodeKey, isSuperseded, isAckRequired, hasRetriggered );
    }

    bool RemoteActionMonitor::WarnJETfighterDeactivatedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                  bool& isAckRequired, bool& hasRetriggered )
    {
        static PropulsionLineCycler cycler;
        return cycler.Cycle( _ffsJETfighterDeactivatedNotification, isActive, subCodeKey, isSuperseded, isAckRequired, hasRetriggered );
    }

    bool RemoteActionMonitor::WarnJETfighterDeniedOperatingPositionIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                                     bool& isAckRequired, bool& hasRetriggered )
    {
        static PropulsionLineCycler cycler;
        return cycler.Cycle( _jetFighterDenied.OperatingPosition, isActive, subCodeKey, isSuperseded, isAckRequired, hasRetriggered );
    }

    bool RemoteActionMonitor::WarnJETfighterDeniedThrottleTooHighIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                                   bool& isAckRequired, bool& hasRetriggered )
    {
        static PropulsionLineCycler cycler;
        return cycler.Cycle( _jetFighterDenied.ThrottleTooHigh, isActive, subCodeKey, isSuperseded, isAckRequired, hasRetriggered );
    }

    bool RemoteActionMonitor::WarnJETfighterDeniedGearboxEngagedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                                  bool& isAckRequired, bool& hasRetriggered )
    {
        static PropulsionLineCycler cycler;
        return cycler.Cycle( _jetFighterDenied.GearboxEngaged, isActive, subCodeKey, isSuperseded, isAckRequired, hasRetriggered );
    }

    bool RemoteActionMonitor::WarnJETfighterDeniedCriteriaNotMetIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                                  bool& isAckRequired, bool& hasRetriggered )
    {
        static PropulsionLineCycler cycler;
        return cycler.Cycle( _jetFighterDenied.CriteriaNotMet, isActive, subCodeKey, isSuperseded, isAckRequired, hasRetriggered );
    }
    bool RemoteActionMonitor::WarnJETfighterDeniedThreeAxisInControlIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                                      bool& isAckRequired, bool& hasRetriggered )
    {
        static PropulsionLineCycler cycler;
        return cycler.Cycle( _jetFighterDenied.ThreeAxisInControl, isActive, subCodeKey, isSuperseded, isAckRequired, hasRetriggered );
    }

    bool RemoteActionMonitor::ConfirmDPDeactivatedIsPresent( bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                             bool& isAckRequired, bool& hasRetriggered )
    {
        static PropulsionLineCycler cycler;
        return cycler.Cycle( _dpDeactivatedNotification, isActive, subCodeKey, isSuperseded, isAckRequired, hasRetriggered );
    }

    bool RemoteActionMonitor::HaveActiveWarning()
    {
        const auto isTrue = []( const bool& item ) { return item; };
        bool warning = _emergencyDisengageActive ||
            _gearShiftInhibitedLastTime.Any( isTrue ) ||
            _inThrottleShutdown.Any( isTrue ) ||
            _electricMachineForcedNeutralIsActive.Any( isTrue );

        return warning;
    }

    bool RemoteActionMonitor::PropulsionLineCycler::Cycle( PropulsionLineSpecificActionNotification& actionNotification,
                                                           bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                           bool& isAckRequired, bool& hasRetriggered )
    {
        if ( !SystemModelManager::Exists() )
        {
            // Can't continue without a System Model - bung oot noo!
            return false;
        }

        subCodeKey = Notification::SubCodeKeyType::Invalid;
        SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
        auto& propulsionLines = systemModel.PropulsionLines();

        if ( _propulsionLineIndex < propulsionLines.Count() )
        {
            PropulsionLine& propulsionLine = propulsionLines.Item( _propulsionLineIndex );
            auto location = propulsionLine.BoundLocation();

            subCodeKey = NotificationSubCode::CreateKey( propulsionLine.BoundLocation() );

            if ( IsValid( location ) )
            {
                auto& notification = actionNotification[location];
                notification.Notify( isActive, isSuperseded, isAckRequired, hasRetriggered );
            }
            _propulsionLineIndex++;
        }
        bool moreToDo = ( _propulsionLineIndex < propulsionLines.Count() );
        if ( !moreToDo )
        {
            _propulsionLineIndex = 0;
        }
        return moreToDo;
    }

    bool RemoteActionMonitor::ControlStationCycler::Cycle( ActionNotification( &actionNotifications )[SystemConstraints::MaximumTotalControlStations],
                                                           bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                           bool& isAckRequired, bool& hasRetriggered )
    {
        if ( !SystemModelManager::Exists() )
        {
            // Can't continue without a System Model - bung oot noo!
            return false;
        }

        subCodeKey = Notification::SubCodeKeyType::Invalid;
        SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
        auto& stations = systemModel.ControlStations();
        if ( _controlStationIndex < stations.Count() )
        {
            ControlStation& station = stations.Item( _controlStationIndex );
            GlobalControlStationIndex globalIndex = station.GlobalIndex();

            if ( globalIndex < SystemConstraints::MaximumControlStations )
            {
                subCodeKey = NotificationSubCode::CreateKey( station.ParentArea()->Index(),
                                                          station.Index(),
                                                          HJTypes::OperatingPositionIndex::None,
                                                          HJTypes::ControlSetType::None,
                                                          HJTypes::ControlSetIndex::None );

                actionNotifications[globalIndex].Notify( isActive, isSuperseded, isAckRequired, hasRetriggered );
            }
            else
            {
                // Index out of range
                _DEBUG_ASSERT_( false );
            }
            _controlStationIndex++;
        }
        bool moreToDo = ( _controlStationIndex < stations.Count() );
        if ( !moreToDo )
        {
            _controlStationIndex = 0;
        }
        return moreToDo;
    }

    bool RemoteActionMonitor::RemoteControlSetCycler::Cycle( DelayedActionNotification( &actionNotifications )[SystemConstraints::MaximumRemoteControlSets],
                                                             bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                             bool& isAckRequired, bool& hasRetriggered )
    {
        if ( !SystemModelManager::Exists() )
        {
            // Can't continue without a System Model - bung oot noo!
            return false;
        }

        subCodeKey = Notification::SubCodeKeyType::Invalid;
        SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
        if ( _controlSetIndex < systemModel.RemoteControlSetCount() )
        {
            RemoteControlSet* pcontrolSet = systemModel.FindRemoteControlSet( _controlSetIndex );

            subCodeKey = NotificationSubCode::CreateKey( pcontrolSet->ParentOperatingPosition()->ParentControlStation()->ParentArea()->Index(),
                                                      pcontrolSet->ParentOperatingPosition()->ParentControlStation()->Index(),
                                                      pcontrolSet->ParentOperatingPosition()->Index(),
                                                      pcontrolSet->Type(),
                                                      pcontrolSet->Index() );

            actionNotifications[_controlSetIndex].Notify( isActive, isSuperseded, isAckRequired, hasRetriggered );

            _controlSetIndex++;
        }
        bool moreToDo = ( _controlSetIndex < systemModel.RemoteControlSetCount() );
        if ( !moreToDo )
        {
            _controlSetIndex = 0;
        }
        return moreToDo;
    }

    bool RemoteActionMonitor::FireFightingControlSetCycler::Cycle( ActionNotification( &actionNotifications )[SystemConstraints::MaximumFireFightingControlSets],
                                                                   bool& isActive, Notification::SubCodeKeyType& subCodeKey, bool& isSuperseded,
                                                                   bool& isAckRequired, bool& hasRetriggered )
    {
        if ( !SystemModelManager::Exists() )
        {
            // Can't continue without a System Model - bung oot noo!
            return false;
        }

        subCodeKey = Notification::SubCodeKeyType::Invalid;
        if ( _fifiControlSetIndex < FireFightingIndex::Count() )
        {
            if ( FireFightingControlSet* pcontrolSet = FireFightingIndex::ItemIfExists( _fifiControlSetIndex );
                 ( pcontrolSet != nullptr ) )
            {
                subCodeKey = NotificationSubCode::CreateKey( pcontrolSet->ParentControlStation()->ParentArea()->Index(),
                                                             pcontrolSet->ParentControlStation()->Index(),
                                                             HJTypes::OperatingPositionIndex::None,
                                                             HJTypes::ControlSetType::None,
                                                             HJTypes::ControlSetIndex::None,
                                                             pcontrolSet->TargetPropulsionLine() );

                actionNotifications[_fifiControlSetIndex].Notify( isActive, isSuperseded, isAckRequired, hasRetriggered );
            }

            _fifiControlSetIndex++;
        }

        bool moreToDo = ( _fifiControlSetIndex < FireFightingIndex::Count() );
        if ( !moreToDo )
        {
            _fifiControlSetIndex = 0;
        }

        return moreToDo;
    }

    void RemoteActionMonitor::ActivateTheCorrectDynamicThrottleShutdownNotification( int32_t inputTargetIndex )
    {
        if ( inputTargetIndex >= _NotificationInputTargetCount )
        {
            // inputTargetIndex not supported
            _DEBUG_ASSERT_( false );
            return;
        }

        // If the guidance for all input targets is already active, just extend it.
        // If the guidance for all other input targets (excluding centre) are already active, supersede that and set the "All" target one active
        // If the guidance is for centre target, active "All" target.
        // PENDING: This guidance needs to be revisited for separate centre lever control.
        DelayedActionNotification& guidance = _dynamicThrottleShutdownNotification[inputTargetIndex];
        DelayedActionNotification& allGuidance = _dynamicThrottleShutdownNotification[(int32_t)HJTypes::InputTarget::All];

        if ( allGuidance.IsScheduled() )
        {
            (void)allGuidance.Activate( NotificationContract::MinimumGuidanceSendTime,
                                        NotificationContract::DynamicGuidanceStaggerTime );
        }
        else
        {
            // Active starboard if port is not active
            // Active port if starboard is not active
            if ( ( ( inputTargetIndex == (int32_t)HJTypes::InputTarget::Starboard ) &&
                   ( !_dynamicThrottleShutdownNotification[(int32_t)HJTypes::InputTarget::Port].IsScheduled() ) ) ||
                 ( ( inputTargetIndex == (int32_t)HJTypes::InputTarget::Port ) &&
                   ( !_dynamicThrottleShutdownNotification[(int32_t)HJTypes::InputTarget::Starboard].IsScheduled() ) ) )
            {
                (void)guidance.Activate( NotificationContract::MinimumGuidanceSendTime,
                                         NotificationContract::DynamicGuidanceStaggerTime );
            }
            // All other cases, active 'All' target
            else
            {
                for ( int32_t i = 0; i < (int32_t)HJTypes::InputTarget::All; i++ )
                {
                    if ( _dynamicThrottleShutdownNotification[i].IsScheduled() )
                    {
                        _dynamicThrottleShutdownNotification[i].Supersede();
                    }
                }
                (void)allGuidance.Activate( NotificationContract::MinimumGuidanceSendTime,
                                            NotificationContract::DynamicGuidanceStaggerTime );
            }
        }
    }


    RemoteControlSetCheck RemoteActionMonitor::StandardControlSetIsInControl( uint32_t& controlSetIndex )
    {
        StandardControlSetCheckFunction inControlCheck( []( StandardControlSet& controlSet )
                                                        {
                                                            return controlSet.IsInControl();
                                                        } );

        return RemoteControlSetCheck( SystemModelManager::Instance().SystemModel(), controlSetIndex, inControlCheck );
    }


    void RemoteActionMonitor::HandlePropulsionLineModeUpdated( PropulsionLine& propulsionLine, const SourceEvents& eventFlags )
    {
        // Only interested in Updates (ignore Expiries)
        if ( !eventFlags.LatchedSourceUpdated )
        {
            return;
        }

        // Highlander::Instance() will _TRACE_ASSERT_ if we haven't been set-up yet
        SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
        const auto location = propulsionLine.BoundLocation();
        auto& propulsionLines = systemModel.PropulsionLines();

        // Emergency Disengage
        {
            bool emergencyDisengageActiveNow = propulsionLine.IndicateEmergencyDisengageActive().Value( false );
            if ( emergencyDisengageActiveNow && ( !_emergencyDisengageActive ) )
            {
                // Activate the notification whenever we see a new emergency disengage.
                (void)_emergencyDisengageNotification.Activate( NotificationContract::DynamicGuidanceStaggerTime );

                // Stop any active throttle shutdown notifications. Throttle shutdown notifications
                // will be masked while the emergencyDisengageNotification is active (4 s)
                _throttleShutdownNotification.ForAll( []( ActionNotification& notification ) -> void { notification.Supersede(); } );
                for ( int_fast8_t i = 0; i < _NotificationInputTargetCount; i++ )
                {
                    _dynamicThrottleShutdownNotification[i].Supersede();
                }
                _emergencyDisengageActive = true;
            }

            if ( _emergencyDisengageActive && !emergencyDisengageActiveNow )
            {
                // Only turn off the emergencyDisengageActive if ALL PropulsionLines are out of EmergencyDisengage
                bool anyPropulsionLineEmergencyDisengage = false;
                for ( uint32_t i = 0; i < propulsionLines.Count(); i++ )
                {
                    anyPropulsionLineEmergencyDisengage |= propulsionLines.Item( i ).IndicateEmergencyDisengageActive().Value( false );
                }
                _emergencyDisengageActive = anyPropulsionLineEmergencyDisengage;
            }
        }

        // Electric Machine Forced Neutral
        {
            bool electricMachineForcedNeutralActiveNow = propulsionLine.ElectricMachineForcedNeutral().Value( false );
            if ( electricMachineForcedNeutralActiveNow && !_electricMachineForcedNeutralIsActive[location] )
            {
                _electricMachineForcedNeutralNotification[location].Activate( NotificationContract::MinimumWarningSendTime );

                // Stop any active throttle shutdown notifications. Throttle shutdown notifications
                // will be masked while the electric-machine interlock notification is active (4 s)
                _throttleShutdownNotification.ForAll( []( ActionNotification& notification ) -> void { notification.Supersede(); } );
                for ( int_fast8_t i = 0; i < _NotificationInputTargetCount; i++ )
                {
                    _dynamicThrottleShutdownNotification[i].Supersede();
                }
            }
            _electricMachineForcedNeutralIsActive[location] = electricMachineForcedNeutralActiveNow;

        }


        // Backup control
        if ( propulsionLine.Mode().Equals( AVX3Types::PropulsionLineMode::Backup ) )
        {
            // Disable the Check Backup Control Notification when one more propulsion lines go into backup
            _checkBackupControlNotification.Disable();
        }

        ProcessPrecedingPropulsionLineModeNotifications( systemModel, propulsionLine, _anyPropulsionLineInBackup,
                                                         AVX3Types::PropulsionLineMode::Backup, _deactivateBackupNotification );

        ProcessPrecedingPropulsionLineModeNotifications( systemModel, propulsionLine, _anyPropulsionLineInLocal,
                                                         AVX3Types::PropulsionLineMode::Local, _deactivateLocalNotification );

        _mismatchedPropulsionLineModePrecedence = ( _anyPropulsionLineInBackup && _anyPropulsionLineInLocal );


        // Not part of the above if statement as we want that else if to run whenever Mode!=Backup
        if ( propulsionLine.Mode().Equals( AVX3Types::PropulsionLineMode::ThrottleShutdown ) )
        {
            // Don't kick off the throttle shutdown notification until any emergency disengage
            // notification or electric machine gearbox interlock notification has finished
            bool anyElectricMachineGearboxInterlockNotificationIsPresent = _electricMachineForcedNeutralNotification.Any(
                []( const ActionNotification& notification ) -> bool { return notification.IsActive() && !notification.IsSuperseded(); } );
            if ( !( _emergencyDisengageNotification.IsActive() && ( !_emergencyDisengageNotification.IsSuperseded() ) ) &&
                 !anyElectricMachineGearboxInterlockNotificationIsPresent )
            {
                // Don't kick off the throttle shutdown notification until something is in control
                if ( Transfer::ControlSetInControl() != nullptr )
                {
                    if ( IsValid( location ) &&
                         ( !_inThrottleShutdown[location] ) )
                    {
                        // Activate throttle shutdown
                        _inThrottleShutdown[location] = true;
                        (void)_throttleShutdownNotification[location].Activate( NotificationContract::DynamicGuidanceStaggerTime );
                        int32_t inputTargetIndex = (int32_t)RemoteDemandTarget::GetInputTarget( propulsionLine );
                        if ( inputTargetIndex < _NotificationInputTargetCount )
                        {
                            ActivateTheCorrectDynamicThrottleShutdownNotification( inputTargetIndex );
                        }
                    }
                }
            }
        }
        else
        {
            _inThrottleShutdown[propulsionLine.BoundLocation()] = false;
        }
        // Shaft Brake
        if ( IsValid( location ) && ( DEPRECATEDVesselControlParameters::ShaftBrakeConfiguration( location ) != HJTypes::ShaftBrakeConfiguration::NotFitted ) )
        {
            bool shaftBrakeIsInhibitedNow = propulsionLine.ShaftBrakeStatus().Equals( HJTypes::ShaftBrakeStatus::Inhibited );
            bool shaftBrakeActivatedNow = propulsionLine.ShaftBrakeStatus().Equals( HJTypes::ShaftBrakeStatus::Active );

            if ( shaftBrakeActivatedNow &&
                  !_shaftBrakeHasActivated[location] &&
                ( DEPRECATEDVesselControlParameters::ShaftBrakeConfiguration(location) == HJTypes::ShaftBrakeConfiguration::Manual ) )
            {
                _shaftBrakeActivatedNotificiation[location].Activate( NotificationContract::MinimumWarningSendTime );
            }
            _shaftBrakeHasActivated[location] = shaftBrakeActivatedNow;

            if ( shaftBrakeIsInhibitedNow &&
                 !_shaftBrakeIsInhibited[location] )
            {
                _shaftBrakeInhibitedNotificiation[location].Activate( NotificationContract::MinimumWarningSendTime );
            }
            _shaftBrakeIsInhibited[location] = shaftBrakeIsInhibitedNow;
        }

        // DP Control
        if ( DEPRECATEDVesselControlParameters::DPIsFitted() )
        {
            static PropulsionLineSpecific<HJTypes::DirectPropulsionControlPriority> dpPriority( HJTypes::DirectPropulsionControlPriority::None );
            if ( IsValid( location ) )
            {
                bool dummy = false;
                const HJTypes::DirectPropulsionControlPriority last = dpPriority[location];
                // PENDING: DP: CCUControl currently doesn't 'Add' the DP Priority Sources - but since this block is conditioned
                // on `DPIsFitted` it will never try to read them.
                // REMEMBER! If the CCU does ever get DP, ADD THE SOURCES!!!
                dpPriority[location] = propulsionLine.DirectPropulsionInControlPriority().Value( HJTypes::DirectPropulsionControlPriority::None );
                // We call this on every pass as we may need to supersede based on a Mode change
                ActiveDPPriorityUpdated( propulsionLine, last, dpPriority[location] );
    }
        }
    }

    void RemoteActionMonitor::HandleControlShaftEngagementFeedbackUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                                           const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags )
    {
        // Only interested in Updates (ignore Expiries)
        if ( !eventFlags.LatchedSourceUpdated )
        {
            return;
        }
        if ( propulsionLine.Gearbox() == nullptr && ! AVX3::Utilities::ElectricMachineOutputIsFitted( DEPRECATEDVesselControlParameters::PropulsionType()) )
        {
            // No gearbox, and not a vessel with an electric machine
            return;
        }

        // Assuming correctly built system model

        auto location = propulsionLine.BoundLocation();
        static const uint32_t activeTime = NotificationContract::DynamicGuidanceStaggerTime + NotificationContract::MinimumGuidanceSendTime;

        if ( IsValid( location ) )
        {
            // Mask shift inhibits while transitioning to Diesel in a hybrid - this
            // avoids triggering shift-inhibits off transients. If the transition fails
            // due to shift inhibits arising from not being able to match the RPMs the
            // user will be notified via other notifications
            bool gearShiftInhibited = propulsionLine.ControlGearShiftInhibited().Value( false ) &&
                                      propulsionLine.PowerMode().NotEquals( AVX3Types::PropulsionLinePowerMode::EngagingDiesel );

            // Use shaft engagement for controlling backflush notifications - this ensures
            // we activate and de-activate correctly in electric mode.
            HJTypes::GearboxState shaftEngagement = propulsionLine.ControlShaftEngagementFeedback().Value( HJTypes::GearboxState::Unknown );

            // Use physical gearbox for controlling the shift inhibit notifications -
            // if no gearbox is fitted, but there is an electric machine, we use the shaft engagement feedback.
            HJTypes::GearboxState gear;
            if ( propulsionLine.Gearbox() != nullptr )
            {
                gear = propulsionLine.Gearbox()->ControlGearboxFeedback().Value( HJTypes::GearboxState::Unknown );
            }
            else
                gear = propulsionLine.ControlShaftEngagementFeedback().Value( HJTypes::GearboxState::Unknown );

            ActionNotification& notification = [&shaftEngagement, &propulsionLine, location]() -> ActionNotification&
            {

                 // When in Electric mode, if the EM is directly coupled,
                 // Drive engagement and disengagement inhibited warning will be activated instead of the "gear shift inhibited" one
                if ( ( DEPRECATEDVesselControlParameters::ElectricMachineCoupling( location ) == HJTypes::ElectricMachineCoupling::Direct) &&
                     ( propulsionLine.PowerMode().Equals( AVX3Types::PropulsionLinePowerMode::Electric ) ||
                       propulsionLine.PowerMode().Equals( AVX3Types::PropulsionLinePowerMode::EngagingElectric ) ) )
                {
                    if ( ( shaftEngagement == HJTypes::GearboxState::Drive ) || ( shaftEngagement == HJTypes::GearboxState::Backflush ) )
                    {
                        return _driveDisengagementInhibitedNotification[location];
                    }
                    else
                    {
                            return _driveEngagementInhibitedNotification[location];
                    }
                }
                else
                {
                    return _gearShiftInhibitedNotification[location];
                }
            }();

            if ( ( shaftEngagement == HJTypes::GearboxState::Backflush ) && ( _lastShaftEngagementState[location] != HJTypes::GearboxState::Backflush ) )
            {
                (void)_backflushEngagedNotification[location].Activate( NotificationContract::ConfirmationExpiryTime );
            }
            else if ( ( shaftEngagement != HJTypes::GearboxState::Backflush ) && ( _lastShaftEngagementState[location] == HJTypes::GearboxState::Backflush ) )
            {
                _backflushEngagedNotification[location].Supersede();
            }
            else
            {
                // Shaft engagement did not just change to or from Back-flush
                // Do nothing
            }

            int32_t inputTargetIndex = (int32_t)RemoteDemandTarget::GetInputTarget( propulsionLine );

            // If the Interlocks have been Overridden these notifications are not required
            if ( propulsionLine.InterlocksOverridden().Value( false ) )
            {
                _gearShiftInhibitedLastTime[location] = false;
                gearShiftInhibited = false;

                _dynamicThrottleShutdownNotification[inputTargetIndex].Supersede();
                _dynamicThrottleShutdownNotification[(int32_t)HJTypes::InputTarget::All].Supersede();

                notification.Supersede();
            }
            else if ( ( _gearShiftInhibitedLastTime[location] == false ) && ( gearShiftInhibited == true ) )
            {
                // A new shift inhibit. Trigger, unless we last triggered less than a second ago.
                if ( inputTargetIndex < _NotificationInputTargetCount )
                {
                    DelayedActionNotification& guidance = _dynamicThrottleShutdownNotification[inputTargetIndex];
                    DelayedActionNotification& allGuidance = _dynamicThrottleShutdownNotification[(int32_t)HJTypes::InputTarget::All];
                    // Need to (re-)activate a Guidance and the notification if either:
                    //       * Neither that target-all or target for the shift inhibited gearbox guidance is active
                    //       * A guidance is active but was activated over 1 s ago.
                    if ( ( !( guidance.IsActive() || allGuidance.IsActive() ) ) ||
                         ( guidance.IsActive() && ( guidance.Timer.Remaining() < ( activeTime - 1000 ) ) ) ||
                         ( allGuidance.IsActive() && ( allGuidance.Timer.Remaining() < ( activeTime - 1000 ) ) ) )
                    {
                        if ( ( propulsionLine.FFSController() != nullptr ) &&
                            HJTypes::Utilities::JETfighterIsActive( propulsionLine.FFSController()->State().Value( HJTypes::JETfighterState::Unknown ) ) )
                        {
                            // Throttle is NOT controlled by the remote control set. Do NOT display the Throttle Shutdown Guidance.
                            // PENDING: AX: This should check for Backup, Local, Direct, EngineInLocal and possibly more.
                            //              Also the same guidance in ThrottleDown should at least check for EnigneInLocal.
                            //              Being active in JETfighter is mutually exclusive to ThrottleShutdown, therefore I can get away with
                            //              only handling JETfighter and Idle guidance triggered by gear shift inhibit here for #9799.
                            //              Implementing the full set requires much more effort and I am short on time for the FiFi and DP projects.
                            //              Plus, this behaviour has been around for a long time.
                            (void) notification.Activate( NotificationContract::MinimumWarningSendTime );
                        }
                        else
                        {
                        (void)notification.Activate( NotificationContract::DynamicGuidanceStaggerTime );
                        ActivateTheCorrectDynamicThrottleShutdownNotification( inputTargetIndex );
                    }
                }
            }
            }
            else if ( ( _gearShiftInhibitedLastTime[location] == true ) && ( gearShiftInhibited == true ) )
            {
                // Still shift inhibited. For now no action - let the guidance run and expire
                // then we'll raise a new Warning if it's still a problem later
            }
            else
            {
                // Either T->F or F->F. Supersede the notification if its active and we just gear shifted.

                if ( _lastGearboxState[location] == gear )
                {
                    // No action - let the guidance/warning expire
                    // PENDING - May want to treat D->D differently, because if the shift stopped being inhibited
                    // here it means they pressed the button again to cancel, so maybe we should supersede?
                }
                else
                {
                    // Gear shift achieved! Supersede
                    notification.Supersede();
                }
            }
            _gearShiftInhibitedLastTime[location] = gearShiftInhibited;
            _lastGearboxState[location] = gear;
            _lastShaftEngagementState[location] = shaftEngagement;
        }
        else
        {
            // Bad propulsion line!
            _DEBUG_ASSERT_( false );
        }
    }

    void RemoteActionMonitor::HandleStandardControlDualInputUpdated( DualInput& dualInput, const SourceEvents& eventFlags )
    {
        // Only interested in Updates (ignore Expiries) from the In-Control DualInput...
        if ( !eventFlags.LatchedSourceUpdated ||
             !dualInput.AnyParentIsInControl() )
        {
            return;
        }

        const auto* pinput0 = dualInput.Input( 0 );
        const auto* pinput1 = dualInput.Input( 1 );

        if ( pinput0 != nullptr && pinput0->Latched().has_value() &&
             pinput1 != nullptr && pinput1->Latched().has_value() )
        {
            const auto input0Value = pinput0->Latched().value();
            const auto input1Value = pinput1->Latched().value();

            const uint8_t input0TargetIndex = Enum::Value( pinput0->Target() );
            const uint8_t input1TargetIndex = Enum::Value( pinput1->Target() );

            if ( ( ( dualInput.Configuration() == DualInput::UnitConfiguration::Throttle ) ||
                   ( dualInput.Configuration() == DualInput::UnitConfiguration::Combined ) ||
                   ( dualInput.Configuration() == DualInput::UnitConfiguration::Mixed ) ) &&
                 ( input0TargetIndex < _NotificationInputTargetCount ) &&
                 ( input1TargetIndex < _NotificationInputTargetCount ) )
            {
                // If unset, set the initial input values
                if ( !IsInRange( _initialStandardControlInputs[input0TargetIndex] ) )
                {
                    _initialStandardControlInputs[input0TargetIndex] = input0Value;
                }
                if ( !IsInRange( _initialStandardControlInputs[input1TargetIndex] ) )
                {
                    _initialStandardControlInputs[input1TargetIndex] = input1Value;
                }

                HJTypes::SignalBipolar input0Movement = ( IsInRange( input0Value ) &&
                                                          IsInRange( _initialStandardControlInputs[input0TargetIndex] ) ) ?
                    input0Value - _initialStandardControlInputs[input0TargetIndex] :
                    HJTypes::SignalBipolar::Error;
                HJTypes::SignalBipolar input1Movement = ( IsInRange( input1Value ) &&
                                                          IsInRange( _initialStandardControlInputs[input1TargetIndex] ) ) ?
                    input1Value - _initialStandardControlInputs[input1TargetIndex] :
                    HJTypes::SignalBipolar::Error;

                if ( !_checkBackupControlNotification.IsDisabled() &&
                     ( ( IsInRange( input0Movement ) && ( Abs( input0Movement ) > _CheckBackupControlMovementThreshold ) ) ||
                       ( IsInRange( input1Movement ) && ( Abs( input1Movement ) > _CheckBackupControlMovementThreshold ) ) ) )
                {
                    (void)_checkBackupControlNotification.Activate( NotificationContract::ConfirmationExpiryTime,
                                                                    _CheckBackupControlNotificationDelay );
                    // One-Shot:
                    _checkBackupControlNotification.Disable();
                }


                // Note - ThrottleIsAtIdle is valid to use for HybridThrottles  as well as Throttles as it operates on the raw input
                auto inputIsIdle = []( const auto inputValue, HJTypes::ControlSurface inputSurface ) -> bool
                {
                    if ( inputSurface == HJTypes::ControlSurface::Throttle )
                    {
                        return TransferRules::ThrottleIsAtIdle( inputValue );
                    }
                    else if ( inputSurface == HJTypes::ControlSurface::Combined )
                    {
                        return TransferRules::CombinedIsAtIdle( inputValue );
                    }
                    else
                    {
                        // do nothing. This is mixed lever and the input surface is reverse.
                    }

                    return false;
                };

                bool input0Idle = inputIsIdle( input0Value, dualInput.InputSurface( 0 ) );
                bool input1Idle = inputIsIdle( input1Value, dualInput.InputSurface( 1 ) );

                if ( !input0Idle && !input1Idle )
                {
                    // Nothing to do
                }
                else if ( input0Idle && input1Idle )
                {
                    for ( auto& notification : _dynamicThrottleShutdownNotification )
                    {
                        notification.Supersede();
                    }
                }
                else
                {
                    const uint8_t inputTargetIndex = input0Idle ? input0TargetIndex : input1TargetIndex;
                    _dynamicThrottleShutdownNotification[inputTargetIndex].Supersede();

                    if ( static_cast<HJTypes::InputTarget>( inputTargetIndex ) == HJTypes::InputTarget::Centre )
                    {
                        // In ActivateTheCorrectDynamicThrottleShutdownNotification(), if the guidance is for centre target, it activate "All" target.
                        _dynamicThrottleShutdownNotification[(int32_t)HJTypes::InputTarget::All].Supersede();
                    }
                }
            }
        }
    }

    void RemoteActionMonitor::HandleThreeAxisControlInputsUpdated( ThreeAxisControlSet& controlSet, const SourceEvents& eventFlags )
    {
        // Only interested in Updates (ignore Expiries) from the In-Control Three Axis Input...
        if ( !eventFlags.LatchedSourceUpdated ||
             !controlSet.IsInControl() )
        {
            return;
        }

        const auto surgeInput = controlSet.SurgeInput().Value( HJTypes::SignalBipolar::Error );
        const auto swayInput = controlSet.SwayInput().Value( HJTypes::SignalBipolar::Error );
        const auto yawInput = controlSet.YawInput().Value( HJTypes::SignalBipolar::Error );

        // If unset, set the initial input values
        if ( !IsInRange( _initialThreeAxisControlInputs[0] ) )
        {
            _initialThreeAxisControlInputs[0] = surgeInput;
        }
        if ( !IsInRange( _initialThreeAxisControlInputs[1] ) )
        {
            _initialThreeAxisControlInputs[1] = swayInput;
        }
        if ( !IsInRange( _initialThreeAxisControlInputs[2] ) )
        {
            _initialThreeAxisControlInputs[2] = yawInput;
        }

        HJTypes::SignalBipolar surgeMovement = ( IsInRange( surgeInput ) &&
                                                 IsInRange( _initialThreeAxisControlInputs[0] ) ) ?
            surgeInput - _initialThreeAxisControlInputs[0] :
            HJTypes::SignalBipolar::Error;
        HJTypes::SignalBipolar swayMovement = ( IsInRange( swayInput ) &&
                                                IsInRange( _initialThreeAxisControlInputs[1] ) ) ?
            swayInput - _initialThreeAxisControlInputs[1] :
            HJTypes::SignalBipolar::Error;
        HJTypes::SignalBipolar yawMovement = ( IsInRange( yawInput ) &&
                                               IsInRange( _initialThreeAxisControlInputs[2] ) ) ?
            yawInput - _initialThreeAxisControlInputs[2] :
            HJTypes::SignalBipolar::Error;

        if ( !_checkBackupControlNotification.IsDisabled() &&
             ( ( IsInRange( surgeMovement ) && ( Abs( surgeMovement ) > _CheckBackupControlMovementThreshold ) ) ||
               ( IsInRange( swayMovement ) && ( Abs( swayMovement ) > _CheckBackupControlMovementThreshold ) ) ||
               ( IsInRange( yawMovement ) && ( Abs( yawMovement ) > _CheckBackupControlMovementThreshold ) ) ) )
        {
            (void)_checkBackupControlNotification.Activate( NotificationContract::ConfirmationExpiryTime,
                                                            _CheckBackupControlNotificationDelay );
            // One-Shot:
            _checkBackupControlNotification.Disable();
        }
    }

    void RemoteActionMonitor::HandleControlModeSTMStateChanged( AVX3::ControlModeSTM::State previous, AVX3::ControlModeSTM::State current )
    {
        if ( ControlModeManager::IsSubstateOfThreeAxisThrustHolding( previous ) &&
             !ControlModeManager::IsSubstateOfThreeAxisThrustHolding( current ) )
        {
            ControlModeAndActionDeactivated( RemoteNotificationController::ControlModeAndActionNotification::ThreeAxisThrustHold );
        }
        else if ( !ControlModeManager::IsSubstateOfThreeAxisThrustHolding( previous ) &&
                  ControlModeManager::IsSubstateOfThreeAxisThrustHolding( current ) )
        {
            ControlModeAndActionActivated( RemoteNotificationController::ControlModeAndActionNotification::ThreeAxisThrustHold );
        }
        else if ( ControlModeManager::IsSubstateOfVelocityHolding( previous ) &&
                  !ControlModeManager::IsSubstateOfVelocityHolding( current ) )
        {
            ControlModeAndActionDeactivated( RemoteNotificationController::ControlModeAndActionNotification::VelocityHold );
        }
        else if ( !ControlModeManager::IsSubstateOfVelocityHolding( previous ) &&
                  ControlModeManager::IsSubstateOfVelocityHolding( current ) )
        {
            ControlModeAndActionActivated( RemoteNotificationController::ControlModeAndActionNotification::VelocityHold );
        }
        else if ( ControlModeManager::IsSubstateOfVirtualAnchor( previous ) &&
                  ControlModeManager::IsSubstateOfThreeAxis( current ) )
        {
            ControlModeAndActionDeactivated( RemoteNotificationController::ControlModeAndActionNotification::VirtualAnchor );
        }
        else if ( !ControlModeManager::IsSubstateOfVirtualAnchor( previous ) &&
                  ControlModeManager::IsSubstateOfVirtualAnchor( current ) )
        {
            ControlModeAndActionActivated( RemoteNotificationController::ControlModeAndActionNotification::VirtualAnchor );
        }
        else if ( ControlModeManager::IsSubstateOfStationKeeping( previous ) &&
                  ControlModeManager::IsSubstateOfThreeAxis( current ) )
        {
            ControlModeAndActionDeactivated( RemoteNotificationController::ControlModeAndActionNotification::StationKeeping );
        }
        else if ( !ControlModeManager::IsSubstateOfStationKeeping( previous ) &&
                  ControlModeManager::IsSubstateOfStationKeeping( current ) )
        {
            ControlModeAndActionActivated( RemoteNotificationController::ControlModeAndActionNotification::StationKeeping );
        }
        else if ( ControlModeManager::IsSubstateOfAdvancedControlExternal( previous ) &&
                  !ControlModeManager::IsSubstateOfAdvancedControlExternal( current ) )
        {
            ControlModeAndActionDeactivated( RemoteNotificationController::ControlModeAndActionNotification::AdvancedControlExternal );
        }
        else if ( !ControlModeManager::IsSubstateOfAdvancedControlExternal( previous ) &&
                  ControlModeManager::IsSubstateOfAdvancedControlExternal( current ) )
        {
            ControlModeAndActionActivated( RemoteNotificationController::ControlModeAndActionNotification::AdvancedControlExternal );
        }
        else if ( ControlModeManager::IsSubstateOfThreeAxisExternal( previous ) &&
                  !ControlModeManager::IsSubstateOfThreeAxisExternal( current ) )
        {
            ControlModeAndActionDeactivated( RemoteNotificationController::ControlModeAndActionNotification::ThreeAxisExternal );
        }
        else if ( !ControlModeManager::IsSubstateOfThreeAxisExternal( previous ) &&
                  ControlModeManager::IsSubstateOfThreeAxisExternal( current ) )
        {
            ControlModeAndActionActivated( RemoteNotificationController::ControlModeAndActionNotification::ThreeAxisExternal );
        }
        else
        {
            // No action.
        }
    }

    void RemoteActionMonitor::HandleControlModeChangeDenied( HJTypes::ControlMode deniedControlMode,
                                                             HJTypes::ControlAction deniedControlAction )
    {
        if ( Transfer::ControlSetInControl() != nullptr )
        {
            RemoteNotificationController::ControlModeAndActionNotification notification =
                RemoteNotificationController::ToControlModeAndActionNotification( deniedControlMode, deniedControlAction );

            if ( notification != RemoteNotificationController::ControlModeAndActionNotification::Invalid )
            {
                ControlModeAndActionChangeDenied( notification, Transfer::ControlSetInControl() );
            }
            else
            {
                // Do Nothing
            }
        }
    }

    void RemoteActionMonitor::HandleJETanchorRefusedFunctionNotAvailable( HJTypes::ControlMode deniedControlMode,
                                                                          HJTypes::ControlAction deniedControlAction )
    {
        if ( Transfer::ControlSetInControl() != nullptr )
        {
            RemoteNotificationController::ControlModeAndActionNotification notification =
                RemoteNotificationController::ToControlModeAndActionNotification( deniedControlMode, deniedControlAction );

            if ( notification != RemoteNotificationController::ControlModeAndActionNotification::Invalid )
            {
                JETanchorRefusedFunctionNotAvailable( notification );
            }
            else
            {
                // Do Nothing
            }
        }
    }


    void RemoteActionMonitor::HandleAdvancedControlsSetpointStatusUpdated( AdvancedController& advancedController,
                                                                           const SourceEvents& eventFlags )
    {
        static float referenceDeltaYaw = NAN;

        if ( ControlModeManager::ControlMode() == HJTypes::ControlMode::VirtualAnchor )
        {
            float deltaYaw = Convert::ToFloat( advancedController.SetpointDeltaYaw().Value( HJTypes::AngleDegreesBipolarShortish::Error ) );
            if ( !IsFinite( referenceDeltaYaw ) )
            {
                referenceDeltaYaw = deltaYaw;
            }
            else if ( IsFinite( deltaYaw ) )
            {
                float swing = Wrap( DegreesToRadians<float>( referenceDeltaYaw ) - DegreesToRadians<float>( deltaYaw ) );
                if ( Abs( swing ) >= DegreesToRadians<float>( 45.0f ) )
                {
                    (void)_virtualAnchorSwingNotification.Activate( NotificationContract::MinimumWarningSendTime );
                    referenceDeltaYaw = deltaYaw;
                }
            }
            else
            {
                // Can't do anything
            }
        }
        else
        {
            referenceDeltaYaw = NAN;
        }
    }


    void RemoteActionMonitor::HandleJETanchorAlarmNotificationEnabled( HamJet::Types::HJTypes::ControlMode controlMode,
                                                                       HamJet::Types::HJTypes::ControlAction controlAction )
    {
        RemoteNotificationController::JETanchorNotification notification = RemoteNotificationController::ToJETanchorNotification( controlMode,
                                                                                                                                  controlAction );

        // Look through all the errors and check what's the biggest error that triggered the notification
        RemoteErrorController::RemoteErrorListSource* premoteErrorListSource = FindLocalNodeErrorList();

        if ( premoteErrorListSource != nullptr )
        {
            const Collections::List<ErrorListItem>& remoteErrorList = premoteErrorListSource->Value();

            for ( uint_fast8_t i = 0; i < remoteErrorList.Count(); i++ )
            {
                const ErrorListItem* perror = remoteErrorList.Item( i );

                if ( perror != nullptr )
                {
                    for ( auto errorID : _AlarmJETanchorFaultErrorList )
                    {
                        if ( perror->ID == (uint8_t)errorID )
                        {
                            _enabledJETanchorFaultNotification = notification;
                        }
                    }

                    if ( perror->ID == (uint8_t)AVX3Types::RemoteErrorID::AdvancedControlsGPSDegraded )
                    {
                        _enabledPoorGPSFaultNotification = notification;
                    }

                }
            }
        }
    }

    void RemoteActionMonitor::HandleRemoteBackupControlUpdated( RemoteDemandController& remoteDemandController, const SourceEvents& eventFlags )
    {
        // Only interested in Updates (ignore Expiries)
        if ( !eventFlags.LatchedSourceUpdated )
        {
            return;
        }

        auto& propulsionLines = SystemModelManager::Instance().SystemModel().PropulsionLines();
        for ( const auto& iterator : propulsionLines )
        {
            if ( auto& propulsionline = iterator.Item();
                 remoteDemandController.RemoteBackupControllerIsActive( propulsionline.BoundLocation() ).Value( false ) )
            {
                // We are now in backup. Disable this.
                _checkBackupControlNotification.Disable();

                int32_t inputTargetIndex = (int32_t)RemoteDemandTarget::GetInputTarget( propulsionline );
                if ( inputTargetIndex < _NotificationInputTargetCount )
                {
                    // Can't align so don't show this.
                    _dynamicThrottleShutdownNotification[inputTargetIndex].Supersede();
                }
            }
        }
    }

    void RemoteActionMonitor::HandleFFSStatusUpdated( FFSController& ffsController, const SourceEvents& eventFlags )
    {
        static PropulsionLineSpecific< HamJet::RTE::Utilities::ChangeDetector<HJTypes::JETfighterState> > fifiState( HJTypes::JETfighterState::Unknown );

        if ( const auto* ppropulsionLine = ffsController.Parent();
             ppropulsionLine != nullptr )
        {
            if ( const auto location = ppropulsionLine->BoundLocation();
                 IsValid( location ) )
            {
                bool changed = false;
                fifiState[location].DetectChange( changed, ffsController.State().Value( HJTypes::JETfighterState::Unknown ) );
                if ( changed )
                {
                    JETfighterStateUpdated( fifiState[location], location );
                }
                else
                {
                    // No State change. Check for denied reason as there could be a requestingFiFi but got denied.
                    // JETfighter Denied reason is sent for every request that is denied then cleared right after.
                    if ( RemoteControlSet* pinControlSet = Transfer::ControlSetInControl();
                         pinControlSet != nullptr )
                    {
                        if ( const auto reasonDenied = ffsController.RequestDeniedReason().Value( HJTypes::JETfighterRequestDeniedReason::None );
                             reasonDenied != HJTypes::JETfighterRequestDeniedReason::None )
                        {
                            JETfighterRequestIsDenied( reasonDenied, location );
                        }
                    }
                }
            }
        }
    }

    void RemoteActionMonitor::HandlePropulsionLineErrorListUpdated( PropulsionErrorController& propulsionErrorController,
                                                                    const SourceEvents& eventFlags )
    {
        auto& notification = _dpDeactivatedNotification[propulsionErrorController.Parent()->BoundLocation()];
        if ( notification.IsActive() )
        {
            if ( ErrorListContainsDPError( propulsionErrorController ) )
            {
                notification.Supersede();
            }
        }
    }


    void RemoteActionMonitor::HandleAutomaticGearboxDemandStateSignal( HJTypes::PropulsionLineLocation location, AutomaticGearboxDemandSTM::Signal signal )
    {
        if ( !IsValid( location ) )
        {
            return;
        }

        // Valid location - handle this signal
        if ( ( signal == AutomaticGearboxDemandSTM::Signal::BackflushUnavailable ) && _showBackflushUnavailableWarning[location] )
        {
            _backflushUnavailableNotificiation[location].Activate( NotificationContract::MinimumWarningSendTime );
        }
        else if ( signal == AutomaticGearboxDemandSTM::Signal::GearboxButtonUnavailable )
        {
            NotifyGearboxButtonUnavailable( location );
        }
        else
        {
            // Do nothing
        }
    }

    void RemoteActionMonitor::HandleGearboxDemandStateSignal( HJTypes::PropulsionLineLocation location, GearboxDemandSTM::Signal signal )
    {
        if ( !IsValid( location ) )
        {
            return;
        }

        // Valid location - handle this signal
        if ( ( signal == GearboxDemandSTM::Signal::BackflushUnavailable ) && _showBackflushUnavailableWarning[location] )
        {
            _backflushUnavailableNotificiation[location].Activate( NotificationContract::MinimumWarningSendTime );
        }
        else if ( signal == GearboxDemandSTM::Signal::GearboxButtonUnavailable )
        {
            NotifyGearboxButtonUnavailable( location );
        }
        else
        {
            // Do nothing
        }
    }

    void RemoteActionMonitor::NotifyGearboxButtonUnavailable( HJTypes::PropulsionLineLocation location )
    {
            const auto* ppropulsionLine = SystemModelManager::Instance().SystemModel().FindPropulsionLine( location );
        // If a Gearbox Demand STM emitted a "Gearbox Button Unavailable" signal, but the propulsion-line is in Remote,
        // trigger a "Gearbox Control Unavailable" notification, as this is a situation where the skipper would
            // normally have gearbox control, but currently doesn't (may be due to Engine in Local or gearbox control disallowed in Generation mode).
        // For Automatic STMs a "Boost Jet Activation Denied" notification can be triggered
        // (may be due to a Three-Axis or Aft-Facing Control Set in control).
            if ( ppropulsionLine != nullptr )
            {
                const auto remoteGearboxControlStatus = ppropulsionLine->RemoteGearboxControlStatus().Value( AVX3Types::GearboxControlStatus::Error );

                switch ( remoteGearboxControlStatus )
                {
                case AVX3Types::GearboxControlStatus::NotInRemote:
                    _gearboxControlUnavailable.NotInRemoteNotification[location].Activate( NotificationContract::MinimumWarningSendTime );
                    break;
                case AVX3Types::GearboxControlStatus::EngineInLocal:
                    _gearboxControlUnavailable.EngineInLocalNotification[location].Activate( NotificationContract::MinimumWarningSendTime );
                    break;
                case AVX3Types::GearboxControlStatus::NotInDieselMode:
                    _gearboxControlUnavailable.NotInDieselNotification[location].Activate( NotificationContract::MinimumWarningSendTime );
                    break;
                case AVX3Types::GearboxControlStatus::ElectricMachineInLocal:
                    _gearboxControlUnavailable.ElectricMachineInLocalNotification[location].Activate( NotificationContract::MinimumWarningSendTime );
                    break;
                case AVX3Types::GearboxControlStatus::ShaftBrakeEngaged:
                    _gearboxControlUnavailable.ShaftBrakeEngagedNotification[location].Activate( NotificationContract::MinimumWarningSendTime );
                    break;
                case AVX3Types::GearboxControlStatus::NoElectricMachineControl:
                    _gearboxControlUnavailable.NoElectricMachineControlNotification[location].Activate( NotificationContract::MinimumWarningSendTime );
                break;
            case AVX3Types::GearboxControlStatus::ProhibitedByFiFi:
                // Generic denied notification
                _gearboxControlUnavailable.GearChangeDenied[location].Activate( NotificationContract::MinimumWarningSendTime );
                break;
            case AVX3Types::GearboxControlStatus::AutoEngageDisabled:
                _gearboxControlUnavailable.AutomaticGearboxActivationDenied[location].Activate( NotificationContract::MinimumWarningSendTime );
                break;
                default:
                // Shouldn't really happen if the Propulsion Controller is doing its job properly
                    // Don't show any notification
                    _DEBUG_ASSERT_( false );
                    break;
                }
            }
        }

    void RemoteActionMonitor::HandleSystemModelUpdated()
    {
        // Determine if we should show Backflush Unavailable warnings
        _showBackflushUnavailableWarning.SetAll( false );
        const SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
        for ( const auto& iterator : systemModel.PropulsionLines() )
        {
            const auto& propulsionLine = iterator.Item();
            const auto location = propulsionLine.BoundLocation();
            if ( IsValid( location ) )
            {
                // We only want to show Backflush Unavailable warnings if it's sometimes available and sometimes not
                _showBackflushUnavailableWarning[location] = propulsionLine.BackflushAvailabilityDependsOnPowerMode( DEPRECATEDVesselControlParameters::PropulsionType() );
            }
        }
    }
}
