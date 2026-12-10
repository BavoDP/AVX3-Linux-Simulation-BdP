/// The CombinedControl Source Manager
///
/// Manages the routing of received CAN messages to the Source Owners to update the Sources in the CCUControl System Model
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
    class CombinedControlSourceManager
    {
    public:
        /// Message Handlers:

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNRemoteButtonInput)
        static void HandleRemoteButtonInputMessage( const HamJet::Protocols::AVX3Protocol::RemoteButtonInput& message,
                                                    HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                    HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNOperatorHMIButtonInput)
        static void HandleOperatorHMIButtonInputMessage( const HamJet::Protocols::AVX3Protocol::OperatorHMIButtonInput& message,
                                                         HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                         HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNHybridButtonInput)
        static void HandleHybridButtonInputMessage( const HamJet::Protocols::AVX3Protocol::HybridButtonInput& message,
                                                    HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                    HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNElectricAndHybridButtonInput)
        static void Handle( const HamJet::Protocols::AVX3Protocol::ElectricAndHybridButtonInput& message,
                            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNControlInput)
        static void HandleControlInputMessage( const HamJet::Protocols::AVX3Protocol::ControlInput& message,
                                               HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                               HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNRemoteBackupButtonInput)
        static void HandlRemoteBackupButtonInputMessage( const HamJet::Protocols::AVX3Protocol::RemoteBackupButtonInput& message,
                                                         HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                         HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNVesselControlInput)
        static void HandleVesselControlInputMessage( const HamJet::Protocols::AVX3Protocol::VesselControlInput& message,
                                                     HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                     HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNAdvancedControlsSetpointStatus)
        static void HandleAdvancedControlsSetpointStatusMessage( const HamJet::Protocols::AVX3Protocol::AdvancedControlsSetpointStatus& message,
                                                                 HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                                 HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNVesselVelocityFeedback)
        static void HandleVesselVelocityFeedbackMessage( const HamJet::Protocols::AVX3Protocol::VesselVelocityFeedback& message,
                                                         HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                         HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// NOTE: Now on COMMAND Tick like everything else (we can do this now that we have Loop-backs). For the full story see:
        ///  - Ticket #6194 (http://hamctl/trac/ticket/6194)
        ///     - Review:2287 (http://hamctl-reviewboard/reviews/r/2287/) + Commit [15178] (http://hamctl/trac/changeset/15178/Software)
        ///  - Ticket #6510 (http://hamctl/trac/ticket/6510)
        ///     - Review:2421 (http://hamctl-reviewboard/reviews/r/2421/) + Commit [16952] (http://hamctl/trac/changeset/16952/Software)
        /// NOTE also that Loop-back Send is thread-safe by design - so we're all good there.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNControlSync)
        static void HandleControlSyncMessage( const HamJet::Protocols::AVX3Protocol::ControlSync& message,
                                              HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                              HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNIlluminationInput)
        static void HandleIlluminationInputMessage( const HamJet::Protocols::AVX3Protocol::IlluminationInput& message,
                                                    HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                    HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNAreaIllumination)
        static void HandleAreaIlluminationMessage( const HamJet::Protocols::AVX3Protocol::AreaIllumination& message,
                                                   HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                   HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNAlarmAcknowledge)
        static void HandleAlarmAcknowledgeMessage( const HamJet::Protocols::AVX3Protocol::AlarmAcknowledge& message,
                                                   HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                   HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNAutopilotInput)
        static void HandleAutopilotInputMessage( const HamJet::Protocols::AVX3Protocol::AutopilotInput& message,
                                                 HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                 HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNAutopilotFeedback)
        static void HandleAutopilotFeedbackMessage( const HamJet::Protocols::AVX3Protocol::AutopilotFeedback& message,
                                                    HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                    HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNVesselExtendedDigitalInput)
        static void HandleVesselExtendedDigitalInputMessage( const HamJet::Protocols::AVX3Protocol::VesselExtendedDigitalInput& message,
                                                             HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                             HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNRemotePropulsionDemand)
        static void HandleRemotePropulsionDemandMessage( const HamJet::Protocols::AVX3Protocol::RemotePropulsionDemand& message,
                                                         HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                         HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNRemotePropulsionVectorDemand)
        static void HandleRemotePropulsionVectorDemandMessage( const HamJet::Protocols::AVX3Protocol::RemotePropulsionVectorDemand& message,
                                                               HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                               HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNBackupPropulsionDemand)
        static void HandleBackupPropulsionDemandMessage( const HamJet::Protocols::AVX3Protocol::BackupPropulsionDemand& message,
                                                         HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                         HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNVesselControlStatus)
        static void HandleVesselControlStatusMessage( const HamJet::Protocols::AVX3Protocol::VesselControlStatus& message,
                                                      HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                      HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNRemoteErrorPage)
        static void HandleRemoteErrorPageMessage( const HamJet::Protocols::AVX3Protocol::RemoteErrorPage& message,
                                                  HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                  HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionLineErrorPage)
        static void HandlePropulsionLineErrorPageMessage( const HamJet::Protocols::AVX3Protocol::PropulsionLineErrorPage& message,
                                                          HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                          HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNNotification)
        static void HandleNotificationMessage( const HamJet::Protocols::AVX3Protocol::Notification& message,
                                               HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                               HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionLineStatus)
        static void HandlePropulsionLineStatusMessage( const HamJet::Protocols::AVX3Protocol::PropulsionLineStatus& message,
                                                       HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                       HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionControlFeedback)
        static void HandlePropulsionControlFeedbackMessage( const HamJet::Protocols::AVX3Protocol::PropulsionControlFeedback& message,
                                                            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionVectorControlFeedback)
        static void HandlePropulsionVectorControlFeedbackMessage( const HamJet::Protocols::AVX3Protocol::PropulsionVectorControlFeedback& message,
                                                                  HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                                  HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionIndicationFeedback)
        static void HandlePropulsionIndicationFeedbackMessage( const HamJet::Protocols::AVX3Protocol::PropulsionIndicationFeedback& message,
                                                               HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                               HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNLinearPropulsionLineOutput)
        static void HandlePropulsionLineOutputMessage( const HamJet::Protocols::AVX3Protocol::LinearPropulsionLineOutput& message,
                                                       HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                       HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPowertrainOutput)
        static void Handle( const HamJet::Protocols::AVX3Protocol::PowertrainOutput& message,
                            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionControlResponse)
        static void HandlePropulsionControlResponseMessage( const HamJet::Protocols::AVX3Protocol::PropulsionControlResponse& message,
                                                            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNStationOverrides)
        static void HandleStationOverridesMessage( const HamJet::Protocols::AVX3Protocol::StationOverrides& message,
                                                   HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                   HamJet::Protocols::ISO11783Protocol::Address sourceAddress );


        /// Used to disable sources from CCUs that aren't Active/Stand-down and aren't sending source messages
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNLeadershipStatus)
        static void HandleLeadershipStatusMessage( const HamJet::Protocols::AVX3Protocol::LeadershipStatus& message,
                                                   HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                   HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle JetOilStatus parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNJetOilStatus)
        ///
        static void HandleJetOilStatusMessage( const HamJet::Protocols::AVX3Protocol::JetOilStatus& message,
                                               HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                               HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle JetFeedback parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNLinearJetFeedback)
        ///
        static void HandleJetFeedbackMessage( const HamJet::Protocols::AVX3Protocol::LinearJetFeedback& message,
                                              HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                              HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle ElectricMachineFeedback parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNElectricMachineFeedback)
        ///
        static void Handle( const HamJet::Protocols::AVX3Protocol::ElectricMachineFeedback& message,
                            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Unit Status parameter group messages.
        /// May come from any of the Unit Monitors.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNUnitStatus)
        ///
        static void HandleUnitStatusMessage( const HamJet::Protocols::AVX3Protocol::UnitStatus& message,
                                             HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                             HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle ElectricalSystemErrorPage parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNElectricalSystemErrorPage)
        ///
        static void Handle( const HamJet::Protocols::AVX3Protocol::ElectricalSystemErrorPage& message,
                            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Energy Storage System Status parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNEnergyStorageSystemStatus)
        ///
        static void Handle( const HamJet::Protocols::AVX3Protocol::EnergyStorageSystemStatus& message,
                            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Electrical System Status parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNElectricalSystemStatus)
        ///
        static void Handle( const HamJet::Protocols::AVX3Protocol::ElectricalSystemStatus& message,
                            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Alarm Reset parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNAlarmReset)
        ///
        static void Handle( const HamJet::Protocols::AVX3Protocol::AlarmReset& message,
                            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Function Handlers:

        /// @attribute Handler(LeadershipStateChanged, Function)
        ///
        static void HandleLeadershipStateChanged();

    private:
        static bool NotificationIsRelevant( HamJet::Types::AVX3Types::NotificationID id,
                                            HamJet::Models::SystemModels::AVX3::NotificationSubCode subCode );

    };

}
// namespace AVX3
