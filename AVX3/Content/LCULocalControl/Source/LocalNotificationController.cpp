/// LCU Local Control Notification Controller
///
/// Local Control notifications are solely derived from Backup,
/// Propulsion Line and Local Errors from the same Location.
/// The notification list is not announced in any way (i.e. not
/// communicated on the bus).
///
/// @file   LocalNotificationController.cpp
/// @date   19/12/2018
///

// Includes
#include "LocalNotificationController.h"
#include "LocalNotificationManager.h"
#include "LeadershipManager.h"

#include "AVX3Types/Types.h"

using namespace AVX3;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Models::SystemModels::AVX3;

bool LocalNotificationController::_changesToAnnounce = false;


LocalNotificationController::LocalNotificationController() :
    NotificationController(),
    _primaryNotifications( 0, _PrimaryNotificationMap, _PrimaryNotificationMapCount ),
    _secondaryNotifications( _SecondaryNotificationsStartupDelay, _SecondaryNotificationMap, _SecondaryNotificationMapCount )
{
}

void LocalNotificationController::Poll()
{
    Instance().PollOne();
}

bool LocalNotificationController::HasActiveNotification()
{
    LocalNotificationController& notificationController = Instance();

    return ( ErrorNo::ErrorOK == notificationController.Status ) ?
        NotificationController::HasActiveNotification( notificationController._primaryNotifications ) ||
        NotificationController::HasActiveNotification( notificationController._secondaryNotifications ):
        false;
}

uint32_t LocalNotificationController::ActiveNotificationCount()
{
    LocalNotificationController& notificationController = Instance();

    return ( ErrorNo::ErrorOK == notificationController.Status ) ?
        NotificationController::ActiveNotificationCount( notificationController._primaryNotifications ) +
        NotificationController::ActiveNotificationCount( notificationController._secondaryNotifications ) :
        0;
}

bool LocalNotificationController::HasActiveAlarm()
{
    LocalNotificationController& notificationController = Instance();
    if ( ErrorNo::ErrorOK != notificationController.Status )
    {
        return false;
    }
    else
    {
        return NotificationController::HasActiveAlarm( notificationController._primaryNotifications ) ||
               NotificationController::HasActiveAlarm( notificationController._secondaryNotifications );
    }
}

void LocalNotificationController::AcknowledgeNotification( NotificationID id, Notification::SubCodeKeyType subCodeKey )
{
    LocalNotificationController& notificationController = Instance();
    Notification* ptoAcknowledge = notificationController._primaryNotifications.Find( NotificationListItem::CreateKey( id, subCodeKey ) );
    if ( nullptr == ptoAcknowledge )
    {
        ptoAcknowledge = notificationController._secondaryNotifications.Find( NotificationListItem::CreateKey( id, subCodeKey ) );
    }

    if (nullptr != ptoAcknowledge)
    {
        ptoAcknowledge->AcknowledgeRequired = false;
        _changesToAnnounce = true;
    }
}

bool LocalNotificationController::Update()
{
    return UpdateList( _primaryNotifications, _PrimaryNotificationMap, _PrimaryNotificationMapCount ) ||
           ( SecondaryNotificationsDelayExpired() ? UpdateList( _secondaryNotifications, _SecondaryNotificationMap, _SecondaryNotificationMapCount )
                                                  : false );
}

bool LocalNotificationController::Announce( bool changed )
{
    // Local Notifications are "announced" by passing the NotificationList
    // directly to the NotificationManager
    if ( changed || _changesToAnnounce )
    {
        _changesToAnnounce = false;
        LocalNotificationManager::HandleLocalNotificationListUpdated( _primaryNotifications );
        LocalNotificationManager::HandleLocalNotificationListUpdated( _secondaryNotifications );
    }

    // Now that we've announced everything can clean up the list
    CleanUpList( _primaryNotifications );
    CleanUpList( _secondaryNotifications );

    return true;
}

/// Has attribute Handler(OperatingConditionSTMStateChanged, Function)
///
void LocalNotificationController::HandleOperatingConditionSTMStateChanged( const AVX3::OperatingConditionSTM* psignallingSTM,
                                                                           AVX3::OperatingConditionSTM::State previous,
                                                                           AVX3::OperatingConditionSTM::State current )
{
    if ( psignallingSTM == nullptr )
    {
        _DEBUG_ASSERT_( false );
    }
    else
    {
        // If the operating condition transitions from Non-Participating to Operational then restart the
        // secondary notification expiry timer to give the LCULocalControl time to update its sources before it
        // notifies the user with an alarm. Also remember to clear the lists...
        if ( ( psignallingSTM->SubstateOfNonParticipating( previous ) ) && ( psignallingSTM->SubstateOfOperational( current ) ) )
        {
            if ( Exists() && ( Instance().Status == ErrorNo::ErrorOK ) )
            {
                Instance()._primaryNotifications.Clear();
                Instance()._secondaryNotifications.ClearAndReset();

                // Unlike VCU/CCU-SDU, NotificationController and NotificationManager are inside one node.
                // There is no source update effect to re-trigger notification list source update.
                // Here we force a manual update when we become Operational. #7490
                _changesToAnnounce = true;
            }
        }
    }
}

uint32_t LocalNotificationController::ActiveAlarmCount()
{
    uint32_t activeAlarmCount = 0;

    uint32_t primaryCount = PrimaryNotifications().Count();

    for ( uint32_t i = 0; i < primaryCount; i++ )
    {
        Notification* pnotification = PrimaryNotifications().Item( i );

        if ( pnotification != nullptr )
        {
            if ( pnotification->Level == NotificationLevel::Alarm &&
                 !pnotification->Superseded &&
                 ( ( pnotification->State == NotificationState::Active ) || ( pnotification->State == NotificationState::Reactivated ) ) )
            {
                activeAlarmCount++;
            }
        }
    }

    if ( SecondaryNotificationsDelayExpired() )
    {
        uint32_t secondaryCount = SecondaryNotifications().Count();

        for ( uint32_t i = 0; i < secondaryCount; i++ )
        {
            Notification* pnotification = SecondaryNotifications().Item( i );

            if ( pnotification != nullptr )
            {
                if ( pnotification->Level == NotificationLevel::Alarm &&
                     !pnotification->Superseded &&
                    ( ( pnotification->State == NotificationState::Active ) || ( pnotification->State == NotificationState::Reactivated ) ) )
                {
                    activeAlarmCount++;
                }
            }
        }
    }

    return activeAlarmCount;
}
