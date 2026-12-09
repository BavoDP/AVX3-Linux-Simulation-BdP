/// This message packer supports both little-endian and big-endian byte order (but always little-endian bit order).
///
/// The little-endian mode (bigEndian=false) packs bits in (the common and usual) Intel format
/// The big-endian mode (bigEndian=true) packs bits in Motorola format.
///
/// The Motorola format is not specified by any CAN standards but is specified by the dbc file format. There
/// doesn't appear to be any good written specification but the bit ordering can be reverse-engineered from
/// the dbc file editor at https://www.csselectronics.com/pages/dbc-editor-can-bus-database
/// (note that css electronics are the originators of the dbc format)
///

// Includes
#include <cstdint>
#include <cstring>
#include <bit>

#include "HJDataUtilities/Packer.h"
#include "HJDataUtilities/IPackable.h"

#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Diagnostics/Debug.h"
#include <HamRTime/Math/Arithmetic.h>

using namespace HamJet::RTE;
// Defines

// Types

// Local Functions

namespace HamJet::Data::Utilities
{
    Packer::Packer( uint8_t *pinto, uint32_t capacity )
        : _pinto( pinto ), _capacity( capacity ), _index( 0 )
    {
    }

    void Packer::AddRange( const void* pdata, uint32_t count )
    {
        _TRACE_ASSERT_( _index % 8 == 0 );
        if ( count > 0 )
        {
            _DEBUG_ASSERT_( pdata != nullptr );
            if ( pdata == nullptr )
            {
                return;
            }
            memcpy( _pinto + _index / 8, pdata, count );
            _index += count * 8;
        }
    }

    void Packer::AddFloat( float data )
    {
        // This is a generic method used by both Packer and BigEndianPacker,
        // so we route this via the virtual AddUInt32() method which will handle
        // the endianness correctly for each packer type.
        static_assert(sizeof( float ) == sizeof( uint32_t ), "Assuming 4 byte floats");
        uint32_t copy = 0;
        // Copy the float into the memory location of the uint32_t to be pushed into the bits
        memcpy( &copy, &data, sizeof( float ) );
        AddUInt32( copy );
    }

    void Packer::AddDouble( double data )
    {
        // This is a generic method used by both Packer and BigEndianPacker,
        // so we route this via the virtual AddUInt32() method which will handle
        // the endianness correctly for each packer type.
        static_assert(sizeof( double ) == sizeof( uint64_t ), "Assuming 8 byte doubles");
        uint64_t copy = 0;
        // Copy the float into the memory location of the uint64_t to be pushed into the bits
        memcpy( &copy, &data, sizeof( double ) );
        AddULong( copy, 64 );
    }

    void Packer::Add( const IPackable* ppackable )
    {
        SkipToBoundary();
        _index += 8 * ppackable->PackIntoBytes( _pinto + _index / 8, _capacity - _index / 8 );
    }

    void Packer::Skip( uint32_t nbits, bool bigEndian )
    {
        while ( nbits > 32 )
        {
            Add( UINT32_MAX, 32, bigEndian );
            nbits -= 32;
        }
        Add( UINT32_MAX, nbits, bigEndian );
    }

    void Packer::SkipToBoundary( bool bigEndian )
    {
        if ( (_index % 8) == 0 )
        {
            // Already aligned
        }
        else
        {
            Add( UINT32_MAX, 8 - (_index % 8), bigEndian );
        }
    }

    uint32_t Packer::Size() const
    {
        return (_index + 7) / 8;
    }

    void Packer::Rewind()
    {
        _index = 0;
    }

