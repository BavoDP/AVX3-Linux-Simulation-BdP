/// A Non-Volatile FileSystem. Implements the FileSystem Interface with an NVDriver.
///

// Includes
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Memory/WorkingObject.h"
#include "HamRTime/Threading/AutoLock.h"
#include "HamRTime/Utilities/CRC32STM.h"

#include "HJDataUtilities/Enum.h"

#include "HJFileSystem/Extensions/NVFileSystem.h"
#include "HJFileSystem/Extensions/NVStorage.h"

using HamJet::RTE::Diagnostics::Trace;
using HamJet::RTE::Diagnostics::ScopedInterval;
using namespace HamJet::Data::Utilities;

namespace
{

class RetTrace
{
public:
    RetTrace( const bool& trace, const char* function, const ErrorNo& result ) :
        _trace( trace ),
        _function( function ),
        _result( result ),
        _count( )
    { }

    RetTrace( const bool& trace, const char* function, const ErrorNo& result, const uint32_t* count ) :
        _trace( trace ),
        _function( function ),
        _result( result ),
        _count( count )
    { }

    ~RetTrace()
    {
        if ( _count.has_value() )
        {
            Trace::WriteLineIf( _trace, "%s: %s [%u]", _function, _result == ErrorOK ? "OK!" : "FAIL :-(", *_count == nullptr ? UINT32_MAX : **_count );
        }
        else
        {
            Trace::WriteLineIf( _trace, "%s: %s", _function, _result == ErrorOK ? "OK!" : "FAIL :-(" );
        }
    }
private:
    const bool& _trace;
    const char* _function;
    const ErrorNo& _result;
    const std::optional<const uint32_t*> _count;
};

}

namespace HamJet::DataAccess
{
    using WorkingBlock = HamJet::RTE::Memory::WorkingObject<Block>;

    // Local Functions

    NVFileSystem::NVFileSystem( HamJet::Drivers::NVDriver* pdriver,
                                HamJet::RTE::Diagnostics::IntervalDiagnostic& fileSaveTimeDiagnostic )
    {
        Init( pdriver, fileSaveTimeDiagnostic );
    }

    void NVFileSystem::Init( HamJet::Drivers::NVDriver* pdriver, HamJet::RTE::Diagnostics::IntervalDiagnostic& fileSaveTimeDiagnostic )
    {
        _DEBUG_ASSERT_( pdriver != nullptr );
        _pfileSaveTime = &fileSaveTimeDiagnostic;
        _storage.Init( pdriver );
        _storage.CheckStorage( _inputWorkingMemory );
    }

