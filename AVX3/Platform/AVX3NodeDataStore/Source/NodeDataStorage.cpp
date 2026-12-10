/// Static class providing a mechanism to store and retrieve node records and member maps non-volatile-like.
///

// Includes
#include "AVX3NodeDataStore/NodeDataStorage.h"

#include "HJDataUtilities/DataHelpers.h"
#include "HamRTime/Threading/AutoLock.h"

using namespace HamJet::Repositories::System::AVX3Node;

using namespace HamJet::Data::Utilities;

using namespace HamJet::Types;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;

using namespace HamJet::Protocols;

using namespace HamJet::DataAccess;
using namespace HamJet::RTE::Threading;
using namespace HamJet::RTE::Diagnostics;

namespace HamJet::Repositories::System::AVX3Node
{

    // Local Data

    FileSystem* NodeDataStorage::_pfileSystem = nullptr;
    PackageVersion NodeDataStorage::_packageVersion;

    const NodeDataStorage::NodeDataDirectorySet NodeDataStorage::_Instance0Directories =
    {
        static_cast<File::DirectoryID>(AVX3Types::DirectoryID::NodeRecordStore0),
        static_cast<File::DirectoryID>(AVX3Types::DirectoryID::MemberMapStore0),
        static_cast<File::DirectoryID>(AVX3Types::DirectoryID::RegistrationStore0)
    };

    const NodeDataStorage::NodeDataDirectorySet NodeDataStorage::_Instance1Directories =
    {
        static_cast<File::DirectoryID>(AVX3Types::DirectoryID::NodeRecordStore1),
        static_cast<File::DirectoryID>(AVX3Types::DirectoryID::MemberMapStore1),
        static_cast<File::DirectoryID>(AVX3Types::DirectoryID::RegistrationStore1)
    };


    NodeDataStorage::NodeDataDirectorySet NodeDataStorage::_activeDirectories = NodeDataStorage::_Instance0Directories;
    NodeDataStorage::NodeDataDirectorySet NodeDataStorage::_pendingDirectories = NodeDataStorage::_Instance1Directories;

    // Assume we're not a registration node until we're initialised as one
    bool NodeDataStorage::_isRegistrationNode( false );
    // Assume that we are up to date until we've checked to avoid faults on startup
    bool NodeDataStorage::_registrationIsRequired( false );
    Discrete NodeDataStorage::_crudAvailability( Discrete::Error );

    const uint8_t NodeDataStorage::_Instance0ActiveFlag = 0x0F;
    const uint8_t NodeDataStorage::_Instance1ActiveFlag = 0xF0;

    // Local Functions

    ErrorNo NodeDataStorage::Init( HamJet::DataAccess::FileSystem* pfileSystem,
                                   PackageVersion packageVersion, bool isRegistrationNode )
    {
        _DEBUG_ASSERT_( pfileSystem != nullptr );
        if (pfileSystem == nullptr)
        {
            return ErrorIllegal;
        }
        _isRegistrationNode = isRegistrationNode;
        _pfileSystem = pfileSystem;
        _packageVersion = packageVersion;
        return LoadActiveAndClearPending();
    }

