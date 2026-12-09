/// A Database of Notification Data for generating text Summaries.
///
///

#pragma once

#include "NotificationDatabase.h"
#include "SummaryNotificationData.h"

namespace AVX3
{
class SummaryNotificationDatabase : public NotificationDatabase
{
public:
    SummaryNotificationDatabase()
    {
        // Populate the default Notification for future calls to our own GetNotification with the AlarmUnknownNotification data
        _punknownNotification = static_cast<SummaryNotificationData*>( GetNotificationFromDatabase( _notifications, nullptr,
                                                                       HamJet::Types::AVX3Types::NotificationID::AlarmUnknownNotification ) );
    }

    /// @see NotificationDatabase::GetNotification
    ///
    NotificationData* GetNotification( HamJet::Types::AVX3Types::NotificationID id )
    {
        return GetNotificationFromDatabase( _notifications, _punknownNotification, id );
    }

private:
    static SummaryNotificationData* _punknownNotification;
    static SummaryNotificationData _notifications[NotificationCount];

};

}