    ErrorNo NVFileSystem::CreateFile( File::DirectoryID directoryID, File::FileID fileID, uint32_t size, const void* pdata /*=nullptr*/,
                                      uint8_t majorVersion /*=0*/, uint8_t minorVersion /*=0*/ )
    {
        ErrorNo result = ErrorNo::ErrorOK;
        Trace::WriteLineIf( _Trace, "%s: %02u:0x%08X [%u] ...", __FUNCTION__, ( uint8_t )directoryID, fileID, size );
        RetTrace ret( _Trace, __FUNCTION__, result );

        // Lock until this operation is complete
        HamJet::RTE::Threading::AutoLock lock( _fileSystemMutex );

        if ( _storage.Status() != ErrorNo::ErrorOK )
        {
            result = _storage.Status();
        }
        else if ( _storage.HasDevice() == false )
        {
            result = ErrorNo::ErrorNoDevice;
        }
        else if ( File::HeaderSize + size > Block::Capacity )
        {
            // Files must be smaller than a block
            result = ErrorNo::ErrorNotSupported;
        }
        if ( fileID == File::FileID::None ||
             fileID > File::FileID::Last ||
             directoryID > File::DirectoryID::Last ||
             majorVersion > ( uint8_t )File::Version::MajorMaximum ||
             minorVersion > ( uint8_t )File::Version::MinorMaximum )
        {
            result = ErrorNo::ErrorIllegal;
        }

        if ( result != ErrorNo::ErrorOK )
        {
            return result;
        }

        ScopedInterval interval( _pfileSaveTime );
        // Worst case we will add 3 blocks and deallocate 1
        // But we'll only know AFTER we start writing to blocks.
        // This could be optimised by checking whether we're updating
        // an existing block or adding a new one as these have different block allocation requirements,
        // but we'd have to re-check afterwards in case the compaction got rid of the block we were planning on updating!
        // For now, just do it here and assume the worst:
        // 1 block for the new place for the existing block
        // 1 block for the new file if it can't fit
        // 1 block for the overflow from the existing block
        if ( _storage.FreeBlockCount() < 3 )
        {
            Trace::WriteLineIf( _Trace, "%s: Compacting", __FUNCTION__);
            // Try compacting to get the block we need
            result = _storage.CompactStorage( 3 - _storage.FreeBlockCount(), _inputWorkingMemory, _outputWorkingMemory, true );

            if ( result != ErrorNo::ErrorOK )
            {
                Trace::WriteLineIf( _Trace, "%s: Compacting Error!", __FUNCTION__ );
                return result;
            }
        }
        // Create file from given data
        File file( directoryID, fileID, size, pdata, majorVersion, minorVersion );

        // Find the block this file should be put into
        BlockHeader* pheader = _storage.FindBestHeader( file );

        // Two ways to create a file: update an existing block or create a new one:
        if ( pheader == nullptr )
        {
            // Nowhere currently in storage that is ready to hold this file
            // Create a new block at an unallocated index
            // No blocks will be deallocated
            uint32_t outputBlockIndex = _storage.FindUnallocatedBlock( 0 );
            if ( outputBlockIndex == _storage.BlockCount() )
            {
                // couldn't get a new block
                result = ErrorNo::ErrorNoSpace;
                return result;
            }
            // Create a new block
            WorkingBlock inputBlock( _inputWorkingMemory );
            bool inserted;
            bool overflow;
            bool modified = inputBlock.Get().Insert( nullptr, file, inserted, overflow, outputBlockIndex );
            // This should never overflow or fail as this is a new block!
            if ( modified == false || inserted == false || overflow == true )
            {
                _DEBUG_ASSERT_( false );
                result = ErrorNo::ErrorInvalid;
                return result;
            }
            // Write the new block to the device
            result = _storage.WriteBlock( inputBlock.Get() );
            if ( result != ErrorNo::ErrorOK )
            {
                return result;
            }
        }
        else
        {
            // Update the existing block
            WorkingBlock inputBlock( _inputWorkingMemory, *pheader );
            result = _storage.ReadBlock( inputBlock.Get() );
            if ( result != ErrorNo::ErrorOK )
            {
                return result;
            }
            if ( inputBlock.Get().FileExists( file ) )
            {
                // The file already exists!
                result = ErrorNo::ErrorExists;
                return result;
            }

            // Find an unallocated block to commit this operation to storage
            // One block will be deallocated at the end
            uint32_t outputBlockIndex = _storage.FindUnallocatedBlock( 1 );
            if ( outputBlockIndex == _storage.BlockCount() )
            {
                // No unallocated space to perform the operation
                result = ErrorNo::ErrorNoSpace;
                return result;
            }
            if ( outputBlockIndex == inputBlock.Get().BlockIndex() )
            {
                // Something's gone wrong
                _DEBUG_ASSERT_( false );
                result = ErrorNo::ErrorInternal;
                return result;
            }
            // Copy the input block's header
            WorkingBlock outputBlock( _outputWorkingMemory );
            bool inserted;
            bool overflow;
            bool modified = outputBlock.Get().Insert( &inputBlock.Get(), file, inserted, overflow, outputBlockIndex );
            if ( modified )
            {
                result = _storage.WriteBlock( outputBlock.Get() );
                if ( result != ErrorNo::ErrorOK )
                {
                    return result;
                }
            }
            // Handle overflow will ensure the bitset is up to date no matter what
            result = _storage.HandleOverflow( inserted, overflow, file, inputBlock.Get(), outputBlock.Get() );
            if ( result != ErrorNo::ErrorOK )
            {
                return result;
            }
            // Now we're done with the input block (but only if we modified it)
            if ( modified )
            {
                _storage.DeallocateBlock( inputBlock.Get().BlockIndex() );
            }
        }
        // Finally, commit the changes to the bitset
        result = _storage.WriteBitset();

        Trace::WriteLineIf( _Trace, "%s: %s", __FUNCTION__, result == ErrorOK ? "OK!" : "FAIL :-(" );
        return result;
    }

