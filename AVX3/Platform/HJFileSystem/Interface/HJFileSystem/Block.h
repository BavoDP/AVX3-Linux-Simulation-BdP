/// A fixed size Block in HJFileSystem. A block holds many files. A file can only belong to one block.
/// All operations that write to the block will copy it to a new location specified by a new BlockHeader.
///

#pragma once

// Includes
#include <stdint.h>
#include "HamRTime/ErrorNo.h"
#include "HJFileSystem/File.h"
#include "BlockHeader.h"

// Defines

// Types
// As the block data size is 498, we need a uint16_t to address it all
using BlockAddress = uint16_t;

namespace HamJet::DataAccess
{
    class Block
    {
    public:
        static constexpr uint32_t BlockCapacity = BlockHeader::BlockSize - BlockHeader::HeaderSize - sizeof( uint32_t );

        /// Block implementation

        /// Create an empty block with no index allocated
        /// This should be used when creating a Block to perform operations on and write out
        Block();

        /// Create an empty block given a BlockHeader.
        /// This should be used when creating a Block to read data into from storage.
        /// This will copy the header into a local copy.
        /// The BlockHeader must be read and validated seperately.
        /// Data must be read and validated before this class may be used.
        ///
        Block( BlockHeader& header );

        /// Wipe the data in this block. Use this to re-use the Block (with the same Index) after committing it to storage,
        /// for example when using ProcessOverflow. Note again that the BlockIndex will not be affected.
        /// See the WorkingBlock wrapper for a way to re-use the memory for a different Block entirely.
        ///
        void Wipe();

        /// Get a pointer to the Header for this Block
        ///
        const BlockHeader& Header() const;
        BlockHeader& Header();

        /// Get the Index of the block
        ///
        uint32_t BlockIndex() const;

        /// Get the address (on the storage device) of the header of this block
        ///
        uint32_t HeaderAddress() const;

        /// Get the address (on the storage device) of the data of this block
        ///
        uint32_t DataAddress() const;

        /// Find out whether a file exists in this block.
        /// Has no side effects.
        ///
        /// @return     false if the file doesn't exist
        ///
        bool FileExists( const File& file ) const;

        /// Get a file from the block given an empty File. The FileHeader of the File
        /// must contain the Directory, FileID, and size of pdata.
        /// If the file was created with no pdata it will read only the header
        /// otherwise it will read the data in too.
        /// It will only read data up to the size given in the FileHeader.
        ///
        /// If getNext is true will return the *next* file in the block after the one
        /// specified in the file header. After return, the FileHeader in file will be updated
        /// with the header of the file actually read.
        ///
        /// @return     the result of the operation
        ///
        ErrorNo GetFile( File& file, bool getNext = false );

        /// Create a copy of a block with an extra file inserted.
        /// This operation may fail to insert the file if there is not enough free space in the block,
        /// however this may still result in modification to the block to maintain ordering.
        /// This operation may cause a file or files already in the block to no longer fit.
        /// If this is the case, overflow will be set to true.
        /// This operation may determine partway through that the input block should not be modified,
        /// in which case it will return false and invalidate the data in this block.
        /// The recovery action will be given by the status booleans.
        ///
        /// No matter what the value of inserted and overflow, if this function returns true this block
        /// should be committed to storage before proceeding with recovery actions.
        ///
        /// @param pinput       A pointer to the input Block which will be copied, with the addition of the new file, into this block.
        ///                     May be nullptr if creating a block from scratch.
        /// @param file         A reference to the file to Insert
        /// @param inserted     A reference to a bool which will be set to indicate whether the file was inserted
        /// @param overflow     A reference to a bool which will be set to indicate overflow
        /// @param newIndex     The new, previously unallocated blockIndex of the block
        ///
        /// @return     Whether the block has a change that should be committed. The data in the block may have been modified
        ///             but the operation cancelled partway through. The block data will be invalidated in this case to ensure it
        ///             will not be committed. The block must be Wiped before it may be re-used.
        ///
        bool Insert( Block* pinput, const File& file, bool& inserted, bool& overflow, uint32_t newIndex );

