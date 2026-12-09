/// A Bitset that stores information about the state of a storage device for HJFileSystem
///

#pragma once

// Includes
#include <stdint.h>
#include "HamRTime/Collections/BitArray.h"

// Defines

// Types

namespace HamJet::DataAccess
{
class Bitset
{
public:
    /// Bitset implementation
    /// Create a new, uninitialised bitset.
    /// The values will be junk until the bytes from storage are loaded and validated.
    ///
    Bitset();

    /// Create a new Bitset with default values, with a given sequence number.
    /// This should be used if creating a bitset from scratch.
    ///
    Bitset( uint64_t sequenceNumber );

    /// Get the Sequence Number of this Bitset.
    ///
    uint64_t SequenceNumber();

    /// Increment the SequenceNumber of this Bitset.
    ///
    void IncrementSequenceNumber();

    /// Get the state of a bit in the Bitset
    ///
    bool Get( uint32_t index );

    /// Set the state of a bit in the Bitset
    ///
    void Set( uint32_t index, bool value );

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
    /// Calculate the CRC of this Bitset.
    ///
    uint32_t CalculateCRC();

    /// The structure of a bitset based FileSystem on the device. If the version in storage differs, the storage will be reformatted.
    /// 0x01: Release 1 - Initial Release
    /// 0x02: Release 1.1 - Added Version to File::FileHeader
    static const uint32_t Version = 0x02;
    /// 32 bytes = 256 blocks. This aligns with Block::BlockSize = 512 and storage Capacity = 131072 (128K)
    /// If we want to use larger storage we'll need to increase the BlockSize or create a larger Bitset class
    static const uint32_t BitsetCount = 32;
    static const uint32_t ReservedCount = 16;

    // We want to read this directly from storage with no padding
    // NOTE - pragma pack is NOT portable in general, but IS supported in all
    // MSVC and GCC versions that we use. This may not be the case in the future.
    // https://msdn.microsoft.com/en-us/library/2e70t5y1(v=vs.120).aspx
    // https://gcc.gnu.org/onlinedocs/gcc-5.3.0/gcc/Structure-Packing-Pragmas.html#Structure-Packing-Pragmas
#pragma pack(push,1)
    struct BitsetData
    {
    public:
        uint32_t Version;
        uint64_t SequenceNumber;
        uint8_t Bits[BitsetCount];
        uint8_t Reserved[ReservedCount];
        uint32_t CRC;
    };
#pragma pack(pop)
    static const uint32_t BitsetDataSize = sizeof( BitsetData );

    struct BitsetData _data;

    static_assert( Bitset::BitsetDataSize == ( sizeof( uint32_t ) + sizeof( uint64_t ) + sizeof( uint32_t ) +
                                             ( sizeof( uint8_t ) * BitsetCount ) + ( sizeof( uint8_t ) * ReservedCount ) ),
                                               "Struct has padding." );

    static const uint32_t BitsetCRCLength = ( sizeof( uint32_t ) + sizeof( uint64_t ) + ( sizeof( uint8_t ) * BitsetCount ) + ( sizeof( uint8_t ) * ReservedCount) );
    static const uint32_t BitsetCRCStart = 0;

    HamJet::RTE::Collections::BitArray _helper;
    bool _dataIsValid;

public:
    // Expose the maximum supported block count of this Bitset class
    static const uint32_t SupportedBlockCount = ( BitsetCount * 8 );
    static const uint32_t TotalSize = ( 2 * BitsetDataSize );

    // Expose where the two Bitsets reside on the storage device
    static const uint32_t AddressA = 0;
    static const uint32_t AddressB = AddressA + BitsetDataSize;
    static const uint32_t AddressEnd = AddressA + TotalSize;

};

}
