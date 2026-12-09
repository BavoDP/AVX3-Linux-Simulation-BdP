/// Console Notification Manager
///
/// Maintains the NotificationScheduler for the SDUConsole Node, and listens
/// to the SDUDisplay (via the system model) for updates on what notification it is indicating.
/// When the SDUDisplay is present the sounder and AlarmAckOrSilence button will follow the SDUDisplay.
/// When it is missing the NotificationScheduler will be used to determine which notification to indicate.
///
/// @file ConsoleNotificationManager.h
/// @date 05/12/2016
///

#pragma once

//Includes
#include "NotificationScheduler.h"
#include "SounderNotificationDatabase.h"
#include "OperatingConditionManager.h"

#include "AVX3SystemModel/Layout/NotificationIndicator.h"
#include "AVX3SystemModel/Layout/RemoteController.h"
#include "AVX3SystemModel/Layout/RemoteNotificationController.h"

#include "HJTypes/Types.h"

#include "AVX3Protocol/Protocol.h"
#include "ISO11783Protocol/Protocol.h"
#include "HJNetworkComms/NetworkPort.h"
#include "HamRTime/Timing/ExpiryTimer.h"

namespace AVX3
{
class ConsoleNotificationManager
{
public:

    /// Initialise this NotificationManager
    ///
    static void Init();

    /// Get the highest active level of the Notifications in the RemoteNotificationList
    ///
    static NotificationData::NotificationLevel HighestActiveLevel();

    /// @attribute Handler(IndicatedNotificationUpdated, Function)
    static void HandleIndicatedNotificationUpdated( HamJet::Models::SystemModels::AVX3::NotificationIndicator& notificationIndicator,
                                                    const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Tick this manager.
    /// Ticks the scheduler. If the DisplaySource is not available, action any changes.
    /// If we just lost the DisplaySource, switch to whatever it's doing now.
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

    /// Handle when the In-Control Control Set is updated
    ///
    /// @attribute Handler(InControlSetUpdated, Function)
    ///
    static void HandleInControlSetUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                           const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(LeaderFound, Function)
    ///
    static void HandleLeaderFound();

    /// @attribute Handler(LeaderMissing, Function)
    ///
    static void HandleLeaderMissing();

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

    /// When the Display goes missing, this NotificationManager will switch to its own internal
    /// scheduler, rather than relying on the Display's reported IndicatedNotification.
    ///
    static bool DisplayIsMissing() { return _displayIsMissing; }

private:

    // Private constructor/destructor as this is a static class
    ConsoleNotificationManager() = delete;
    ~ConsoleNotificationManager() = delete;

    static bool NotificationIndicatorSourcesAvailable( HamJet::Models::SystemModels::AVX3::NotificationIndicator& notificationIndicator );

    /// Send the Acknowledgement message for the given Notification
    /// If given nullptr, it will send NotificationID::None
    ///
    static void SendAcknowledgement( const ScheduledNotification* pnotification );

    /// Update the Alarm Lamp with the HighestActiveLevel
    ///
    static void UpdateAlarmLamp();

    static void SetIndicatedNotification( const NotificationData* pnotification );

    // We need to wait a few seconds before claiming the Display is missing both to give the Display a chance to boot up on initial
    // power on, and for the Console to have a chance of seeing it in the case where it resets.
    // 7 seconds as the Display *should* be up within 5, with 2 seconds for it to send a Heartbeat and the Status message.
    // If it's not we'll still get the Fault, but no Alarm will be displayed as there is a 20s mask on Secondary Alarms.
    // This has a side effect of the Sounder not sounding for 7 seconds for Primary Alarms, if the Display doesn't power on.
    // It will also mask the initial Throttle Shutdown sound on power on, unless it lasts long enough to be actually displayed.
    // Verified with Systems.
    static constexpr uint32_t _DisplayStartupGraceTime = 7000;
    static HamJet::RTE::Timing::ExpiryTimer _displayStartupGraceTimer;
    static bool _displayIsMissing;

    static bool _inControl;

    static SounderNotificationDatabase _notificationDatabase;
    static NotificationScheduler _scheduler;
    static uint_fast8_t _lastSequenceNumber;

    static NotificationData::NotificationLevel _highestActiveLevel;
    static bool _sendingAcknowledgements;
    static bool _sendingFirstAcknowledgement;

    // We need to have lost our leader without finding a new one for 2.5 seconds before raising the Alarm
    static const uint32_t _LeaderLostExpiryTime = 2500;
    static HamJet::RTE::Timing::ExpiryTimer _leaderLostTimer;
};

}
