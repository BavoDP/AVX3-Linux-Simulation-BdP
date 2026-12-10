/// Remote specific notification controlling.
///

// Includes
#include "RemoteNotificationController.h"
#include "RemoteActionMonitor.h"
#include "OperatingConditionManager.h"
#include "LeadershipManager.h"
#include "SystemModelManager.h"
#include "PerformanceMonitor.h"
#include "ElectricalSystemNotificationGenerator.h"

#include "HJNetworkComms/NetworkService.h"
#include "AVX3Protocol/Protocol.h"
#include "HJNetworkComms/NetworkPort.h"
#include "ISO11783Protocol/Protocol.h"

#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"

#include "HamRTime/Diagnostics/IntervalDiagnostic.h"
#include "HJDataUtilities/BitArithmetic.h"

using namespace AVX3;
using namespace HamJet::Comms::Network;
using namespace HamJet::Protocols;
using namespace HamJet::Types;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Timing;
using namespace HamJet::Models;

using ElectricalSystemErrorListSource = HamJet::Models::SystemModels::AVX3::ElectricalSystemErrorController::ElectricalSystemErrorListSource;

NotificationGeneratorsVec RemoteNotificationController::_notificationGenerators { };

RemoteNotificationController::RemoteNotificationController()
    : NotificationController(),
    _primaryNotifications( 0, _PrimaryNotificationMap, _PrimaryNotificationMapCount ),
    _secondaryNotifications( _SecondaryNotificationsStartupDelay, _SecondaryNotificationMap, _SecondaryNotificationMapCount ),
    _generatedNotifications( _SecondaryNotificationsStartupDelay, &_notificationGenerators ),
    _notificationLists(),
    _notificationSchedule{ nullptr },
    _currentSchedule( 0 )
{
    _primaryNotifications.SetUpdateDiagnostic( PerformanceMonitor::Acquire( "RNC Update Primary" ) );
    _secondaryNotifications.SetUpdateDiagnostic( PerformanceMonitor::Acquire( "RNC Update Secondary" ) );
    _generatedNotifications.SetUpdateDiagnostic( PerformanceMonitor::Acquire( "RNC Update Generated" ) );

    // Add each NotificationList to the reference collection
    _notificationLists.Add( _primaryNotifications );
    _notificationLists.Add( _secondaryNotifications );
    _notificationLists.Add( _generatedNotifications );

    // Initialise the schedule order that we'll update the NotificationLists
    _notificationSchedule[0] = &_primaryNotifications;
    _notificationSchedule[1] = &_secondaryNotifications;
    _notificationSchedule[2] = &_primaryNotifications;
    _notificationSchedule[3] = &_generatedNotifications;
}

void RemoteNotificationController::Poll()
{
    if ( Exists() )
    {
        Instance().PollOne();
    }
}

void RemoteNotificationController::HandleAlarmAcknowledgementUpdated( SystemModels::AVX3::OperatorHMI& operatorHMI,
        const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only interested in Updates (ignore Expiries)
    if ( !eventFlags.LatchedSourceUpdated )
    {
        return;
    }
    if ( !Exists() )
    {
        return;
    }

    if ( Instance().Status == ErrorNo::ErrorOK )
    {
        if ( const auto alarmAcknowledgement = operatorHMI.AlarmAcknowledgement().Latched();
             alarmAcknowledgement.has_value() )
        {
            // If the source is functional (not expired or invalid), then the call to this function
            // should have come from the SourceManager, and we assume that will only update the sources
            // and pull the trigger when we are Operational.
            _DEBUG_ASSERT_(OperatingConditionManager::IsOperational());

            Notification* ptoAcknowledge = Instance().FindInLists( alarmAcknowledgement.value() );
            if ( ptoAcknowledge != nullptr )
            {
                ptoAcknowledge->AcknowledgeRequired = false;
                // Lock the notification into the list until it has announced with the change to AcknowledgeRequired
                ptoAcknowledge->IsLockedInNotificationList = true;
            }
        }
    }
}

