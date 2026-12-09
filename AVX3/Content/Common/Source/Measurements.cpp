/// Base class for managing Measurements for the other classes in this Node.
/// Has a very thin default implementation of "No Measurements".
///

#include "Measurements.h"
#include "MembershipManager.h"

#include "HJNetworkComms/NetworkService.h"
#include "HJFileSystem/FileSystemManager.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Types;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::DataAccess;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Comms::Network;
using namespace HamJet::Comms::NMEA2000;
using namespace HamJet::Protocols;


namespace AVX3
{

    void Measurements::Load()
    {
        if ( !Exists() )
        {
            Trace::WriteLineIf( _Trace, "%s: NO INSTANCE!!! WTF???", __FUNCTION__ );
            return;
        }
        auto& theInstance = Instance();
        Trace::WriteLineIf( _Trace, __FUNCTION__ );

        if ( theInstance.LoadMeasurements() )
        {
            theInstance._status = ErrorOK;

            if ( !IsInRange( theInstance._currentGeneration ) )
            {
                // We have Measurement(s) but no Generation! We must be an older Unit that pre-dates the Measurements Backup & Restore...
                Trace::WriteLine( "%s: INITIALIZING GENERATION!!!", __FUNCTION__ );
                theInstance._currentGeneration = _FirstGeneration;
                theInstance.SaveSetupFile();
            }
        }
        else
        {
            theInstance._status = ErrorNoEntry;
            if ( !theInstance.SetupIsValid() )
            {
                Trace::WriteLineIf( _Trace, "%s: No Measurements and No Valid Setup - Clearing Generation...", __FUNCTION__ );
                ClearGeneration();
            }
        }
        // Fire our trigger and notify the rest of the node
        // NOTE that the trigger is pulled regardless of the actual state of the Measurements.
        // Handlers are responsible for checking if the Measurements they need are actually present and correct.
        // 'Generation' has been cleared if nothing at all could be loaded.
        theInstance.PullUpdatedTrigger();

        // Send a burst of Statuses (Stati???) at a faster rate now that we're up and running
        theInstance._sendStatusCounter.Set( _OnChangeSendStatusCount );
        // Having just loaded, give ourselves some grace before kicking off any Restore via Peer Synchronisation
        theInstance._outOfDateGraceCounter = 0;
    }


    void Measurements::SetUp( MeasurementsFunction function )
    {
        Trace::WriteLineIf( _Trace, "%s(%s)", __FUNCTION__, ToString( function ) );

        SetUp( function, 0 );
    }

    void Measurements::SetUp( MeasurementsFunction function, uint8_t location, uint8_t instanceNumber/* = 0 */ )
    {
        if ( !Exists() )
        {
            Trace::WriteLineIf( _Trace, "%s: NO INSTANCE!!! WTF???", __FUNCTION__ );
            return;
        }
        auto& theInstance = Instance();
        Trace::WriteLineIf( _Trace, "%s(%s, %u, %u)", __FUNCTION__, ToString( function ), location, instanceNumber );

        // NOTE: There should be an NV File System available at this point!
        _DEBUG_ASSERT_( FileSystemManager::NVFileSystem() != nullptr );

        theInstance._function = function;
        theInstance._location = location;
        theInstance._instanceNumber = instanceNumber;

        theInstance.LoadSetupFile();
    }

    void Measurements::LoadSetupFile()
    {
        // Determine if this Setup is different from the last (or is the very first)
        MeasurementsStatus lastSetup;
        if ( FileSystemManager::LoadParameterGroup( _StorageNVDirectoryID, lastSetup ) )
        {
            if ( SetupIsValid() )
            {
                if ( ( lastSetup.Function != _function ) || ( lastSetup.Location != _location ) )
                {
                    Trace::WriteLineIf( _Trace, "%s: CHANGED!!! (%s != %s) || (%u != %u)", __FUNCTION__,
                                                ToString( lastSetup.Function ), ToString( _function ),
                                                lastSetup.Location, _location );
                    // Clear whatever we need to for having new Measurements (i.e. ERASE the Measurements directory if applicable...)
                    OnChangeOfPositionDetected();
                }
                else
                {
                    _currentGeneration = lastSetup.Generation;
                    Trace::WriteLineIf( _Trace, "%s: {%s: %u.%u} @ %u", __FUNCTION__,
                                                ToString( Function() ), Location(), InstanceNumber(), (uint8_t)_currentGeneration );
                }
            }
            else
            {
                // We weren't given a valid Setup (i.e. we have a bung Node Record) BUT we previously had a valid Setup!
                // Adopt our old Setup until we know different...
                _location = lastSetup.Location;
                _function = lastSetup.Function;
                _currentGeneration = lastSetup.Generation;
                Trace::WriteLineIf( _Trace, "%s: SETUP INVALID - REVERT TO LAST {%s: %u.%u} @ %u", __FUNCTION__,
                                            ToString( Function() ), Location(), InstanceNumber(), (uint8_t)_currentGeneration );
            }
        }
        else
        {
            // Either this is a brand new or erased Unit, or an older Unit that pre-dates the Measurements Backup & Restore.
            // In the last case we MUST NOT erase valid Measurements - so just save the current Setup if it's valid...
            Trace::WriteLineIf( _Trace, "%s: No Setup File...", __FUNCTION__ );
            SaveSetupFile();
        }
    }

