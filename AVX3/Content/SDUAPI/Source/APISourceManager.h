/// The API Source Manager
///
/// Manages the routing of received CAN messages to the Source Owners to update the Sources
/// in the SDUAPI System Model.
///
/// PENDING:(WLF:) This is now pretty thin - can it be incorporated into the XxxModelManager???
///
/// @file APISourceManager.h
/// @date 18/01/2017
///

#ifndef __APISOURCEMANAGER_H__
#define __APISOURCEMANAGER_H__

// Includes
#include "ISO11783Protocol/Protocol.h"
#include "AVX3Protocol/Protocol.h"

#include "HJNetworkComms/NetworkPort.h"


namespace AVX3
{
    class APISourceManager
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

        /// Handle AutopilotFeedback parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNAutopilotFeedback)
        ///
        static void HandleAutopilotFeedbackMessage( const HamJet::Protocols::AVX3Protocol::AutopilotFeedback& message,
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

} // namespace AVX3

#endif // __APISOURCEMANAGER_H__