    ErrorNo NVFileSystem::WriteFile( File::DirectoryID directoryID, File::FileID fileID, uint32_t size, const void* pdata,
                                     uint8_t majorVersion /*=0*/, uint8_t minorVersion /*=0*/ )
    {
        Trace::WriteLineIf( _Trace, "%s: %02u:0x%08X [%u] ...", __FUNCTION__, ( uint8_t )directoryID, fileID, size );
        // Lock until this operation is complete
        ErrorNo result = ErrorNo::ErrorOK;
        RetTrace ret( _Trace, __FUNCTION__, result );

        HamJet::RTE::Threading::AutoLock lock( _fileSystemMutex );

        if ( _storage.Status() != ErrorNo::ErrorOK )
        {
            result = _storage.Status();
        }
        else if ( _storage.HasDevice() == false )
        {
            result = ErrorNo::ErrorNoDevice;
        }
        else if ( File::HeaderSize + size > Block::Capacity )
        {
            // Files must be smaller than a block
            result = ErrorNo::ErrorNotSupported;
        }
        else if ( fileID == File::FileID::None ||
                  fileID > File::FileID::Last ||
                  directoryID > File::DirectoryID::Last ||
                  majorVersion > ( uint8_t )File::Version::MajorMaximum ||
                  minorVersion > ( uint8_t )File::Version::MinorMaximum )
        {
            result = ErrorNo::ErrorIllegal;
        }

        if ( result != ErrorNo::ErrorOK )
        {
            return result;
        }

        ScopedInterval interval( _pfileSaveTime );
        // Worst case we will add 3 blocks and deallocate 1
        // But we'll only know AFTER we start writing to blocks.
        // We have to compact now if at all, otherwise the file
        // we want to write to could move around!
        // Assume the worst:
        // 1 block for the new place for the existing block
        // 1 block for the updated file if it can't fit
        // 1 block for the overflow from the existing block
        if ( _storage.FreeBlockCount() < 3 )
        {
            Trace::WriteLineIf( _Trace, "%s: Compacting", __FUNCTION__);
            // Try compacting to get the block we need
            result = _storage.CompactStorage( 3 - _storage.FreeBlockCount(), _inputWorkingMemory, _outputWorkingMemory, true );

            if ( result != ErrorNo::ErrorOK )
            {
                Trace::WriteLineIf( _Trace, "%s: Compacting Error!", __FUNCTION__ );
                return result;
            }
        }
        // Create file from given data
        File fileToUpdate( directoryID, fileID, size, pdata, majorVersion, minorVersion );

        // Find the header of the block that could contain this file
        BlockHeader* pheader = _storage.FindExistingHeader( fileToUpdate );
        if ( pheader == nullptr )
        {
            // No block where this file could exist
            result = ErrorNo::ErrorNoEntry;
            return result;
        }
        // Load in the block that could contain this file
        WorkingBlock inputBlock( _inputWorkingMemory, *pheader );
        result = _storage.ReadBlock( inputBlock.Get() );
        if ( result != ErrorNo::ErrorOK )
        {
            return result;
        }

        // Check that the file exists before writing it
        if ( !inputBlock.Get().FileExists( fileToUpdate ) )
        {
            // The file could exist in this block but doesn't!
            result = ErrorNo::ErrorNoEntry;
            return result;
        }

        // Find an unallocated block to commit this operation to storage
        // One block will be deallocated at the end of all this
        uint32_t outputBlockIndex = _storage.FindUnallocatedBlock( 1 );
        if ( outputBlockIndex == _storage.BlockCount() )
        {
            // No unallocated space to perform the operation
            result = ErrorNo::ErrorNoSpace;
            return result;
        }
        if ( outputBlockIndex == inputBlock.Get().BlockIndex() )
        {
            // Something's gone wrong
            _DEBUG_ASSERT_( false );
            result = ErrorNo::ErrorInternal;
            return result;
        }
        // Copy the input block's header
        WorkingBlock outputBlock( _outputWorkingMemory );
        bool inserted;
        bool overflow;
        bool modified = outputBlock.Get().Insert( &inputBlock.Get(), fileToUpdate, inserted, overflow, outputBlockIndex );
        if ( modified )
        {
            result = _storage.WriteBlock( outputBlock.Get() );
            if ( result != ErrorNo::ErrorOK )
            {
                return result;
            }
        }
        // Handle overflow will ensure the bitset is up to date no matter what
        result = _storage.HandleOverflow( inserted, overflow, fileToUpdate, inputBlock.Get(), outputBlock.Get() );
        if ( result != ErrorNo::ErrorOK )
        {
            return result;
        }
        if ( modified )
        {
            // Now we're done with the input block
            _storage.DeallocateBlock( inputBlock.Get().BlockIndex() );
        }
        // Finally, commit the changes to the bitset
        result = _storage.WriteBitset();

        return result;
    }