    void Measurements::SaveSetupFile()
    {
        Trace::WriteLineIf( _Trace, "%s: {%s: %u.%u} @ %u", __FUNCTION__,
                                    ToString( Function() ), Location(), InstanceNumber(), (uint8_t)_currentGeneration );

        // NOTE that the 'None' Generation (ValidatedUInt8::NotFitted) is regarded as 'Valid'!!!
        // So we use 'InRange()' so that Generations 'None' and 'Error' never get saved...
        if ( IsValid( Function() ) && IsInRange( _currentGeneration ) && SetupIsValid() )
        {
            const MeasurementsStatus setup( Function(), Location(), InstanceNumber(), _currentGeneration );
            bool success = FileSystemManager::StoreParameterGroup( _StorageNVDirectoryID, setup );

            Trace::WriteLineIf( _Trace, "%s: %s Setup {%s: %u.%u} @ %u", __FUNCTION__, success ? "Saved" : "FAILED TO SAVE",
                                                                         ToString( Function() ), Location(), InstanceNumber(), (uint8_t)_currentGeneration );

            // Send a burst of Statuses (Stati???) at a faster rate whenever anything has changed
            Instance()._sendStatusCounter.Set( _OnChangeSendStatusCount );
        }
        else
        {
            Trace::WriteLineIf( _Trace, "%s: Setup INVALID - not saved...", __FUNCTION__ );
        }
    }


    void Measurements::SendStatus()
    {
        if ( Exists() )
        {
            auto& theInstance = Instance();
            theInstance._sendStatusCounter.Increment();
            if ( theInstance._sendStatusCounter.Value() <= 0 )
            {
                MeasurementsStatus message( theInstance._function, theInstance._location, theInstance._instanceNumber,
                                            theInstance._currentGeneration );
                if ( !NetworkService::Send( &message, MembershipManager::MembershipTxNetwork() ) )
                {
                    // We failed to Send! Go back one so we re-try next time round...
                    theInstance._sendStatusCounter.Decrement();
                }
            }
        }
    }

    void Measurements::Tick()
    {
        if ( Exists() )
        {
            Instance().PollRestore();
        }
    }

    void Measurements::PollRestore()
    {
        switch ( _restoreState )
        {
            case Idle:
                if ( (MembershipManager::SystemKey() != Key32::None) &&
                     IsValid( Function() ) &&
                     SetupIsValid() &&
                     (_currentGeneration == GenerationNone) &&
                     (FindBackupNodeNetworkInfo() != nullptr) )
                {
                     // Restore is due, kick off the process
                    _restoreState = RetrieveNext;
                    _restoreFileIndex = 0;
                    Trace::WriteLineIf( _Trace, "%s: Generation = None - KICK OFF!", __FUNCTION__ );
                }
                break;

            //////////////////////////////
            // Retrieve Measurements Files
            case RetrieveNext:
                // Kick off the next retrieval, if required
                _restoreFile = GetFileID( _restoreFileIndex );
                if ( _restoreFile == FileID::None )
                {
                    // No more files to retrieve - move on to retrieving the Setup (MeasurementsStatus)
                    _restoreState = SetupFile;
                }
                else
                {
                    // Make the request to the Backup
                    if ( RequestFile( _restoreFile ) )
                    {
                        // Bump our index for next time
                        ++_restoreFileIndex;
                        _restoreState = RetrieveWait;
                    }
                    else
                    {
                        // We can't current make our request, drop back to Idle and try again in due course
                        Trace::WriteLineIf( _Trace, "%s: FAILED to Request file 0x%08X", __FUNCTION__, _restoreFile );
                        _restoreState = Idle;
                    }
                }
                break;
            case RetrieveWait:
                // Wait for the file response
                break;

            //////////////////////////////
            // Retrieve Setup File
            case SetupFile:
                // Kick off the setup file retrieval (which contains the new generation)
                Trace::WriteLineIf( _Trace, "%s: Requesting Setup(Generation) file", __FUNCTION__ );

                _restoreFile = BackupSetupFileID();
                // Make the request to the Backup
                if ( RequestFile( _restoreFile ) )
                {
                    _restoreState = SetupFileWait;
                }
                else
                {
                    // We can't current make our request, drop back to Idle and try again in due course
                    _restoreState = Idle;
                }
                break;
            case SetupFileWait:
                // Wait for the file response
                break;
            case Success:
                // Reload the generation and all the measurements too and notify other code...
                LoadSetupFile();
                Trace::WriteLineIf( _Trace, "%s: DONE! Restored Generation %u", __FUNCTION__, _currentGeneration );
                if ( LoadMeasurements() )
                {
                    PullUpdatedTrigger();
                }
                // Having just loaded, give ourselves some grace before kicking off any Restore via Peer Synchronisation
                _outOfDateGraceCounter = 0;
                _restoreState = Idle;
                break;
        }
    }

