/// A header for a fixed size Block in HJFileSystem.
///

// Includes
#include "HJFileSystem/BlockHeader.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Utilities/CRC32STM.h"
#include "HJDataUtilities/Packer.h"
#include "HJDataUtilities/Unpacker.h"
#include "Bitset.h"

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

using namespace HamJet::RTE::Utilities;
using namespace HamJet::Data::Utilities;

namespace HamJet::DataAccess
{
    std::optional<BlockHeader> BlockHeader::FromData( uint8_t index, const BlockHeaderData& data )
    {
        if ( data.HeaderCRC == CalculateCRC( data ) )
        {
            return BlockHeader{ index, data.FirstDirectory, data.FirstFileID, data.UsedSpace };
        }
        else
        {
            return std::nullopt;
        }
    }

    BlockHeader::BlockHeader( uint8_t index, File::DirectoryID firstDirectory, File::FileID firstFileID, uint16_t usedSpace ) :
        // In order of declaration which doesn't match the order in the constructor.
        // This is because the declaration has been shuffled to minimise size.
        _firstFileID( firstFileID ),
        _usedSpace( usedSpace ),
        _firstDirectory( firstDirectory ),
        _blockIndex( index )
    {}

    uint32_t BlockHeader::HeaderAddress( uint32_t index )
    {
        return ( Bitset::AddressEnd + ( index * BlockSize ) );
    }

    uint32_t BlockHeader::Address() const
    {
        return HeaderAddress( _blockIndex );
    }

    uint8_t BlockHeader::BlockIndex() const
    {
        return _blockIndex;
    }

    void BlockHeader::Update( uint8_t blockIndex, uint16_t usedSpace )
    {
        _blockIndex = blockIndex;
        _usedSpace = usedSpace;
    }

    File::DirectoryID BlockHeader::FirstDirectory() const
    {
        // Will be defaulted if invalid
        return _firstDirectory;
    }

    File::FileID BlockHeader::FirstFileID() const
    {
        // Will be defaulted if invalid
        return _firstFileID;
    }

    void BlockHeader::SetFirstFile( uint64_t fileKey )
    {
        _firstDirectory = File::DirectoryIDFromKey( fileKey );
        _firstFileID = File::FileIDFromKey( fileKey );
    }

    uint16_t BlockHeader::UsedSpace() const
    {
        // Will be defaulted if invalid
        return _usedSpace;
    }

    void BlockHeader::PopulateBlockHeaderData( BlockHeaderData& dataOut ) const
    {
        dataOut = BlockHeaderData
        {
            0x00,
            0x0000,
            _firstDirectory,
            _firstFileID,
            _usedSpace,
            0xFFFFFFFF
        };
        dataOut.HeaderCRC = CalculateCRC( dataOut );
    }

    uint32_t BlockHeader::CalculateCRC( const BlockHeaderData& data )
    {
        // CRC is over all the fields up to the HeaderCRC
        CRC32STM crc( reinterpret_cast< const uint8_t* >( &data ), HeaderCRCLength, HeaderCRCStart );
        return crc.Hash();
    }

}
