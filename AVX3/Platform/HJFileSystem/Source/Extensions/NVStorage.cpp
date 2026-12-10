/// A Non-Volatile Storage manager. Manages writing and reading Blocks and Bitsets for the NVFileSystem.
///

// Includes
#include "HJFileSystem/Extensions/NVStorage.h"
#include "HJFileSystem/Block.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Memory/WorkingObject.h"
#include "HamRTime/Utilities/CRC32STM.h"
#include "Bitset.h"

// Defines

// External data

// Constant data

// Global data

// Macros

// External Functions

using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Utilities;

using namespace HamJet::DataAccess;

using WorkingBitset = HamJet::RTE::Memory::WorkingObject<Bitset>;
using WorkingBlock = HamJet::RTE::Memory::WorkingObject<Block>;

namespace
{
    std::optional<Bitset> bitsetWorkingMemory{};
    Bitset* pactiveBitset = nullptr;
}

// Local data

// Local Functions

/// Use this to find a block header with a given index in the allocated block list
///
bool BlockHeaderIndexMatches( const BlockHeader& item, const uint32_t& index )
{
    return ( item.BlockIndex() == index );
}

int32_t BlockHeaderFirstFileIDAscending( const BlockHeader& left, const BlockHeader& right )
{
    int32_t ret;
    uint64_t leftKey = File::FileKey( left.FirstDirectory(), left.FirstFileID() );
    uint64_t rightKey = File::FileKey( right.FirstDirectory(), right.FirstFileID() );
    if ( leftKey < rightKey )
    {
        ret = -1;
    }
    else if ( leftKey > rightKey )
    {
        ret = 1;
    }
    else
    {
        ret = 0;
    }
    return ret;
}

// Types

// Local data

NVStorage::NVStorage() :
_pdriver( nullptr ),
_blockCount( 0 ),
_allocatedBlocks(),
_deviceFailureBucket( _DeviceFailureBucketFaultLevel, _DeviceFailureBucketIncrement, _DeviceFailureBucketDecrement ),
_deviceFailureCount( 0 )
{
    static_assert ( NVStorage::_BlockCount == Bitset::SupportedBlockCount, "Block Count mismatch" );
    static_assert ( NVStorage::_BlockCount == BlockHeader::SupportedBlockCount, "Block Count mismatch" );

    _status = ErrorNo::ErrorNotInitialised;

    // Note - due to the way this class is implemented, we can't have two instances of NVStorage at a time
    // This could be changed by making the Bitset memory a member of the class, but that would require
    // owners of the class to know about Bitsets.
    // This is how it's always been. It would be nice to add a DEBUG / TRACE assert here to enforce this,
    // but the Unit Tests currently _do_ create multiple instances of NVFileSystem (and hence NVStorage)
    // but get away with it by not using them at the same time. It would be nice to tidy that up (and also make the tests
    // not depend on running sequentially like they do now) but that is a bigger job.
}

void NVStorage::Init( HamJet::Drivers::NVDriver* pdriver )
{
    _pdriver = pdriver;
    // Our technique to protect against a bad init is to invalidate the driver pointer
    if ( _pdriver == nullptr )
    {
        // No device given on init
        _status = ErrorNo::ErrorNoDevice;
    }
    else if ( _pdriver->CheckDevice() == false )
    {
        // Can't communicate with the device
        _status = ErrorNo::ErrorDevice;
        Trace::WriteLineIf( _Trace, "%s Device check failed", __FUNCTION__ );
        _pdriver = nullptr;
    }
    else
    {
        _blockCount = ( _pdriver->Capacity() - Bitset::AddressEnd ) / BlockHeader::BlockSize;
        // If this is greater than the supported block count something is wrong
        // (ie we're using HJFileSystem with a device larger than the Bitset definition supports)
        _DEBUG_ASSERT_( _blockCount <= Bitset::SupportedBlockCount );
        bool useA = DetermineBitset();
        // If the driver hasn't been invalidated by now we know what bitset to use
        if ( _pdriver == nullptr )
        {
            _status = ErrorNo::ErrorDevice;
        }
        else
        {
            if ( !LoadBitset( useA ) )
            {
                _pdriver = nullptr;
                _status = ErrorNo::ErrorDevice;
            }
            else
            {
                // All done!
                _status = ErrorNo::ErrorOK;
            }
        }
    }
}

