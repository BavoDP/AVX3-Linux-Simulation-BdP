/// LCU Local Control Notification Controller
///
/// Local Control notifications are solely derived from Backup,
/// Propulsion Line and Local Errors from the same Location.
/// The notification list is not announced in any way (i.e. not
/// communicated on the bus).
///
/// @file   LocalNotificationController.h
/// @date   19/12/2018
///

#pragma once

// Includes
#include <stdint.h>

#include "NotificationController.h"
#include "OperatingConditionSTM.h"

#include "HamRTime/Patterns/Highlander.h"
#include "HamRTime/Timing/ExpiryTimer.h"

namespace AVX3
{
    class LocalNotificationController : public NotificationController, HamJet::RTE::Patterns::Highlander<LocalNotificationController>
    {
    public:
        LocalNotificationController();

        static bool HasActiveNotification();

        static uint32_t ActiveNotificationCount();

        static bool HasActiveAlarm();

        static bool SecondaryNotificationsDelayExpired()
        {
            return Instance()._secondaryNotifications.StartupDelayExpired();
        }

        static void AcknowledgeNotification( HamJet::Types::AVX3Types::NotificationID id, Notification::SubCodeKeyType subCodeKey );

        // Accumulates the total number of Active Alarms in both PrevailingNotificationLists
        static uint32_t ActiveAlarmCount();

        /// @attribute Handler(CommandTick, 50)
        ///
        static void Poll();

        /// Handle Operating Condition state change
        ///
        /// @attribute Handler(OperatingConditionSTMStateChanged, Function)
        ///
        static void HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                             OperatingConditionSTM::State previous, OperatingConditionSTM::State current );

        static MapBasedNotificationList& PrimaryNotifications() { return Instance()._primaryNotifications; }
        static MapBasedNotificationList& SecondaryNotifications() { return Instance()._secondaryNotifications; }

    private:

        MapBasedNotificationList _primaryNotifications;
        MapBasedNotificationList _secondaryNotifications;
        static_assert( NotificationListCountPerLocalSystem == 2 );

        bool Update() override;
        bool Announce( bool changed ) override;

        // Secondary notifications have a startup delay of 20s.
        static const uint32_t _SecondaryNotificationsStartupDelay = 20000;

        // see LocalNotificationControllerData.cpp
        static const NotificationMapItem _PrimaryNotificationMap[];
        static const uint_fast8_t _PrimaryNotificationMapCount;
        static const NotificationMapItem _SecondaryNotificationMap[];
        static const uint_fast8_t _SecondaryNotificationMapCount;

        static bool _changesToAnnounce;
    };

}