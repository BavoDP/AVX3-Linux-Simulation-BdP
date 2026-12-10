/// A Non-Volatile Storage manager. Manages writing and reading Blocks and Bitsets for the NVFileSystem.
///

#pragma once

// Includes
#include <stdint.h>
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Utilities/LeakyBucket.h"
#include "HJHAL/NVDriver.h"
#include "HamRTime/Collections/List.h"
#include "HJFileSystem/File.h"
#include "HJFileSystem/BlockHeader.h"

// Defines

// Types
namespace HamJet::DataAccess
{
    /// Forward declare Block here so that this class can use it without including it in the public interface
    class Block;

    /// A Non-Volatile Storage manager. Manages Blocks and Bitsets for NVFileSystem.
    ///
    class NVStorage
    {
    public:
        NVStorage();

        /// Initialise the storage by reading the current state of the device.
        /// If the device is in an invalid state, _pdriver will be set to nullptr.
        /// Subsequent calls that use the driver will fail and return ErrorNoDevice.
        /// If both bitsets are invalid, this will create and commit the first empty bitset
        /// to storage.
        ///
        void Init( HamJet::Drivers::NVDriver* pdriver );

        /// Check if the storage has a valid storage device
        ///
        bool HasDevice();

        /// Get the count of blocks on the storage device
        ///
        uint32_t BlockCount();

        /// Get the number of blocks able to be used on the storage device.
        /// Should be checked before performing an operation that will call
        /// WriteBlock.
        /// Note that this will not be the entire BlockCount even with no
        /// blocks allocated as we require some blocks free to perform copy on write for power safety.
        ///
        uint32_t FreeBlockCount();

        /// Read a Block from storage into memory
        ///
        ErrorNo ReadBlock( Block& block );

        /// Write a Block to storage. Note this will allocate this block
        /// for you on success.
        ///
        ErrorNo WriteBlock( Block& block );

        /// Write the current state of the bitset to storage
        ///
        ErrorNo WriteBitset();

        /// Format the storage. This resets the bitset to its initial state to clear the store and
        /// also clears all allocated blocks
        ///
        ErrorNo FormatStorage();

        /// Compact the storage enough to free at least a required number of blocks
        /// This is necessary as it is possible under certain situations that all blocks will be
        /// allocated, but there is some free space that can still be squeezed out if required
        ///
        ///
        /// @param required             The number of blocks required out of this compact operation.
        ///                             This operation may free more blocks than this, but will not free all possible
        ///                             blocks unless greedy is set.
        ///                             Note that the more blocks desired, the longer this may take
        ///                             Especially if the file system has already been compacted
        ///
        /// @param workingMemory1       Reference to working memory suitable for a Block object to use to perform the compaction.
        ///                             Any data in the working memory may be overwritten, and it will be cleared on completion if used.
        ///
        /// @param workingMemory2       Reference to a second Block object to use to perform the compaction.
        ///                             Any data in the working memory may be overwritten, and it will be cleared on completion if used.
        ///
        /// @param greedy               Whether to keep compacting once the required number of blocks are freed
        ///                             This will compact the whole file system
        ///
        /// @return the success or failure to recover the desired number of blocks
        ///
        ErrorNo CompactStorage( uint32_t required, std::optional<Block>& workingMemory1, std::optional<Block>& workingMemory2, bool greedy = false );

        /// Find the BlockHeader corresponding to the Block in which a File
        /// should exist.
        /// Will return nullptr if no currently allocated block could have the file
        /// Does not guarantee that the file exists in the block.
        ///
        BlockHeader* FindExistingHeader( const File& file );

        /// Find the BlockHeader corresponding to the first block where the first file
        /// is in the given directory.
        /// Will return nullptr if no currently allocated block starts with files in
        /// the directory
        ///
        BlockHeader* FindExistingHeader( File::DirectoryID directory );


        /// Find the BlockHeader corresponding to the Block in which a File
        /// should be put. In the case that there is a Block ready to house the file,
        /// this will return the same as FindExistingHeader. In the case that there are no
        /// blocks ready to house the file, but there are "good enough" blocks with enough free space
        /// it will return the best one. Will return nullptr if the only option is to create a new Block.
        ///
        BlockHeader* FindBestHeader( const File& file );

