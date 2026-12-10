/// Backup Notification Controller
///
/// Backup notifications are solely derived from Backup,
/// Propulsion Line and Local Errors from the same Location.
/// The notification list is not announced in any way (i.e. not
/// communicated on the bus).
///
/// @file   BackupNotificationController.h
/// @date   23/01/2017
///

#pragma once

// Includes
#include <stdint.h>

#include "NotificationController.h"

#include "HamRTime/Patterns/Highlander.h"


// Defines & Macros

// Types

namespace AVX3
{
    class BackupNotificationController : public NotificationController, HamJet::RTE::Patterns::Highlander<BackupNotificationController>
    {
    public:
        BackupNotificationController();

        static bool HasActiveNotification();

        /// @attribute Handler(CommandTick, 50)
        ///
        static void Poll();

    private:

        MapBasedNotificationList _notifications;

        bool Update() override;
        bool Announce(bool changed) override;

        // see BackupNotificationControllerData.cpp
        static const NotificationMapItem _NotificationMap[];
        static const uint_fast8_t _NotificationMapCount;

    };

}
