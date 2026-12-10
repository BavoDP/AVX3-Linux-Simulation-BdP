/// A header for a fixed size Block in HJFileSystem.
///

#pragma once

// Includes
#include <stdint.h>
#include <optional>
#include "HJFileSystem/File.h"

// Defines

// Types

namespace HamJet::DataAccess
{
    // We want to read this directly from storage with no padding
    // NOTE - pragma pack is NOT portable in general, but IS supported in all
    // MSVC and GCC versions that we use. This may not be the case in the future.
    // https://msdn.microsoft.com/en-us/library/2e70t5y1(v=vs.120).aspx
    // https://gcc.gnu.org/onlinedocs/gcc-5.3.0/gcc/Structure-Packing-Pragmas.html#Structure-Packing-Pragmas
#pragma pack(push,1)
    struct BlockHeaderData
    {
    public:
        uint8_t Overflow;
        uint16_t Reserved;
        File::DirectoryID FirstDirectory;
        File::FileID FirstFileID;
        uint16_t UsedSpace;
        // HeaderCRC is over the prior fields
        uint32_t HeaderCRC;
    };
#pragma pack(pop)

    class BlockHeader
    {
    public:
        // Expose the size of our internal BlockHeaderData
        static constexpr uint32_t HeaderSize = sizeof( BlockHeaderData );
        static_assert( HeaderSize == ( sizeof( uint8_t ) + sizeof( uint16_t ) + sizeof( File::DirectoryID ) + sizeof( File::FileID ) +
                                       sizeof( uint32_t ) + sizeof( uint16_t ) ), "Struct has padding" );
        // Expose the BlockSize of the FileSystem. Specified here because the BlockHeader is the first thing that depends on it
        static constexpr uint32_t BlockSize = 512;
        static constexpr uint32_t SupportedBlockCount = 256;

        /// Get the address (on the storage device) of the BlockHeader with a certain index
        ///
        static uint32_t HeaderAddress( uint32_t index );

        /// Fallible construction function.
        /// A blockheader will either be created here, and only if the data is valid,
        /// or created from scratch (which leaves validity up to the user).
        /// This creates a guarantee that there is no such thing as a "not yet valid" BlockHeader.
        ///
        static std::optional<BlockHeader> FromData( uint8_t index, const BlockHeaderData& data );

        /// BlockHeader implementation
        /// Create a BlockHeader with no index.
        /// This may be used to create a header from scratch and set the index later.
        ///
        BlockHeader() = default;

        /// Get the address (on the storage device) of this BlockHeader
        ///
        uint32_t Address() const;

        /// Get the BlockIndex of this header
        ///
        uint8_t BlockIndex() const;

        /// Update the BlockIndex of this header and the number of bytes stored in the Block this BlockHeader on write.
        /// Note: This does not include the size of the DataCRC
        ///
        void Update( uint8_t blockIndex, uint16_t usedSpace );

        /// Get the directory of the first file stored in the Block this BlockHeader specifies
        ///
        File::DirectoryID FirstDirectory() const;

        /// Get the first FileID stored in the Block this BlockHeader specifies
        ///
        File::FileID FirstFileID() const;

        /// Set the Directory and FileID of the first file in this block
        /// Takes a file key and decompiles it.
        ///
        void SetFirstFile( uint64_t fileKey );

        /// Get the number of bytes stored in the Block this BlockHeader specifies
        /// Note: This does not include the size of the DataCRC
        ///
        uint16_t UsedSpace() const;

        /// Get the serialisable (via reinterpret_cast to bytes) Block Header Data.
        ///
        void PopulateBlockHeaderData( BlockHeaderData& dataOut ) const;

    private:
        /// Constructor from known good values
        /// Private as this should be accessed only by the FromData fallible construction function
        ///
        BlockHeader( uint8_t index, File::DirectoryID firstDirectory, File::FileID firstFileID, uint16_t usedSpace );

        /// Calculate the CRC of some BlockHeader Data.
        ///
        static uint32_t CalculateCRC( const BlockHeaderData& data );

        static constexpr uint32_t HeaderCRCLength = ( sizeof( uint8_t ) + sizeof( uint16_t ) + sizeof( uint8_t ) + sizeof( uint32_t ) + sizeof( uint16_t ) );
        static constexpr uint32_t HeaderCRCStart = 0;

        // The currently supported HeaderFormat
        static constexpr uint16_t HeaderFormat = 0x1000;

        // Only store a subset of the BlockHeaderData.
        // This saves A LOT of space and we don't need to store the rest anyway!
        // Note that this is ordered to avoid packing.
        File::FileID _firstFileID = File::FileID::None;
        // We only need a uint9_t here as the max file size is 494 bytes,
        // and only 4 bits of DirectoryID are actually used, so we could save another 256 bytes here if we're willing to go down the path
        // of packing this data more tightly.
        uint16_t _usedSpace = 0;
        File::DirectoryID _firstDirectory = File::DirectoryID::Root;
        // We only need to support 256 blocks.
        // So 0-255 for the Block Index is perfect!
        static_assert( SupportedBlockCount - 1 <= UINT8_MAX, "Index does not support the block count" );
        uint8_t _blockIndex = UINT8_MAX;
    };
}