    void Packer::Add( uint32_t data, uint_fast8_t numBitsRemaining, bool bigEndian )
    {
        _TRACE_ASSERT_( numBitsRemaining > 0 && numBitsRemaining <= 32 );

        uint_fast8_t bitsWritten = 0;
        while ( numBitsRemaining > 0 )
        {
            if ( _index / 8 >= _capacity )
            {
                // Ouch! - buffer overflow - should we trace assert?
                break;
            }

            uint_fast8_t bitPositionInByte = _index % 8;
            // Number of bits of space available in the current buffer (_pinto) byte
            uint_fast8_t bitsAvailable = 8 - bitPositionInByte;
            // For big endian, the available bits is limited by the 8 bit boundaries in data
            // For little endian, the bits in data can be packed in the contiguous order, so numBitsRemaining are always available
            uint_fast8_t bitsAvailableAtDataBitOffset = bigEndian ? (numBitsRemaining - 1) % 8 + 1
                                                                  : numBitsRemaining;
            // Pick the smallest number of bits to write that fit our 3 constraints:
            //   - the bits we have remaining,
            //   - the bits available in the current byte of the buffer, and
            //   - the bits available in the current byte of the data (for big-endian)
            uint_fast8_t numberOfBitsToWrite = Math::Min( numBitsRemaining, bitsAvailable, bitsAvailableAtDataBitOffset );

            // The position in the input data of the next bits to write.
            // For big-endian (Motorola format), we extract from MSB first, so we shift by (numBitsRemaining - numberOfBitsToWrite)
            // For little-endian (Intel format), we extract sequentially from LSB, so we shift by bitsWritten
            uint_fast8_t bitPositionInData = bigEndian ? (numBitsRemaining - numberOfBitsToWrite)
                : bitsWritten;

            // Create a mask with the lower numberOfBitsToWrite bits set to 1
            uint8_t mask = (1u << numberOfBitsToWrite) - 1;
            uint8_t bits = (data >> bitPositionInData) & mask;

            // Calculate shift: Intel writes from low end, Motorola from high end
            uint_fast8_t shift = bigEndian ? (bitsAvailable - numberOfBitsToWrite) : bitPositionInByte;

            if ( _index % 8 == 0 )
            {
                // If we're at the start of a byte, we write the bits directly (overwriting any previous data) and
                // clearing the high bits for the next write
                // This will always occur for the first write to a byte because bitsAvailable will have limited the previous write to the byte boundary
                // For big-endian, we still need to shift the bits into the correct position within the byte
                _pinto[_index / 8] = bits << shift;
            }
            else
            {
                // Otherwise, we need to merge the bits with the existing byte
                _pinto[_index / 8] |= bits << shift;
            }

            numBitsRemaining -= numberOfBitsToWrite;
            _index += numberOfBitsToWrite;
            bitsWritten += numberOfBitsToWrite;
        }
    }

    void Packer::AddULong( uint64_t data, uint_fast8_t nbits, bool bigEndian )
    {
        _TRACE_ASSERT_( nbits > 0 && nbits <= 64 );

        if ( nbits <= 32 )
        {
            Add( static_cast<uint32_t>(data), nbits, bigEndian );
        }
        else
        {
            if ( bigEndian )
            {
                Add( static_cast<uint32_t>(data >> 32), nbits - 32, bigEndian );
                Add( static_cast<uint32_t>(data), 32, bigEndian );
            }
            else
            {
                Add( static_cast<uint32_t>(data), 32, bigEndian );
                Add( static_cast<uint32_t>(data >> 32), nbits - 32, bigEndian );
            }
        }
    }

    void Packer::AddFloat( float data, bool bigEndian )
    {
        static_assert(sizeof( float ) == sizeof( uint32_t ), "Assuming 4 byte floats");
        uint32_t copy = 0;
        // Copy the float into the memory location of the uint32_t to be pushed into the bits
        memcpy( &copy, &data, sizeof( float ) );
        AddUInt32( copy, bigEndian );
    }

    void Packer::AddDouble( double data, bool bigEndian )
    {
        static_assert(sizeof( double ) == sizeof( uint64_t ), "Assuming 8 byte doubles");
        uint64_t copy = 0;
        // Copy the float into the memory location of the uint64_t to be pushed into the bits
        memcpy( &copy, &data, sizeof( double ) );
        AddULong( copy, 64, bigEndian );
    }

}