    ErrorNo NodeDataStorage::LoadActiveAndClearPending()
    {
        ErrorNo result = ErrorOK;

        _DEBUG_ASSERT_( _pfileSystem != nullptr );
        if (_pfileSystem == nullptr)
        {
            return ErrorNotInitialised;

        }
        if (!_pfileSystem->FileExists(_ActiveSetFlagDirectory, _ActiveSetFlagFileID))
        {
            // The file telling us which directory is active is missing
            // This either means that no node records have been committed yet
            // OR something really bad has happened. We don't have any way of distinguishing
            // the two, so we'll assume everything is fine and leave the _activeDirectory pointing as _instance0DirectoryID
            // PENDING - Set ErrorDefaulted here to indicate we're defaulting to the default active directory?
            //           Calling code has to know this is a tolerable "error"
            result = ErrorDefaulted;
        }
        else
        {
            // Initialise activeFileID to an invalid value
            uint8_t activeFlag = 0xFF;
            result = _pfileSystem->ReadFile(_ActiveSetFlagDirectory, _ActiveSetFlagFileID, 1, &activeFlag);
            if (result != ErrorOK)
            {
                // Something has gone wrong! Abort!
                // Don't assert as this is a problem with the filesystem, not a coding error
            }
            else
            {
                if (activeFlag == _Instance0ActiveFlag)
                {
                    _activeDirectories = _Instance0Directories;
                    _pendingDirectories = _Instance1Directories;
                }
                else if (activeFlag == _Instance1ActiveFlag)
                {
                    _activeDirectories = _Instance1Directories;
                    _pendingDirectories = _Instance0Directories;
                }
                else
                {
                    // Something has gone very wrong!
                    _DEBUG_ASSERT_(activeFlag == _Instance0ActiveFlag || activeFlag == _Instance1ActiveFlag);
                    result = ErrorInvalid;
                }

            }
        }

        // Lock the active directories and unlock the pending
        // PENDING - lock is not  implemented yet and causes a debug assert
        //_pfileSystem->LockDirectory(_activeDirectories.MemberMapDirectory, true);
        //_pfileSystem->LockDirectory(_activeDirectories.NodeRecordDirectory, true);
        //_pfileSystem->LockDirectory(_activeDirectories.RegistrationDirectory, true);
        //_pfileSystem->LockDirectory(_pendingDirectories.MemberMapDirectory, false);
        //_pfileSystem->LockDirectory(_pendingDirectories.NodeRecordDirectory, false);
        //_pfileSystem->LockDirectory(_pendingDirectories.RegistrationDirectory, false);

        // Erase the pending directory
        result = _pfileSystem->EraseDirectory(_pendingDirectories.MemberMapDirectory);
        result = _pfileSystem->EraseDirectory(_pendingDirectories.NodeRecordDirectory);
        result = _pfileSystem->EraseDirectory(_pendingDirectories.RegistrationDirectory);

        if ( _isRegistrationNode )
        {
            CheckRegistration();
        }

        return result;
    }

    void NodeDataStorage::CheckRegistration()
    {
        RegistrationData currentRegistrationData;
        if ( RetrieveCurrentRegistrationData( currentRegistrationData ) == ErrorOK )
        {
            RegistrationData lastValidRegistrationData;
            if ( RetrieveLastValidRegistrationData( lastValidRegistrationData ) == ErrorOK )
            {
                // The two codes will match if our Registration is up to date
                SetRegistrationIsRequired( currentRegistrationData != lastValidRegistrationData );
            }
            else
            {
                // Either the file is not present, or something bad happened when reading it.
                // As we have a Current Registration this means Registration is required.
                SetRegistrationIsRequired( true );
            }
        }
        else
        {
            // No Current Registration (or couldn't read the file)
            // In this case we don't require Registration
            SetRegistrationIsRequired( false );
        }
    }

    void NodeDataStorage::SetRegistrationIsRequired( bool isRequired )
    {
        _registrationIsRequired = isRequired;

        if ( !_registrationIsRequired )
        {
            // Clear the Cumulative Registration Update Data.
            // Same as saving a blank instance.

            CumulativeRegistrationUpdateData crud;
            if ( Store( _activeDirectories.RegistrationDirectory, _CumulativeRegistrationUpdateDataFileID,
                        sizeof( CumulativeRegistrationUpdateData ), reinterpret_cast<const uint8_t*>( &crud ) ) == ErrorNo::ErrorOK )
            {
                _crudAvailability = crud.Availability();
            }
            else
            {
                _crudAvailability = Discrete::Error;
            }
        }
    }

    ErrorNo NodeDataStorage::StoreNodeRecord( GUID28 guid, NodeNumber node, uint32_t size, const uint8_t* pdata )
    {
        _DEBUG_ASSERT_( _pendingDirectories.NodeRecordDirectory != _activeDirectories.NodeRecordDirectory );
        return StoreRecord( _pendingDirectories.NodeRecordDirectory, guid, node, size, pdata );
    }

    ErrorNo NodeDataStorage::StoreMemberMap( GUID28 guid, NodeNumber node, uint32_t size, const uint8_t* pdata )
    {
        _DEBUG_ASSERT_( _pendingDirectories.MemberMapDirectory != _activeDirectories.MemberMapDirectory );
        return StoreRecord( _pendingDirectories.MemberMapDirectory, guid, node, size, pdata );
    }

