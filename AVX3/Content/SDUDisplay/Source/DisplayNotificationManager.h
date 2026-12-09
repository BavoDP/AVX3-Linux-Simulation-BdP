/// Display Notification Manager
///
/// Maintains the NotificationScheduler for the SDUDisplay Node.
/// Keeps classes up to date with the current state of Notifications.
/// Sends messages to control the SDUConsole node.
/// Handles source updates from the RemoteNotificationController and the DisplayInputController.
///

#pragma once

// Includes
#include "NotificationScheduler.h"
#include "DisplayNotificationDatabase.h"
#include "OperatingConditionManager.h"

#include "AVX3SystemModel/Layout/RemoteController.h"
#include "AVX3SystemModel/Layout/RemoteNotificationController.h"
#include "HamRTime/Timing/ExpiryTimer.h"


namespace AVX3
{
class DisplayNotificationManager
{
public:
    /// Initialise this NotificationManager
    ///
    static void Init();

    /// Tick this manager
    /// If we're currently sending AlarmAcknowledge messages, send the next one.
    ///
    /// @attribute Handler(CommandTick, 50)
    ///
    static void Tick();

    /// Send Acknowledgement Messages with all of the Silenced Alarms from the Scheduler
    /// One will be sent every Tick until all have been sent.
    ///
    /// @attribute Handler(CommandTick, 1000)
    ///
    static void StartSendingAcknowledgements();

    /// Get a pointer to the Display Notification Data to indicate
    /// Will be nullptr if no Notification is to be indicated
    ///
    static const DisplayNotificationData* IndicatedNotification();

    /// The number of Alarms in the scheduler, not including Silenced/Acknowledged or Expired Alarms.
    ///
    static uint32_t ScheduledAlarmCount();

    /// Get the subcode for the Indicated Notification
    ///
    static HamJet::Models::SystemModels::AVX3::NotificationSubCode IndicatedNotificationSubCode();

    /// Get the highest active level of the Notifications in the RemoteNotificationList
    ///
    static NotificationData::NotificationLevel HighestActiveLevel();

    /// Handle when an item in the RemoteNotificationList is updated
    ///
    /// @attribute Handler(RemoteNotificationListUpdated, Function)
    ///
    static void HandleRemoteNotificationListUpdated( HamJet::Models::SystemModels::AVX3::RemoteNotificationController& remoteNotificationController,
                                                     const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Handle when an item in the RemoteNotificationList is updated
    ///
    /// @attribute Handler(RemoteNotificationLevelUpdated, Function)
    ///
    static void HandleRemoteNotificationLevelUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                      const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Handle when the user pushes the Alarm Ack/Silence button
    ///
    /// @attribute Handler(AlarmButtonEvent, Function)
    ///
    static void HandleAlarmButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent );

    /// Handle when whether or not we're in-control changed
    ///
    /// @attribute Handler(InControlStateChanged, Function)
    ///
    static void HandleInControlStateChanged( bool isInControlNow );

    /// @attribute Handler(LeaderFound, Function)
    ///
    static void HandleLeaderFound();

    /// @attribute Handler(LeaderMissing, Function)
    ///
    static void HandleLeaderMissing();

    /// @attribute Handler(MainAreaInBackupScreen, Function)
    ///
    static void HandleMainAreaInBackupScreen( bool inBackupScreen );

    /// Handler for changes to the operating condition
    ///
    /// @param psignallingSTM  Pointer to the STM calling the trigger
    /// @param previous        Previous state of the STM
    /// @param current         Current state of the STM
    ///
    /// @attribute Handler(OperatingConditionSTMStateChanged, Function)
    ///
    static void HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                         OperatingConditionSTM::State previous, OperatingConditionSTM::State current );

    /// Get the Summary of a given Notification from this NotificationManager's database.
    /// May be empty if no Summary is present in the database for that Notification.
    /// This text should be copied into a local buffer immediately, as this relies on ProcessSubcode,
    /// which will alter all instances of this Notification if called again.
    ///
    static const char* GetNotificationSummary( HamJet::Types::AVX3Types::NotificationID id,
                                               HamJet::Models::SystemModels::AVX3::NotificationSubCode subCode );

    /// Get the level of a given Notification from this NotificationManager's database
    /// Will be NotificationLevel::None if the id is not present in the database.
    ///
    static NotificationData::NotificationLevel GetNotificationLevel( HamJet::Types::AVX3Types::NotificationID id );

private:
    // Private constructor/destructor as this is a static class
    DisplayNotificationManager() = delete;
    ~DisplayNotificationManager() = delete;

    /// Update the ButtonManager based on the current IndicatedNotification state
    ///
    static void UpdateButtons();

    /// Send the Acknowledgement message for the given Notification
    /// If given nullptr, it will send NotificationID::None
    ///
    static void SendAcknowledgement( const ScheduledNotification* pnotification );

    /// Indicated, to any handlers, that the indicated Notification changed
    ///
    /// @attribute Trigger(IndicatedNotificationChanged, Function)
    ///
    static void IndicatedNotificationChanged();

    static DisplayNotificationDatabase _notificationDatabase;
    static NotificationScheduler _scheduler;

    static NotificationData::NotificationLevel _highestActiveLevel;
    static bool _sendingAcknowledgements;
    static bool _sendingFirstAcknowledgement;

    // We need to have lost our leader without finding a new one for 2.5 seconds before raising the Alarm
    static const uint32_t _LeaderLostExpiryTime = 2500;
    static HamJet::RTE::Timing::ExpiryTimer _leaderLostTimer;

};

}