void RemoteNotificationController::HandleRemoteNotificationListUpdated( SystemModels::AVX3::RemoteNotificationController& remoteNotificationController,
        const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only interested in Updates (ignore Expiries)
    if ( !eventFlags.LatchedSourceUpdated )
    {
        return;
    }
    if ( !Exists() )
    {
        return;
    }
    if ( Instance().Status == ErrorNo::ErrorOK )
    {
        // Only synchronise notifications when Operational and in Standby
        if ( ( OperatingConditionManager::IsOperational() ) && ( LeadershipManager::State() == AVX3Types::LeadershipState::Standby ) )
        {
            // Go through each item in the received Notification List and if the item exists in the local primary or secondary list
            // then update it otherwise add it to the correct list.
            // PENDING: This is inefficient, if the interface provided only the changed/removed item it could have
            //          the same functionality with less overhead
            for ( uint8_t i = 0; i < remoteNotificationController.NotificationList().Value().Count(); i++ )
            {
                SystemModels::AVX3::NotificationListItem* pitem = remoteNotificationController.NotificationList().Value().Item( i );
                if ( ( pitem != nullptr ) && ( pitem->ID != AVX3Types::NotificationID::None ) )
                {
                    // PENDING: AlexM-FPHMerge: Verify this -> changeset 24168 (FPH) vs 24164 (trunk)
                    Notification::SubCodeKeyType notificationSubCodeKey = pitem->SubCode.CreateKey();
                    uint64_t notificationKey = pitem->CreateKey();

                    Notification* ptoSync = Instance().FindInLists( notificationKey );

                    // Could be from any of the lists, but either way the action is the same:
                    if ( ptoSync != nullptr )
                    {
                        ptoSync->AcknowledgeRequired = pitem->AcknowledgeRequired;
                        ptoSync->Superseded = pitem->Superseded;
                        ptoSync->Trigger = pitem->TriggerID;
                    }
                    else
                    {
                        // This Notification isn't in any of our lists!
                        // Figure out which list it belongs in (and what the level should be),
                        // then add it.
                        // This is so that if the Active Leader notices an Error and raises an Alarm while we're offline,
                        // then we come online after that Error has Healed but before it has been Acknowledged,
                        // we will still have the Alarm in our list, keeping the Alarm lamp lit until it has been Acknowledged,
                        // and keeping the SDU in the loop about that Alarm.
                        // If the Notification is Action driven we can't know when it will Heal or be Superseded,
                        // so we'll just supersede it instantly.

                        bool found = false;
                        for ( auto& iter : Instance()._notificationLists )
                        {
                            auto& notificationList = iter.Item();
                            auto staticData = notificationList.FindNotificationStaticData( pitem->ID );
                            if ( staticData.has_value() )
                            {
                                if ( !notificationList.HasTooManyNotifications() )
                                {
                                    AVX3Types::NotificationState state = ( pitem->Healed ) ? AVX3Types::NotificationState::Healed : AVX3Types::NotificationState::Active;
                                    Notification newNotification {
                                        pitem->ID,
                                        pitem->SubCode.CreateKey(),
                                        pitem->Healed ? AVX3Types::NotificationState::Healed : AVX3Types::NotificationState::Active,
                                        staticData->Level,
                                        pitem->AcknowledgeRequired };

                                    newNotification.Trigger = pitem->TriggerID;

                                    // Automatically supersede anything that's action driven: We can't keep track of it
                                    newNotification.Superseded = staticData->IsActionDriven || pitem->Superseded;

                                    Instance().AddToList( notificationList, newNotification, true );
                                }

                                // We've now synchronised this one, so break from the inner loop and sync the next one.
                                found = true;
                                break;
                            }
                            else
                            {
                                // Failed to find the item's static data!
                                // That's OK, it could be in a different list
                            }
                        }
                        Trace::WriteLineIf( !found, "Couldn't find %s", ToString( pitem->ID ) );
                        _DEBUG_ASSERT_INFO_( found, "Notification static data not found!" );
                        // If we got here and didn't find a place for it in any of the lists, probably a Protocol mismatch
                    }
                }
            }
        }
    }
}


bool RemoteNotificationController::HasActiveAlarm()
{
    if ( !Exists() || ( Instance().Status != ErrorNo::ErrorOK ) )
    {
        return false;
    }

    for ( auto& iter : Instance()._notificationLists )
    {
        if ( NotificationController::HasActiveAlarm( iter.Item() ) )
        {
            return true;
        }
    }
    return false;
}