    ErrorNo NodeDataStorage::StoreCRUD( const CumulativeRegistrationUpdateData& crud )
    {
        _DEBUG_ASSERT_( _pendingDirectories.RegistrationDirectory != _activeDirectories.RegistrationDirectory );
        // We're saving to the PENDING - DON'T update _crudAvailability...
        return Store( _pendingDirectories.RegistrationDirectory, _CumulativeRegistrationUpdateDataFileID,
                    sizeof( CumulativeRegistrationUpdateData ), reinterpret_cast<const uint8_t*>(&crud) );
    }

    ErrorNo NodeDataStorage::StoreCurrentRegistrationData( Key32 unitGUIDDigest, bool toActive /*=false*/ )
    {
        _DEBUG_ASSERT_( _pendingDirectories.RegistrationDirectory != _activeDirectories.RegistrationDirectory );
        // Create Registration Data from the given unit GUID digest and the Package Version of the currently running application.
        RegistrationData currentRegistrationData( unitGUIDDigest, _packageVersion );
        auto& directorySet = toActive ? _activeDirectories : _pendingDirectories;

        ErrorNo result = Store( directorySet.RegistrationDirectory, _CurrentRegistrationFileID,
            sizeof( RegistrationData ), reinterpret_cast<const uint8_t*>(&currentRegistrationData) );
        if ( result == ErrorNo::ErrorOK )
        {
            RegistrationData lastValidRegistrationData;
            result = RetrieveLastValidRegistrationData( lastValidRegistrationData );
            if ( result == ErrorNo::ErrorNoEntry )
            {
                // This is fine, the current registration has never been registered.
                // Nothing to do here except return that we stored the new Registration Code OK.
                result = ErrorNo::ErrorOK;
            }
            else if ( result == ErrorNo::ErrorOK )
            {
                if ( !toActive && (currentRegistrationData == lastValidRegistrationData) )
                {
                    // We have been given a new "Pending" code to store, but it's the same as the LastValid Registration
                    // in the Active directory. Re-confirm this Code in the Pending directory.
                    result = Store( _pendingDirectories.RegistrationDirectory, _LastValidRegistrationFileID,
                        sizeof( RegistrationData ), reinterpret_cast<const uint8_t*>(&currentRegistrationData) );
                    if ( result == ErrorOK )
                    {
                        // We don't need to re-check anything, the Current Registration Code should now
                        // match the Last Valid Registration Code.
                        SetRegistrationIsRequired( false );
                    }
                }
                else if ( toActive && (currentRegistrationData != lastValidRegistrationData) )
                {
                    // We have been given a new "Active" code to store, but it's different to the LastValid Registration
                    // in the Active directory. Clear this Code from the Active directory.
                    (void)_pfileSystem->DeleteFile( _pendingDirectories.RegistrationDirectory, _LastValidRegistrationFileID );
                    SetRegistrationIsRequired( true );
                }
                else
                {
                    // Do nothing. When we flip the pending directory to active it will re-check anyway.
                }
            }
            else
            {
                // An actual problem, which we should return.
            }
        }

        return result;
    }

    ErrorNo NodeDataStorage::ConfirmCurrentRegistrationData( FiveDigitPIN registrationCode )
    {
        ErrorNo result = ErrorNo::ErrorInvalid;
        if ( IsInRange( registrationCode ) )
        {
            RegistrationData registrationData;
            result = RetrieveCurrentRegistrationData( registrationData );

            if ( result == ErrorNo::ErrorOK )
            {
                if ( registrationData.Confirm( registrationCode ) == false )
                {
                    result = ErrorNo::ErrorAccess;
                }
                else
                {
                    // Note: This stores straight into the Active Directory as this should happen well after the
                    // original Node Data Retrieval activity
                    result = Store( _activeDirectories.RegistrationDirectory, _LastValidRegistrationFileID,
                        sizeof( RegistrationData ), reinterpret_cast<const uint8_t*>(&registrationData) );
                    if ( result == ErrorOK )
                    {
                        // We don't need to re-check anything, the Current Registration Code should now
                        // match the Last Valid Registration Code.
                        SetRegistrationIsRequired( false );
                    }
                }
            }
        }

        return result;
    }