    void Measurements::AdvanceToNextFile()
    {
        // Move to next stage/file
        if ( _restoreState == RetrieveWait )
        {
            _restoreState = RetrieveNext;
        }
        else if ( _restoreState == SetupFileWait )
        {
            _restoreState = Success;
        }
        else
        {
            _DEBUG_ASSERT_( false );
            // Should never happen - Leave state untouched...
        }
    }

    bool Measurements::RequestFile( FileID fileID )
    {
        bool success = false;
        const NodeNetworkInfo* pnetworkInfo = FindBackupNodeNetworkInfo();
        if ( ( pnetworkInfo != nullptr ) &&
             ( pnetworkInfo->NetworkID != LocalNetwork ) )
        {
            // Kill any previously running requests
            _requestor.Cancel();

            // Setup our PG
            _nvfileFields.Clear();
            _nvfileFields.Directory.SetValue( BackupDirectory() );
            _nvfileFields.File.SetValue( fileID );

            NetworkPort* pport = NetworkService::Port( pnetworkInfo->NetworkID );

            // Start the NMEA2000 request
            Trace::WriteLineIf( _Trace, "%s: %02u:0x%08X from %u.%u", __FUNCTION__, (uint32_t)BackupDirectory(), fileID.BaseValue(),
                                                                    pnetworkInfo->NetworkID, pnetworkInfo->Address );
            _requestor.Start( HJProtocol::PGNNVFile, *pport, pnetworkInfo->NetworkID, pnetworkInfo->Address, &_nvfileFields );
            success = true;
        }
        else
        {
            // else, Backup is not reachable! - we just ignore the start request for now ...
            Trace::WriteLineIf( _Trace, "%s: Cannot Contact Measurements Backup Node", __FUNCTION__ );
        }
        return success;
    }

    void Measurements::HandleRequestError( GroupFunction* pfunction )
    {
        if ( Exists() && (pfunction == &(Instance()._requestor)) )
        {
            Instance().HandleRequestFailed();
        }
    }

