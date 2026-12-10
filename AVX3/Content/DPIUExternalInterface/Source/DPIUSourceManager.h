/// The DPIU Source Manager
///
/// Manages the routing of received CAN messages to the Source Owners to update the Sources
/// in the DPIUExternalInterface System Model.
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
    class DPIUSourceManager
    {
    public:
        /// Message Handlers:

        /// Handle PropulsionLineStatus parameter group messages (from PCU/CCU).
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionLineStatus)
        ///
        static void Handle( const HamJet::Protocols::AVX3Protocol::PropulsionLineStatus& message,
                            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle DirectPropulsionControlFeedback parameter group messages (from PCU/CCU).
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNDirectPropulsionControlFeedback)
        ///
        static void Handle( const HamJet::Protocols::AVX3Protocol::DirectPropulsionControlFeedback& message,
                            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle PropulsionControlSync parameter group messages.
        /// Used to keep the ControlSyncClient in step with the rest of the system.
        /// Sync Triggers are not used in the DPIU just yet - but watch this space...
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionControlSync)
        ///
        static void Handle( const HamJet::Protocols::AVX3Protocol::PropulsionControlSync& message,
                            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

    private:

    };

}
// namespace AVX3