    bool NodeDataStorage::CumulativeRegistrationUpdateDataIsAvailable()
    {
        if ( _crudAvailability == Discrete::Error )
        {
            CumulativeRegistrationUpdateData crud;
            ErrorNo result = RetrieveCumulativeRegistrationUpdateData( crud );

            if ( result == ErrorNo::ErrorOK )
            {
                _crudAvailability = crud.Availability();
            }
        }
        // Be pessimistic and assume there is no data unless we know for sure there is...
        return ( _crudAvailability == Discrete::On );
    }

    ErrorNo NodeDataStorage::MergeRegistrationUpdateData( GUID28 removedUnitGUID,
                                                          GUID28 addedUnitGUID )
    {
        ErrorNo result = ErrorNo::ErrorInvalid;
        if ( IsInRange( removedUnitGUID ) &&
             IsInRange( addedUnitGUID ) )
        {
            CumulativeRegistrationUpdateData crud;
            result = RetrieveCumulativeRegistrationUpdateData( crud );

            if ( result != ErrorNo::ErrorNotInitialised )
            {
                if ( crud.Merge( removedUnitGUID, addedUnitGUID ) )
                {
                    // NOTE: This stores straight into the Active Directory as this should happen after the original Node Data Retrieval has
                    // been committed from Pending to Active
                    result = Store( _activeDirectories.RegistrationDirectory, _CumulativeRegistrationUpdateDataFileID,
                                    sizeof( CumulativeRegistrationUpdateData ), reinterpret_cast<const uint8_t*>( &crud ) );
                    if ( result == ErrorNo::ErrorOK )
                    {
                        _crudAvailability = crud.Availability();
                    }
                    else
                    {
                        _crudAvailability = Discrete::Error;
                    }
                }
                else
                {
                    result = ErrorNo::ErrorInvalid;
                }
            }
        }

        return result;
    }

    ErrorNo NodeDataStorage::RetrieveCumulativeRegistrationUpdateData( CumulativeRegistrationUpdateData::UnitGUIDArray& removedUnitGUIDs,
                                                                       CumulativeRegistrationUpdateData::UnitGUIDArray& addedUnitGUIDs,
                                                                       bool& isValid )
    {
        ErrorNo result = ErrorNo::ErrorInvalid;

        CumulativeRegistrationUpdateData crud;
        result = RetrieveCumulativeRegistrationUpdateData( crud );

        if ( result == ErrorNo::ErrorOK )
        {
            CopyArray( removedUnitGUIDs, crud.RemovedUnits() );
            CopyArray( addedUnitGUIDs, crud.AddedUnits() );
            isValid = !crud.CapacityOverflowed();
        }

        return result;
    }

    ErrorNo NodeDataStorage::StoreRecord(File::DirectoryID directory, GUID28 guid, NodeNumber node, uint32_t size, const uint8_t* pdata)
    {
        ErrorNo result = ErrorNo::ErrorOK;
        const File::FileID firstChunkFileId = GetRecordFileId( guid, node, RecordChunk::First );
        const File::FileID secondChunkFileId = GetRecordFileId( guid, node, RecordChunk::Second );
        if ( size > MaximumChunkSize )
        {
            result = Store( directory, firstChunkFileId, MaximumChunkSize, pdata );
            if ( result == ErrorNo::ErrorOK )
            {
                // size - MaximumChunkSize cannot wrap here due to the above check for size > MaximumChunkSize,
                // similarly pdata + MaximumChunkSize will still be a valid pointer.
                // PENDING: Note that if size > 2 * MaximumChunkSize, the second chunk will fail to store with ErrorInvalid,
                // but we don't report a failure here which means we'll happily hand out the first block to anyone that asks for
                // it which causes CRC failures in the handling node.
                result = Store( directory, secondChunkFileId, size - MaximumChunkSize, pdata + MaximumChunkSize );
            }
        }
        else
        {
            result = Store( directory, firstChunkFileId, size, pdata );
            // Clean up any leftover second chunks:
            if ( result == ErrorNo::ErrorOK )
            {
                (void)Delete( directory, secondChunkFileId );
            }
        }
        Debug::WriteLine( "%s: Completed storing to GUID: %u, NodeNumber %u", __FUNCTION__,
                          guid.BaseValue(), node.BaseValue() );

        return result;
    }

