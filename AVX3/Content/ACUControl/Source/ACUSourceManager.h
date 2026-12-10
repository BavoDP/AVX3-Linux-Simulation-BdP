/// The ACU Source Manager
///
/// Manages the routing of received CAN messages to the Source Owners to update the Sources
/// in the ACUControl System Model.
///
/// PENDING:(WLF:) This is now pretty thin - can it be incorporated into the XxxModelManager???
///

#pragma once

// Includes
#include "ISO11783Protocol/Protocol.h"
#include "AVX3Protocol/Protocol.h"

#include "HJNetworkComms/NetworkPort.h"


namespace AVX3
{
    class ACUSourceManager
    {
    public:
        /// Handlers:

        /// Handle Control Sync parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNControlSync)
        ///
        static void HandleControlSyncMessage(const HamJet::Protocols::AVX3Protocol::ControlSync& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress);

        /// Handle Control Input parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNControlInput)
        ///
        static void HandleControlInputMessage(const HamJet::Protocols::AVX3Protocol::ControlInput& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress);

        /// Handle VesselVectorControlCapability parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNVesselVectorControlCapability)
        ///
        static void HandleVesselVectorControlCapabilityMessage( HamJet::Protocols::AVX3Protocol::VesselVectorControlCapability& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle StationOverrides parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNStationOverrides)
        ///
        static void HandleStationOverridesMessage( const HamJet::Protocols::AVX3Protocol::StationOverrides& message,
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

    };

}
// namespace AVX3