    ErrorNo NVFileSystem::ReadFile( File::DirectoryID directoryID, File::FileID fileID, uint32_t maxSize, void* pdata, uint32_t* pbytesRead /*=nullptr*/,
                                    uint8_t* pmajorVersion /*=nullptr*/, uint8_t* pminorVersion /*=nullptr*/ )
    {
        Trace::WriteLineIf( _Trace, "%s: %02u:0x%08X [%u] ...", __FUNCTION__, ( uint8_t )directoryID, fileID, maxSize );
        // Lock until this operation is complete
        HamJet::RTE::Threading::AutoLock lock( _fileSystemMutex );

        ErrorNo result = ErrorNo::ErrorOK;
        RetTrace ret( _Trace, __FUNCTION__, result, pbytesRead );

        if ( _storage.Status() != ErrorNo::ErrorOK )
        {
            result = _storage.Status();
        }
        else if ( _storage.HasDevice() == false )
        {
            result = ErrorNo::ErrorNoDevice;
        }
        else if ( fileID == File::FileID::None ||
                  fileID > File::FileID::Last ||
                  directoryID > File::DirectoryID::Last )
        {
            result = ErrorNo::ErrorIllegal;
        }

        if ( result != ErrorNo::ErrorOK )
        {
            return result;
        }

        // Find the header of the block that could contain this file
        File fileToRead( directoryID, fileID, maxSize, pdata );
        BlockHeader* pheader = _storage.FindExistingHeader( fileToRead );
        if ( pheader == nullptr )
        {
            // No block where this file could exist
            result = ErrorNo::ErrorNoEntry;
            return result;
        }
        // We can use GetFile with a nullptr data pointer to read the header
        // But the header isn't exposed to the caller, so return an error
        if ( pdata == nullptr )
        {
            result = ErrorNo::ErrorIllegal;
            return result;
        }

        // Load the data into the file from the block
        result = GetFileFromBlock( *pheader, fileToRead );

        if ( result == ErrorNo::ErrorOK )
        {
            // Read out the Version numbers
            if ( pmajorVersion != nullptr )
            {
                *pmajorVersion = File::MajorVersion( fileToRead.Header().Version );
            }
            if ( pminorVersion != nullptr )
            {
                *pminorVersion = File::MinorVersion( fileToRead.Header().Version );
            }
            // Set the number of bytes read
            if ( pbytesRead != nullptr )
            {
                ( *pbytesRead ) = fileToRead.Header().DataLength;
            }
        }
        return result;
    }

