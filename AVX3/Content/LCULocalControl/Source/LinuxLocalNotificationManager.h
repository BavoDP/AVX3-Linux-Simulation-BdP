/// Local Notification Manager
///
/// Maintains the NotificationScheduler for the LCULocal Node.
/// It is called by the class in charge of controlling notifications when the Notification List is updated.
///

#pragma once

//Includes
#include "NotificationScheduler.h"
#include "LocalNotificationDatabase.h"
#include "OperatingConditionManager.h"

#include "HJTypes/Types.h"

#include "AVX3Protocol/Protocol.h"
#include "ISO11783Protocol/Protocol.h"
#include "HJNetworkComms/NetworkPort.h"
#include "HamRTime/Timing/ExpiryTimer.h"


namespace AVX3
{
class LocalNotificationManager
{
public:
    using PrevailingNotificationList = HamJet::RTE::Collections::FixedSizeList<Notification, MaximumNotificationCountPerList>;

    /// Initialise this NotificationManager
    ///
    static void Init();

    /// Tick this manager.
    /// Ticks the scheduler and action any changes.
    ///
    /// @attribute Handler(CommandTick, 50)
    ///
    static void Tick();

    /// To be kept aligned with the period in the attribute
    ///
    static constexpr uint32_t TickPeriod = 50;

    /// The number of Alarms in the scheduler, not including Silenced/Acknowledged or Expired Alarms.
    ///
    static uint32_t ScheduledAlarmCount();

    /// Handle when an item in the Local Notification List  is updated
    ///
    static void HandleLocalNotificationListUpdated( const PrevailingNotificationList& prevailingNotifications );

    /// Handle when the user pushes the Alarm Ack/Silence button
    ///
    /// @attribute Handler(AlarmButtonEvent, Function)
    ///
    static void HandleAlarmButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent );

    /// Handler for changes to the operating condition
    ///
    /// @param psignallingSTM  Pointer to the STM calling the trigger
    /// @param previous        The previous state of the STM
    /// @param current         The current state of the STM
    ///
    /// @attribute Handler(OperatingConditionSTMStateChanged, Function)
    ///
    static void HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
        OperatingConditionSTM::State previous, OperatingConditionSTM::State current );

    /// Get the level of a given Notification from this NotificationManager's database
 /// Will be NotificationLevel::None if the id is not present in the database.
 ///
    static NotificationData::NotificationLevel GetNotificationLevel( HamJet::Types::AVX3Types::NotificationID id );

private:

    static const bool _Trace = false;
    // http://hamctl/trac/ticket/6405
    // When the LCU is not active - alarm is automatically muted after 5s.
    // Intention is that the alarm will remain on the LCU, and require a button press to acknowledge.
    // But the user will not be distracted by the sounder.
    static constexpr uint32_t _MaximumUnattendedSounderTicks = ( 5000 / TickPeriod );

    // Private constructor/destructor as this is a static class
    LocalNotificationManager() = delete;
    ~LocalNotificationManager() = delete;

    static void SetIndicatedNotification( const NotificationData* notificationID, HamJet::Models::SystemModels::AVX3::NotificationSubCode subCode );

    static LocalNotificationDatabase _notificationDatabase;
    static NotificationScheduler _scheduler;
    // We need local storage for the Summary text with any Tokens replaced...
    static char _indicatedNotificationText[];
};

}
// namespace AVX3