bool NVStorage::HasDevice()
{
    return ( _pdriver != nullptr );
}

uint32_t NVStorage::BlockCount()
{
    return _blockCount;
}

uint32_t NVStorage::FreeBlockCount()
{
    // Always keep one block secret
    uint32_t allocated = ( _allocatedBlocks.Count() + 1 );
    if ( _blockCount < allocated )
    {
        return 0;
    }
    return ( _blockCount - allocated );
}

ErrorNo NVStorage::CheckStorage( std::optional<Block>& workingMemory )
{
    ErrorNo result = ErrorOK;

    for ( uint8_t i = 0; i < _allocatedBlocks.Count(); i++ )
    {
        BlockHeader* pheader = _allocatedBlocks.Item( i );
        WorkingBlock block( workingMemory, *pheader );

        result = ReadBlock( block.Get() );
        if ( result != ErrorOK )
        {
            Trace::WriteLineIf( _Trace, "%s Validate error in block %d !!", __FUNCTION__, pheader->BlockIndex() );
            break;
        }
    }

    Trace::WriteLineIf( _Trace, "%s NV storage check %s %d", __FUNCTION__, result == ErrorNo::ErrorOK ? "OK" : "FAIL", result );

    _status = result;
    return result;
}

bool NVStorage::DetermineBitset()
{
    pactiveBitset = nullptr;
    bitsetWorkingMemory.reset();

    // Initialise useA to true just to avoid compiler warning
    bool useA = true;
    struct BitsetStats
    {
        bool IsValid = false;
        uint64_t Sequence = 0;
    };

    uint32_t read = 0;
    const auto bitsetStats = [&]( uint32_t address ) -> BitsetStats
    {
        WorkingBitset bitset( bitsetWorkingMemory );
        read += _pdriver->Read( address, bitset.Get().DataIn(), bitset.Get().DataSize() );

        bool valid = bitset.Get().Validate();
        return { valid, valid ? bitset.Get().SequenceNumber() : 0 };
    };

    BitsetStats bitsetAStats = bitsetStats( Bitset::AddressA );
    BitsetStats bitsetBStats = bitsetStats( Bitset::AddressB );

    if ( read != ( Bitset::TotalSize ) )
    {
        // invalidate the driver 'cause we can't read the bitset from it
        Trace::WriteLineIf( _Trace, "%s Bitset read error - read = %u", __FUNCTION__, read );
        _pdriver = nullptr;
    }
    else
    {
        // use the latest, valid bitset
        if ( !bitsetAStats.IsValid )
        {
            if ( !bitsetBStats.IsValid )
            {
                // No valid bitset!
                // Create bitset A and write it to storage
                // We'll read it back out to load it (as if it was always there)
                WorkingBitset newBitset( bitsetWorkingMemory, 0 );
                if ( !WriteDevice( Bitset::AddressA, newBitset.Get().DataOut(), newBitset.Get().DataSize()) )
                {
                    _pdriver = nullptr;
                }
                useA = true;
            }
            else
            {
                // We must use b
                useA = false;
            }
        }
        else
        {
            if ( !bitsetBStats.IsValid )
            {
                // Must use A
                useA = true;
            }
            else
            {
                // Both are valid, use the most recent
                if ( bitsetAStats.Sequence > bitsetBStats.Sequence )
                {
                    useA = true;
                }
                else if ( bitsetAStats.Sequence < bitsetBStats.Sequence )
                {
                    useA = false;
                }
                else
                {
                    // Both bitsets have the same sequence number?
                    Trace::WriteLineIf( _Trace, "%s Bitset sequence number conflict", __FUNCTION__ );
                    _pdriver = nullptr;
                }
            }
        }
    }
    return useA;
}

