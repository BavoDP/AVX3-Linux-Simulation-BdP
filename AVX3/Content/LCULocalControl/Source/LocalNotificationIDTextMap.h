/// A Mapping of Local Notification IDs to their respective display texts.
///

#pragma once

#include "AVX3Types/Types.h"
#include "HamRTime/Collections/StaticMap.h"

namespace AVX3
{
    class LocalNotificationIDTextMap
    {
    public:
        static const char* GetLocalNotificationIDText( HamJet::Types::AVX3Types::NotificationID notificationID )
        {
            // Use a fallback for unmapped IDs
            const char* pfallback = ToString( notificationID );
            return *NotificationIDTextMap::Find( _LocalNotificationIDtoTextMap,
                                                 _LocalNotificationIDtoTextMapCount,
                                                 notificationID,
                                                 &pfallback );
        }

    private:
        using NotificationIDTextMap = HamJet::RTE::Collections::StaticMap<HamJet::Types::AVX3Types::NotificationID, const char*>;
        static const NotificationIDTextMap _LocalNotificationIDtoTextMap[];

        static const uint_fast8_t _LocalNotificationIDtoTextMapCount;
    };
}
