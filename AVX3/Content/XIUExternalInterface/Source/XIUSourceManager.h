/// The XIU Source Manager
///
/// Manages the routing of received CAN messages to the Source Owners to update the Sources
/// in the XIUExternalInterface System Model.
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
    class XIUSourceManager
    {
    public:
        /// Message Handlers:

        /// Handle Propulsion Indication Feedback parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionIndicationFeedback)
        ///
        static void HandlePropulsionIndicationFeedbackMessage( const HamJet::Protocols::AVX3Protocol::PropulsionIndicationFeedback& message,
                                                               HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                               HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Propulsion Control Feedback parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionControlFeedback)
        ///
        static void HandlePropulsionControlFeedbackMessage( const HamJet::Protocols::AVX3Protocol::PropulsionControlFeedback& message,
                                                            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Propulsion Vector Control Feedback parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionVectorControlFeedback)
        ///
        static void HandlePropulsionVectorControlFeedbackMessage( const HamJet::Protocols::AVX3Protocol::PropulsionVectorControlFeedback& message,
                                                                  HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                                  HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle PropulsionLineOutput parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNLinearPropulsionLineOutput)
        ///
        static void HandlePropulsionLineOutputMessage( const HamJet::Protocols::AVX3Protocol::LinearPropulsionLineOutput& message,
                                                       HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                       HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Control Sync parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNControlSync)
        ///
        static void HandleControlSyncMessage( const HamJet::Protocols::AVX3Protocol::ControlSync& message,
                                              HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                              HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Propulsion Line Status parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionLineStatus)
        ///
        static void HandlePropulsionLineStatusMessage( const HamJet::Protocols::AVX3Protocol::PropulsionLineStatus& message,
                                                       HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                       HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Jet Status parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNJetOilStatus)
        ///
        static void HandleJetOilStatusMessage( const HamJet::Protocols::AVX3Protocol::JetOilStatus& message,
                                               HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                               HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Supply Status parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNSupplyStatus)
        ///
        static void HandleSupplyStatusMessage( const HamJet::Protocols::AVX3Protocol::SupplyStatus& message,
                                               HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                               HamJet::Protocols::ISO11783Protocol::Address sourceAddress );


        /// Handle Leadership Status parameter group messages.
        /// Used to disable sources from VCUs that aren't Active/Standdown and aren't sending source messages
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNLeadershipStatus)
        ///
        static void HandleLeadershipStatusMessage( const HamJet::Protocols::AVX3Protocol::LeadershipStatus& message,
                                                   HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                   HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

    };

}
