/// A contract between the NotificationController and the NotificationScheduler.
///
/// Holds the required timing inter-dependencies in a central place.
///
/// @file   NotificationContract.h
/// @date   13/02/2017
///

#pragma once

#include <stdint.h>

namespace AVX3 {
namespace NotificationContract
{
    // All times are in ms

    // The Notifications in the NotificationScheduler must not Expire later than these times.
    // Notifications may Expire earlier than this if the scheduler deems it necessary.
    // If a Notification Expires later than these times, the NotificationScheduler will be allowing the
    // NotificationController to determine the Expiry Time, which is an abdication of duty!
    static const uint32_t ConfirmationExpiryTime = 5000;
    static const uint32_t GuidanceExpiryTime = 30000;
    static const uint32_t WarningExpiryTime = 5000;
    // Unfortunately the RemoteActionMonitor needs to know the minimum display time so that it knows
    // how long to stagger warnings and corresponding guidances
    static const uint32_t MinimumDisplayTime = 3000;
    // Note: Alarms never Expire

    // The NotificationController must not send a Notification for less than these Minimum times,
    // unless the Notification has been Healed or Superseded. It may send for as long as it likes
    // after these Minimum times.
    // If a Notification is sent for less than this time, the NotificationController will be determining
    // the Notification Expiry Time, which isn't its job!
    // The ExtraSendTime is to allow some wiggle room for comms failures, and timing differences between the nodes
    static const uint32_t ExtraSendTime = 5000;
    static const uint32_t MinimumGuidanceSendTime = GuidanceExpiryTime + ExtraSendTime;
    static const uint32_t MinimumWarningSendTime = WarningExpiryTime + ExtraSendTime;
    // No ExtraSendTime for confirmations because while they're being sent we re-trigger the guidance not the warning,
    // and the extra send time makes a period where we would re-triger the guidance instead of the warning. They're sent for long enough anyway.
    static const uint32_t MinimumConfirmationSendTime = ConfirmationExpiryTime;
    // How long to wait between a Warning and it's corresponding dynamic guidance. Needs to be longer than the stagger time,
    // plus a bit of overhead to avoid it coming up before the warning has had it's minimum display time
    // Number defined by AL
    static const uint32_t DynamicGuidanceStaggerTime = 4000;
    // Note: there is no MinimumAlarmSendTime, it must send the Alarms until they are Healed and Acknowledged, or Superseded.

    // For the above comments to be true, these static asserts must hold
    static_assert( MinimumConfirmationSendTime >= ConfirmationExpiryTime,
        "The Confirmation will stop being sent before it will Expire, therefore the NotificationController is determining the display time." );

    static_assert( MinimumGuidanceSendTime >= GuidanceExpiryTime,
        "The Guidance will stop being sent before it will Expire, therefore the NotificationController is determining the display time." );

    static_assert( MinimumWarningSendTime >= WarningExpiryTime,
        "The Warning will stop being sent before it will Expire, therefore the NotificationController is determining the display time." );

    static_assert( DynamicGuidanceStaggerTime >= MinimumDisplayTime,
        "The Dynamic Guidance is being sent beofre the Warning had its minimum display time so will be shown twice." );

}
}