        /// Find the next allocated BlockHeader after previousHeader
        /// If previousHeader is nullptr, will return the first allocated BlockHeader (or nullptr if none allocated)
        /// Returns nullptr if there are no more allocated blocks.
        ///
        BlockHeader* FindNextHeader( const BlockHeader* pheader );

        /// Find the index of an unallocated block
        /// Will return _blockCount if there are no unallocated blocks left
        /// (as the last valid index is (_blockCount - 1)
        ///
        /// @param blocksFreedAfter     The number of blocks that will be freed after whatever operation this
        ///                             block is being used for. This will ensure that an operation will fail rather
        ///                             than leave the file system in a read-only state
        ///
        uint32_t FindUnallocatedBlock( uint32_t blocksFreedAfter );

        /// Remove the header with the given block index from the list of allocated block headers
        /// and update the bitset. This should be called only once the input block is completely unused,
        /// ie when all operations are completed as it will allow the input block to be overwritten.
        /// Deallocating before this point will violate copy on write power safety.
        ///
        /// Returns false if the header wasn't in the list
        ///
        bool DeallocateBlock( uint32_t blockIndex );

        /// Handle all the different Insert failure and overflow cases after an Insert to a block.
        /// The input block should be deallocated and the bitset committed to storage after all this is done.
        ///
        ErrorNo HandleOverflow( bool success, bool overflow, File& file, Block& inputBlock, Block& outputBlock );

        /// Check whether the storage is operating properly.
        /// Will be one of ErrorOK, ErrorNotInitialised, ErrorNoDevice, ErrorDevice, ErrorInvalid, ErrorInternal.
        /// Note that ErrorDevice is filtered by a leaky bucket and will only be triggered by numerous failures.
        ///
        /// @return     The current status of the NV Storage
        ///
        ErrorNo Status();

        /// @return The number of times a read or write operation to the storage device has failed
        ///
        uint32_t DeviceFailureCount() { return _deviceFailureCount; }

        /// @return The defined size of a Block
        ///
        uint32_t BlockSize() { return BlockHeader::BlockSize; }

        ErrorNo CheckStorage( std::optional<Block>& workingMemory );

    private:
        /// Determine which Bitset to use.
        /// Returns true to use A, false to use B.
        /// If no bitset is usable it will set _pdriver to nullptr.
        ///
        bool DetermineBitset();

        /// Load bitset A or B depending on whether useA is set.
        /// Returns false if no Bitset could be loaded.
        ///
        bool LoadBitset( bool useA );

        /// Read a BlockHeader from storage and add it to the list of allocated blocks.
        /// Returns false if the header couldn't be read, failed to validate, or if the list is full.
        ///
        bool ReadHeader( uint32_t index );

        /// Insert a header into the list of allocated block headers
        /// and update the bitset.
        /// Returns false if the list is full
        /// Private as it is called automatically by WriteBlock
        ///
        bool AllocateBlock( const BlockHeader& header );

        /// Helper function for writing data to the storage device
        /// Will verify that the written data is correct, and attempt a one-shot
        /// retry if it is not
        ///
        bool WriteDevice( uint32_t address, const uint8_t* pbuffer, uint32_t count );

        /// Update counter and leaky bucket when a device operation fails
        ///
        void RecordDeviceFailure();

        /// Update leaky bucket when a device operation succeeds
        ///
        void RecordDeviceSuccess();

        HamJet::Drivers::NVDriver* _pdriver;
        uint32_t _blockCount;

        // Allocated here because we're going to write from it to FRAM
        // and we can't do that from the stack
        BlockHeaderData _blockHeaderData;

        bool _activeBitsetIsA;

        // Note this lines up with Bitset::SupportedBlockCount
        static constexpr uint32_t _BlockCount = 256;
        HamJet::RTE::Collections::FixedSizeList<BlockHeader, _BlockCount> _allocatedBlocks;

        // This leaky bucket has been designed to:
        //  - Filter out any fault that occurs less than 1 in 10 times
        //  - Trigger on three subsequent faults
        static constexpr uint32_t _DeviceFailureBucketFaultLevel = 21;
        static constexpr uint32_t _DeviceFailureBucketIncrement = 10;
        static constexpr uint32_t _DeviceFailureBucketDecrement = 1;
        HamJet::RTE::Utilities::LatchingLeakyBucket _deviceFailureBucket;
        uint32_t _deviceFailureCount;
        ErrorNo _status;

        static constexpr bool _Trace = false;
    };
}
