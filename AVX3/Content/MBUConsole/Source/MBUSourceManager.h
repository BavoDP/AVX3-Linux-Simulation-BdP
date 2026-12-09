/// The MBU Source Manager
///
/// Manages the routing of received CAN messages to the Source Owners to update the Sources
/// in the MBUConsole System Model.
///
/// PENDING:(WLF:) This is now pretty thin - can it be incorporated into the XxxModelManager???
///

#pragma once

// Includes
#include "ISO11783Protocol/Protocol.h"
#include "AVX3Protocol/Protocol.h"

#include "HJNetworkComms/NetworkPort.h"

#include "AVX3SystemModel/Layout/Source/ListSourceItems.h"


namespace AVX3
{
    class MBUSourceManager
    {
    public:
        /// Message Handlers:

        /// Handle ControlSync parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNControlSync)
        ///
        static void HandleControlSyncMessage( const HamJet::Protocols::AVX3Protocol::ControlSync& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle AreaIllumination parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNAreaIllumination)
        ///
        static void HandleAreaIlluminationMessage( const HamJet::Protocols::AVX3Protocol::AreaIllumination& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle RemoteAvailabilityIndication parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNRemoteAvailabilityIndication)
        ///
        static void HandleRemoteAvailabilityIndicationMessage( const HamJet::Protocols::AVX3Protocol::RemoteAvailabilityIndication& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Notification parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNNotification)
        ///
        static void HandleNotificationMessage( const HamJet::Protocols::AVX3Protocol::Notification& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );


        /// Handle LeadershipStatus parameter group messages.
        /// Used to disable sources from VCUs that aren't Active/Standdown and aren't sending source messages
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNLeadershipStatus)
        ///
        static void HandleLeadershipStatusMessage( const HamJet::Protocols::AVX3Protocol::LeadershipStatus& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

    private:
        static bool NotificationIsRelevant( HamJet::Types::AVX3Types::NotificationID id,
                                            HamJet::Models::SystemModels::AVX3::NotificationSubCode subCode );

    };

}
