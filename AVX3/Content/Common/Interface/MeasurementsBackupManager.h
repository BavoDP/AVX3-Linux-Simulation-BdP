/// Class for backing-up Measurements for the other Nodes in the System.
///

#pragma once

// Includes
#include <stdint.h>

#include "AVX3Protocol/Protocol.h"
#include "AVX3SystemModel/Physical/Nodes/Node.h"
#include "AVX3SystemModel/SystemConstraints.h"

#include "NMEA2000Comms/Requestor.h"
#include "HJNetworkComms/NetworkPort.h"
#include "HJFileSystem/FileSystem.h"


// Types
namespace AVX3
{
class MeasurementsBackupManager
{
public:
    /// Enable / Disable
    ///
    static void Enable( bool enable );

    /// Look for any Backups to kick-start
    ///
    /// @attribute Handler(CommandTick, 100)
    static void Poll();

    /// Handle an incoming Measurements Status message. This is used to trigger a Backup when Measurements have changed.
    ///
    /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNMeasurementsStatus)
    static void HandleMessage( const HamJet::Protocols::AVX3Protocol::MeasurementsStatus& message,
                               HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                               HamJet::Comms::Network::NetworkPortReference sourceNetwork );

    /// Handle an incoming NV File message - most likely a response to our Request...
    ///
    /// @attribute Handler(CommandPG, HamJet::Protocols::HJProtocol::PGNumber::PGNNVFile)
    static void HandleMessage( const HamJet::Protocols::HJProtocol::NVFile& message,
                               HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                               HamJet::Comms::Network::NetworkPortReference sourceNetwork );

    /// Handle an error with our File Requestor Group Function.
    ///
    /// @attribute Handler(GroupFunctionError, Function)
    static void HandleRequestError( HamJet::Comms::NMEA2000::GroupFunction* pfunction );

    /// Clear all Backup management state whenever the Node Tracker gets cleared.
    ///
    /// @attribute Handler(NodeTrackerCleared, Function)
    static void HandleNodeTrackerCleared();

private:
    static constexpr bool _Trace = true;

    // The Directory the Backup will be stored in
    static constexpr auto _BackupNVDirectoryID = (HamJet::DataAccess::File::DirectoryID)HamJet::Types::AVX3Types::DirectoryID::Backup;
    // The Directory that Measurements are stored in on the Nodes being backed up
    static constexpr auto _StorageNVDirectoryID = (HamJet::DataAccess::File::DirectoryID)HamJet::Types::AVX3Types::DirectoryID::PersistentVariables;

    /// Maximum things we need to Backup are:
    ///     1 Backup for ALL ACUs
    ///     1 Backup for EACH PCU
    ///     1 Backup for EACH JCUControl Node
    ///     1 Backup for EACH DPIU
    /// VCUControl Measurements are not backed-up - we just use the local store...
    static constexpr uint_fast8_t _MaximumMeasurementsBackups = 1 +
        HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPCUs +
        HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumJCUs * HamJet::Models::SystemModels::AVX3::SystemConstraints::JCUNodesPerUnit +
        HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumDPIUs;

    struct BackupRecord
    {
        HamJet::Types::AVX3Types::MeasurementsFunction Function;
        uint8_t Location;
        uint8_t Instance;
        HamJet::Types::HJTypes::ValidatedUInt8 SavedGeneration;
        HamJet::Types::HJTypes::ValidatedUInt8 ReportedGeneration;
        HamJet::Types::HJTypes::ValidatedUInt8 PeerReportedGeneration;
        HamJet::Types::HJTypes::ValidatedUInt8 FetchingGeneration;
        uint8_t FetchCount;
        const HamJet::Models::SystemModels::AVX3::Node* pNode;
        const HamJet::Models::SystemModels::AVX3::Node* pPeerNode;
    };

    /// Private constructor as this is a static class
    MeasurementsBackupManager() = delete;
    virtual ~MeasurementsBackupManager() = default;

    /// Load all the existing Backups for this Vessel
    ///
    static void LoadBackups();

    /// Prepares for fetching the next measurement by PG and Qualifier, then increments the fetch count to prepare for a following fetch
    ///
    static void PrepareNextIncrementalMeasurement( MeasurementsBackupManager::BackupRecord& target,
                                                   HamJet::Protocols::AVX3Protocol::PGNumber pgNumber,
                                                   uint32_t qualifier );

    /// Prepares for fetching the next measurement by PG, then increments the fetch count to prepare for a following fetch
    ///
    static void PrepareNextIncrementalMeasurement( MeasurementsBackupManager::BackupRecord& target,
                                                   HamJet::Protocols::AVX3Protocol::PGNumber pgNumber );

    /// Prepares for fetching the next measurement by file ID and increments the fetch count to prepare for a following fetch
    ///
    static void PrepareNextIncrementalMeasurementByFileID( AVX3::MeasurementsBackupManager::BackupRecord& target,
                                                           uint32_t fileID );

    static void AddBackupRecord( const HamJet::Protocols::AVX3Protocol::MeasurementsStatus& pg,
                                 HamJet::Types::HJTypes::ValidatedUInt8 savedGeneration, HamJet::Types::HJTypes::ValidatedUInt8 reportedGeneration,
                                 const HamJet::Models::SystemModels::AVX3::Node* pnode );
    static BackupRecord* FindBackupRecord( HamJet::Types::AVX3Types::MeasurementsFunction function, uint8_t location, uint8_t instance );

    static void FetchNextMeasurement();
    static bool FetchNextACUControlMeasurement( BackupRecord& target );
    static bool FetchNextJCUControlMeasurement( BackupRecord& target );
    static bool FetchNextPCUPropulsionLineMeasurement( BackupRecord& target );
    static bool FetchNextCCUControlMeasurement( BackupRecord& target );
    static bool FetchNextDPIUExternalInterfaceMeasurement( BackupRecord& target );

    static bool _enabled;

    static BackupRecord _backupRecords[_MaximumMeasurementsBackups];
    static uint8_t _nbackupRecords;

    static BackupRecord* _pbackupInProgress;
    static HamJet::Comms::NMEA2000::Requestor _requestor;
    // The Requestor saves a pointer to the ParameterPairs so this needs to hang around...
    static HamJet::Protocols::HJProtocol::NVFileParameterPairs _requestParams;

};

}
// namespace AVX3
