/// The XCIUControlInterface Source Manager
///
/// Manages the routing of received CAN messages to the Source Owners to update the Sources
/// in the XCIUControlInterfaceExternalInterface System Model.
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
    class XCIUControlInterfaceSourceManager
    {
    public:
        /// Message Handlers:

        /// Handle Jet Feedback parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNLinearJetFeedback)
        ///
        static void HandleJetFeedbackMessage( const HamJet::Protocols::AVX3Protocol::LinearJetFeedback& message,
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

        /// Handle Propulsion Indication Feedback parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionIndicationFeedback)
        ///
        static void HandlePropulsionIndicationFeedbackMessage( const HamJet::Protocols::AVX3Protocol::PropulsionIndicationFeedback& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Linear Propulsion-Line Output parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNLinearPropulsionLineOutput)
        ///
        static void HandlePropulsionLineOutputMessage( const HamJet::Protocols::AVX3Protocol::LinearPropulsionLineOutput& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Powertrain Control Output parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPowertrainOutput)
        ///
        static void Handle( const HamJet::Protocols::AVX3Protocol::PowertrainOutput& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle External Hybrid Output parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNExternalHybridOutput)
        ///
        static void HandleExternalHybridOutputMessage( const HamJet::Protocols::AVX3Protocol::ExternalHybridOutput& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Control Sync parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNControlSync)
        ///
        static void HandleControlSyncMessage( const HamJet::Protocols::AVX3Protocol::ControlSync& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Remote Availability Indication parameter group messages.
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

        /// Handle Autopilot Input parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNAutopilotInput)
        ///
        static void HandleAutopilotInputMessage( const HamJet::Protocols::AVX3Protocol::AutopilotInput& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Autopilot Feedback parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNAutopilotFeedback)
        ///
        static void HandleAutopilotFeedbackMessage( const HamJet::Protocols::AVX3Protocol::AutopilotFeedback& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Advanced Controls Set-point Status parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNAdvancedControlsSetpointStatus)
        ///
        static void HandleAdvancedControlsSetpointStatusMessage( const HamJet::Protocols::AVX3Protocol::AdvancedControlsSetpointStatus& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle GPS Status parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNGPSStatus)
        ///
        static void HandleGPSStatusMessage( const HamJet::Protocols::AVX3Protocol::GPSStatus& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle North East Velocity parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNNorthEastVelocity)
        ///
        static void HandleNorthEastVelocityMessage( const HamJet::Protocols::AVX3Protocol::NorthEastVelocity& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Vessel Velocity Feedback parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNVesselVelocityFeedback)
        ///
        static void HandleVesselVelocityFeedbackMessage( const HamJet::Protocols::AVX3Protocol::VesselVelocityFeedback& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Geographic Coordinates parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNGeographicCoordinates)
        ///
        static void HandleGeographicCoordinatesMessage( const HamJet::Protocols::AVX3Protocol::GeographicCoordinates& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Control Input parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNControlInput)
        ///
        static void HandleControlInputMessage( const HamJet::Protocols::AVX3Protocol::ControlInput& message,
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


        /// Handle Indicated Notification parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNIndicatedNotification)
        ///
        static void HandleIndicatedNotificationMessage( const HamJet::Protocols::AVX3Protocol::IndicatedNotification& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle ElectricalSystemErrorPage parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNElectricalSystemErrorPage)
        ///
        static void HandleElectricalSystemErrorPageMessage( const HamJet::Protocols::AVX3Protocol::ElectricalSystemErrorPage& message,
                                                            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Battery Status parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNEnergyStorageSystemStatus)
        ///
        static void HandleEnergyStorageSystemStatusMessage( const HamJet::Protocols::AVX3Protocol::EnergyStorageSystemStatus& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle PropulsionLineErrorPage parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionLineErrorPage)
        ///
        static void HandlePropulsionLineErrorPageMessage( const HamJet::Protocols::AVX3Protocol::PropulsionLineErrorPage& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

    private:
        static bool NotificationIsRelevant( HamJet::Types::AVX3Types::NotificationID id,
                                            HamJet::Models::SystemModels::AVX3::NotificationSubCode subCode );
    };

}
// namespace AVX3