    ErrorNo NodeDataStorage::Store( File::DirectoryID directory, File::FileID file, uint32_t size, const uint8_t* pdata )
    {
        _DEBUG_ASSERT_( _pfileSystem != nullptr );
        if ( _pfileSystem == nullptr )
        {
            return ErrorNotInitialised;

        }
        if ( pdata == nullptr )
        {
            _DEBUG_ASSERT_( pdata != nullptr );
            return ErrorIllegal;
        }

        // Lock - prevent another thread creating a file between the delete and create
        // This also prevents this section being accessed whilst a Commit operation is in progress
        AutoLock lock( _pfileSystem->FileSystemMutex() );

        ErrorNo result = ErrorOK;

        if ( _pfileSystem->FileExists( directory, file ) )
        {
            result = _pfileSystem->WriteFile( directory, file, size, pdata );
        }
        else
        {
            result = _pfileSystem->CreateFile( directory, file, size, pdata );
        }
        return result;
    }

    ErrorNo NodeDataStorage::Delete( HamJet::DataAccess::File::DirectoryID directory, HamJet::DataAccess::File::FileID file )
    {
        _DEBUG_ASSERT_( _pfileSystem != nullptr );
        if ( _pfileSystem == nullptr )
        {
            return ErrorNotInitialised;
        }

        // Lock - prevent another thread creating a file between the delete and create
        // This also prevents this section being accessed whilst a Commit operation is in progress
        AutoLock lock( _pfileSystem->FileSystemMutex() );

        return _pfileSystem->DeleteFile( directory, file );
    }

    ErrorNo NodeDataStorage::RetrieveCurrentRegistrationData( RegistrationData& registrationData )
    {
        _DEBUG_ASSERT_( _pendingDirectories.NodeRecordDirectory != _activeDirectories.NodeRecordDirectory );
        _DEBUG_ASSERT_( _pfileSystem != nullptr );
        if ( _pfileSystem == nullptr )
        {
            return ErrorNo::ErrorNotInitialised;
        }
        // Lock - is done in ReadFile and may block this operation whilst a Commit operation is in progress
        ErrorNo result = _pfileSystem->ReadFile( _activeDirectories.RegistrationDirectory, _CurrentRegistrationFileID,
                                                 sizeof( RegistrationData ), reinterpret_cast<uint8_t*>( &registrationData ) );

        if ( result == ErrorNo::ErrorOK )
        {
            // Update the stored Registration Data with the current Package Version first.
            // No point in saving this back to the file as this is the ONLY place that reads the Current Registration File.
            registrationData.Update( _packageVersion );
        }

        return result;
    }

    ErrorNo NodeDataStorage::RetrieveLastValidRegistrationData( RegistrationData& registrationData )
    {
        _DEBUG_ASSERT_( _pendingDirectories.RegistrationDirectory != _activeDirectories.RegistrationDirectory );
        _DEBUG_ASSERT_( _pfileSystem != nullptr );
        if ( _pfileSystem == nullptr )
        {
            return ErrorNotInitialised;
        }
        // Lock - is done in ReadFile and may block this operation whilst a Commit operation is in progress
        return _pfileSystem->ReadFile( _activeDirectories.RegistrationDirectory, _LastValidRegistrationFileID,
                                       sizeof( RegistrationData ), reinterpret_cast<uint8_t*>( &registrationData ) );
    }

    ErrorNo NodeDataStorage::RetrieveCumulativeRegistrationUpdateData( CumulativeRegistrationUpdateData& crud )
    {
        _DEBUG_ASSERT_( _pendingDirectories.RegistrationDirectory != _activeDirectories.RegistrationDirectory );
        _DEBUG_ASSERT_( _pfileSystem != nullptr );
        if ( _pfileSystem == nullptr )
        {
            return ErrorNotInitialised;
        }
        // Lock - is done in ReadFile and may block this operation whilst a Commit operation is in progress
        return _pfileSystem->ReadFile( _activeDirectories.RegistrationDirectory, _CumulativeRegistrationUpdateDataFileID,
                                       sizeof( CumulativeRegistrationUpdateData ), reinterpret_cast<uint8_t*>( &crud ) );
    }

    Error NodeDataStorage::RetrieveNodeRecord(GUID28 guid, NodeNumber node, uint32_t size, uint8_t* pdata, uint32_t* pdataLength)
    {
        _DEBUG_ASSERT_(_pendingDirectories.NodeRecordDirectory != _activeDirectories.NodeRecordDirectory);
        return RetrieveRecord(_activeDirectories.NodeRecordDirectory, guid, node, size, pdata, pdataLength);
    }

