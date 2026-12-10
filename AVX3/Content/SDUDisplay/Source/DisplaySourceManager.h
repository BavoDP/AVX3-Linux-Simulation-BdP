/// The Display Source Manager
///
/// Manages the routing of received CAN messages to the Source Owners to update the Sources
/// in the SDUDisplay System Model.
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
    class DisplaySourceManager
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

        /// Handle SDUDisplayStatus parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNSDUDisplayStatus)
        ///
        static void HandleSDUDisplayStatusMessage( const HamJet::Protocols::AVX3Protocol::SDUDisplayStatus& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle OperatorHMIButtonInput parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNOperatorHMIButtonInput)
        ///
        static void HandleOperatorHMIButtonInputMessage( const HamJet::Protocols::AVX3Protocol::OperatorHMIButtonInput& message,
                                                     HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                     HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle HybridButtonInput parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNHybridButtonInput)
        static void HandleHybridButtonInputMessage( const HamJet::Protocols::AVX3Protocol::HybridButtonInput& message,
                                                    HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                    HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle ControlInput parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNControlInput)
        ///
        static void HandleControlInputMessage( const HamJet::Protocols::AVX3Protocol::ControlInput& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle PropulsionVectorControlFeedback parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionVectorControlFeedback)
        ///
        static void HandlePropulsionVectorControlFeedbackMessage( const HamJet::Protocols::AVX3Protocol::PropulsionVectorControlFeedback& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle RemotePropulsionDemand parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNRemotePropulsionDemand)
        ///
        static void HandleRemotePropulsionDemandMessage( const HamJet::Protocols::AVX3Protocol::RemotePropulsionDemand& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle RemotePropulsionVectorDemand parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNRemotePropulsionVectorDemand)
        ///
        static void HandleRemotePropulsionVectorDemandMessage( const HamJet::Protocols::AVX3Protocol::RemotePropulsionVectorDemand& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        // PENDING:(WLF:)SDUDisplay is currently using a mixture of Control & Indication Feedback for Steering/Reverse.
        // Can we change to use just "Indication Steering/Reverse Feedback"??? Or even just 'Control'???
        // The Indication Steering/Reverse is ONLY used in the DisplayDiagnosticsMonitor...
        //
        /// Handle PropulsionControlFeedback parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionControlFeedback)
        ///
        static void HandlePropulsionControlFeedbackMessage( const HamJet::Protocols::AVX3Protocol::PropulsionControlFeedback& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Propulsion Indication Feedback parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionIndicationFeedback)
        ///
        static void HandlePropulsionIndicationFeedbackMessage( const HamJet::Protocols::AVX3Protocol::PropulsionIndicationFeedback& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle LinearPropulsionLineOutput parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNLinearPropulsionLineOutput)
        ///
        static void HandlePropulsionLineOutputMessage( const HamJet::Protocols::AVX3Protocol::LinearPropulsionLineOutput& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle PowertrainOutput parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPowertrainOutput)
        ///
        static void Handle( const HamJet::Protocols::AVX3Protocol::PowertrainOutput& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle PropulsionLineStatus parameter group messages.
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

        /// Handle Notification parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNNotification)
        ///
        static void HandleNotificationMessage( const HamJet::Protocols::AVX3Protocol::Notification& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle AutopilotFeedback parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNAutopilotFeedback)
        ///
        static void HandleAutopilotFeedbackMessage( const HamJet::Protocols::AVX3Protocol::AutopilotFeedback& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle VesselVelocityFeedback parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNVesselVelocityFeedback)
        ///
        static void HandleVesselVelocityFeedbackMessage( const HamJet::Protocols::AVX3Protocol::VesselVelocityFeedback& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle GPSStatus parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNGPSStatus)
        ///
        static void HandleGPSStatusMessage( const HamJet::Protocols::AVX3Protocol::GPSStatus& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle AdvancedControlsSetpointStatus parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNAdvancedControlsSetpointStatus)
        ///
        static void HandleAdvancedControlsSetpointStatusMessage( const HamJet::Protocols::AVX3Protocol::AdvancedControlsSetpointStatus& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle VesselStatus parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNVesselStatus)
        ///
        static void HandleVesselStatusMessage( const HamJet::Protocols::AVX3Protocol::VesselStatus& message,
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

        /// Handle Jet Feedback parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNLinearJetFeedback)
        ///
        static void HandleJetFeedbackMessage( const HamJet::Protocols::AVX3Protocol::LinearJetFeedback& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Battery Status parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNEnergyStorageSystemStatus)
        ///
        static void HandleEnergyStorageSystemStatusMessage( const HamJet::Protocols::AVX3Protocol::EnergyStorageSystemStatus& message,
                                                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNElectricalSystemStatus)
        ///
        static void HandleElectricalSystemStatusMessage( const HamJet::Protocols::AVX3Protocol::ElectricalSystemStatus& message,
                                                         HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                         HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNElectricalSystemCounters)
        ///
        static void HandleElectricalSystemCountersMessage( const HamJet::Protocols::AVX3Protocol::ElectricalSystemCounters& message,
                                                         HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                         HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNElectricMachineFeedback)
        ///
        static void HandleElectricMachineFeedbackMessage( const HamJet::Protocols::AVX3Protocol::ElectricMachineFeedback& message,
                                                  HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                  HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Vessel Control Status parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNVesselControlStatus)
        ///
        static void HandleVesselControlStatusMessage( const HamJet::Protocols::AVX3Protocol::VesselControlStatus& message,
                                                      HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                      HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionControlResponse)
        ///
        static void HandlePropulsionControlResponseMessage( const HamJet::Protocols::AVX3Protocol::PropulsionControlResponse& message,
                                                            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNFFSStatus)
        ///
        static void Handle( const HamJet::Protocols::AVX3Protocol::FFSStatus& message,
                            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNElectricMachineOutput)
        ///
        static void HandleElectricMachineOutputMessage( const HamJet::Protocols::AVX3Protocol::ElectricMachineOutput& message,
                                                        HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                        HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionLineCounters)
        ///
        static void HandlePropulsionLineCountersMessage( const HamJet::Protocols::AVX3Protocol::PropulsionLineCounters& message,
                                                         HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                         HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

    private:
        static bool NotificationIsRelevant( HamJet::Types::AVX3Types::NotificationID id,
                HamJet::Models::SystemModels::AVX3::NotificationSubCode subCode );

    };

}