bool RemoteNotificationController::HasActiveWarning()
{
    if ( !Exists() || ( Instance().Status != ErrorNo::ErrorOK ) )
    {
        return false;
    }

    if ( RemoteActionMonitor::HaveActiveWarning() )
    {
        return true;
    }

    for ( auto& iter : Instance()._notificationLists )
    {
        if ( NotificationController::HasActiveWarning( iter.Item() ) )
        {
            return true;
        }
    }
    return false;
}

bool RemoteNotificationController::Update()
{
    if ( _currentSchedule < _NotificationScheduleCount )
    {
        // We're updating the current list in the schedule.
        if ( auto* pnotificationList = _notificationSchedule[_currentSchedule];
             ( pnotificationList != nullptr ) && pnotificationList->StartupDelayExpired() )
        {
            // The current list can be backed either by a NotificationMap or a collection of INotificationGenerators
            auto* pmap = pnotificationList->NotificationMap();
            auto* pgenerators = pnotificationList->NotificationGenerators();

            // Only one of these should be non-null
            _DEBUG_ASSERT_( !( pmap != nullptr && pgenerators != nullptr ) );

            auto* pdiagnostic = pnotificationList->UpdateDiagnostic();
            ScopedInterval interval( pdiagnostic );

            if ( pmap != nullptr )
            {
                return UpdateList( *pnotificationList, pmap, pnotificationList->NotificationMapCount() );
            }
            else if ( pgenerators != nullptr )
            {
                return UpdateList( *pnotificationList, *pgenerators );
            }
            else
            {
                // Error: no Notification map or generators set!
                _DEBUG_ASSERT_( false );
            }
        }
    }
    else
    {
        // Error: _currentSchedule out of range!
        _DEBUG_ASSERT_( false );
    }

    return false;
}

bool RemoteNotificationController::Announce( bool changed )
{
    if ( changed || ( _cycle >= MaximumNotificationCountPerList ) )
    {
        // We actually start from the most recent Notification and work backwards
        _cycle = 0;
    }

    if ( ( _cycle == ( MaximumNotificationCountPerList - 1 ) ) && ( NotificationCount() == 0 ) )
    {
        // On last send cycle and absolutely NOTHING to send! We will send a 'None' Notification to keep sources from expiring
        _cycle = -1;
    }

    bool doNext = true;

    if ( _cycle < 0 )
    {
        // No Notifications - Announce the default "None" Notification
        doNext = AnnounceNotification( nullptr );
    }
    else
    {
        // Work forwards through the vector of lists, the primary list is at the beginning and should be announced first.
        uint32_t iList = 0;
        while ( doNext && ( iList < _notificationLists.Count() ) )
        {
            auto& notificationList = _notificationLists.Item( iList );
            if ( _cycle < (int_fast8_t)notificationList.Count() )
            {
                // Work backwards through the notification list
                Notification* ptoAnnounce = notificationList.Item( notificationList.Count() - 1 - _cycle );
                doNext = AnnounceNotification( ptoAnnounce );
            }

            iList++;
        }
    }

    if ( doNext )
    {
        if ( _cycle == (int_fast8_t)( MaximumNotificationCountPerList - 1 ) )
        {
            // Sent last id, check if anything needs removing/updating
            for ( auto& iter : _notificationLists )
            {
                CleanUpList( iter.Item() );
            }
        }
        _cycle++;

        _currentSchedule++;
        if ( _currentSchedule == _NotificationScheduleCount )
        {
            _currentSchedule = 0;
        }
    }

    return doNext;
}