    ErrorNo NodeDataStorage::RetrieveMemberMap(GUID28 guid, NodeNumber node, uint32_t size, uint8_t* pdata, uint32_t* pdataLength)
    {
        // We don't have any Diagnostics exposed for Member Map Retrieval failures, so just report the ErrorNo and ignore the Diagnostic.
        _DEBUG_ASSERT_(_pendingDirectories.MemberMapDirectory != _activeDirectories.MemberMapDirectory);
        return RetrieveRecord(_activeDirectories.MemberMapDirectory, guid, node, size, pdata, pdataLength).Value();
    }

    ErrorNo NodeDataStorage::RetrieveNextNodeRecord(GUID28 previousGuid, NodeNumber previousNode,
        GUID28& nextGuid, NodeNumber& nextNode, uint32_t size, uint8_t* pdata, uint32_t* pdataLength)
    {
        _DEBUG_ASSERT_(_pendingDirectories.NodeRecordDirectory != _activeDirectories.NodeRecordDirectory);
        return RetrieveNextRecord(_activeDirectories.NodeRecordDirectory, previousGuid, previousNode, nextGuid, nextNode, size, pdata, pdataLength);
    }

    ErrorNo NodeDataStorage::RetrieveNextMemberMap(GUID28 previousGuid, NodeNumber previousNode,
        GUID28& nextGuid, NodeNumber& nextNode, uint32_t size, uint8_t* pdata, uint32_t* pdataLength)
    {
        _DEBUG_ASSERT_(_pendingDirectories.MemberMapDirectory != _activeDirectories.MemberMapDirectory);
        return RetrieveNextRecord(_activeDirectories.MemberMapDirectory, previousGuid, previousNode, nextGuid, nextNode, size, pdata, pdataLength);
    }

    Error NodeDataStorage::RetrieveRecord( File::DirectoryID directory, GUID28 guid, NodeNumber node,
                                           uint32_t size, uint8_t* pdata, uint32_t* pdataLength )
    {
        _DEBUG_ASSERT_( _pfileSystem != nullptr );
        if (_pfileSystem == nullptr)
        {
            return Error{ ErrorNotInitialised };

        }
        if (pdata == nullptr)
        {
            _DEBUG_ASSERT_(pdata != nullptr);
            _DEBUG_ASSERT_(pdataLength != nullptr);
            return Error{ ErrorIllegal };
        }

        File::FileID fileId = GetRecordFileId( guid, node, RecordChunk::First );

        // Lock - is done in ReadFile and may block this operation whilst a Commit operation is in progress
        uint32_t chunkSize = 0;
        const ErrorNo firstChunk = _pfileSystem->ReadFile( directory, fileId, size, pdata, &chunkSize );

        // If the first chunk used up all the given size of pdata, do not attempt to read the second chunk.
        // Instead, assume it doesn't exist, as we have no more space to read it into.
        // This will almost never happen, but we do need to check to be defensive to ensure we never write
        // outside the given buffer.
        // We do not check size or chunkSize against MaximumChunkSize here:
        // 1) size is currently *always* larger than MaximumChunkSize
        // 2) not checking means this logic will always work, even if MaximumChunkSize changes.
        uint32_t secondChunkSize = 0;
        Error result{};
        if ( ( firstChunk == ErrorNo::ErrorOK ) &&
             ( size > chunkSize ) )
        {
            fileId = GetRecordFileId( guid, node, RecordChunk::Second );
            // size - chunkSize is guaranteed not to wrap by the above check for size > chunkSize.
            // If this check fails there isn't any space for a second chunk, in the memory given.
            // Given that this check has succeeded here, pdata + chunkSize will also be a valid pointer.
            ErrorNo secondChunk = _pfileSystem->ReadFile( directory, fileId, size - chunkSize, pdata + chunkSize, &secondChunkSize );
            if ( secondChunk != ErrorNo::ErrorNoEntry )
            {
                // Will be OK if a second chunk was read, or if there is an error this is now our overall result to report
                if ( secondChunk != ErrorNo::ErrorOK )
                {
                    result = { secondChunk, "Error reading the optional second chunk" };
                }
                // else: Both chunks are OK, leave result as OK
            }
            // else: Leave result as OK, second chunks are not mandatory
        }
        else
        {
            // Something wrong with the first chunk:
            result = Error{ firstChunk };
        }

        if ( pdataLength != nullptr )
        {
            *pdataLength = chunkSize + secondChunkSize;
        }

        return result;
    }

