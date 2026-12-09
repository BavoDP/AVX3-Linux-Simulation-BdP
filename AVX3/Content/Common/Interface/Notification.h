/// Basic Notification structure, used in the process of raising notifications
/// See the "ScheduledNotification" which describes a notification ready to be scheduled
/// for display

#pragma once

// Includes
#include <stdint.h>

#include "AVX3SystemModel/Layout/Source/ListSourceItems.h"
#include "AVX3SystemModel/Layout/RemoteNotificationController.h"
#include "AVX3Types/Types.h"

// Defines & Macros

// Types

namespace AVX3
{
    struct Notification
    {
        // Re-alias this locally to save lots of typing (esp. in VCU RemoteActionMonitor)
        using SubCodeKeyType = HamJet::Models::SystemModels::AVX3::NotificationSubCode::Key;

        // Defined in NotificationController.cpp
        static const Notification TooManyNotifications;

        // Default constructor, use the default member initializers for all fields.
        constexpr Notification() { }
        constexpr Notification( HamJet::Types::AVX3Types::NotificationID id,
                                SubCodeKeyType subCodeKey,
                                HamJet::Types::AVX3Types::NotificationState state,
                                HamJet::Types::AVX3Types::NotificationLevel level,
                                bool acknowledgeRequired ) :
            ID( id ),
            SubCodeKey( subCodeKey ),
            State( state ),
            Level( level ),
            AcknowledgeRequired( acknowledgeRequired )
        { }


        HamJet::Types::AVX3Types::NotificationID ID = HamJet::Types::AVX3Types::NotificationID::None;
        SubCodeKeyType SubCodeKey = SubCodeKeyType::None;
        HamJet::Types::AVX3Types::NotificationState State = HamJet::Types::AVX3Types::NotificationState::None;
        HamJet::Types::AVX3Types::NotificationLevel Level = HamJet::Types::AVX3Types::NotificationLevel::Alarm;
        uint8_t Trigger = 0;
        bool Superseded = false;
        bool AcknowledgeRequired = true;
        bool IsLockedInNotificationList = false;
    };

    // MaximumNotificationCount (per List) was set to 20, based on sending ONE from each of the two Lists every 50 ms ControlSync Cycle, and repeating every second.
    // The result in practice was a maximum Notification Count (per System, regardless of which type) of 40.
    // Although the ControlSync is now every 100 ms, the RemoteNotificationController still polls and sends every 50 ms
    // We have now changed the number of Lists for the Remote Notification Controller to 3 (Primary/Secondary/Generated), and boosted the count per List to 40, therefore:
    constexpr uint_fast8_t MaximumNotificationCountPerList = 40;
    constexpr uint_fast8_t NotificationListCountPerLocalSystem = 2;
    constexpr uint_fast8_t NotificationListCountPerRemoteSystem = 3;
    // Backup has only a single NotificationList, but it doesn't announce any Notifications at all: the LED is either on or off.
    constexpr uint_fast8_t MaximumNotificationCountPerLocalSystem = MaximumNotificationCountPerList * NotificationListCountPerLocalSystem;
    constexpr uint_fast8_t MaximumNotificationCountPerRemoteSystem = MaximumNotificationCountPerList * NotificationListCountPerRemoteSystem;

    static_assert( MaximumNotificationCountPerRemoteSystem <= HamJet::Models::SystemModels::AVX3::RemoteNotificationController::NotificationListCapacity,
                   "This implementation of Notifications exceeds the capacity of the System Model" );
}