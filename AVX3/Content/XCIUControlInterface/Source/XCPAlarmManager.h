/// Management of System Alarms between the AVX3 System and J1939/ISO11783 Network in an AVX XCP-based System.
///

#pragma once

// Includes
#include "SummaryNotificationDatabase.h"
#include "RateLimitedSender.h"
#include "TrackedAlarm.h"

#include "XCProtocol/Protocol.h"
#include "HJNetworkComms/NetworkService.h"
#include "AVX3SystemModel/Layout/RemoteNotificationController.h"


// Types
namespace AVX3
{
    /// Management of System Alarms between the AVX3 System and J1939/ISO11783 Network in an AVX XCP-based System.
    ///
    class XCPAlarmManager
    {
    public:
        /// Get notified when the System Model has been set-up by an attempt to load a NodeRecord
        ///
        /// @attribute Handler(SystemModelUpdated, Function)
        static void HandleSystemModelUpdated();

        /// Send the next Alarm in the list.
        /// Should cycle through all Alarms in 3 s. So Period is chosen to be 3000 ms / NotificationListCapacity => 25 ms
        ///
        /// @attribute Handler(CommandTick, 25)
        static void TickAlarms();
        static_assert( ( 3000 / HamJet::Models::SystemModels::AVX3::RemoteNotificationController::NotificationListCapacity ) == 25,
                       "Calculation of cycle time no longer matches the comment." );

        /// If a request is in-progress, send the next Alarm Text in the list.
        /// Only 1 Connected-Mode message can be in flight at any one time, so we time this to allow a decent period between them.
        ///
        /// @attribute Handler(CommandTick, 100)
        static void TickAlarmText();

        /// Alarm Acknowledge is a Source - so we need to send it regularly or else suffer the LOSR Alarm!!!
        ///
        /// @attribute Handler(CommandTick, 200)
        static void TickAlarmAcknowledge();


        /// Handle a request for Alarm Text from the External Controller (XCP-side).
        /// NOTE that a single request is directed at an XCP-Node instance, and therefore for the Text of ALL Alarms managed by that instance.
        ///
        /// @param sourceNetwork        Network on which the request was received
        /// @param sourceAddress        Address from which the request was received
        /// @param destinationAddress   Address the Request was directed at (must NOT be 'Global')
        /// @param ack                  Acknowledgement message that can be filled out by the function
        ///
        /// @return     Whether or not to send the Acknowledgement ('true' means 'Send ACK/NACK').
        ///
        /// @attribute Handler(Request, HamJet::Protocols::XCProtocol::PGNumber::PGNAlarmText)
        static bool HandleAlarmTextRequest( HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                            HamJet::Protocols::ISO11783Protocol::Address destinationAddress,
                                            HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack );

        /// Handle a command for Alarm Acknowledgement from the External Controller (XCP-Side).
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::XCProtocol::PGNumber::PGNAlarmAcknowledge)
        static void HandleAlarmAcknowledgeMessage( const HamJet::Protocols::XCProtocol::AlarmAcknowledge& message,
                                                   HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                   HamJet::Protocols::ISO11783Protocol::Address sourceAddress );


        /// Handle when an item in the RemoteNotificationList is updated
        ///
        /// @attribute Handler(RemoteNotificationListUpdated, Function)
        static void HandleRemoteNotificationListUpdated(
                                                    HamJet::Models::SystemModels::AVX3::RemoteNotificationController& remoteNotificationController,
                                                    const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Get a reference to the Notification Database being used by the Alarm Manager
        ///
        static AVX3::NotificationDatabase& NotificationDatabase() { return _notificationDatabase; }

        /// Determine if the notification ID is present on the tracked alarm list
        ///
        /// @return     If the notification is present return True, otherwise False
        ///
        static bool NotificationIsPresent( HamJet::Types::AVX3Types::NotificationID id );

        /// Find a tracked alarm corresponding to the given AlarmReset message
        /// Will return nullptr if the alarm is not found
        ///
        static const TrackedAlarm* FindAlarm( const HamJet::Protocols::XCProtocol::SubSystemReset& resetMessage );

    private:
        // Private constructor as this is a static class
        XCPAlarmManager() = delete;
        ~XCPAlarmManager() = default;

        static constexpr bool _Trace = false;

        static constexpr uint_fast8_t _MaxAlarms = HamJet::Models::SystemModels::AVX3::RemoteNotificationController::NotificationListCapacity;
        using TrackedAlarmList = HamJet::RTE::Collections::FixedSizeList<TrackedAlarm, _MaxAlarms >;

        /// Announce the Alarm on the External Network (XCP-side)
        static void Send( const TrackedAlarm& alarm );
        static bool SendText( const TrackedAlarm& alarm, HamJet::Protocols::ISO11783Protocol::Address source,
                                                         HamJet::Protocols::ISO11783Protocol::Address destination );

        static bool MatchAlarm( const TrackedAlarm& item, const HamJet::Models::SystemModels::AVX3::NotificationListItem& notification );
        static bool MatchAlarm( const TrackedAlarm& item, const HamJet::Protocols::XCProtocol::AlarmAcknowledge& acknowledge );
        static bool MatchAlarm( const TrackedAlarm& item, const HamJet::Protocols::XCProtocol::SubSystemReset& acknowledge );


        static SummaryNotificationDatabase _notificationDatabase;
        static TrackedAlarmList _trackedAlarmList;

        static HamJet::Protocols::ISO11783Protocol::Address _textingSource;
        static HamJet::Protocols::ISO11783Protocol::Address _textDestination;
        static uint8_t _nextAlarmToText;

        // Alarm Acknowledge is a Source - so we need to send it regularly or else suffer the LOSR Alarm!!!
        static RateLimitedSender _acknowledgeSender;
    };
}
// namespace AVX3