    ErrorNo NodeDataStorage::RetrieveNextRecord(File::DirectoryID directory, GUID28 previousGuid, NodeNumber previousNode,
       GUID28& nextGuid, NodeNumber& nextNode, uint32_t size, uint8_t* pdata, uint32_t* pdataLength)
    {
        _DEBUG_ASSERT_( _pfileSystem != nullptr );
        if (_pfileSystem == nullptr)
        {
            return ErrorNotInitialised;
        }

        if (pdata == nullptr)
        {
            _DEBUG_ASSERT_(pdata != nullptr);
            _DEBUG_ASSERT_(pdataLength != nullptr);
            return ErrorIllegal;
        }

        File::FileID fileId = GetRecordFileId( previousGuid, previousNode, RecordChunk::First );

        // A bit scary due to the potential for an infinite loop, but as we can encounter second chunks for the previous Node,
        // or other Nodes, we need to be able to ignore them and hunt for the next first chunk of a different Node.
        // We can then go back or forwards to find the second chunk later.
        // This loop is guaranteed to exit by way of early return when either:
        // the next Record is (fully) read from the file system, or any read fails.
        for ( ;; )
        {
            File::FileID nextFileId = File::FileID::None;
            uint32_t chunkSize = 0;
            // Lock - is done in ReadNextFile and may block this operation whilst a Commit operation is in progress
            ErrorNo err = _pfileSystem->ReadNextFile( directory, fileId, nextFileId, size, pdata, &chunkSize );

            if ( err == ErrorNo::ErrorOK )
            {
                const auto fileInfo = GetRecordFileInformation( nextFileId );
                if ( ( ( fileInfo.GUID != previousGuid ) ||
                       ( fileInfo.Node != previousNode ) ) &&
                     ( fileInfo.Chunk == RecordChunk::First ) )
                {
                    // We have just successfully read the first chunk for the next Node
                    nextGuid = fileInfo.GUID;
                    nextNode = fileInfo.Node;

                    // If the first chunk used up all the given size of pdata, do not attempt to read the second chunk.
                    // Instead, assume it doesn't exist, as we have no more space to read it into.
                    // This will almost never happen, but we do need to check to be defensive to ensure we never write
                    // outside the given buffer.
                    // We do not check size or chunkSize against MaximumChunkSize here:
                    // 1) size is currently *always* larger than MaximumChunkSize
                    // 2) not checking means this logic will always work, even if MaximumChunkSize changes.
                    ErrorNo secondChunkErr = ErrorNo::ErrorNoEntry;
                    uint32_t secondChunkSize = 0;
                    if ( size > chunkSize )
                    {
                        const auto secondChunkFileId = GetRecordFileId( fileInfo.GUID, fileInfo.Node, RecordChunk::Second );
                        // size - chunkSize is guaranteed not to wrap by the above check for size > chunkSize.
                        // If this check fails there isn't any space for a second chunk, in the memory given.
                        // Given that this check has succeeded here, pdata + chunkSize will also be a valid pointer.
                        secondChunkErr = _pfileSystem->ReadFile( directory, secondChunkFileId,
                                                                 ( size - chunkSize ), ( pdata + chunkSize ),
                                                                 &secondChunkSize );
                    }

                    if ( pdataLength != nullptr )
                    {
                        *pdataLength = chunkSize + secondChunkSize;
                    }

                    // If both chunks are OK, then we're all OK.
                    // If the second chunk exists but was truncated, the whole Record is truncated.
                    // Similarly if something else went wrong reading the second chunk, report it back.
                    // However, if there wasn't a second chunk, that's fine as it's not mandatory.
                    return ( secondChunkErr == ErrorNoEntry ) ? ErrorNo::ErrorOK : secondChunkErr;
                }
                else
                {
                    // Skip over any extra files for the previous node, or anything that's not a first chunk.
                    fileId = nextFileId;
                }
            }
            else
            {
                // There was an error - probably ErrorNoEntry which signals the end of iteration
                return err;
            }
        }

        // Unreachable:
        return ErrorNo::ErrorInternal;
    }

