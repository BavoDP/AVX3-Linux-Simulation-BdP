/// A Database of Display Notification Data.
///
#pragma once

#include "NotificationDatabase.h"
#include "DisplayNotificationData.h"

namespace AVX3
{
class DisplayNotificationDatabase : public NotificationDatabase
{
public:
    DisplayNotificationDatabase()
    {
        // Populate the default Notification for future calls to our own GetNotification with the AlarmUnknownNotification data
        _punknownNotification = static_cast<DisplayNotificationData*>( GetNotificationFromDatabase( _notifications, nullptr,
            HamJet::Types::AVX3Types::NotificationID::AlarmUnknownNotification ) );
    }

    /// @see NotificationDatabase::GetNotification
    ///
    NotificationData* GetNotification( HamJet::Types::AVX3Types::NotificationID id )
    {
        return GetNotificationFromDatabase( _notifications, _punknownNotification, id );
    }

private:
    static DisplayNotificationData* _punknownNotification;
    static DisplayNotificationData _notifications[NotificationCount];

};

}
