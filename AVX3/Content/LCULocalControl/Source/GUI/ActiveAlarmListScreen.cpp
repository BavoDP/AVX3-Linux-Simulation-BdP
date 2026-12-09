/// Static class to manage the ActiveAlarmListScreen of the LCU.
///

// Includes
#include "ActiveAlarmListScreen.h"
#include "LocalNotificationManager.h"
#include "LocalNotificationIDTextMap.h"

#include "SummaryNotificationData.h"
#include "OperatingConditionManager.h"

using namespace AVX3;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::RTE::Collections;


// Local data
static FixedSizeList<Notification, ActiveAlarmListScreenCapacity> _allLocalNotifications;

// Class Implementation

ActiveAlarmListScreen::ActiveAlarmListScreen( const char* ptitle ) : SingleStringItemListScreen( ptitle, false, Widgets::Red, _itemBuffer )
{
}

void ActiveAlarmListScreen::Populate()
{
    Clear();
    RefreshAllLocalNotificationsList();
    SanitiseAllLocalNotificationsList();

    if ( !OperatingConditionManager::IsOperational() )
    {
        // Don't populate with anything if we're not Operational
        return;
    }
    for ( uint32_t i = 0; i < _allLocalNotifications.Count(); i++ )
    {
        Notification* pitem = _allLocalNotifications.Item( i );
        if ( pitem != nullptr )
        {
            if ( ActiveNotificationIsAlarm( *pitem ) )
            {
                // This is an active Alarm
                const char* pnotificationText = LocalNotificationIDTextMap::GetLocalNotificationIDText( pitem->ID );
                if ( pnotificationText == nullptr )
                {
                    // Not supported fault/Node Type
                    _DEBUG_ASSERT_INFO_( false, "ActiveAlarmListScreen::Populate - pnotificationText is nullptr" );
                    // Don't increment the alarm count
                }
                else
                {
                    SummaryNotificationData summary( pitem->ID, NotificationData::NotificationLevel::Alarm, pnotificationText );
                    HamJet::Models::SystemModels::AVX3::NotificationSubCode subCode;
                    subCode.UnpackKey( pitem->SubCodeKey );
                    summary.ProcessSubcode( subCode );

                    // The string gets copied into the Item so it's OK that the Summary is temporary here...
                    int32_t index = AddItem( summary.Summary() );
                    if ( index < 0 )
                    {
                        // Don't process any more, we can't show them
                        break;
                    }
                }
            }
        }
    }
}

void ActiveAlarmListScreen::RefreshAllLocalNotificationsList()
{
    uint32_t primaryNotificationCount = LocalNotificationController::PrimaryNotifications().Count();

    for ( uint32_t i = 0; i < primaryNotificationCount; i++ )
    {
        Notification* pitem = LocalNotificationController::PrimaryNotifications().Item( i );
        if ( ( pitem != nullptr ) && !NotificationIsPresentIn( *pitem, _allLocalNotifications ) )
        {
            _allLocalNotifications.Add( *pitem );
        }
    }

    // No point adding them if they're not supposed to be monitored
    if ( LocalNotificationController::SecondaryNotificationsDelayExpired() )
    {
        uint32_t secondaryNotificationCount = LocalNotificationController::SecondaryNotifications().Count();

        for ( uint32_t i = 0; i < secondaryNotificationCount; i++ )
        {
            Notification* pitem = LocalNotificationController::SecondaryNotifications().Item( i );
            if ( ( pitem != nullptr ) && !NotificationIsPresentIn( *pitem, _allLocalNotifications ) )
            {
                _allLocalNotifications.Add( *pitem );
            }
        }
    }
}

bool ActiveAlarmListScreen::ActiveNotificationIsAlarm( Notification& notification )
{
    bool isActiveAlarm = false;

    if ( notification.ID == NotificationID::None )
    {
        // No Notifications active
    }
    else if ( ( notification.AcknowledgeRequired == false ) && ( notification.State == NotificationState::Healed ) )
    {
        // This Notification is on its way out
    }
    else if ( notification.Superseded == true )
    {
        // This Notification has been superseded by another
    }
    else if ( LocalNotificationManager::GetNotificationLevel( notification.ID ) != NotificationData::NotificationLevel::Alarm )
    {
        // This Notification is not an Alarm
    }
    else
    {
        // It must be an alarm
        isActiveAlarm = true;
    }

    return isActiveAlarm;
}

bool ActiveAlarmListScreen::NotificationIsPresentIn( Notification& notification, List<Notification>& notificationList )
{
    return ( notificationList.IndexOf( notification ) != notificationList.NotFound );
}

bool ActiveAlarmListScreen::NotificationIsNoLongerPresent( Notification& notification )
{
    // Check all the lists for the notification
    bool presentInPrimary = NotificationIsPresentIn( notification, LocalNotificationController::PrimaryNotifications() );
    // Only check secondary if they're being monitored
    bool presentInSecondary = ( LocalNotificationController::SecondaryNotificationsDelayExpired() &&
                                NotificationIsPresentIn( notification, LocalNotificationController::SecondaryNotifications() ) );

    bool presentInAllLocalNotifications = NotificationIsPresentIn( notification, _allLocalNotifications );

    // Is the notification in local list but not in controller lists?
    return ( !presentInPrimary && !presentInSecondary && presentInAllLocalNotifications );
}

void ActiveAlarmListScreen::SanitiseAllLocalNotificationsList()
{
    uint32_t allLocalNotificationsCount = _allLocalNotifications.Count();

    for ( uint32_t i = 0; i < allLocalNotificationsCount; i++ )
    {
        Notification* pitem = _allLocalNotifications.Item( i );
        // If the Notification has been removed from the Primary or Secondary Notifications it should be removed
        if ( pitem != nullptr && NotificationIsNoLongerPresent( *pitem ) )
        {
            _allLocalNotifications.Remove( *pitem );
        }
    }
}