    void Measurements::HandleRequestFailed()
    {
        // Record the Error BEFORE we call Cancel()
        ErrorNo error = _requestor.LastError();
        Trace::WriteLineIf( _Trace, "%s: %s", __FUNCTION__, ToString( error ) );
        // FAILED! Woe!
        _restoreFile = FileID::None;
        // NOTE THAT THIS WILL CLEAR THE REQUESTOR'S Last Error!!! It sets it to 'ErrorOK'...
        _requestor.Cancel();

        if ( error == ErrorAgain )
        {
            Trace::WriteLineIf( _Trace, "%s: Unavailable - SKIPPING!", __FUNCTION__ );
            if ( _restoreState == SetupFileWait )
            {
                // There was no Setup File! An empty Backup we did find...
                if ( Instance().SetupIsValid() )
                {
                    // There was absolutely nothing to Restore from!
                    // Count this "No Measurements" state as our First Generation...
                    _currentGeneration = _FirstGeneration;
                    Instance().SaveSetupFile();
                }
                _restoreState = Idle;
            }
            else
            {
                // File doesn't exist - most likely the Measurement hasn't been created yet, or has been deliberately erased by a User action.
                // The latter can happen if we have a Peer that got deliberately erased and we didn't.
                // Delete any existing copy of this file, then just move along to the next Measurement and backup what we can...
                NVFileSystem* pfileSystem = FileSystemManager::NVFileSystem();
                if ( pfileSystem != nullptr )
                {
                    // We don't care if this succeeds or fails - it if fails, it is most likely 'cos the file didn't exist in the first place
                    (void)pfileSystem->DeleteFile( _StorageNVDirectoryID, _restoreFile );
                }
                AdvanceToNextFile();
            }
        }
        else
        {
            Trace::WriteLineIf( _Trace, "%s: ABORTING!", __FUNCTION__ );
            // Measurements file cannot be retrieved from the VCU for some reason ... shut the whole thing down
            // PENDING: If we have lost the VCU for some reason, we will get an ErrorTimeout, but we will abort here.
            // Perhaps we should track this failure and should kick the restore process again, once the (a) VCU is back?
            _currentGeneration = GenerationError;
            _restoreState = Idle;
        }
    }

    void Measurements::HandleNVFileMessage( const HJProtocol::NVFile& message,
                                            ISO11783Protocol::Address sourceAddress, NetworkPortReference sourceNetwork )
    {
        if ( Exists() )
        {
            if ( auto& requestor = Instance()._requestor;
                 requestor.IsRunning() && ( requestor.Address() == sourceAddress ) && ( requestor.NetworkPortReference() == sourceNetwork ) )
            {
                // This *IS* the droid we're looking for...
                Instance().HandleRequestSucceeded( message );
            }
        }
    }

    void Measurements::HandleRequestSucceeded( const HJProtocol::NVFile& message )
    {
        // We could also check for being in the right Restore State (i.e. a "Wait" state) - but that is already
        // effectively taken care of by checking that the Requestor is actually running...
        if ( ( message.Directory == BackupDirectory() ) && ( message.File == _restoreFile ) )
        {
            // We requested it! ... so, translate the ID back to a 'local' one (without Classifier) and store it
            // Locally, the file ID consists of just the PGN and Qualifier - we drop the classifiers
            // See HLDM#498
            FileID localFileID = LocalFileIDFrom( _restoreFile );

            Trace::WriteLineIf( _Trace, "%s: Saving File %02u:0x%08X", __FUNCTION__, (uint32_t)_StorageNVDirectoryID, localFileID );
            if ( FileSystemManager::WriteOrCreateFile( _StorageNVDirectoryID, localFileID, message.Content.Count(), message.Content.Data() ) )
            {
                AdvanceToNextFile();
            }
            else
            {
                // Ouch! - we can't write/create the file - abort the whole procedure
                _restoreState = Idle;
                _currentGeneration = GenerationError;
            }

            _restoreFile = FileID::None;
            _requestor.Done();
        }
    }

    FileID Measurements::LocalFileIDFrom( FileID backupFileID ) const
    {
        uint32_t pgn = PGN_FROM_HJFILEID( backupFileID );
        uint32_t qualifier = QUALIFIER_FROM_HJFILEID_WITH_CLASSIFIER( backupFileID );
        Trace::WriteLineIf( _Trace, "%s: pgn=%u, qual=%u", __FUNCTION__, pgn, qualifier );
        return HJ_FILEID_FROM_PGN_AND_QUALIFIER( pgn, qualifier );
    }

    void Measurements::OnChangeOfPositionDetected()
    {
        // Handle a change of Vessel or a change of Position within a Vessel
        // The default is to wipe the existing Measurements (in fact, the entire 'PersistentVariables' Directory).
        // This can be overridden by implementing classes...

        Trace::WriteLine( "%s: WIPING THE MEASUREMENTS!!!", __FUNCTION__ );
        // Wipe the Generation as we want this to trigger a Restore from Backup if that's possible
        ClearGeneration();
        // NOTE that this wipes the ENTIRE 'PersistentVariables' Directory (although some things will maintain themselves - such as
        // stored Vessel Key)
        // This will also trigger an attempt to Re-Save this Setup - but it will fail as we are now at 'Generation None'
        FileSystemManager::NVFileSystem()->EraseDirectory( _StorageNVDirectoryID );
    }


    void Measurements::HandleNewVesselKeyDetected()
    {
        if ( Exists() )
        {
            Instance().OnChangeOfPositionDetected();
        }
    }