bool NVStorage::ReadHeader( uint32_t index )
{
    // Intentionally static because the stack might be in DATA_SRAM which is CCM
    // and not accessible to DMA
    static BlockHeaderData data;
    uint32_t read = _pdriver->Read( BlockHeader::HeaderAddress( index ), reinterpret_cast<uint8_t*>( &data ), BlockHeader::HeaderSize );
    if ( read != BlockHeader::HeaderSize )
    {
        // Couldn't read block header
        RecordDeviceFailure();
        return false;
    }
    else
    {
        RecordDeviceSuccess();
    }

    if ( auto header = BlockHeader::FromData( index, data );
         header.has_value() )
    {
        // Need to Insert in order of FirstFileKey to keep the list ordered
        return AllocateBlock( header.value() );
    }
    else
    {
        // Invalid block header
        // Don't set _status, leave that up to the caller
        return false;
    }
}

bool NVStorage::LoadBitset( bool useA )
{
    uint32_t read = 0;
    uint32_t bitsetAddress = useA ? Bitset::AddressA : Bitset::AddressB;
    pactiveBitset = &bitsetWorkingMemory.emplace();
    read = _pdriver->Read( bitsetAddress, pactiveBitset->DataIn(), pactiveBitset->DataSize() );
    _activeBitsetIsA = useA;
    if ( read != ( pactiveBitset->DataSize() ) )
    {
        Trace::WriteLineIf( _Trace, "%s: Bitset read error - read - %u", __FUNCTION__, read );
        _DEBUG_ASSERT_( false );
        return false;
    }
    else if ( pactiveBitset->Validate() == false )
    {
        Trace::WriteLineIf( _Trace, "%s: Bitset validation error", __FUNCTION__ );
        _DEBUG_ASSERT_( false );
        return false;
    }
    else
    {
        Trace::WriteLineIf( _Trace, "%s %s S:%u", __FUNCTION__, useA ? "A" : "B", pactiveBitset->SequenceNumber());
        // We're done with the Bitsets!
        // Load in all the blocks the Bitset has allocated
        for ( uint32_t i = 0; i < _blockCount; i++ )
        {
            if ( pactiveBitset->Get( i ) )
            {
                Trace::WriteLineIf( _Trace, "%s: Loading header %d", __FUNCTION__, i );
                if ( !ReadHeader( i ) )
                {
                    // Reading header failed.
                    // PENDING: Do something?
                    Trace::WriteLineIf( _Trace, "%s: Invalid header! %d", __FUNCTION__, i );
                    // Note: _status will be set by the caller of this (private) function
                    return false;
                }
            }
        }
        // All done!
        return true;
    }
}

ErrorNo NVStorage::ReadBlock( Block& block )
{
    if ( _pdriver == nullptr )
    {
        return ErrorNo::ErrorNoDevice;
    }

    ErrorNo ret = ErrorNo::ErrorOK;
    uint32_t read = 0;
    // The old code re-read the Header here. However it has already been loaded and used to choose the block already.
    // So this has been removed.
    // Only read in the amount the header says is used
    read = _pdriver->Read( block.DataAddress(), block.DataIn(), block.DataSize() );
    if ( read != block.DataSize() )
    {
        ret = ErrorNo::ErrorDevice;
        RecordDeviceFailure();
    }
    else
    {
        ret = ErrorNo::ErrorOK;
        RecordDeviceSuccess();
    }
    if ( !block.Validate() )
    {
        ret = ErrorNo::ErrorInvalid;
        _status = ret;
    }

    return ret;
}

ErrorNo NVStorage::WriteBlock( Block& block )
{
    ErrorNo ret = ErrorNo::ErrorOK;

    {
        // Write the Block Header
        block.Header().PopulateBlockHeaderData( _blockHeaderData );
        const uint8_t* pbytes = reinterpret_cast< const uint8_t* >( &_blockHeaderData );
        if ( !WriteDevice( block.Header().Address(), pbytes, BlockHeader::HeaderSize ) )
        {
            ret = ErrorNo::ErrorDevice;
        }
        else
        {
            // Any code to commit changes to storage should be invoked here
        }
    }

    if ( ret == ErrorNo::ErrorOK )
    {
        if ( const uint8_t* pdata = block.DataOut();
             pdata != nullptr )
        {
            // Write the Block Data
            if ( !WriteDevice( block.DataAddress(), pdata, block.DataSize() ) )
            {
                ret = ErrorNo::ErrorDevice;
            }
            else
            {
                // Any code to commit changes to storage should be invoked here
            }
        }
    }
    if ( ret == ErrorNo::ErrorOK )
    {
        // If we successfully wrote, allocate the block
        AllocateBlock( block.Header() );
    }

    Trace::WriteLineIf( _Trace, "%s: I:%d E:%d [%s]", __FUNCTION__, block.BlockIndex(), ret, ret == ErrorNo::ErrorOK ? "OK" : "Err");

    // Don't set our internal Status based on a failure to write - we leave that up to the leaky bucket
    return ret;
}

