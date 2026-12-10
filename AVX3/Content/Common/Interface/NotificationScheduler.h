/// Class to handle adding, ticking and expiring a list of Notifications,
/// while exposing the one Notification that should be indicated.

#pragma once

// Includes
#include <stdint.h>
#include "NotificationDatabase.h"
#include "Notification.h"
#include "ScheduledNotification.h"
#include "AVX3Types/Types.h"
#include "HamRTime/Collections/List.h"
#include "AVX3SystemModel/Layout/Source/ListSource.h"

// Defines

// Types

namespace AVX3
{
class NotificationScheduler
{
public:
    /// Create the NotificationScheduler with the database of Notifications it will use, and the period it will be Ticked at.
    ///
    explicit NotificationScheduler( NotificationDatabase& database, bool notificationTimeoutIsEnabled = false, uint32_t period = 50 );

    /// Tick to expire Notifications and select the one to indicate.
    /// Tick period only determines resolution, not expiry rate.
    /// Returns true if the IndicatedNotification changed, false otherwise
    ///
    bool Tick();

    /// Get a pointer to the the Notification Data to indicate
    /// Will be nullptr if no Notification is to be indicated
    ///
    const NotificationData* IndicatedNotification() const;

    /// Get the number of currently scheduled Notifications with a Display Level of Alarm.
    /// This means it does not include Silenced, Acknowledged or Expired Alarms.
    ///
    uint32_t ScheduledAlarmCount() const;

    /// Get a pointer to the the Scheduled Notification currently indicated
    /// Will be nullptr if no Notification is to be indicated
    ///
    const ScheduledNotification* IndicatedScheduledNotification() const { return _pindicatedNotification; }

    /// Get a pointer to the the Next Notification Data to Silence.
    /// Will be nullptr if no more Notifications are waiting to be Acknowledged.
    /// If start is true, it will start from the beginning again.
    ///
    const ScheduledNotification* NextSilencedNotification( bool start );

    /// Get the SubCode for the Indicated Notification
    ///
    HamJet::Models::SystemModels::AVX3::NotificationSubCode IndicatedNotificationSubCode() const;

    /// Update a Notification from a NotificationListItem
    /// If the Notification isn't already on the List of currently active Notifications, it will be added.
    /// If the status of an existing Notification is updated, it will be updated in place.
    /// This Update will have no effect on the IndicatedNotification until the next Tick.
    ///
    void UpdateNotification( HamJet::Models::SystemModels::AVX3::NotificationListItem& item );

    /// Update a Notification from a NotificationController::Notification
    /// If the Notification isn't already on the List of currently active Notifications, it will be added.
    /// If the status of an existing Notification is updated, it will be updated in place.
    /// This Update will have no effect on the IndicatedNotification until the next Tick.
    ///
    void UpdateNotification( Notification& item );

    /// Silence the currently indicated Notification.
    /// Will have no effect if the currently indicated Notification cannot be Silenced.
    ///
    void SilenceIndicatedNotification();

    /// Reactivate all Notifications that have been Silenced but not Acknowledged.
    /// This should be called when Control is transferred to this Operating Position.
    /// Reactivated Notifications will not be displayed until the next Tick.
    ///
    void ReactivateAllSilencedNotifications();

    /// When the Leader is lost we need to remove all Notifications and add the special "DisplayLeaderLost" Alarm.
    /// While the Leader is lost UpdateNotification will NOT have any effect.
    ///
    void HandleNotificationSourceLost();

    /// When the Leader is found after being lost we need to remove the special "DisplayLeaderLost" Alarm.
    /// Once the Leader if found UpdateNotification will begin working again.
    ///
    void HandleNotificationSourceFound();

    /// When we leave Operational we need to remove all notifications.
    ///
    void HandleLeftOperational();

    /// Set/Reset the scheduler to inhibit
    /// When inhibit is true, it removes all active notifications, _pindicatedNotification will be nulled in next tick
    /// and prevents update of _activeNotifications.
    ///
    void Inhibit( bool inhibit );

private:

