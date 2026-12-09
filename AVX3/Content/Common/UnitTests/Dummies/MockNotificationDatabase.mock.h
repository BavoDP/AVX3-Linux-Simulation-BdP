/// A Database of Mock Notification Data. This just uses the base NotificationData.
///

#pragma once

#include <stdint.h>
#include "NotificationDatabase.h"
#include "NotificationData.h"

namespace AVX3
{
    class MockNotificationDatabase : public NotificationDatabase
    {
    public:
        MockNotificationDatabase()
        {
            // Populate the default Notification for future calls to our own GetNotification with the AlarmUnknownNotification data
            _punknownNotification = GetNotificationFromDatabase( _notifications, nullptr,
                                                                 HamJet::Types::AVX3Types::NotificationID::AlarmUnknownNotification );
        }

        /// @see NotificationDatabase::GetNotification
        ///
        NotificationData* GetNotification( HamJet::Types::AVX3Types::NotificationID id ) override
        {
            return GetNotificationFromDatabase( _notifications, _punknownNotification, id );
        }

    private:
        static NotificationData* _punknownNotification;
        static NotificationData _notifications[NotificationCount];
    };

}