bool NVStorage::DeallocateBlock( uint32_t blockIndex )
{
    if ( pactiveBitset == nullptr )
    {
        _status = ErrorInternal;
        return false;
    }

    bool removed = false;
    // Mark the old block as unused
    pactiveBitset->Set( blockIndex, false );
    // Don't use List::Remove as this checks for equivalence of all fields
    // We want to remove the one with the same blockID
    BlockHeader* ptoRemove = _allocatedBlocks.Find( &BlockHeaderIndexMatches, blockIndex );
    if ( ptoRemove == nullptr )
    {
        _DEBUG_ASSERT_( false );
        _status = ErrorNo::ErrorNoEntry;
    }
    else
    {
        removed = _allocatedBlocks.Remove( *ptoRemove );
        _DEBUG_ASSERT_( removed == true );
        // This check is inside a DEBUG ASSERT so will be preprocessed out in Release
        // This is because there's no recovery action but it's still a valid consistency check
        // Check that there are no more allocated blocks with the same block index
        _DEBUG_ASSERT_( _allocatedBlocks.Find( &BlockHeaderIndexMatches, blockIndex ) == nullptr );
    }
    return removed;
}

bool NVStorage::AllocateBlock( const BlockHeader& header )
{
    if ( pactiveBitset == nullptr )
    {
        _status = ErrorInternal;
        return false;
    }

    bool inserted = false;
    // Mark the new block as in use
    pactiveBitset->Set( header.BlockIndex(), true );
    // Need to Insert in order of FirstFileKey to keep the list ordered
    // This check is inside a DEBUG ASSERT so will be preprocessed out in Release
    // This is because there's no recovery action but it's still a valid consistency check
    // Check that there are no currently allocated blocks with the same block index
    _DEBUG_ASSERT_( _allocatedBlocks.Find( &BlockHeaderIndexMatches, static_cast<uint32_t>( header.BlockIndex() ) ) == nullptr );

    inserted = _allocatedBlocks.Insert( &BlockHeaderFirstFileIDAscending, header );
    _DEBUG_ASSERT_( inserted );
    return inserted;
}

bool NVStorage::WriteDevice( uint32_t address, const uint8_t* pbuffer, uint32_t count )
{
    bool success = false;
    for ( uint_fast8_t i = 0; i < 2 && !success; i++ )
    {
        uint32_t written = _pdriver->Write( address, pbuffer, count );
        if ( written == count )
        {
            success = _pdriver->Verify( address, pbuffer, count );
            Trace::WriteLineIf( !success, "%s: Write Verify Failed", __FUNCTION__ );
        }
        if ( success )
        {
            RecordDeviceSuccess();
        }
        else
        {
            // Either we failed to write the right number of bytes, or
            // verification failed. Either way, we count it as a device fault
            RecordDeviceFailure();
        }
    }
    return success;
}

ErrorNo NVStorage::WriteBitset()
{
    if ( pactiveBitset == nullptr )
    {
        return ErrorInternal;
    }

    ErrorNo ret = ErrorNo::ErrorOK;
    // Write the modified Bitset to the OTHER bitset location. This is how we handle power safety.
    uint32_t bitsetOverwriteAddress = _activeBitsetIsA ? Bitset::AddressB : Bitset::AddressA;
    // Mark this bitset as the latest and greatest
    pactiveBitset->IncrementSequenceNumber();
    const uint8_t* pbitset = pactiveBitset->DataOut();
    if ( pbitset == nullptr )
    {
        _DEBUG_ASSERT_( false );
        ret = ErrorNo::ErrorInternal;
        _status = ret;
    }
    else
    {
        if ( !WriteDevice( bitsetOverwriteAddress, pbitset, pactiveBitset->DataSize() ) )
        {
            ret = ErrorNo::ErrorDevice;
        }
        else
        {
            // Any code to commit changes to storage should be invoked here
            // Now that our modified bitset is in storage, flip the active bitset to the other one
            // We don't need to reload it from storage because we've already got the valid data in memory
            // so just flip our tracker.
            _activeBitsetIsA = _activeBitsetIsA ? false : true;
        }
    }

    Trace::WriteLineIf( _Trace, "%s %s S:%u E:%d",
                        __FUNCTION__,
                        bitsetOverwriteAddress == Bitset::AddressA ? "A" : "B",
                        pactiveBitset->SequenceNumber(),
                        ret );

    return ret;
}