    ErrorNo NVFileSystem::ReadNextFile( File::DirectoryID directoryID, File::FileID previousFileID, File::FileID& nextFileID, uint32_t maxSize,
                                        void* pdata, uint32_t* pbytesRead /*=nullptr*/, uint8_t* pmajorVersion /*=nullptr*/, uint8_t* pminorVersion /*=nullptr*/ )
    {
        Trace::WriteLineIf( _Trace, "%s: %02u:0x%08X ...", __FUNCTION__, ( uint8_t )directoryID, previousFileID );
        // Lock until this operation is complete
        HamJet::RTE::Threading::AutoLock lock( _fileSystemMutex );

        ErrorNo result = ErrorNo::ErrorOK;
        RetTrace ret( _Trace, __FUNCTION__, result );

        if ( _storage.Status() != ErrorNo::ErrorOK )
        {
            result = _storage.Status();
        }
        else if ( _storage.HasDevice() == false )
        {
            result = ErrorNo::ErrorNoDevice;
        }
        else if ( previousFileID > File::FileID::Last ||
                  directoryID > File::DirectoryID::Last )
        {
            result = ErrorNo::ErrorIllegal;
        }

        if ( result != ErrorNo::ErrorOK )
        {
            return result;
        }

        // The next file could be in a different block to the previous one
        // Make a dummy file with a file ID one greater than the previous
        // and use it to retrieve the block
        File dummyFile( directoryID, ( ( File::FileID )( ( uint32_t )previousFileID + 1 ) ), maxSize, pdata );
        // FindBestHeader will either find the header that dummyFile exists in, or the first with a firstFileKey greater
        // than our dummy key - which is exactly what we want
        BlockHeader* pheader = _storage.FindBestHeader( dummyFile );
        if ( pheader == nullptr )
        {
            // No block where this file could exist
            result = ErrorNo::ErrorNoEntry;
            return result;
        }

        // We can use GetFile with a nullptr data pointer to read the header
        // But the header isn't exposed to the caller, so return an error
        if ( pdata == nullptr )
        {
            result = ErrorNo::ErrorIllegal;
            return result;
        }

        // Load the data into the file from the block
        File fileToRead( directoryID, previousFileID, maxSize, pdata );
        result = GetFileFromBlock( *pheader, fileToRead, true );

        if ( result == ErrorNo::ErrorNoEntry )
        {
            // The block didn't contain another file beyond previousFileID
            // Try the next block
            BlockHeader* pnextHeader = _storage.FindNextHeader( pheader );
            if ( pnextHeader == nullptr )
            {
                // No more blocks so there can't be another file
                nextFileID = File::FileID::None;
                result = ErrorNo::ErrorNoEntry;
            }
            else
            {
                // See if we can get a file from the next block
                result = GetFileFromBlock( *pnextHeader, fileToRead, true );
            }
        }

        if ( ( result == ErrorNo::ErrorOK ) ||
             ( result == ErrorNo::ErrorTruncated ) )
        {
            // Check whether the new file we read is in the same directory.
            // Return an error if not
            if ( fileToRead.Header().Directory != directoryID )
            {
                nextFileID = File::FileID::None;
                result = ErrorNo::ErrorNoEntry;
            }
            else
            {
                nextFileID = fileToRead.Header().File;
            }
            // Read out the Version numbers
            if ( pmajorVersion != nullptr )
            {
                *pmajorVersion = File::MajorVersion( fileToRead.Header().Version );
            }
            if ( pminorVersion != nullptr )
            {
                *pminorVersion = File::MinorVersion( fileToRead.Header().Version );
            }
            // Set the number of bytes read
            if ( pbytesRead != nullptr )
            {
                ( *pbytesRead ) = fileToRead.Header().DataLength;
            }
        }

        return result;
    }

    ErrorNo NVFileSystem::DeleteFile( File::DirectoryID directoryID, File::FileID fileID )
    {
        Trace::WriteLineIf( _Trace, "%s: %02u:0x%08X ...", __FUNCTION__, ( uint8_t )directoryID, fileID );
        // Lock until this operation is complete
        HamJet::RTE::Threading::AutoLock lock( _fileSystemMutex );

        ErrorNo result = ErrorNo::ErrorOK;
        RetTrace ret( _Trace, __FUNCTION__, result );

        if ( _storage.Status() != ErrorNo::ErrorOK )
        {
            result = _storage.Status();
        }
        else if ( _storage.HasDevice() == false )
        {
            result = ErrorNo::ErrorNoDevice;
        }
        else if ( fileID == File::FileID::None ||
                  fileID > File::FileID::Last ||
                  directoryID > File::DirectoryID::Last )
        {
            result = ErrorNo::ErrorIllegal;
        }

        if ( result != ErrorNo::ErrorOK )
        {
            return result;
        }

        File fileToDelete( directoryID, fileID );
        // Find the header of the block that could contain this file
        BlockHeader* pheader = _storage.FindExistingHeader( fileToDelete );
        if ( pheader == nullptr )
        {
            // No block where this file could exist
            result = ErrorNo::ErrorNoEntry;
            return result;
        }
        // Load the block into memory
        WorkingBlock inputBlock( _inputWorkingMemory, *pheader );
        result = _storage.ReadBlock( inputBlock.Get() );
        if ( result != ErrorNo::ErrorOK )
        {
            return result;
        }
        // Check that the file exists before deleting it
        if ( !inputBlock.Get().FileExists( fileToDelete ) )
        {
            // The file could exist in this block but doesn't!
            result = ErrorNo::ErrorNoEntry;
            return result;
        }
        // Find an unallocated block to commit this operation to storage
        // One block will be deallocated at the end of all this
        uint32_t outputBlockIndex = _storage.FindUnallocatedBlock( 1 );
        if ( outputBlockIndex == _storage.BlockCount() )
        {
            // No unallocated space to perform the operation
            result = ErrorNo::ErrorNoSpace;
            return result;
        }
        if ( outputBlockIndex == inputBlock.Get().BlockIndex() )
        {
            // Something's gone wrong
            _DEBUG_ASSERT_( false );
            result = ErrorNo::ErrorInternal;
            return result;
        }
        // Copy the input block's header
        WorkingBlock outputBlock( _outputWorkingMemory );
        bool success = outputBlock.Get().Delete( inputBlock.Get(), fileToDelete, outputBlockIndex );
        if ( success == false )
        {
            // We must have given bad args to delete..
            _DEBUG_ASSERT_( false );
            result = ErrorNo::ErrorInternal;
            return result;
        }
        if ( outputBlock.Get().Header().UsedSpace() == 0 )
        {
            // The block didn't survive the delete
            // No need to write the block to storage
            // It will be deallocated at the end of this function
        }
        else
        {
            result = _storage.WriteBlock( outputBlock.Get() );
            if ( result != ErrorNo::ErrorOK )
            {
                return result;
            }
        }
        // Either way we're done with the input block now
        _storage.DeallocateBlock( inputBlock.Get().BlockIndex() );
        result = _storage.WriteBitset();

        return result;
    }

