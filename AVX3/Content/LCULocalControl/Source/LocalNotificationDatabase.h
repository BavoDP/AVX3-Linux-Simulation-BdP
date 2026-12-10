/// A Database of Local Notification Data.
///
/// @file LocalNotificationDatabase.h
/// @date 18/01/2019
///

#ifndef __LOCALNOTIFICATIONDATABASE__
#define __LOCALNOTIFICATIONDATABASE__

#include "NotificationDatabase.h"
#include "NotificationData.h"

namespace AVX3
{
class LocalNotificationDatabase : public NotificationDatabase
{
public:
    LocalNotificationDatabase()
    {
        // Populate the default Notification for future calls to our own GetNotification with the AlarmUnknownNotification data
        _punknownNotification = GetNotificationFromDatabase( _notifications, nullptr,
            HamJet::Types::AVX3Types::NotificationID::AlarmUnknownNotification );
    }

    /// @see NotificationDatabase::GetNotification
    ///
    NotificationData* GetNotification( HamJet::Types::AVX3Types::NotificationID id )
    {
        return GetNotificationFromDatabase( _notifications, _punknownNotification, id );
    }

private:
    static NotificationData* _punknownNotification;
    static NotificationData _notifications[NotificationCount];

};

} // namespace AVX3

#endif //__LOCALNOTIFICATIONDATABASE__