ErrorNo NVStorage::FormatStorage()
{
    ErrorNo ret = ErrorNo::ErrorOK;
    // As both bitsets are next to each other we can erase the total area
    uint32_t erased = _pdriver->Erase( Bitset::AddressA, Bitset::TotalSize );
    // Note according to the NVDriver interface: "In the case of memory with
    // sectors this may erase more than requested", so erasing _more_ bytes than expected shouldn't
    // be considered a device failure here (and we'll have achieved our mission of formatting the storage).
    if ( erased < Bitset::TotalSize )
    {
        RecordDeviceFailure();
        // If we didn't erase enough bytes, either we reached the end of the device
        // (unlikely given we put bitsets at the start) or there
        // was a device failure (seems more likely).
        ret = ErrorNo::ErrorDevice;
    }
    else
    {
        RecordDeviceSuccess();
    }

    // Reload a new Bitset so that the File system still works but from a fresh state
    if ( !LoadBitset( DetermineBitset() ) )
    {
        _status = ErrorNo::ErrorDevice;
        return _status;
    }
    // As we have just cleared the file system we also need to free all the allocated blocks
    _allocatedBlocks.Clear();
    return ret;
}

ErrorNo NVStorage::CompactStorage( uint32_t required, std::optional<Block>& workingMemory1, std::optional<Block>& workingMemory2, bool greedy/*=false*/ )
{
    /// Don't bother setting _status in this function as it will be set by the more primitive functions if required.
    /// Error cases that aren't set by these aren't really part of our status

    /// Our strategy is this:
    /// Iterate through all allocated block headers and check if it can fit at least one more file
    /// Look at the next block header, load the block from memory
    /// Copy the files from this block into the current block
    /// Write this combined block into a new unallocated block
    /// Update and commit the bitset
    /// Continue until the current block is full or cannot be added to anymore
    /// Go to the next block
    /// Keep going until the desired number of blocks have been freed, or it's impossible to continue
    uint32_t compacted = 0;
    uint8_t currentIndex = 0;
    uint8_t compactedIntoCurrent = 0;

    // Compact until we have recovered as many free blocks as we asked for
    // Or forever if greedy == true
    // This loop will be broken out of when we're at the end of the list, if we get there
    while ( compacted < required || greedy == true )
    {
        if ( currentIndex >= _allocatedBlocks.Count() - 1 )
        {
            // last block, end here
            break;
        }

        BlockHeader* pcurrent = _allocatedBlocks.Item( currentIndex );
        WorkingBlock currentBlock( workingMemory1, *pcurrent );
        uint32_t currentBlockIndex = currentBlock.Get().BlockIndex();
        ErrorNo err = ReadBlock( currentBlock.Get() );
        if ( err != ErrorNo::ErrorOK )
        {
            return err;
        }
        compactedIntoCurrent = 0;
        bool furthercompactionPossible = true;
        // Note that the nextIndex stays constant but will refer to different blocks as we deallocate them
        uint32_t nextIndex = ( currentIndex + 1 );
        // Fill up this 'currentBlock' until no further compaction is possible
        while ( ( pcurrent->UsedSpace() <= ( Block::Capacity - File::MinimumFileSize ) ) &&
            nextIndex < _allocatedBlocks.Count() &&
            furthercompactionPossible )
        {
            BlockHeader* pnext = _allocatedBlocks.Item( nextIndex );
            WorkingBlock nextBlock( workingMemory2, *pnext );
            err = ReadBlock( nextBlock.Get() );
            if ( err != ErrorNo::ErrorOK )
            {
                return err;
            }

            // Find a place to put the new and improved 'currentBlock'
            // We will deallocate at least one block - the old currentBlock
            // This may have been the block we just wrote to but such is the price to pay for power safety
            // We could modify the currentBlock in memory, but we'd have to keep track of all the blocks we deallocate
            uint32_t newBlockIndex = FindUnallocatedBlock( 1 );
            if ( newBlockIndex == _blockCount )
            {
                // No space to compact
                return ErrorNo::ErrorNoSpace;
            }

            bool overflow = false;
            bool success = currentBlock.Get().Append( nextBlock.Get(), overflow, newBlockIndex );
            if ( success == false )
            {
                // failed to add (not enough space for ANY files in nextblock to be appended)
                furthercompactionPossible = false;
            }
            else
            {
                if ( overflow == false )
                {
                    // This block has no data left
                    if ( !DeallocateBlock( nextBlock.Get().BlockIndex() ) )
                    {
                        return _status;
                    }
                    compactedIntoCurrent++;
                }
                else
                {
                    // There is data left in the block we couldn't push into the current block
                    // commit the currentBlock to storage now
                    err = WriteBlock( currentBlock.Get() );
                    if ( err != ErrorNo::ErrorOK )
                    {
                        return err;
                    }
                    // We need to copy the remaining data in the input block to a new place
                    // One block will be deallocated at the end of all this
                    uint32_t newIndex = FindUnallocatedBlock( 1 );
                    if ( newIndex == _blockCount )
                    {
                        // couldn't get a new block
                        return ErrorNo::ErrorNoSpace;
                    }
                    if ( newIndex == nextBlock.Get().BlockIndex() )
                    {
                        // Something's gone wrong
                        _DEBUG_ASSERT_( false );
                        return ErrorNo::ErrorInternal;
                    }
                    // Process the overflow with a clean slate (ignore return value as this shouldn't fail)
                    currentBlock.Get().Wipe();
                    success = currentBlock.Get().ProcessOverflow( nextBlock.Get(), newIndex );
                    _DEBUG_ASSERT_( success );
                    if ( success == false )
                    {
                        return ErrorNo::ErrorInternal;
                    }
                    DeallocateBlock( nextBlock.Get().BlockIndex() );
                    // Our time with this block is over
                    furthercompactionPossible = false;
                }
                // Now that we're done, deallocate the original index for the block we appended to
                // And update our records with the latest index
                DeallocateBlock( currentBlockIndex );
                currentBlockIndex = currentBlock.Get().BlockIndex();
                // commit what we've done to storage
                err = WriteBlock( currentBlock.Get() );
                if ( err != ErrorNo::ErrorOK )
                {
                    return err;
                }
                // We made a change to the file system, commit this to the bitset
                err = WriteBitset();
                if ( err != ErrorNo::ErrorOK )
                {
                    return err;
                }
            }
        }
        // End of appending to current block loop
        currentIndex++;
        compacted += compactedIntoCurrent;
    }
    // Note that if desired == 0 this function will always return ErrorOK
    if ( compacted < required )
    {
        // The file system can't be compacted any more
        return ErrorNo::ErrorNoSpace;
    }
    return ErrorNo::ErrorOK;
}

