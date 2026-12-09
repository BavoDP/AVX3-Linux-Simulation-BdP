/// A single notification which is (or is to be) scheduled for indication/display.
/// Notifications may be one of:
///    - Guidance or Confirmation (Information Notification),
///    - Warning or Alarm (Alert Notification).

#pragma once

// Includes
#include <stdint.h>
#include "HamRTime/Timing/ExpiryTimer.h"
#include "NotificationData.h"
#include "NotificationContract.h"

// Defines & Macros

// Types

namespace AVX3
{
class ScheduledNotification
{
public:
    /// Default constructor as we want to maintain pools of Notifications
    ///
    ScheduledNotification() = default;

    /// Reset all state and start this Notification with the given NotificationData and SubCode
    /// The SubCode will only be applied to the NotificationData when Data is called!
    ///
    void Activate( NotificationData* pnotification,
                   HamJet::Models::SystemModels::AVX3::NotificationSubCode subCode,
                   uint8_t triggerID );

    /// Reset all state and re-start this Notification with the same NotificationData it had before,
    /// without resetting the Age.
    ///
    void Reactivate();

    /// Reset all state and re-start this Notification with the same NotificationData it had before,
    /// resetting the Age and setting to the new TriggerID.
    ///
    void Retrigger( uint8_t triggerID );

    /// Get a pointer to the NotificationData this Notification was last activated with.
    /// This NotificationData will be Processed with the correct SubCode on this call.
    /// Do not hold on to this pointer, take copies of everything you need out of it.
    ///
    NotificationData const* Data() const;

    /// Get the SubCode for this Notification
    ///
    HamJet::Models::SystemModels::AVX3::NotificationSubCode SubCode() const { return _subCode; }

    /// Get the TriggerID this Notification was last triggered with.
    /// Returns UINT8_MAX if this Notification has not been triggered.
    ///
    uint8_t TriggerID() const;

    /// Get the Priority of this Notification according to the NotificationData.
    ///
    NotificationData::NotificationPriority Priority() const;

    /// Is this Notification in a state where it should be Displayed?
    ///
    bool ToDisplay() const;

    /// Is this Notification in a state where it should be Removed?
    ///
    bool ToRemove() const;

    /// Is this Notification Silenced (but not Acknowledged)?
    ///
    bool IsSilenced() const;

    /// Is this Notification an Unsilenced or Unacknowledged Alarm?
    ///
    bool IsScheduledAlarm() const;

    /// Get whether the Notification needs Acknowledgement.
    ///
    bool NeedsAcknowledgement() const;

    /// Get whether the Notification has been Healed
    ///
    bool IsHealed() const;

    /// Get whether this Notification has been shown for at least the minimum display time
    ///
    bool MinimumDisplayTimeMet() const;

    /// Get the age of this Notification (number of times it has been ticked since being Activated/Reactivated).
    /// Stops at (UINT32_MAX / period) rather than wrapping.
    ///
    uint32_t Age() const;

    /// Let this Notification know that it is currently being displayed
    ///
    void Show();

    /// Let this Notification know that it is currently not being displayed
    ///
    void Hide();

    /// Tick this Notification while it is active.
    /// Used to expire the ExpiryTimers
    ///
    void Tick( bool timeoutIsEnabled = false, uint32_t period = 50 );

    /// Heal a Notification.
    /// An Alarm will only expire when it is also Acknowledged, other Notifications will expire when the
    /// MinimumDisplayTime has been met.
    ///
    void Heal();

    /// Silence an Alarm.
    /// A Silenced Alarm will be reactivated when Control is Transferred to this SDU.
    ///
    void Silence();

    /// Acknowledge an Alarm.
    /// An acknowledged Alarm will only expire when it is also healed.
    ///
    void Acknowledge();

    /// Force the Removal of a Notification.
    /// The DisplayLevel will immediately be set to ToRemove and all Timers will be stopped.
    /// No further functions should be called on this Notification.
    ///
    void Remove();

    /// Resets the Last Update timeout timer
    ///
    void Update( bool notificationTimeoutIsEnabled );

private:
    enum class DisplayLevel
    {
        // Notifications with this DisplayLevel will be removed next tick
        ToRemove,
        // Notifications with this DisplayLevel will not be shown again
        Expired,
        Information,
        Warning,
        SilencedAlarm,
        AcknowledgedAlarm,
        Alarm
    };

    /// Start the Notification running with the currently stored NotificationData
    /// May be used to Activate and Reactivate a Notification
    ///
    void Start();

    /// Expire this Notification
    /// Will start the RemovalTimer if required
    ///
    void Expire();

    // Timers (all times in ms)
    // There is a minimum amount of time a notification must be displayed for, in one contiguous block, before it has met the
    // minimum display requirements
    static const uint32_t _MinimumDisplayTime = NotificationContract::MinimumDisplayTime;
    HamJet::RTE::Timing::ExpiryTimer _minimumDisplayTimer;
    // There is a maximum amount of time a notification may be active for before it becomes irrelevant
    // Note there's no AlarmExpiryTime, Notifications with level AlarmAlert do not expire
    static const uint32_t _ConfirmationExpiryTime = NotificationContract::ConfirmationExpiryTime;
    static const uint32_t _GuidanceExpiryTime = NotificationContract::GuidanceExpiryTime;
    static const uint32_t _WarningExpiryTime = NotificationContract::WarningExpiryTime;
    // If a Notification is not currently showing, it will expire this many ms earlier.
    // This is to avoid a Notification that's just about to expire from being flashed on screen.
    static const uint32_t _BackgroundEarlyExpiryTime = 1500;
    static const uint32_t _NoExpiryTime = UINT32_MAX;
    uint32_t _expiryTime;

    // State
    // A pointer to the NotificationData corresponding to the ID this Notification was Activated with
    NotificationData* _pnotification;
    // The subcode the NotificationData was initialised with
    HamJet::Models::SystemModels::AVX3::NotificationSubCode _subCode;
    // The triggerID this Notification was Activated or Reactivated with. Used for re-triggering an already active Notification.
    uint8_t _triggerID;
    // Which DisplayLevel to display
    DisplayLevel _displayLevel;
    // The age of this Notification (in Ticks). Stops short of (_NoExpiryTime / period) rather than wrapping
    uint32_t _age;
    // A bitfield containing the status of this Notification. Used to save space as we want to hold a bunch of these in memory.
    struct StatusBits
    {
        bool IsMinimumDisplayTimeMet : 1;
        bool IsShowing : 1;
        bool IsHealed : 1;
    };

    StatusBits _status;

    // In milliseconds, how long a notification remains active while not being updated
    // Notification will be forcefully removed when the _lastUpdateTimer expires
    // Note that as Notifications are all Updated when a single Notification PG is received,
    // this is in addition to the Source Expiry in the System Model.
    // The cycle time used to be 1s, but was increased to 2s to allow for more Notifications
    static constexpr uint32_t NotificationCycleTime = 2000;
    // The timeout used to be 2s, so apply the same 2x grace as before
    static const uint32_t _LastUpdateTimeout = NotificationCycleTime * 2;
    HamJet::RTE::Timing::ExpiryTimer _lastUpdateTimer;
};

}