    ErrorNo NVFileSystem::EraseDirectory( File::DirectoryID directoryID )
    {
        Trace::WriteLineIf( _Trace, "%s: %02u ...", __FUNCTION__, ( uint8_t )directoryID );
        // Lock until this operation is complete
        HamJet::RTE::Threading::AutoLock lock( _fileSystemMutex );

        ErrorNo result = ErrorNo::ErrorOK;
        RetTrace ret( _Trace, __FUNCTION__, result );

        if ( _storage.Status() != ErrorNo::ErrorOK )
        {
            result = _storage.Status();
        }
        else if ( _storage.HasDevice() == false )
        {
            result = ErrorNo::ErrorNoDevice;
        }
        else if ( directoryID > File::DirectoryID::Last )
        {
            result = ErrorNo::ErrorIllegal;
        }

        if ( result != ErrorNo::ErrorOK )
        {
            return result;
        }

        File firstFile( directoryID, File::FileID::None );

        // Find the block that would contain a file with our directoryID and file ID=0.
        BlockHeader* pheader = _storage.FindExistingHeader( firstFile );
        if ( pheader == nullptr )
        {
            // No block could contain a file with our directoryID and file ID=0.
            // This means either the directory is empty to start with, OR the first block
            // starts with a file from our directory (with file ID!=0)

            // Look for the first block that starts with our directory ID
            pheader = _storage.FindExistingHeader( directoryID );
        }
        while ( pheader != nullptr )
        {
            // Load the block into memory
            WorkingBlock inputBlock( _inputWorkingMemory, *pheader );
            result = _storage.ReadBlock( inputBlock.Get() );
            if ( result != ErrorNo::ErrorOK )
            {
                return result;
            }
            // Find an unallocated block to commit this operation to storage
            // One block will be deallocated at the end of all this
            uint32_t outputBlockIndex = _storage.FindUnallocatedBlock( 1 );
            if ( outputBlockIndex == _storage.BlockCount() )
            {
                // No unallocated space to perform the operation
                result = ErrorNo::ErrorNoSpace;
                return result;
            }
            if ( outputBlockIndex == inputBlock.Get().BlockIndex() )
            {
                // Something's gone wrong
                _DEBUG_ASSERT_( false );
                result = ErrorNo::ErrorInternal;
                return result;
            }
            // Copy the input block's header
            WorkingBlock outputBlock( _outputWorkingMemory );
            bool success = outputBlock.Get().Delete( inputBlock.Get(), directoryID, outputBlockIndex );
            if ( success == false )
            {
                // We must have given bad args to delete..
                _DEBUG_ASSERT_( false );
                result = ErrorNo::ErrorInternal;
                return result;
            }
            if ( outputBlock.Get().Header().UsedSpace() == 0 )
            {
                // The block didn't survive the delete
                // No need to write the block to storage
                // It will be deallocated at the end of this function
            }
            else
            {
                result = _storage.WriteBlock( outputBlock.Get() );
                if ( result != ErrorNo::ErrorOK )
                {
                    return result;
                }
            }
            // Either way we're done with the input block now
            _storage.DeallocateBlock( inputBlock.Get().BlockIndex() );

            // Find the new first block starting with our directory. This will be the "next"
            // as we just deleted the previous block
            pheader = _storage.FindExistingHeader( directoryID );
        }

        result = _storage.WriteBitset();

        if ( result == ErrorNo::ErrorOK )
        {
            DirectoryErased( directoryID );
        }

        return result;
    }