BlockHeader* NVStorage::FindExistingHeader( const File& file )
{
    BlockHeader* pheader = nullptr;
    // Find the block this file should exist in: The last block where the First FileKey is less than or equal to the file FileKey.
    // Eg:
    //    0      1      2      3
    //  |---|  |---|  |---|  |---|
    //  | 2 |  | 3 |  | 5 |  | 7 |
    //  |---|  |---|  |---|  |---|
    //
    //  Find for 1: return nullptr;
    //  Find for 2: return 0;
    //  Find for 3: return 1;
    //  Find for 4: return 1;
    //  Find for 5: return 2;
    //  Find for 6: return 2;
    //  Find for 7: return 3;
    //  Find for 8: return 3;
    //
    // Note: If we don't break out of the loop then it must be in the last allocated block: return pheader = last temp
    // If we break on the first iteration then the file can't be in any allocated block: return pheader = nullptr
    // Both of these cases are handled implicitly by the code below, be careful when making changes.
    //
    uint64_t fileKey = File::FileKey( file.Header().Directory, file.Header().File );
    for ( uint8_t i = 0; i < _allocatedBlocks.Count(); i++ )
    {
        // temp is always one step ahead of pHeader, the final return value
        BlockHeader* ptemp = _allocatedBlocks.Item( i );
        uint64_t firstFileKey = File::FileKey( ptemp->FirstDirectory(), ptemp->FirstFileID() );
        if ( firstFileKey > fileKey )
        {
            // It must be in the block before this one (ie current value of pHeader)
            break;
        }
        // Try the next one
        pheader = ptemp;
    }
    return pheader;
}