    ErrorNo NodeDataStorage::CommitPending()
    {
        _DEBUG_ASSERT_( _pfileSystem != nullptr );
        if (_pfileSystem == nullptr)
        {
            return ErrorNotInitialised;
        }

        // Lock to prevent other threads entering while we are doing this.
        // Also prevents store and retrieve whilst committing
        AutoLock lock(_pfileSystem->FileSystemMutex());

        // Lock pending directory
        ErrorNo result = ErrorOK;

        // Create the file for storing the active directory pointer, if it doesn't exist
        if (!_pfileSystem->FileExists(_ActiveSetFlagDirectory, _ActiveSetFlagFileID))
        {
            // Create the file as an empty file
            result = _pfileSystem->CreateFile(_ActiveSetFlagDirectory, _ActiveSetFlagFileID, 1, nullptr);
        }

        if (result != ErrorOK)
        {
            // The file didn't exist, and something went wrong with the create!
            _DEBUG_ASSERT_(result != ErrorOK);
        }
        else
        {
            uint8_t activeFlag;
            if (_pendingDirectories.NodeRecordDirectory == _Instance0Directories.NodeRecordDirectory)
            {
                // Set instance 0 to be active
                activeFlag = _Instance0ActiveFlag;
            }
            else
            {
                // Set instance 1 to be active
                activeFlag = _Instance1ActiveFlag;
            }
            // Change active directory pointer on disk
            result = _pfileSystem->WriteFile(_ActiveSetFlagDirectory, _ActiveSetFlagFileID, 1, &activeFlag);
            // Force an update of the CRUD Availability state the next time someone asks for it...
            _crudAvailability = Discrete::Error;
        }

        if (result != ErrorOK)
        {
            // Something went wrong writing the active directory pointer to disk
            _DEBUG_ASSERT_(result != ErrorOK);
        }
        else
        {
            // Update the active and pending directory flags and wipe the pending directory
            result = LoadActiveAndClearPending();
        }

        return result;
    }

    bool NodeDataStorage::HasNodeRecord(GUID28 guid, NodeNumber node)
    {
        _DEBUG_ASSERT_(_pendingDirectories.NodeRecordDirectory != _activeDirectories.NodeRecordDirectory);
        return HasRecord(_activeDirectories.NodeRecordDirectory, guid, node);
    }

    bool NodeDataStorage::HasMemberMap(GUID28 guid, NodeNumber node)
    {
        _DEBUG_ASSERT_(_pendingDirectories.NodeRecordDirectory != _activeDirectories.NodeRecordDirectory);
        return HasRecord(_activeDirectories.MemberMapDirectory, guid, node);
    }

    bool NodeDataStorage::HasRecord(File::DirectoryID directory, GUID28 guid, NodeNumber node)
    {
        _DEBUG_ASSERT_( _pfileSystem != nullptr );
        if (_pfileSystem == nullptr)
        {
            // ErrorNotInitialised
            return false;
        }
        // Only need to check the first chunk for existence, the second can be assumed to exist if needed
        File::FileID fileId = GetRecordFileId(guid, node, RecordChunk::First);
        return _pfileSystem->FileExists(directory, fileId);
    }

    File::FileID NodeDataStorage::GetRecordFileId(GUID28 guid, NodeNumber node, RecordChunk chunk )
    {
        // PENDING: chunking Removal:
        // This is only a temporary limitation to support Node Record chunking.
        _DEBUG_ASSERT_( node <= 0x7 );
        if ( node > 0x7 )
        {
            return File::FileID::None;
        }
        return
        {
            ( (uint32_t)guid << 4 ) |
            ( ( (uint32_t)chunk & 0x1 ) << 3 ) |
            ( (uint8_t)node & 0x07 )
        };
    }

    NodeDataStorage::RecordFileInformation NodeDataStorage::GetRecordFileInformation( HamJet::DataAccess::File::FileID fileID )
    {
        // PENDING: chunking Removal: Set NodeNumber mask back to 0xF
        return
        {
            static_cast<GUID28>( ( (uint32_t)fileID >> 4 ) & 0x0FFFFFFF ),
            static_cast<NodeNumber>( (uint32_t)fileID & 0x00000007 ),
            static_cast<RecordChunk>( ( (uint32_t)fileID >> 3 ) & 0x1 )
        };
    }
}