    ErrorNo NVFileSystem::FormatFileSystem()
    {
        // Lock until this operation is complete
        HamJet::RTE::Threading::AutoLock lock( _fileSystemMutex );

        ErrorNo result = ErrorNo::ErrorOK;
        RetTrace ret( _Trace, __FUNCTION__, result );

        if ( !_storage.HasDevice() )
        {
            result = ErrorNo::ErrorNoDevice;
            return result;
        }
        return  _storage.FormatStorage();
    }

    void NVFileSystem::LockDirectory( File::DirectoryID directoryID, bool lock )
    {
        // PENDING: Directory locking not implemented
        _DEBUG_ASSERT_( false );
        if ( directoryID == File::DirectoryID::Root )
        {
            // lock all directories recursively
            for ( File::DirectoryID dir{ Enum::Value( File::DirectoryID::Root ) + 1 };
                  dir <= File::DirectoryID::Last;
                  Enum::Increment( dir ) )
            {
                LockDirectory( dir, lock );
            }
        }
        else
        {
            _DEBUG_ASSERT_( directoryID <= File::DirectoryID::Last );
            if ( directoryID <= File::DirectoryID::Last )
            {
                // PENDING: implement locking here
            }
        }
    }

    bool NVFileSystem::IsDirectoryLocked( File::DirectoryID directoryID )
    {
        ( void )directoryID;
        // PENDING: Directory locking not implemented
        _DEBUG_ASSERT_( false );
        if ( _storage.HasDevice() == false )
        {
            return false;
        }
        return false;
    }

    bool NVFileSystem::FileExists( File::DirectoryID directoryID, File::FileID fileID )
    {
        // Lock until this operation is complete
        HamJet::RTE::Threading::AutoLock lock( _fileSystemMutex );

        if ( fileID == File::FileID::None )
        {
            _DEBUG_ASSERT_( false );
            return false;
        }
        if ( fileID > File::FileID::Last )
        {
            _DEBUG_ASSERT_( false );
            return false;
        }
        if ( directoryID > File::DirectoryID::Last )
        {
            _DEBUG_ASSERT_( false );
            return false;
        }

        if ( _storage.HasDevice() == false )
        {
            return false;
        }

        File fileToFind( directoryID, fileID );
        BlockHeader* pheader = _storage.FindExistingHeader( fileToFind );
        if ( pheader == nullptr )
        {
            // file doesn't exist
            return false;
        }
        WorkingBlock inputBlock( _inputWorkingMemory, *pheader );
        ErrorNo err = _storage.ReadBlock( inputBlock.Get() );
        if ( err != ErrorNo::ErrorOK )
        {
            return false;
        }

        if ( !inputBlock.Get().FileExists( fileToFind ) )
        {
            // The file would exist in this block if anywhere but it doesn't.
            return false;
        }
        else
        {
            return true;
        }
    }

    ErrorNo NVFileSystem::GetFileFromBlock( BlockHeader& header, File& fileToRead, bool getNext /*= false*/ )
    {
        WorkingBlock inputBlock( _inputWorkingMemory, header );
        ErrorNo err = _storage.ReadBlock( inputBlock.Get() );
        if ( err != ErrorNo::ErrorOK )
        {
            return err;
        }
        // Load the data into the file from the block
        err = inputBlock.Get().GetFile( fileToRead, getNext );
        return err;
    }

    ErrorNo NVFileSystem::Status()
    {
        return _storage.Status();
    }

}