BlockHeader* NVStorage::FindExistingHeader( File::DirectoryID directory )
{
    BlockHeader* pheader = nullptr;
    // Find the the first block where the first directory matches the "directory" argument
    //
    for ( uint8_t i = 0; i < _allocatedBlocks.Count(); i++ )
    {
        BlockHeader* pthisHeader = _allocatedBlocks.Item( i );
        if ( pthisHeader->FirstDirectory() == directory )
        {
            // This is the block we want
            pheader = pthisHeader;
            break;
        }
    }
    return pheader;
}

BlockHeader* NVStorage::FindBestHeader( const File& file )
{
    // We either want the ideal block, or the second best one.
    // FindExistingHeader will return the ideal block if there is one.
    BlockHeader* pbestHeader = FindExistingHeader( file );

    if ( pbestHeader == nullptr )
    {
        // The ideal block (ready to insert after) doesn't exist, find the best (to insert before) from what is currently allocated
        // This is the first block with a first FileKey that is greater than the file FileKey
        uint64_t fileKey = File::FileKey( file.Header().Directory, file.Header().File );
        for ( uint8_t i = 0; i < _allocatedBlocks.Count(); i++ )
        {
            // temp is always one step ahead of pHeader, the final return value
            BlockHeader* ptemp = _allocatedBlocks.Item( i );
            uint64_t firstFileKey = File::FileKey( ptemp->FirstDirectory(), ptemp->FirstFileID() );
            if ( firstFileKey > fileKey )
            {
                // This is the best we're gunna get
                pbestHeader = ptemp;
                break;
            }
        }
    }
    return pbestHeader;
}


BlockHeader* NVStorage::FindNextHeader( const BlockHeader* pheader )
{
    BlockHeader* pnextHeader = nullptr;
    if ( pheader == nullptr )
    {
        if (_allocatedBlocks.Count() > 0)
        {
            return _allocatedBlocks.Item(0);
        }
        else
        {
            return nullptr;
        }
    }
    else
    {
        // Find the block matching our header pointer
        //
        for ( uint8_t i = 0; i < _allocatedBlocks.Count(); i++ )
        {
            BlockHeader* pthisHeader = _allocatedBlocks.Item( i );
            if ( pthisHeader == pheader )
            {
                // Return the next block
                pnextHeader = _allocatedBlocks.Item(i+1);
                break;
            }
        }
    }
    return pnextHeader;
}

uint32_t NVStorage::FindUnallocatedBlock( uint32_t blocksFreedAfter )
{
    if ( pactiveBitset == nullptr )
    {
        return ErrorInternal;
    }

    uint32_t blockIndex = 0;
    // Check that allocating this block won't render the file system read only
    // (only allocate the last block if the user promises they'll release at least one
    // block afterwards in advance)
    uint32_t allocatedAfter = _allocatedBlocks.Count() + 1 - blocksFreedAfter;
    if ( allocatedAfter >= _blockCount )
    {
        return _blockCount;
    }
    while ( blockIndex < _blockCount )
    {
        if ( pactiveBitset->Get( blockIndex ) == false )
        {
            break;
        }
        blockIndex++;
    }
    return blockIndex;
}