        /// Create a copy of a block with the given file deleted.
        /// This operation may result in the block being empty. The caller should check UsedSpace to see.
        /// In this case the block does not need to be committed to storage, updating the bitset
        /// to delete the whole block is sufficient.
        ///
        /// @param input        A reference to the input Block that contains the file, which will be copied (excluding the file) into this block.
        /// @param file         A reference to the file to Delete.
        /// @param newIndex     The new, previously unallocated blockIndex of the block
        ///
        /// @return     Whether the operation succeeded. In the case that the file didn't exist, will return true (as it doesn't exist!).
        ///
        bool Delete( Block& input, const File& file, uint32_t newIndex );

        /// Create a copy of a block with all files matching the given directory deleted.
        /// This operation may result in the block being empty. The caller should check UsedSpace to see.
        /// In this case the block does not need to be committed to storage, updating the bitset
        /// to delete the whole block is sufficient.
        ///
        /// @param input        A reference to the input Block that contains the file, which will be copied (excluding the directory) into this block.
        /// @param directory    The directory to Delete.
        /// @param newIndex     The new, previously unallocated blockIndex of the block
        ///
        /// @return     Whether the operation succeeded. In the case that the file didn't exist, will return true (as it doesn't exist!).
        ///
        bool Delete( Block& input, File::DirectoryID directory, uint32_t newIndex );

        /// Call this function to process the rest of an input block after an Insert operation overflowed.
        /// This should be done after committing the block to storage, ensuring that the file has been inserted into a block.
        ///
        /// If Insert returned false you must Wipe the block and call Insert on the block again (with a different index than the one you just committed).
        /// After inserting the file into the new block ProcessOverflow should be called.
        /// This call may fail if there is not enough room after the inserted file for all of the overflow.
        /// The overflow that does fit will have been processed, so you must commit this block to storage before calling
        /// Wipe and ProcessOverflow, again with a different index.
        /// This call should not fail as the overflow will never be so large that it can't fit in an empty block.
        ///
        /// If Insert returned true you can just commit that block to storage, Wipe the block and call ProcessOverflow with a new index.
        /// This call should not fail as the overflow will never be so large that it can't fit in an empty block.
        ///
        ///
        /// @param input       A reference to the input Block to process.
        /// @param newIndex     The new, previously unallocated blockIndex of the block
        ///
        /// @return     Whether all of the overflow was handled
        ///
        bool ProcessOverflow( Block& input, uint32_t newIndex );

        /// Append a block into this block. The input block's first file key must be greater than
        /// this block's last file key.
        /// If there is still data remaining in the input block, overflow will be set
        ///
        ///
        /// @param input        A reference to the input Block to append to this block.
        /// @param overflow     A reference to a bool which will be set to indicate overflow
        /// @param newIndex     The new, previously unallocated blockIndex of the block
        ///
        /// @return     Whether any data from the input block was appended
        ///
        bool Append( Block& input, bool& overflow, uint32_t newIndex );

        /// Get a pointer to copy data into.
        ///
        /// After calling this function, Validate must be called and the result checked
        /// before the class can be used.
        ///
        /// Modification of the class before Validate is called will have no effect. Reading from the class
        /// will return default values.
        ///
        /// This may be the same pointer as DataOut(), however this is not guaranteed and there will be
        /// different side effects. Therefore saving this pointer or attempting to parse or fiddle with
        /// the raw bytes is not recommended.
        ///
        uint8_t* DataIn();

        /// Get a pointer to copy data from. Do not use this function to copy data into the class.
        ///
        /// Modification of the class after this function is called but before
        /// the data is read out WILL result in invalid data being written to the device.
        ///
        /// Calling this function when the original data hasn't been successfully validated will return nullptr!
        /// You have been warned!
        ///
        /// This may be the same pointer as DataIn(), however this is not guaranteed and there will be
        /// different side effects. Therefore saving this pointer or attempting to parse or fiddle with
        /// the raw bytes is not recommended.
        ///
        const uint8_t* DataOut();