    void Measurements::HandleDirectoryErased( File::DirectoryID directoryID )
    {
        if ( !Exists() )
        {
            return;
        }
        auto& theInstance = Instance();

        if ( _StorageNVDirectoryID == directoryID )
        {
            Trace::WriteLineIf( _Trace, __FUNCTION__ );

            // Measurements have been erased, re-create Setup (IF it is valid) update cache and trigger...
            if ( IsInRange( theInstance._currentGeneration ) )
            {
                // The erasure was triggered by an external means - so increment the Generation
                // This effectively means that the new Generation is "No Measurements"
                theInstance.AdvanceToNextGeneration();
                // RE-SAVE the current Setup (IF it is valid)...
                theInstance.SaveSetupFile();
            }
            theInstance.ResetMeasurements();
            // Fire our trigger and notify the rest of the node
            // Note that at this point the Measurements will be defaulted, and the Handlers are responsible
            // for checking if the Measurements they need are actually present and correct.
            theInstance.PullUpdatedTrigger();
        }
    }


    void Measurements::HandleMessage( const MeasurementsStatus& message,
                                      ISO11783Protocol::Address sourceAddress, NetworkPortReference sourceNetwork )
    {
        if ( !Exists() )
        {
            return;
        }
        auto& theInstance = Instance();

        if ( (message.Function == theInstance._function) &&
             (message.Location == theInstance._location) &&
             (message.Instance == theInstance._instanceNumber) )
        {
            // This is our Measurements Peer!
            // Not all Measurements implementations have a Peer. Since MeasurementsStatus messages are not "looped-back", those that are peer-less
            // will simply never see one.
            // NOTE that we only ever expect to see ONE Peer, or NONE (although the ONE may be seen on two Networks)

            // Check if we trust it...
            if ( !HamJet::SystemAccess::AVX3::NodeTracker::IsTrusted( sourceAddress, sourceNetwork ) )
            {
                // Nope! Abort...
                return;
            }

            static NetworkPortReference latchedNetwork = NoNetwork;

            if ( (latchedNetwork == NoNetwork) || (latchedNetwork == sourceNetwork) )
            {
                // Handle this one...
                latchedNetwork = sourceNetwork;
                if ( GenerationXIsNewerThanY( message.Generation, theInstance._currentGeneration ) )
                {
                    if ( ++theInstance._outOfDateGraceCounter >= _NewerPeerGraceCountOut )
                    {
                        Trace::WriteLineIf( _Trace, "%s: Out-Of-Sync with Peer (%u vs %u): Clearing Generation...", __FUNCTION__,
                                                                        (uint8_t)theInstance._currentGeneration, message.Generation );
                        theInstance._outOfDateGraceCounter = 0;
                        // Kick-off the attempted Restore from Backup...
                        ClearGeneration();
                        // Don't try to re-save the Setup File - leave it as it is so we hold our existing set-up until the
                        // Restore succeeds. If it fails - we'll just be back where we started...
                    }
                }
                else
                {
                    theInstance._outOfDateGraceCounter = 0;
                }
            }
            else
            {
                // Reset our latching so we latch to the next Network regardless. This is meant to simply stop double-counting from
                // receiving MeasurementsStatus messages from our Measurements Peer on two Networks.
                latchedNetwork = NoNetwork;
            }
        }
    }


    ValidatedUInt8 Measurements::NextGeneration() const
    {
        if ( IsInRange( _currentGeneration ) )
        {
            return ( _currentGeneration == ValidatedUInt8::Maximum ) ? _FirstGeneration + 1
                                                                     : _currentGeneration + 1;
        }
        else
        {
            // First Generation
            return _FirstGeneration;
        }
    }

    bool Measurements::GenerationXIsNewerThanY( ValidatedUInt8 genX, ValidatedUInt8 genY )
    {
        if ( !IsInRange( genX ) )
        {
            // If X is Bad, it cannot be better than Y
            return false;
        }
        else if ( !IsInRange( genY ) )
        {
            // If Y is Bad, X is only newer if it's "Not Bad"
            return IsInRange( genX );
        }
        else if ( genX == _FirstGeneration )
        {
            // If X is at "First Version" it's only better than Y if Y is "unwritten"
            return !IsInRange( genY );
        }
        else
        {
            // Compare mathematically to determine the newest. We assume these never get more than half-the-range- out-of-sync...
            return ( (int8_t)genX - (int8_t)genY ) > 0;
        }
    }

}