ErrorNo NVStorage::HandleOverflow( bool success, bool overflow, File& file, Block& inputBlock, Block& outputBlock )
{
    /// Don't bother setting _status in this function as it will be set by the more primitive functions if required.
    /// Error cases that aren't set by these aren't really part of our status

    ErrorNo err = ErrorNo::ErrorOK;
    // Here's where it gets interesting:
    // We could have succeeded in inserting/updating the file, or not.
    // Either way, we could have also kicked a file or files out the end of the inputBlock, which now need a home AFTER the new file
    // These need to go in a new block, or immediately after the new file if it belongs in a new block. Not all the files might fit in this
    // new block, so we must put as many as we can in that same block, and then any extra must be put in another new block.
    if ( success )
    {
        if ( overflow )
        {
            // The file made it in but there was overflow:
            // Wipe the outputBlock and process all the overflow into a new unallocated block index
            // Update the bitset
            // Update the allocated header list

            // One block will be deallocated at the end of all this
            uint32_t newIndex = FindUnallocatedBlock( 1 );
            if ( newIndex == _blockCount )
            {
                // couldn't get a new block
                return ErrorNo::ErrorNoSpace;
            }
            if ( newIndex == inputBlock.BlockIndex() )
            {
                // Something's gone wrong
                _DEBUG_ASSERT_( false );
                return ErrorNo::ErrorInternal;
            }
            // Process the overflow with a clean slate (ignore return value as this shouldn't fail)
            outputBlock.Wipe();
            success = outputBlock.ProcessOverflow( inputBlock, newIndex );
            _DEBUG_ASSERT_( success );
            if ( success == false )
            {
                return ErrorNo::ErrorInternal;
            }
            err = WriteBlock( outputBlock );
            if ( err != ErrorNo::ErrorOK )
            {
                return err;
            }
        }
        else
        {
            // Nothing to do
        }
    }
    else
    {
        // The file didn't make it in
        // Write the file into a new unallocated block index
        // If there was overflow too:
        //      Process as much overflow as possible in this current block
        //      If there is still overflow:
        //          Commit the block
        //          Half update the bitset and allocated block list to reflect the added block
        //          Wipe the block and process all the overflow into a new unallocated block index
        // Commit the block (either the one with the file + overflow or just overflow)
        // Update the bitset
        // Update the allocated header list

        // One block will be deallocated at the end of all this
        uint32_t newIndex = FindUnallocatedBlock( 1 );
        if ( newIndex == _blockCount )
        {
            // couldn't get a new block
            return ErrorNo::ErrorNoSpace;
        }
        if ( newIndex == inputBlock.BlockIndex() )
        {
            // Something's gone wrong
            _DEBUG_ASSERT_( false );
            return ErrorNo::ErrorInternal;
        }
        // Write the file to this block instead as a new block
        bool newOverflow;
        bool inserted;
        success = outputBlock.Insert( nullptr, file, inserted, newOverflow, newIndex );

        // This write cannot overflow as there's nothing there to start with!
        // If it doesn't succeed something went really wrong
        _DEBUG_ASSERT_( newOverflow == false );
        if ( inserted != true )
        {
            return ErrorNo::ErrorInternal;
        }
        // If the original Insert overflowed (NOT the one we just did)
        if ( overflow )
        {
            // Try process the overflow in the block we have (don't wipe)
            success = outputBlock.ProcessOverflow( inputBlock, newIndex );
            if ( !success )
            {
                // There is still overflow!
                // Commit this block to save what we've done so far
                err = WriteBlock( outputBlock );
                if ( err != ErrorNo::ErrorOK )
                {
                    return err;
                }
                // Find a new unallocated block
                // One block will be deallocated at the end of all this
                uint32_t anotherNewIndex = FindUnallocatedBlock( 1 );
                if ( anotherNewIndex == _blockCount )
                {
                    // couldn't get a new block
                    return ErrorNo::ErrorNoSpace;
                }
                if ( anotherNewIndex == inputBlock.BlockIndex() )
                {
                    // Something's gone wrong
                    _DEBUG_ASSERT_( false );
                    return ErrorNo::ErrorInternal;
                }
                // Process the overflow with a clean slate
                outputBlock.Wipe();
                outputBlock.ProcessOverflow( inputBlock, anotherNewIndex );
            }
        }
        err = WriteBlock( outputBlock );
        if ( err != ErrorNo::ErrorOK )
        {
            return err;
        }
    }
    return err;
}

ErrorNo NVStorage::Status()
{
    if ( _deviceFailureBucket.IsFaulty() )
    {
        return ErrorNo::ErrorDevice;
    }
    return _status;
}

void NVStorage::RecordDeviceFailure()
{
    _deviceFailureBucket.Increment();
    _deviceFailureCount++;
}

void NVStorage::RecordDeviceSuccess()
{
    _deviceFailureBucket.Decrement();
}