bool RemoteNotificationController::AnnounceNotification( Notification* ptoAnnounce )
{
    AVX3Protocol::Notification msg;
    if ( ptoAnnounce != nullptr )
    {
        msg.ID = (AVX3Types::NotificationID)ptoAnnounce->ID;
        msg.SubCodeKey = ( AVX3Types::NotificationSubCodeKey )ptoAnnounce->SubCodeKey;
        msg.AcknowledgeRequired = ptoAnnounce->AcknowledgeRequired;
        msg.Healed = (ptoAnnounce->State == AVX3Types::NotificationState::Healed);
        msg.Superseded = ptoAnnounce->Superseded;
        msg.TriggerID = ptoAnnounce->Trigger;

        if (ptoAnnounce->State == AVX3Types::NotificationState::Reactivated)
        {
            ptoAnnounce->State = AVX3Types::NotificationState::Active;
        }

        // Unlock so can be removed from all lists
        ptoAnnounce->IsLockedInNotificationList = false;

        // Don't remove Healed Notifications, that gets done after all of the
        // notifications have been sent otherwise it affects the list
    }
    else
    {
        // Do nothing, leave defaults
    }

    // Only actually send the message if we are the active or standdown leader
    if ( LeadershipManager::IsLeading( AVX3Types::Group::Vessel ) )
    {
        return NetworkService::Send(&msg);
    }

    // If not leading always indicate success so next notification can be announced.
    // If you don't indicate success here then action-base notifications will never
    // be removed from the list on Standby nodes.
    return true;
}

uint32_t RemoteNotificationController::NotificationCount() const
{
    uint32_t count = 0;
    for( auto& iter : _notificationLists )
    {
        count += iter.Item().Count();
    }
    return count;
}

Notification* RemoteNotificationController::FindInLists( uint64_t notificationKey )
{
    for( auto& iter : _notificationLists )
    {
        auto* pnotification = iter.Item().Find( notificationKey );
        if ( pnotification != nullptr )
        {
            return pnotification;
        }
    }

    return nullptr;
}

/// Has attribute Handler(OperatingConditionSTMStateChanged, Function)
///
void RemoteNotificationController::HandleOperatingConditionSTMStateChanged( const AVX3::OperatingConditionSTM* psignallingSTM,
        AVX3::OperatingConditionSTM::State previous, AVX3::OperatingConditionSTM::State current )
{
    if (psignallingSTM == nullptr)
    {
        _DEBUG_ASSERT_( false );
    }
    else
    {
        // If the operating condition transitions from Non-Participating to Operational then restart the
        // secondary notification expiry timer to give the VCUControl time to update its sources before it
        // notifies the user with an alarm. Also remember to clear the lists...
        if ((psignallingSTM->SubstateOfNonParticipating( previous )) && (psignallingSTM->SubstateOfOperational( current )))
        {
            auto& instance = Instance();
            if ( Exists() && ( instance.Status == ErrorNo::ErrorOK) )
            {
                Instance()._primaryNotifications.Clear();

                instance._secondaryNotifications.ClearAndReset();
                instance._generatedNotifications.ClearAndReset();
            }
        }
    }
}

RemoteNotificationController::ControlModeAndActionNotification RemoteNotificationController::ToControlModeAndActionNotification( HamJet::Types::HJTypes::ControlMode mode,
                                                                                                                                 HamJet::Types::HJTypes::ControlAction action )
{
    ControlModeAndActionNotification notification = ControlModeAndActionNotification::Invalid;

    switch (mode)
    {
    case HJTypes::ControlMode::Thrust:
        if ( action == HJTypes::ControlAction::Holding )
        {
            notification = ControlModeAndActionNotification::ThreeAxisThrustHold;
        }
        break;

    case HJTypes::ControlMode::VirtualAnchor:
        notification = ControlModeAndActionNotification::VirtualAnchor;
        break;

    case HJTypes::ControlMode::StationKeeping:
        notification = ControlModeAndActionNotification::StationKeeping;
        break;

    case HJTypes::ControlMode::Velocity:
        if ( action == HJTypes::ControlAction::Holding )
        {
            notification = ControlModeAndActionNotification::VelocityHold;
        }
        break;

    case HJTypes::ControlMode::AdvancedControlExternal:
        notification = ControlModeAndActionNotification::AdvancedControlExternal;
        break;

    case HJTypes::ControlMode::ThreeAxisExternal:
        notification = ControlModeAndActionNotification::ThreeAxisExternal;
        break;

    default:
        // Do Nothing
        break;
    }

    return notification;
}

