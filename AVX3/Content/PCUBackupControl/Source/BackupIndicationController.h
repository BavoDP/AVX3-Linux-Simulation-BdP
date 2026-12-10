/// Backup Indication Controller
///
/// Static class to send Indication messages to the Backup network
///
/// Periodically sends Backup Indication messages.
///

#pragma once

//Includes
#include "ISO11783Protocol/Protocol.h"

#include "AVX3Protocol/Protocol.h"
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"

#include "HJNetworkComms/NetworkPort.h"

#include "RateLimitedSender.h"
#include "GearboxDemandSTM.h"

#include "AVX3SystemModel/SystemModel.h"
#include "BackupIndex.h"
#include "BackupAvailabilitySTM.h"

namespace AVX3
{
    class BackupIndicationController
    {
    public:
        /// @attribute Handler(PrivateNetworkEstablished, Function)
        ///
        static void HandleBackupNetworkEstablished( HamJet::Comms::Network::NetworkPortReference networkReference );

        /// Handle the System Model being updated
        ///
        /// @attribute Handler(SystemModelUpdated, Function )
        ///
        static void HandleSystemModelUpdated();

        /// Handle PropulsionLineModeUpdated function.
        ///
        /// @attribute Handler(PropulsionLineModeUpdated, Function)
        ///
        static void HandlePropulsionLineModeUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                     const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle PropulsionIndicationFeedbackUpdated function.
        ///
        /// @attribute Handler(IndicationFeedbackUpdated, Function)
        ///
        static void HandleIndicationFeedbackUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine &propulsionLine,
                                                     const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle ControlShaftEngagementFeedbackUpdated function.
        ///
        /// @attribute Handler(ControlShaftEngagementFeedbackUpdated, Function)
        ///
        static void HandleControlShaftEngagementFeedbackUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine &propulsionLine,
                                                                 const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle PowertrainOutputUpdated function.
        ///
        /// @attribute Handler(PowertrainOutputUpdated, Function)
        ///
        static void HandlePowertrainOutputUpdated( const HamJet::Models::SystemModels::AVX3::PropulsionOutputController& propulsionOutputController,
                                                   const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Send a SendPropulsionLineIndication message to the BIUConsole nodes every 1 s and on change
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void SendPropulsionLineIndication(bool changed = false);

        /// Send a GearboxIndication message to the BIUConsole nodes every 1 s and on change
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void SendGearboxIndication( bool changed = false );

        /// Send a SendJetAxesIndication message to the BIUConsole nodes every 1 s and on change
        ///
        /// @attribute Handler(CommandTick, 50)
        ///
        static void SendJetAxesIndication( bool changed = false );

        /// @attribute Handler(BackupAvailabilitySTMStateChanged, Function)
        ///
        static void HandleBackupAvailabilitySTMStateChanged( uint8_t index, BackupAvailabilitySTM::State previous, BackupAvailabilitySTM::State current );

        /// Expose the PropulsionLineMode value
        ///
        static HamJet::Types::AVX3Types::PropulsionLineMode PropulsionLineMode() { return _propulsionLineMode; }

    private:
        BackupIndicationController();

        static bool ControlStationHasInControlControlSet(uint32_t area, uint32_t controlStation);

        static HamJet::Comms::Network::NetworkPortReference _backupNetworkReference;

        static HamJet::Types::AVX3Types::PropulsionLineMode _propulsionLineMode;

        static HamJet::Types::HJTypes::GearboxState _shaftEngagementFeedback;
        static HamJet::Types::HJTypes::GearboxState _shaftEngagementOutput;
        static bool _remoteGearboxControlAvailable;
        static bool _backupGearboxControlAvailable;

        static HamJet::Types::HJTypes::IncDec _steeringPulse;
        static HamJet::Types::HJTypes::IncDec _reversePulse;
        static HamJet::Types::HJTypes::PercentageBipolarShortish _steeringPosition;
        static HamJet::Types::HJTypes::PercentageBipolarShortish _reversePosition;

        static RateLimitedSender _propulsionLineIndicationSender;
        static RateLimitedSender _gearboxIndicationSender[BackupIndex::MaximumBackupControlSetCount];
        static RateLimitedSender _jetAxesIndicationSender;
    };

}
