/// The ESIUControlInterface Source Manager
///
/// Manages the routing of received CAN messages to the Source Owners to update the Sources
/// in the ESIUControlInterfaceExternalInterface System Model.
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
    class ESIUControlInterfaceSourceManager
    {
    public:
        /// Message Handlers:

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionControlResponse)
        static void HandlePropulsionControlResponseMessage( const HamJet::Protocols::AVX3Protocol::PropulsionControlResponse& message,
                                                            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Propulsion Indication Feedback parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNElectricMachineOutput)
        ///
        static void HandleElectricMachineOutputMessage( const HamJet::Protocols::AVX3Protocol::ElectricMachineOutput& message,
                                                        HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                        HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNHybridModeLimits)
        static void HandleHybridModeLimits( const HamJet::Protocols::AVX3Protocol::HybridModeLimits& message,
                                            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPowertrainLimits)
        static void HandlePowertrainLimits( const HamJet::Protocols::AVX3Protocol::PowertrainLimits& message,
                                            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Control Sync parameter group messages.
        ///
        /// Used to keep the ControlSyncClient in step with the rest of the system.
        /// For the ESIU, this triggers sending of Feedback messages at the right time WHEN ON A VESSEL BUS.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNControlSync)
        ///
        static void HandleControlSyncMessage( const HamJet::Protocols::AVX3Protocol::ControlSync& message,
                                              HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                              HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle PropulsionControlSync parameter group messages.
        ///
        /// Used to keep the ControlSyncClient in step with the rest of the system.
        /// For the ESIU, this triggers sending of Feedback messages at the right time WHEN ON A PROPULSION-LINE BUS.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionControlSync)
        ///
        static void Handle( const HamJet::Protocols::AVX3Protocol::PropulsionControlSync& message,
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

        /// Handle ElectricalSystemErrorPage parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNElectricalSystemErrorPage)
        ///
        static void HandleElectricalSystemErrorPageMessage( const HamJet::Protocols::AVX3Protocol::ElectricalSystemErrorPage& message,
                                                            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle RemoteElectricalSystemDemand parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNRemoteElectricalSystemDemand)
        ///
        static void HandleRemoteElectricalSystemDemand( const HamJet::Protocols::AVX3Protocol::RemoteElectricalSystemDemand& message,
                                                        HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                        HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle ElectricalSystemOperation parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNElectricalSystemOperation)
        ///
        static void HandleElectricalSystemOperation( const HamJet::Protocols::AVX3Protocol::ElectricalSystemOperation& message,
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

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionLineStatus)
        ///
        static void HandlePropulsionLineStatus( const HamJet::Protocols::AVX3Protocol::PropulsionLineStatus& message,
                                                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionIndicationFeedback)
        ///
        static void HandlePropulsionIndicationFeedbackMessage( const HamJet::Protocols::AVX3Protocol::PropulsionIndicationFeedback& message,
                                                               HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                               HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

    };

}