bool RemoteNotificationController::FromControlModeAndActionNotification( ControlModeAndActionNotification notification,
                                                                         HamJet::Types::HJTypes::ControlMode& mode,
                                                                         HamJet::Types::HJTypes::ControlAction& action )
{
    switch (notification)
    {
    case ControlModeAndActionNotification::ThreeAxisThrustHold:
        mode = HJTypes::ControlMode::Thrust;
        action = HJTypes::ControlAction::Holding;
        break;

    case ControlModeAndActionNotification::VirtualAnchor:
        mode = HJTypes::ControlMode::VirtualAnchor;
        break;

    case ControlModeAndActionNotification::StationKeeping:
        mode = HJTypes::ControlMode::StationKeeping;
        break;

    case ControlModeAndActionNotification::VelocityHold:
        mode = HJTypes::ControlMode::Velocity;
        action = HJTypes::ControlAction::Holding;
        break;

    case ControlModeAndActionNotification::AdvancedControlExternal:
        mode = HJTypes::ControlMode::AdvancedControlExternal;
        break;

    case ControlModeAndActionNotification::ThreeAxisExternal:
        mode = HJTypes::ControlMode::ThreeAxisExternal;
        break;

    default:
        // Do Nothing
        mode = HJTypes::ControlMode::Invalid;
        action = HJTypes::ControlAction::Invalid;
    }

    return mode != HJTypes::ControlMode::Invalid;
}

RemoteNotificationController::JETanchorNotification RemoteNotificationController::ToJETanchorNotification( HamJet::Types::HJTypes::ControlMode mode,
                                                                                                           HamJet::Types::HJTypes::ControlAction action )
{
    JETanchorNotification notification = JETanchorNotification::Invalid;

    switch (mode)
    {
    case HJTypes::ControlMode::VirtualAnchor:
        notification = JETanchorNotification::VirtualAnchor;
        break;

    case HJTypes::ControlMode::StationKeeping:
        notification = JETanchorNotification::StationKeeping;
        break;

    case HJTypes::ControlMode::Velocity:
        if ( action == HJTypes::ControlAction::Holding )
        {
            notification = JETanchorNotification::VelocityHold;
        }
        break;

    case HJTypes::ControlMode::AdvancedControlExternal:
        notification = JETanchorNotification::AdvancedControlExternal;
        break;

    default:
        // Do Nothing
        break;
    }

    return notification;
}

bool RemoteNotificationController::FromJETanchorNotification( JETanchorNotification notification,
                                                                HamJet::Types::HJTypes::ControlMode& mode,
                                                                HamJet::Types::HJTypes::ControlAction& action )
{
    // TODO: NCF: Add stabilised helm to this to get notifications...
    switch (notification)
    {
    case JETanchorNotification::VirtualAnchor:
        mode = HJTypes::ControlMode::VirtualAnchor;
        break;

    case JETanchorNotification::StationKeeping:
        mode = HJTypes::ControlMode::StationKeeping;
        break;

    case JETanchorNotification::VelocityHold:
        mode = HJTypes::ControlMode::Velocity;
        action = HJTypes::ControlAction::Holding;
        break;

    case JETanchorNotification::AdvancedControlExternal:
        mode = HJTypes::ControlMode::AdvancedControlExternal;
        break;

    default:
        // Do Nothing
        mode = HJTypes::ControlMode::Invalid;
        action = HJTypes::ControlAction::Invalid;
    }

    return mode != HJTypes::ControlMode::Invalid;
}

void RemoteNotificationController::HandleSystemModelUpdated()
{
    _plocalNodeErrorList = nullptr;

    auto plocalRemoteController = SystemModelManager::Instance().LocalRemoteController();
    SystemModels::AVX3::RemoteErrorController* perrorController = ( plocalRemoteController != nullptr ) ? plocalRemoteController->RemoteErrorController() : nullptr;
    _plocalNodeErrorList = ( perrorController != nullptr ) ? &( perrorController->RemoteErrorList() ) : nullptr;

    _notificationGenerators.Clear();
    ClearElectricalSystemNotificationGenerators();

    // Add a NotificationGenerator for each ElectricalSystemInterface
    for ( const auto& iter : SystemModelManager::Instance().SystemModel().ElectricalSystemInterfaces() )
    {
        const auto* pgenerator = FindElectricalSystemNotificationGenerator( iter.Item() );
        if ( pgenerator != nullptr )
        {
            _notificationGenerators.Add( *pgenerator );
        }
    }
}