        /// Get the size in bytes of the buffer returned by DataIn() and DataOut()
        ///
        uint32_t DataSize();

        /// Validate the bytes from the Data buffer into the class.
        /// If the CRC is invalid this function will return false and this class should not be used until new data is loaded in.
        ///
        bool Validate();

    private:
        /// Calculate the CRC of the data in this Block.
        ///
        uint32_t CalculateCRC() const;

        /// Copy a new file into the data in this block. Will advance the writePos.
        /// When it is called with firstFile=true it will update the header first directory and fileID fields, then set firstFile to false
        ///
        [[nodiscard]] BlockAddress CopyNewFile( uint64_t fileKey, const uint8_t* pheader, const uint8_t* pdata, BlockAddress datalength, BlockAddress startPos, bool* firstFile );

        /// Copy an existing file from a block into this block. Will advance the writePos.
        /// When it is called with firstFile=true it will update the header first directory and fileID fields, then set firstFile to false
        ///
        void CopyExistingFile( uint64_t fileKey, const uint8_t* pinput, BlockAddress length, BlockAddress* writePos, BlockAddress* readPos, bool* firstFile );

        /// Find a file
        ///
        /// @return     The address at which the file header starts, or
        ///             BlockCapacity if the file does not exist in this Block
        ///
        BlockAddress Find( uint64_t fileKey ) const;

        /// Find the file after the file with fileKey. This will not necessarily be in the
        /// same directory.
        ///
        /// @return     The address at which the file header starts, or
        ///             BlockCapacity if fileKey does not exist or is the last file in this Block
        ///
        BlockAddress FindNext( uint64_t fileKey ) const;

        /// Create a copy of a block with all files matching the given directory and file ID deleted.
        /// If fileID is FileID::None, all files matching the directoryID will be deleted.
        /// This operation may result in the block being empty. The caller should check UsedSpace to see.
        /// In this case the block does not need to be committed to storage, updating the bitset
        /// to delete the whole block is sufficient.
        ///
        /// @param input        A reference to the input Block that contains the file, which will be copied (excluding the file) into this block.
        /// @param directoryID  A pointer to the DirectoryID of the file(s) to delete
        /// @param fileID       A pointer to the FileID of the file to delete. If equal to FileID::None, will delete
        ///                     all files matching directoryID
        /// @param newIndex     The new, previously unallocated blockIndex of the block
        ///
        /// @return     Whether the operation succeeded. In the case that the file didn't exist, will return true (as it doesn't exist!).
        ///
        bool Delete( Block& input, File::DirectoryID directoryID, File::FileID fileID, uint32_t newIndex );

        // We want to read this directly from storage with no padding
        // NOTE - pragma pack is NOT portable in general, but IS supported in all
        // MSVC and GCC versions that we use. This may not be the case in the future.
        // https://msdn.microsoft.com/en-us/library/2e70t5y1(v=vs.120).aspx
        // https://gcc.gnu.org/onlinedocs/gcc-5.3.0/gcc/Structure-Packing-Pragmas.html#Structure-Packing-Pragmas
#pragma pack(push,1)
        struct BlockData
        {
            // DataCRC is over all the data in this block
            uint32_t DataCRC;
            // NOTE that Data will be accessed with a pointer, so needs to
            // start on a 32-bit boundary UNLESS all platforms support unaligned pointer access
            // (and even then it is likely to give a performance hit). Please add padding
            // if the
            uint8_t Data[BlockCapacity];
        };
#pragma pack(pop)

        static const uint32_t BlockDataSize = sizeof( BlockData );
        static_assert( BlockDataSize == ( sizeof( uint32_t ) + BlockCapacity ), "Struct has padding" );
        // Skip the DataCRC when calculating the CRC
        static const uint32_t DataStart = sizeof( uint32_t );

        BlockHeader _header;
        BlockData _data;

        // Set by another block when it couldn't copy all the data in this block
        // Marks the address in the block at which the data that needs overflow handling starts
        BlockAddress _overflow;
        bool _dataIsValid;

    public:
        static const uint32_t Capacity = BlockCapacity;
    };

}
