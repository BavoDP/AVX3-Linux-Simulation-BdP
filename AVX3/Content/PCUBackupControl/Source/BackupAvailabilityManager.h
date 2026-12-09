/// Backup Availability Manager
///
/// Static class to handle BackupButtonInput messages, ControlIndication messages
/// and generate events for the BackupAvailability state machine
///
/// Periodically sends BackupAvailabilityIndication messages to BIUConsole nodes on the Backup Network
///
/// @file BackupAvailabilityManager.h
/// @date 20/05/2016
///

#pragma once

//Includes
#include "AVX3Protocol/Protocol.h"

#include "HJNetworkComms/NetworkPort.h"

#include "AVX3SystemModel/Layout/Area/BackupControlSet.h"
#include "AVX3SystemModel/Layout/Area/StandardControlSet.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "AVX3SystemModel/Layout/RemoteController.h"

#include "ButtonReceiver.h"
#include "RateLimitedSender.h"

#include "BackupAvailabilitySTM.h"
#include "BackupIndex.h"

#include "HJFileSystem/File.h"
#include "HamRTime/Timing/ExpiryTimer.h"

class TestBackupAvailabilitySTM;

namespace AVX3
{

    class BackupAvailabilityManager
    {
    public:

        /// Initialize the Backup Availability Manager.
        ///
        static void Init();

        /// @attribute Handler(PrivateNetworkEstablished, Function)
        ///
        static void HandleBackupNetworkEstablished( HamJet::Comms::Network::NetworkPortReference networkReference );

        /// Handle the System Model being updated
        ///
        /// @attribute Handler(SystemModelUpdated, Function)
        ///
        static void HandleSystemModelUpdated();

        /// Check the loss of comms on the InControl BackupControlSet periodically
        ///
        /// @attribute Handler(CommandTick, 1000)
        ///
        static void Tick();

        /// Handle a change in Area Illumination
        ///
        /// @attribute Handler(AreaIlluminationUpdated, Function)
        ///
        static void HandleAreaIlluminationUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                   const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle BackupButtonInput parameter group messages.
        ///
        /// @attribute Handler(BackupOnOffInputUpdated, Function)
        ///
        static void HandleBackupOnOffInputUpdated( HamJet::Models::SystemModels::AVX3::BackupControlSet& backupControlSet,
                                                   const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(PropulsionLineModeUpdated, Function)
        ///
        static void HandlePropulsionLineModeUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                     const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(ControlTransferLockedUpdated, Function)
        ///
        static void HandleControlTransferLockedUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                        const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(InControlSetUpdated, Function)
        ///
        static void HandleInControlSetUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                               const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle Lamp Test Indication parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNLampTestIndication)
        ///
        static void HandleLampTestIndicationMessage( const HamJet::Protocols::AVX3Protocol::LampTestIndication& message,
                                                     HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                     HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(BackupAvailabilitySTMSignal, Function)
        ///
        static void HandleBackupAvailabilitySTMSignal( uint8_t index, AVX3::BackupAvailabilitySTM::Signal signal );

        /// @attribute Handler(BackupAvailabilitySTMStateChanged, Function)
        ///
        static void HandleBackupAvailabilitySTMStateChanged( uint8_t index, AVX3::BackupAvailabilitySTM::State previous,
                                                                            AVX3::BackupAvailabilitySTM::State current);

        /// Send a BackupAvailabilityIndication message to the BIUConsole node associated
        /// with each Control Station on the Backup network.
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void SendAllBackupAvailabilityIndication(bool changed=false);

        /// Indicates whether any Backup Control Sets are Active on this Propulsion-Line.
        ///
        static bool RequestingBackup() { return _requestingBackup; }

        /// Set the LockedOut (locked and not at the in control control station) status
        ///
        static void SetLockedOut( bool locked );

        /// Indicates whether all Backup Control Sets are missing on this Propulsion-Line.
        ///
        static bool MissingAllBackupControlSets() { return _allBackupControlSetCommsLost; }
    private:
        BackupAvailabilityManager();

        /// Indicates whether the Backup Control Set is missing on this Propulsion-Line.
        /// Sets the given isInControl flag to match the Backup Control Set that it checked.
        /// Returns whether the Control Set is Missing
        ///
        static bool BackupControlSetIsMissing( uint8_t index, bool& isInControl );

        /// Send a BackupAvailabilityIndication message to the BIUConsole node of
        /// a given index.
        static void SendBackupAvailabilityIndication( uint8_t index, bool changed );

        static HamJet::Comms::Network::NetworkPortReference _backupNetworkReference;

        static BackupAvailabilitySTM _backupAvailabilitySTM[BackupIndex::MaximumBackupControlSetCount];

        static ButtonStateReceiver _onOffButton[BackupIndex::MaximumBackupControlSetCount];

        static HamJet::RTE::Timing::ExpiryTimer _lampTestsInProgressTimer;
        static bool _stationLampTestInProgress[BackupIndex::MaximumBackupControlSetCount];

        static bool _inControlBackupControlSetCommsLost;

        static bool _allBackupControlSetCommsLost;

        struct NVIlluminationData
        {
            HamJet::Types::HJTypes::IlluminationLevel AreaLevels[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumAreas];
            bool VesselIndicationIsEnabled;
        };
        static NVIlluminationData _nvIlluminationData;

        static bool _requestingBackup;

        static RateLimitedSender _backupAvailabilityIndicationSender[BackupIndex::MaximumBackupControlSetCount];

        static HamJet::Types::AVX3Types::PropulsionLineMode _propulsionLineMode;

        static HamJet::Models::SystemModels::AVX3::RemoteController* _pactiveRemoteController;

        static  HamJet::Models::SystemModels::AVX3::ControlStation* _pinControlStation;

        static const auto _NVDirectoryID = (HamJet::DataAccess::File::DirectoryID)HamJet::Types::AVX3Types::DirectoryID::PersistentVariables;
        static const auto _NVAreaIlluminationID = HJ_FILEID_FROM_PGN( HamJet::Protocols::AVX3Protocol::PGNAreaIllumination );
        static const uint8_t _NVFileMajorVersion = 0;
        static const uint8_t _NVFileMinorVersion = 1;

        friend class ::TestBackupAvailabilitySTM;
    };

}