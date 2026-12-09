/// Static class to manage the ActiveAlarmListScreen of the LCU.
///

#pragma once

// Includes
#include "GUI/Widgets.h"
#include "GUI/SingleStringItemListScreen.h"
#include "GUI/LocalSystemFaultTrackerConfiguration.h"
#include "LocalNotificationController.h"


// Types

namespace AVX3
{
    static constexpr uint32_t ActiveAlarmListScreenCapacity = MaximumNotificationCountPerLocalSystem;

    class ActiveAlarmListScreen : public SingleStringItemListScreen
    {
    public:
        ActiveAlarmListScreen() = delete;
        explicit ActiveAlarmListScreen( const char* ptitle );

        void Populate() override;

    private:
        // item buffer passed into the ListScreen base class for its storage
        HamJet::RTE::Collections::FixedSizeArray<TextBuffer, ActiveAlarmListScreenCapacity> _itemBuffer;

        // Checks if a notification is in our local list of notifications
        static bool NotificationIsPresentIn( Notification& notification, HamJet::RTE::Collections::List<Notification>& notificationList );

        // Checks if a notification is still in our local list of notifications but gone from the controller's notification lists
        static bool NotificationIsNoLongerPresent( Notification& notification );

        // Removes all notifications that is still in our local list of notifications but gone from the controller's notification lists
        static void SanitiseAllLocalNotificationsList();

        // Rebuilds our local list of notifications from the controller's notification lists
        static void RefreshAllLocalNotificationsList();

        // Determines if a notification is an active alarm
        static bool ActiveNotificationIsAlarm( Notification& notification );
    };

}
// namespace AVX3