    /// Remove all active notifications from the activeNotififcations list
    void RemoveAllActiveNotifications();

    /// Find the new Notification that should be displayed from
    /// the _activeNotifications List.
    ///
    ScheduledNotification* FindNotificationToDisplay();

    /// Find the Notification with the given id and subCode
    /// Returns nullptr if the Notification wasn't found
    ///
    ScheduledNotification* FindNotification( HamJet::Types::AVX3Types::NotificationID id,
                                             HamJet::Models::SystemModels::AVX3::NotificationSubCode subCode ) const;

    NotificationDatabase& _database;
    ScheduledNotification* _pindicatedNotification;

    // We can only support a fixed number of concurrent notifications
    static const uint32_t _MaximumNotificationCount = 120;
    // The same scheduler is used for both Local and Remote Systems
    static_assert( _MaximumNotificationCount >= MaximumNotificationCountPerLocalSystem );
    static_assert( _MaximumNotificationCount >= MaximumNotificationCountPerRemoteSystem );
    ScheduledNotification _notifications[_MaximumNotificationCount];

    // Hold two lists of pointers to the _notifications array, and move pointers between them
    // whenever notifications are added or expire:
    HamJet::RTE::Collections::FixedSizeList<ScheduledNotification*, _MaximumNotificationCount> _freeNotifications;
    HamJet::RTE::Collections::FixedSizeList<ScheduledNotification*, _MaximumNotificationCount> _activeNotifications;

    bool _leaderPresent;
    bool _inhibit;
    uint32_t _silencedNotificationIndex;

    // We need to keep track of whether there is a new Notification waiting,
    // as an old Notification can still be the "newest" when the actual newest
    // is removed from the list
    bool _newNotificationIsWaiting;
    // We also need to keep track of whether it's the one we're currently showing,
    // so that we keep showing it past the first tick!
    ScheduledNotification* _platchedNewNotification;

    const uint32_t _TickPeriod;

    const bool _NotificationTimeoutIsEnabled;

    /// Signal an added Notification
    /// Note this reference is only guaranteed to be good within the scope of this function.
    /// Don't hold on to it.
    /// @attribute Trigger(NotificationAdded, Function)
    ///
    void NotificationAdded( const ScheduledNotification& notification );

    /// Signal a Notification has been Healed
    /// Note this reference is only guaranteed to be good within the scope of this function.
    /// Don't hold on to it.
    /// @attribute Trigger(NotificationHealed, Function)
    ///
    void NotificationHealed( const ScheduledNotification& notification );

    /// Signal a Notification has been Acknowledged
    /// Note this reference is only guaranteed to be good within the scope of this function.
    /// Don't hold on to it.
    /// @attribute Trigger(NotificationAcknowledged, Function)
    ///
    void NotificationAcknowledged( const ScheduledNotification& notification );

    /// Signal a Notification has been Superseded
    /// Note this reference is only guaranteed to be good within the scope of this function.
    /// Don't hold on to it.
    /// @attribute Trigger(NotificationSuperseded, Function)
    ///
    void NotificationSuperseded( const ScheduledNotification& notification );

    /// Signal a Notification has been Retriggered
    /// Note this reference is only guaranteed to be good within the scope of this function.
    /// Don't hold on to it.
    /// @attribute Trigger(NotificationRetriggered, Function)
    ///
    void NotificationRetriggered( const ScheduledNotification& notification );

    /// Signal a Notification has been Silenced
    /// Note this reference is only guaranteed to be good within the scope of this function.
    /// Don't hold on to it.
    /// @attribute Trigger(NotificationSilenced, Function)
    ///
    void NotificationSilenced( const ScheduledNotification& notification );

    /// Signal a Notification has been Reactivated
    /// Note this reference is only guaranteed to be good within the scope of this function.
    /// Don't hold on to it.
    /// @attribute Trigger(NotificationReactivated, Function)
    ///
    void NotificationReactivated( const ScheduledNotification& notification );

};
}
