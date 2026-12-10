/// Class for backing-up Measurements for the other Nodes in the System.
///

// Includes
#include "MeasurementsBackupManager.h"
#include "Measurements.h"
#include "Context.h"

#include "AVX3SystemTracking/NodeTracker.h"
#include "HJNetworkComms/NetworkService.h"
#include "HJIdentity/NodeIdentity.h"

#include "HamRTime/Diagnostics/Trace.h"

using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Protocols;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;
using namespace HamJet::Comms::Network;
using namespace HamJet::Comms;
using namespace HamJet::DataAccess;
using namespace HamJet::Characteristics;
using HamJet::Models::SystemModels::AVX3::Node;
using HamJet::SystemAccess::AVX3::NodeTracker;

using namespace HamJet::RTE::Diagnostics;


namespace AVX3
{
bool MeasurementsBackupManager::_enabled( false );
MeasurementsBackupManager::BackupRecord MeasurementsBackupManager::_backupRecords[_MaximumMeasurementsBackups];
uint8_t MeasurementsBackupManager::_nbackupRecords;
MeasurementsBackupManager::BackupRecord* MeasurementsBackupManager::_pbackupInProgress;
NMEA2000::Requestor MeasurementsBackupManager::_requestor;
HJProtocol::NVFileParameterPairs MeasurementsBackupManager::_requestParams;


namespace
{
const uint32_t _MaxFileSize = HamJet::Data::Utilities::Maximum( MeasurementsStatus::MaxEncodedSize,
                                                                JetSetupAxisMeasurements::MaxEncodedSize,
                                                                EngineSetupThrottleResponseMeasurements::MaxEncodedSize,
                                                                GPSCharacteristics::MaxEncodedSize,
                                                                AVX3Protocol::VesselThrustAllocationEnvelope::MaxEncodedSize,
                                                                MaximumVelocityMeasurements::MaxEncodedSize,
                                                                AxisControllerCoefficients::MaxEncodedSize,
                                                                JetThrustEnvelope::MaxEncodedSize,
                                                                ThreeAxisControlThrottleMeasurements::MaxEncodedSize,
                                                                ThreeAxisControlSwayMeasurements::MaxEncodedSize,
                                                                DPInterfaceCalibrationMeasurements ::MaxEncodedSize);
}


void MeasurementsBackupManager::Enable( bool enable )
{
    _enabled = enable;
}

void MeasurementsBackupManager::HandleNodeTrackerCleared()
{
    if ( !_enabled )
    {
        return;
    }

    Trace::WriteLineIf( _Trace, "%s: Re-initialising...", __FUNCTION__ );

    memset( (uint8_t*) _backupRecords, 0, sizeof( _backupRecords ) );
    _nbackupRecords = 0;

    LoadBackups();
}

// Load all the existing Backups for this Vessel
void MeasurementsBackupManager::LoadBackups()
{
    NVFileSystem* pfileSystem = FileSystemManager::NVFileSystem();
    _TRACE_ASSERT_INFO_( pfileSystem != nullptr, "No File System Available!!" );
    if ( pfileSystem == nullptr )
    {
        return;
    }

    File::FileID fileId = File::FileID::None;
    File::FileID nextFileId = File::FileID::None;
    uint8_t buffer[_MaxFileSize];
    uint32_t numBytesInBuffer;

    // Add ourselves IF we have Measurements of our own...
    if ( IsValid( Measurements::Function() ) && (Measurements::Function() != MeasurementsFunction::None) )
    {
        MeasurementsStatus pg( Measurements::Function(), Measurements::Location(), Measurements::InstanceNumber(),
                               Measurements::GenerationNone );
        // NOTE that this assumes our local Measurements have been set-up - which they should be as Measurements are loaded in
        // <NodeApp>::HandleNewNodeRecord(), whereas NodeTracker is cleared in UpdateSystemModel()
        AddBackupRecord( pg, Measurements::Generation(), Measurements::Generation(), nullptr );
    }
    else
    {
        Trace::WriteLineIf( _Trace, "%s: No local measurement.", __FUNCTION__ );
    }

    // Lock - is done in ReadNextFile and may block this operation whilst a Commit operation is in progress
    ErrorNo err = pfileSystem->ReadNextFile( _BackupNVDirectoryID, fileId, nextFileId, sizeof(buffer), buffer, &numBytesInBuffer );
    while ( err == ErrorOK )
    {
        fileId = nextFileId;
        // When checking for Setup Files we need to mask off the Qualifier...
        if ( (Measurements::SetupFileID == HJ_FILEID_FROM_PGN( PGN_FROM_HJFILEID( fileId ) )) &&
             (MeasurementsStatus::MaxEncodedSize <= numBytesInBuffer) )
        {
            MeasurementsStatus pg;
            if ( pg.UnpackFromBytes( buffer, numBytesInBuffer ) )
            {
                if ( FindBackupRecord( pg.Function, pg.Location, pg.Instance ) == nullptr )
                {
                    // A brand new thing! Make a record for it in the hope we see it...
                    AddBackupRecord( pg, pg.Generation, Measurements::GenerationNone, nullptr );
                }
                else
                {
                    // An existing thing... CAN ONY HAPPEN FOR OURSELVES!!!
                    // We should only ever have ONE System Credentials per Function / Location / Instance...
                    // The record for our Measurements is already set-up above...
                }
            }
        }
        err = pfileSystem->ReadNextFile( _BackupNVDirectoryID, fileId, nextFileId, sizeof( buffer ), buffer, &numBytesInBuffer );
    }
}


void MeasurementsBackupManager::Poll()
{
    for ( uint_fast8_t i = 0; (_pbackupInProgress == nullptr) && (i < _nbackupRecords); i++ )
    {
        auto& record = _backupRecords[i];
        if ( record.FetchCount == 0 )
        {
            // Kick-off a Backup operation...
            bool success = false;
            switch ( record.Function )
            {
                case MeasurementsFunction::ACUControl:
                    success = FetchNextACUControlMeasurement( record );
                    break;
                case MeasurementsFunction::JCUControl:
                case MeasurementsFunction::JCUControlS:
                case MeasurementsFunction::JCUControlR:
                    success = FetchNextJCUControlMeasurement( record );
                    break;
                case MeasurementsFunction::PCUPropulsionLine:
                    success = FetchNextPCUPropulsionLineMeasurement( record );
                    break;
                case MeasurementsFunction::CCUControl:
                    success = FetchNextCCUControlMeasurement( record );
                    break;
                case MeasurementsFunction::DPI1:
                case MeasurementsFunction::DPI2:
                case MeasurementsFunction::DPI3:
                    success = FetchNextDPIUExternalInterfaceMeasurement( record );
                    break;
                default:
                    // ABORT!!!
                    record.FetchCount = UINT8_MAX;
                    break;
            }
            if ( success )
            {
                Trace::WriteLineIf( _Trace, "%s: Backup Started! (%s: %u.%u) @ %u", __FUNCTION__, ToString( record.Function ),
                                                                                                   record.Location, record.Instance,
                                                                                                   record.ReportedGeneration );
                record.FetchingGeneration = record.ReportedGeneration;
                // Started a backup - This will cause us to exit the 'for' loop
                _pbackupInProgress = &record;
            }
        }
    }
}


// Handle an incoming Measurements Status message. This is used to trigger a Backup when Measurements have changed.
// NOTE that System Credentials messages from ourselves are NOT Looped-back - they are manually routed to NodeTracker, but nowhere else...
void MeasurementsBackupManager::HandleMessage( const MeasurementsStatus& message,
                                               ISO11783Protocol::Address sourceAddress, NetworkPortReference sourceNetwork )
{
    if ( !_enabled )
    {
        return;
    }

    if ( !IsValid( message.Function ) || (message.Function == MeasurementsFunction::None) )
    {
        // Irrelevant - Ignore...
        return;
    }

    Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
    // We don't backup anything within the unit boundary!
    if ( ( pnode != nullptr ) && ( pnode->BaseUnit().UnitGUID() != Identity::NodeIdentity::UnitGUID() ) )
    {
        BackupRecord* precord = FindBackupRecord( message.Function, message.Location, message.Instance );
        if ( precord == nullptr )
        {
            // A brand new thing! Make a record for it BUT DON'T try to back it up just yet - wait until we see a second message...
            AddBackupRecord( message, Measurements::GenerationNone, message.Generation, pnode );
        }
        else if ( ( message.Function == Measurements::Function() ) &&
                  ( message.Location == Measurements::Location() ) &&
                  ( message.Instance == Measurements::InstanceNumber() ) )
        {
            // This is our Peer! Not that it matters, but we are ALWAYS Record [0]...
            precord->pPeerNode = pnode;
            // Update ourselves (only used to compare against the Peer so it doesn't matter if this is not up-to-date in the absence of a Peer)
            precord->SavedGeneration = precord->ReportedGeneration = Measurements::Generation();
            // Update what we got from our Peer
            precord->PeerReportedGeneration = message.Generation;
        }
        else
        {
            // An existing thing, that's not our Peer...
            // Update the Node (may be the first time we've heard from it)
            if ( (precord->pNode == nullptr) || (precord->pNode == pnode) )
            {
                // First one in, OR the one we're 'latched' to
                // Check for: Reported Generation NEWER than Saved AND
                //            ( (same as last time AND we're not fetching) OR (different from what we're fetching AND we're fetching something) )
                if ( Measurements::GenerationXIsNewerThanY( message.Generation, precord->SavedGeneration ) &&
                     ( ( (message.Generation == precord->ReportedGeneration) && (precord->FetchCount == UINT8_MAX) ) ||
                       ( (message.Generation != precord->FetchingGeneration) && (precord->FetchCount != UINT8_MAX) ) ) )
                {
                    // The message is NEWER! Measurements have been updated! Trigger a refresh of the backup...
                    precord->FetchCount = 0;
                }
                precord->pNode = pnode;
                precord->ReportedGeneration = message.Generation;
            }
            else if ( Measurements::GenerationXIsNewerThanY( message.Generation, precord->SavedGeneration ) )
            {
                // NOT the one we're 'latched' to and it's NEWER!
                // Demote the one we're 'latched' to and latch to this one instead
                if ( precord->pNode != nullptr )
                {
                    precord->pPeerNode = precord->pNode;
                    precord->PeerReportedGeneration = precord->ReportedGeneration;
                }
                precord->pNode = pnode;
                precord->ReportedGeneration = message.Generation;
            }
            else
            {
                precord->pPeerNode = pnode;
                precord->PeerReportedGeneration = message.Generation;
            }
        }
    }
}

void MeasurementsBackupManager::HandleMessage( const HJProtocol::NVFile& message,
                                               ISO11783Protocol::Address sourceAddress, NetworkPortReference sourceNetwork )
{
    if ( !_enabled )
    {
        return;
    }

    if ( _requestor.IsRunning() &&
        ( _requestor.Address() == sourceAddress ) && ( _requestor.NetworkPortReference() == sourceNetwork ) &&
        ( nullptr != _pbackupInProgress ) )
    {
        // This IS the droid we're looking for...
        _requestor.Done();

        uint8_t fileClassifier = ( ((uint8_t)_pbackupInProgress->Function & 0xF) << 4 ) +
                                 ( (_pbackupInProgress->Location & 0x7) << 1 ) +
                                 ( (_pbackupInProgress->Instance & 0x1) );
        FileID fileID = HJ_FILEID_FROM_PGN_AND_QUALIFIER_AND_CLASSIFIER( PGN_FROM_HJFILEID( message.File ),
                                                                         QUALIFIER_FROM_HJFILEID( message.File ),
                                                                         fileClassifier );

        bool success = FileSystemManager::WriteOrCreateFile( _BackupNVDirectoryID, fileID, message.Content.Count(), message.Content.Data() );
        // Handle File System Errors by aborting the Backup...
        Trace::WriteLineIf( _Trace, "%s: %s FileID(0x%08X) Size=%u", __FUNCTION__, success ? "Saved" : "FAILED TO SAVE",
                                                                                   fileID, message.Content.Count() );
        if ( !success )
        {
            // Failed - ABORT!!!
            _pbackupInProgress->FetchingGeneration = Measurements::GenerationNone;
            _pbackupInProgress->FetchCount = UINT8_MAX;
            _pbackupInProgress = nullptr;
        }
        else
        {
            FetchNextMeasurement();
        }
    }
}

void MeasurementsBackupManager::HandleRequestError( NMEA2000::GroupFunction * pfailedRequest )
{
    if ( !_enabled )
    {
        return;
    }

    if ( (pfailedRequest == &_requestor) && (_pbackupInProgress != nullptr) )
    {
        if ( _requestor.LastError() == ErrorAgain )
        {
            Trace::WriteLineIf( _Trace, "%s: Unavailable - SKIPPING!", __FUNCTION__ );
            // File doesn't exist - most likely the measurement hasn't been created yet, or has been deliberately erased by a User action.
            // Delete any existing copy of this file, then just move along to the next measurement and backup what we can...
            NVFileSystem* pfileSystem = FileSystemManager::NVFileSystem();
            if ( pfileSystem != nullptr )
            {
                uint8_t fileClassifier = ( ((uint8_t)_pbackupInProgress->Function & 0xF) << 4 ) +
                                            ( (_pbackupInProgress->Location & 0x7) << 1) +
                                            ( (_pbackupInProgress->Instance & 0x1) );
                FileID fileID = HJ_FILEID_FROM_PGN_AND_QUALIFIER_AND_CLASSIFIER( PGN_FROM_HJFILEID( _requestParams.File.GetValue() ),
                                                                                 QUALIFIER_FROM_HJFILEID( _requestParams.File.GetValue() ),
                                                                                 fileClassifier );
                // We don't care if this succeeds or fails - it if fails, it is most likely 'cos the file didn't exist in the first place
                (void)pfileSystem->DeleteFile( _BackupNVDirectoryID, fileID );
            }
            FetchNextMeasurement();
        }
        else
        {
            Trace::WriteLineIf( _Trace, "%s: %s - ABORTING!!!", __FUNCTION__, ToString( _requestor.LastError() ) );
            _pbackupInProgress->FetchingGeneration = Measurements::GenerationNone;
            // Set the Fetch Count to restart and try again
            _pbackupInProgress->FetchCount = 0;
            _pbackupInProgress = nullptr;
        }
    }
}

void MeasurementsBackupManager::AddBackupRecord( const MeasurementsStatus& pg, ValidatedUInt8 savedGeneration,
                                                 ValidatedUInt8 reportedGeneration, const Node* pnode )
{
    if ( _nbackupRecords < _MaximumMeasurementsBackups )
    {
        // Room for one more...
        auto* presult = &_backupRecords[_nbackupRecords++];
        presult->Function = pg.Function;
        presult->Location = pg.Location;
        presult->Instance = pg.Instance;
        presult->SavedGeneration = savedGeneration;
        presult->ReportedGeneration = reportedGeneration;
        Trace::WriteLineIf( _Trace, "%s: Adding Backup Record (%s: %u.%u) @ %u (%s)", __FUNCTION__,
                                                                            ToString( pg.Function ),
                                                                            pg.Location, pg.Instance,
                                                                            (Measurements::GenerationNone == savedGeneration) ? reportedGeneration
                                                                                                                              : savedGeneration,
                                                                            (Measurements::GenerationNone == savedGeneration) ? "Reported"
                                                                                                                              : "Saved" );
        presult->PeerReportedGeneration = Measurements::GenerationNone;
        presult->FetchingGeneration = Measurements::GenerationNone;
        presult->FetchCount = UINT8_MAX;
        presult->pNode = pnode;
        presult->pPeerNode = nullptr;
    }
}

MeasurementsBackupManager::BackupRecord* MeasurementsBackupManager::FindBackupRecord( MeasurementsFunction function,
                                                                                      uint8_t location, uint8_t instance )
{
    uint_fast8_t i = 0;
    for ( auto& record : _backupRecords )
    {
        if ( i++ >= _nbackupRecords )
        {
            return nullptr;
        }
        if ( (record.Function == function) && (record.Location == location) && (record.Instance == instance) )
        {
            return &record;
        }
    }
    // Should never get here...
    return nullptr;
}

void MeasurementsBackupManager::FetchNextMeasurement()
{
    bool success = false;
    switch ( _pbackupInProgress->Function )
    {
        case MeasurementsFunction::ACUControl:
            success = FetchNextACUControlMeasurement( *_pbackupInProgress );
            break;
        case MeasurementsFunction::JCUControl:
        case MeasurementsFunction::JCUControlS:
        case MeasurementsFunction::JCUControlR:
            success = FetchNextJCUControlMeasurement( *_pbackupInProgress );
            break;
        case MeasurementsFunction::PCUPropulsionLine:
            success = FetchNextPCUPropulsionLineMeasurement( *_pbackupInProgress );
            break;
        case MeasurementsFunction::CCUControl:
            success = FetchNextCCUControlMeasurement( *_pbackupInProgress );
            break;
        case MeasurementsFunction::DPI1:
        case MeasurementsFunction::DPI2:
        case MeasurementsFunction::DPI3:
            success = FetchNextDPIUExternalInterfaceMeasurement( *_pbackupInProgress );
            break;
        default:
            // ABORT!!!
            _pbackupInProgress->FetchCount = UINT8_MAX;
            break;
    }
    if ( !success )
    {
        Trace::WriteLineIf( _Trace, "%s: Backup Completed (%s: %u.%u) @ %u", __FUNCTION__, ToString( _pbackupInProgress->Function ),
                            _pbackupInProgress->Location,
                            _pbackupInProgress->Instance,
                            _pbackupInProgress->SavedGeneration );
        _pbackupInProgress->FetchingGeneration = Measurements::GenerationNone;
        _pbackupInProgress = nullptr;
    }
}

bool MeasurementsBackupManager::FetchNextACUControlMeasurement( BackupRecord& target )
{
    ISO11783Protocol::Address address = target.pNode->FirstPresentNetworkInfo()->Address;
    NetworkPortReference network = target.pNode->FirstPresentNetworkInfo()->NetworkID;
    auto* pport = NetworkService::Port( network );
    bool success = true;

    _requestParams.Clear();

    switch ( target.FetchCount )
    {
        case 0:
            PrepareNextIncrementalMeasurement( target, PGNGPSCharacteristics );
            break;
        // There are 3 (HJTypes::ControlAllocationMethod::Count) of these...
        case 1:
            PrepareNextIncrementalMeasurement( target, PGNVesselThrustAllocationEnvelope, 0 );
            break;
        case 2:
            PrepareNextIncrementalMeasurement( target, PGNVesselThrustAllocationEnvelope, 1 );
            break;
        case 3:
            PrepareNextIncrementalMeasurement( target, PGNVesselThrustAllocationEnvelope, 2 );
            break;
        case 4:
            PrepareNextIncrementalMeasurement( target, PGNMaximumVelocityMeasurements );
            break;
        case 5:
            PrepareNextIncrementalMeasurement( target, PGNAxisControllerCoefficients, static_cast<uint32_t>( VesselAxis::Surge ) );
            break;
        case 6:
            PrepareNextIncrementalMeasurement( target, PGNAxisControllerCoefficients, static_cast<uint32_t>( VesselAxis::Sway ) );
            break;
        case 7:
            PrepareNextIncrementalMeasurement( target, PGNAxisControllerCoefficients, static_cast<uint32_t>( VesselAxis::Yaw ) );
            break;
        case 8:
            PrepareNextIncrementalMeasurement( target, PGNVesselKinematicsMeasurements );
            break;
        case 9:
            PrepareNextIncrementalMeasurementByFileID( target, Measurements::SetupFileID );
            break;
        case 10:
            target.SavedGeneration = target.FetchingGeneration;
            // Deliberate Fall-Thru
        default:
            target.FetchCount = UINT8_MAX;
            success = false;
            break;
    }
    if ( success )
    {
        Trace::WriteLineIf( _Trace, "%s: (0x%08X)", __FUNCTION__, _requestParams.File.GetValue() );
        _requestor.Start( HJProtocol::PGNumber::PGNNVFile, *pport, network, address, &_requestParams );
    }
    return success;
}

bool MeasurementsBackupManager::FetchNextJCUControlMeasurement( BackupRecord& target )
{
    auto* pnetworkInfo = target.pNode->FirstPresentNetworkInfo();
    if ( pnetworkInfo == nullptr )
    {
        // Node is not present yet ... can't do a backup!
        return false;
    }

    ISO11783Protocol::Address address = pnetworkInfo->Address;
    NetworkPortReference network = pnetworkInfo->NetworkID;
    auto* pport = NetworkService::Port( network );
    bool success = true;

    _requestParams.Clear();

    switch ( target.FetchCount )
    {
        case 0:
            _requestParams.Directory.SetValue( _StorageNVDirectoryID );
            if ( target.Function == MeasurementsFunction::JCUControlR )
            {
                _requestParams.File.SetValue( HJ_FILEID_FROM_PGN_AND_QUALIFIER( PGNJetSetupAxisMeasurements, JetAxis::Reverse ) );
                // NOTE:- This will cause a double-increment of the Fetch Count, and is intentional so that the JCUControl-R steps over the
                // second fetching and doesn't back-up the Reverse twice
                target.FetchCount++;
            }
            else
            {
                _requestParams.File.SetValue( HJ_FILEID_FROM_PGN_AND_QUALIFIER( PGNJetSetupAxisMeasurements, JetAxis::Steering ) );
                if ( target.Function == MeasurementsFunction::JCUControlS )
                {
                    // NOTE:- This will cause a double-increment of the Fetch Count, and is intentional so that the JCUControl-S steps over the
                    // second fetching and doesn't back-up the Reverse
                    target.FetchCount++;
                }
            }
            target.FetchCount++;
            break;
        case 1:
            PrepareNextIncrementalMeasurement( target, PGNJetSetupAxisMeasurements, static_cast<uint32_t>( JetAxis::Reverse ) );
            break;

        case 2:
            PrepareNextIncrementalMeasurementByFileID( target, Measurements::SetupFileID );
            break;
        case 3:
            target.SavedGeneration = target.FetchingGeneration;
            // Deliberate Fall-Thru
        default:
            target.FetchCount = UINT8_MAX;
            success = false;
            break;
    }
    if ( success )
    {
        Trace::WriteLineIf( _Trace, "%s: (0x%08X)", __FUNCTION__, _requestParams.File.GetValue() );
        _requestor.Start( HJProtocol::PGNumber::PGNNVFile, *pport, network, address, &_requestParams );
    }
    return success;
}

bool MeasurementsBackupManager::FetchNextPCUPropulsionLineMeasurement( BackupRecord& target )
{
    ISO11783Protocol::Address address = target.pNode->FirstPresentNetworkInfo()->Address;
    NetworkPortReference network = target.pNode->FirstPresentNetworkInfo()->NetworkID;
    auto* pport = NetworkService::Port( network );
    bool success = true;

    _requestParams.Clear();

    switch ( target.FetchCount )
    {
        case 0:
            PrepareNextIncrementalMeasurement( target, PGNEngineSetupThrottleResponseMeasurements, static_cast<uint32_t>( ThrottleSurface::Primary ) );
            break;
        case 1:
            PrepareNextIncrementalMeasurement( target, PGNPropulsionLineSetupAxisMeasurements, static_cast<uint32_t>( JetAxis::Steering ) );
            break;
        case 2:
            PrepareNextIncrementalMeasurement( target, PGNPropulsionLineSetupAxisMeasurements, static_cast<uint32_t>( JetAxis::Reverse ) );
            break;
        case 3:
            PrepareNextIncrementalMeasurement( target, PGNStaticCavitationProtectionMeasurements );
            break;
        case 4:
            PrepareNextIncrementalMeasurement( target, PGNEngineSetupThrottleControllerCoefficients );
            break;
        case 5:
            PrepareNextIncrementalMeasurementByFileID( target, Measurements::SetupFileID );
            break;
        case 6:
            target.SavedGeneration = target.FetchingGeneration;
            // Deliberate Fall-Thru
        default:
            target.FetchCount = UINT8_MAX;
            success = false;
            break;
    }
    if ( success )
    {
        Trace::WriteLineIf( _Trace, "%s: (0x%08X)", __FUNCTION__, _requestParams.File.GetValue() );
        _requestor.Start( HJProtocol::PGNumber::PGNNVFile, *pport, network, address, &_requestParams );
    }
    return success;
}

// PENDING CAP: For Edison only.
//              FetchNextJCUControlMeasurement + FetchNextPCUPropulsionLineMeasurement +
//              Vessel Control Measurements
bool MeasurementsBackupManager::FetchNextCCUControlMeasurement( BackupRecord& target )
{
    auto* pnetworkInfo = target.pNode->FirstPresentNetworkInfo();
    if ( pnetworkInfo == nullptr )
    {
        // Node is not present yet ... can't do a backup!
        return false;
    }

    ISO11783Protocol::Address address = pnetworkInfo->Address;
    NetworkPortReference network = pnetworkInfo->NetworkID;
    auto* pport = NetworkService::Port( network );
    bool success = true;

    _requestParams.Clear();

    switch ( target.FetchCount )
    {
        case 0:
            PrepareNextIncrementalMeasurement( target, PGNJetSetupAxisMeasurements, static_cast<uint32_t>( JetAxis::Steering ) );
            break;
        case 1:
            PrepareNextIncrementalMeasurement( target, PGNJetSetupAxisMeasurements, static_cast<uint32_t>( JetAxis::Reverse ) );
            break;
        case 2:
            PrepareNextIncrementalMeasurement( target, PGNEngineSetupThrottleResponseMeasurements, static_cast<uint32_t>( ThrottleSurface::Primary ) );
            break;
        case 3:
            PrepareNextIncrementalMeasurement( target, PGNPropulsionLineSetupAxisMeasurements, static_cast<uint32_t>( JetAxis::Steering ) );
            break;
        case 4:
            PrepareNextIncrementalMeasurement( target, PGNPropulsionLineSetupAxisMeasurements, static_cast<uint32_t>( JetAxis::Reverse ) );
            break;
        case 5:
            PrepareNextIncrementalMeasurement( target, PGNStaticCavitationProtectionMeasurements );
            break;
        case 6:
            // VesselControl Measurement.
            PrepareNextIncrementalMeasurement( target, PGNThreeAxisControlSwayMeasurements );
            break;
        case 7:
            // VesselControl Measurement.
            PrepareNextIncrementalMeasurement( target, PGNThreeAxisControlThrottleMeasurements );
            break;
        case 8:
        case 9:
        case 10:
        case 11:
            {
                // VesselControl Measurement.
                // Backup Thrust Envelopes (we always backup all 4 P-Lines)
                uint_fast8_t index = target.FetchCount - 8;
                auto location = HamJet::Models::System::PropulsionLineMap::Location( index, Context::PropulsionLineCount() );
                PrepareNextIncrementalMeasurement( target, PGNJetThrustEnvelope, static_cast<uint32_t>( location ) );
            }
            break;
        case 12:
            // VesselControl Measurement.
            PrepareNextIncrementalMeasurement( target, PGNVesselThrottleMeasurements );
            break;
        case 13:
            PrepareNextIncrementalMeasurement( target, PGNEngineSetupThrottleControllerCoefficients );
            break;
        case 14:
            PrepareNextIncrementalMeasurementByFileID( target, Measurements::SetupFileID );
            break;
        case 15:
            target.SavedGeneration = target.FetchingGeneration;
            // Deliberate Fall-Thru
        default:
            target.FetchCount = UINT8_MAX;
            success = false;
            break;
    }
    if ( success )
    {
        Trace::WriteLineIf( _Trace, "%s: %d (0x%08X)", __FUNCTION__, target.FetchCount - 1, _requestParams.File.GetValue() );
        _requestor.Start( HJProtocol::PGNumber::PGNNVFile, *pport, network, address, &_requestParams );
    }
    return success;
}

bool MeasurementsBackupManager::FetchNextDPIUExternalInterfaceMeasurement( BackupRecord& target )
{
    auto* pnetworkInfo = target.pNode->FirstPresentNetworkInfo();
    if ( pnetworkInfo == nullptr )
    {
        // Node is not present yet ... can't do a backup!
        return false;
    }

    ISO11783Protocol::Address address = pnetworkInfo->Address;
    NetworkPortReference network = pnetworkInfo->NetworkID;
    auto* pport = NetworkService::Port( network );
    bool success = true;

    _requestParams.Clear();

    switch ( target.FetchCount )
    {
        case 0:
            PrepareNextIncrementalMeasurement( target, PGNDPInterfaceCalibrationMeasurements );
            break;

        case 1:
            PrepareNextIncrementalMeasurementByFileID( target, Measurements::SetupFileID );
            break;
        case 2:
            target.SavedGeneration = target.FetchingGeneration;
            // Deliberate Fall-Thru
        default:
            target.FetchCount = UINT8_MAX;
            success = false;
            break;
    }
    if ( success )
    {
        Trace::WriteLineIf( _Trace, "%s: (0x%08X)", __FUNCTION__, _requestParams.File.GetValue() );
        _requestor.Start( HJProtocol::PGNumber::PGNNVFile, *pport, network, address, &_requestParams );
    }
    return success;
}

void MeasurementsBackupManager::PrepareNextIncrementalMeasurement( BackupRecord& target, PGNumber pgNumber )
{
    auto fileID = HJ_FILEID_FROM_PGN( pgNumber );
    PrepareNextIncrementalMeasurementByFileID( target, fileID );
}

void MeasurementsBackupManager::PrepareNextIncrementalMeasurement( BackupRecord& target, PGNumber pgNumber, uint32_t qualifier )
{
    auto fileID = HJ_FILEID_FROM_PGN_AND_QUALIFIER( pgNumber, qualifier );
    PrepareNextIncrementalMeasurementByFileID( target, fileID );
}

void MeasurementsBackupManager::PrepareNextIncrementalMeasurementByFileID( BackupRecord& target, uint32_t fileID )
{
    _requestParams.Directory.SetValue( _StorageNVDirectoryID );
    _requestParams.File.SetValue( fileID );
    target.FetchCount++;
}
}
// namespace AVX3
