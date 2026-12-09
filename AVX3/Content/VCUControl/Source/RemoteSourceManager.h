/// The Remote Source Manager
///
/// Manages the routing of received CAN messages to the Source Owners to update the Sources
/// in the VCUControl System Model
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
    class RemoteSourceManager
    {
    public:
        /// Message Handlers:

        /// Handle Remote Button Input parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNRemoteButtonInput)
        ///
        static void HandleRemoteButtonInputMessage( const HamJet::Protocols::AVX3Protocol::RemoteButtonInput& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Operator HMI Button Input parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNOperatorHMIButtonInput)
        ///
        static void HandleOperatorHMIButtonInputMessage( const HamJet::Protocols::AVX3Protocol::OperatorHMIButtonInput& message,
                                                         HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                         HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNHybridButtonInput)
        static void HandleHybridButtonInputMessage( const HamJet::Protocols::AVX3Protocol::HybridButtonInput& message,
                                                    HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                    HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNElectricAndHybridButtonInput)
        static void HandleElectricAndHybridButtonInputMessage( const HamJet::Protocols::AVX3Protocol::ElectricAndHybridButtonInput& message,
                                                               HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                               HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Control Input parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNControlInput)
        ///
        static void HandleControlInputMessage( const HamJet::Protocols::AVX3Protocol::ControlInput& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Secondary Control Input parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNSecondaryControlInput)
        ///
        static void Handle( const HamJet::Protocols::AVX3Protocol::SecondaryControlInput& message,
                            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNRemoteBackupButtonInput)
        static void HandlRemoteBackupButtonInputMessage( const HamJet::Protocols::AVX3Protocol::RemoteBackupButtonInput& message,
                                                         HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                         HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Vessel Control Input parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNVesselControlInput)
        ///
        static void HandleVesselControlInputMessage( const HamJet::Protocols::AVX3Protocol::VesselControlInput& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle AdvancedControlsSetpointStatus parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNAdvancedControlsSetpointStatus)
        ///
        static void HandleAdvancedControlsSetpointStatusMessage( const HamJet::Protocols::AVX3Protocol::AdvancedControlsSetpointStatus& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle VesselVelocityFeedback parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNVesselVelocityFeedback)
        ///
        static void HandleVesselVelocityFeedbackMessage( const HamJet::Protocols::AVX3Protocol::VesselVelocityFeedback& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle ControlSync parameter group messages.
        /// NOTE: Now on COMMAND Tick like everything else (we can do this now that we have Loop-backs). For the full story see:
        ///  - Ticket #6194 (http://hamctl/trac/ticket/6194)
        ///     - Review:2287 (http://hamctl-reviewboard/reviews/r/2287/) + Commit [15178] (http://hamctl/trac/changeset/15178/Software)
        ///  - Ticket #6510 (http://hamctl/trac/ticket/6510)
        ///     - Review:2421 (http://hamctl-reviewboard/reviews/r/2421/) + Commit [16952] (http://hamctl/trac/changeset/16952/Software)
        /// NOTE also that Loop-back Send is thread-safe by design - so we're all good there.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNControlSync)
        ///
        static void HandleControlSyncMessage( const HamJet::Protocols::AVX3Protocol::ControlSync& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle RemoteErrorPage parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNRemoteErrorPage)
        ///
        static void HandleRemoteErrorPageMessage( const HamJet::Protocols::AVX3Protocol::RemoteErrorPage& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle PropulsionLineStatus parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionLineStatus)
        ///
        static void HandlePropulsionLineStatusMessage( const HamJet::Protocols::AVX3Protocol::PropulsionLineStatus& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle PropulsionControlFeedback parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionControlFeedback)
        ///
        static void HandlePropulsionControlFeedbackMessage( const HamJet::Protocols::AVX3Protocol::PropulsionControlFeedback& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle PropulsionVectorControlFeedback parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionVectorControlFeedback)
        ///
        static void HandlePropulsionVectorControlFeedbackMessage(const HamJet::Protocols::AVX3Protocol::PropulsionVectorControlFeedback& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle PropulsionIndicationFeedback parameter group messages.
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

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionControlResponse)
        static void HandlePropulsionControlResponseMessage( const HamJet::Protocols::AVX3Protocol::PropulsionControlResponse& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Illumination Input parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNIlluminationInput)
        ///
        static void HandleIlluminationInputMessage( const HamJet::Protocols::AVX3Protocol::IlluminationInput& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Alarm Acknowledge parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNAlarmAcknowledge)
        ///
        static void HandleAlarmAcknowledgeMessage( const HamJet::Protocols::AVX3Protocol::AlarmAcknowledge& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle PropulsionLineErrorPage parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionLineErrorPage)
        ///
        static void HandlePropulsionLineErrorPageMessage( const HamJet::Protocols::AVX3Protocol::PropulsionLineErrorPage& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle BackupErrorPage parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNBackupErrorPage)
        ///
        static void HandleBackupErrorPageMessage( const HamJet::Protocols::AVX3Protocol::BackupErrorPage& message,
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

        /// Handle Vessel Extended Digital Input parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNVesselExtendedDigitalInput)
        ///
        static void HandleVesselExtendedDigitalInputMessage( const HamJet::Protocols::AVX3Protocol::VesselExtendedDigitalInput& message,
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

        /// Handle AreaIllumination parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNAreaIllumination)
        ///
        static void HandleAreaIlluminationMessage( const HamJet::Protocols::AVX3Protocol::AreaIllumination& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Notification parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNNotification)
        ///
        static void HandleNotificationMessage( const HamJet::Protocols::AVX3Protocol::Notification& message,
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
        static void HandleElectricalSystemErrorPageMessage( const HamJet::Protocols::AVX3Protocol::ElectricalSystemErrorPage& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Energy Storage System Status parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNEnergyStorageSystemStatus)
        ///
        static void HandleEnergyStorageSystemStatusMessage( const HamJet::Protocols::AVX3Protocol::EnergyStorageSystemStatus& message,
                                                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Electrical System Status parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNElectricalSystemStatus)
        ///
        static void HandleElectricalSystemStatusMessage( const HamJet::Protocols::AVX3Protocol::ElectricalSystemStatus& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNFiFiDemand)
        ///
        static void Handle( const HamJet::Protocols::AVX3Protocol::FiFiDemand& message,
                            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNFFSStatus)
        ///
        static void Handle( const HamJet::Protocols::AVX3Protocol::FFSStatus& message,
                            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Handle Alarm Reset parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNAlarmReset)
        ///
        static void HandleAlarmResetMessage( const HamJet::Protocols::AVX3Protocol::AlarmReset& message,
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
