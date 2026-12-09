/// A static class to track active notifications
///
///

#pragma once

// Includes
#include "SummaryNotificationDatabase.h"

#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "HamRTime/Collections/LinkedList.h"
#include "AVX3SystemModel/Layout/RemoteNotificationController.h"

// Defines

// Types

namespace AVX3
{
    class RecorderNotificationTracker
    {
    public:

        struct TimeTrackedNotification
        {

            TimeTrackedNotification() :
                ID( HamJet::Types::AVX3Types::NotificationID::None ),
                SubCode(),
                Active(false), Acknowledged(false),
                LastChangedUnixTime( HamJet::Types::HJTypes::UnixTime::Error ),
                LastChangedCentiSecond( HamJet::Types::HJTypes::CentiSeconds::Error )
            { };

            HamJet::Types::AVX3Types::NotificationID ID;
            HamJet::Models::SystemModels::AVX3::NotificationSubCode SubCode;
            bool Active;
            bool Acknowledged;
            HamJet::Types::HJTypes::UnixTime LastChangedUnixTime;
            HamJet::Types::HJTypes::CentiSeconds LastChangedCentiSecond;
        };

        /// @attribute Handler(NewNodeRecordLoaded, Function)
        ///
        static void HandleNewNodeRecordLoaded();

        /// Gets the next active notification.
        /// Gets the first active notification if no previous is given or reaches the end of the list.
        ///
        /// WARNING! If any other classes keeping a pointer to a TimeTrackedNotification should subscribe
        /// to the TrackedNotificationBeingRemoved trigger to keep the pointer pointing to the correct notification.
        ///
        static const TimeTrackedNotification* NextActiveNotification( const TimeTrackedNotification* pprevious = nullptr );

        /// Gets the previous active notification.
        /// Gets the first active notification if no previous is given.
        /// Gets the last active notification if it reaches the beginning of the list.
        ///
        /// WARNING! If any other classes keeping a pointer to a TimeTrackedNotification should subscribe
        /// to the TrackedNotificationBeingRemoved trigger to keep the pointer pointing to the correct notification.
        ///
        static const TimeTrackedNotification* PreviousActiveNotification( const TimeTrackedNotification* pnotification = nullptr );

        /// Gets the total number of Notifications
        ///
        static uint32_t NotificationCount() { return _trackedNotificationList.Count(); }

        /// Gets the notification summary with resolved sub code
        ///
        static const char* GetNotificationSummary( HamJet::Types::AVX3Types::NotificationID id,
                                                   HamJet::Models::SystemModels::AVX3::NotificationSubCode subCode );

        /// Handle when an item in the RemoteNotificationList is updated
        ///
        /// @attribute Handler(RemoteNotificationListUpdated, Function)
        ///
        static void HandleRemoteNotificationListUpdated(
                                                    HamJet::Models::SystemModels::AVX3::RemoteNotificationController& remoteNotificationController,
                                                    const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle a change in system time
        ///
        /// @attribute Handler(SystemTimeUpdated, Function)
        ///
        static void HandleSystemTimeUpdated();

    private:
        // Deleted constructor and destructor as this is a static class
        RecorderNotificationTracker() = delete;
        ~RecorderNotificationTracker() = delete;

        using TrackedNotificationList = HamJet::RTE::Collections::FixedSizeList<TimeTrackedNotification,
                                        HamJet::Models::SystemModels::AVX3::RemoteNotificationController::NotificationListCapacity>;
        static TrackedNotificationList _trackedNotificationList;

        static SummaryNotificationDatabase _notificationDatabase;

        static bool MatchNotificationIDAndSubCode( const TimeTrackedNotification& item,
                                                   const HamJet::Models::SystemModels::AVX3::NotificationListItem& notification );


        /// Gets the next notification.
        /// Gets the first notification if no previous is given or reaches the end of the list.
        ///
        static const TimeTrackedNotification* NextNotification( const TimeTrackedNotification* pprevious );

        /// Gets the previous notification.
        /// Gets the first notification if no notification is given or reaches the beginning of the list.
        ///
        static const TimeTrackedNotification* PreviousNotification( const TimeTrackedNotification* pnotification );

        /// Notify the change of notification
        ///
        /// @attribute Trigger(TrackedNotificationUpdated, Function)
        ///
        static void TrackedNotificationUpdated( const TimeTrackedNotification& notification );

        /// Notify the change of notification
        ///
        /// @attribute Trigger(TrackedNotificationBeingRemoved, Function)
        ///
        static void TrackedNotificationBeingRemoved( const TimeTrackedNotification& notification );
    };
}
