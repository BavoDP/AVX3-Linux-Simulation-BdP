/// This message unpacker that support both little-endian and big-endian byte ordering (but always little-endian bit order).
///
/// BIT ORDERING MODES:
///
/// 1. Little-Endian (Intel) Mode (bigEndian=false):
///    - _index is a linear counter: 0, 1, 2, 3, ...
///    - Maps to physical bit positions within bytes as: Byte(index/8), Bit(index%8)
///    - Bit 0 = LSb, Bit 7 = MSb within each byte
///    - Example: _index=0 → Byte 0, Bit 0 (LSb)
///               _index=7 → Byte 0, Bit 7 (MSb)
///               _index=8 → Byte 1, Bit 0 (LSb)
///
/// 2. Big-Endian (Motorola) Mode (bigEndian=true):
///    - _index is still a linear counter: 0, 1, 2, 3, ...
///    - Maps to physical bit positions within bytes as: Byte(index/8), Bit(7 - index%8)
///    - Bit 0 = LSb, Bit 7 = MSb within each byte (same as Intel!)
///    - BUT reading progresses from MSb to LSb within each byte
///    - Example: _index=0 → Byte 0, Bit 7 (MSb) ← Starts from MSb!
///               _index=7 → Byte 0, Bit 0 (LSb)
///               _index=8 → Byte 1, Bit 7 (MSb)
///

// Includes
#include <cstdint>
#include <cstring>

#include "HJDataUtilities/Unpacker.h"

#include "HamRTime/Math/Math.h"

#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Diagnostics/Debug.h"


// Defines

// Types

// Local Functions

namespace HamJet::Data::Utilities
{
    Unpacker::Unpacker( const uint8_t* pdata, uint32_t  length )
        : _pdata( pdata ), _index( 0 ), _length( length )
    {
    }

    uint32_t Unpacker::GetRange( void* pdata, uint32_t count )
    {
        _TRACE_ASSERT_( _index % 8 == 0 );

        if ( count > 0 )
        {
            _DEBUG_ASSERT_( pdata != nullptr );
            if ( pdata == nullptr )
            {
                return 0;
            }
            count = HamJet::RTE::Math::Min( count, _length - (_index / 8) );
            memcpy( pdata, _pdata + (_index / 8), count );
            _index += count * 8;
        }
        return count;
    }


    float Unpacker::GetFloat()
    {
        static_assert( sizeof( float ) == sizeof( uint32_t ), "Assuming 4 byte floats" );
        float value = 0;
        // Copy the uint32_t pulled from the bits into the memory location of the float
        uint32_t data = Get( sizeof( float ) * 8 );
        memcpy( &value, &data, sizeof( float ) );
        return value;
    }

    double Unpacker::GetDouble()
    {
        static_assert( sizeof( double ) == sizeof( uint64_t ), "Assuming 8 byte doubles" );
        double value = 0;
        // Copy the uint64_t pulled from the bits into the memory location of the double
        uint64_t data = GetULong( sizeof( double ) * 8 );
        memcpy( &value, &data, sizeof( double ) );
        return value;
    }

    bool Unpacker::Get( IPackable* ppackable )
    {
        SkipToBoundary();
        bool result = ppackable->UnpackFromBytes( &_pdata[_index / 8], Remaining() );
        // for now, We assume the IPackable has consumed all available data - pass or fail...
        _index = _length * 8;

        return result;
    }

    void Unpacker::Skip( uint32_t  nbits )
    {
        _index += nbits;
    }

    void Unpacker::SkipToBoundary()
    {
        _index = ((_index + 7) / 8) * 8;
    }

    void Unpacker::Rewind()
    {
        _index = 0;
    }

    uint32_t Unpacker::Remaining() const
    {
        return _length - (_index / 8);
    }

    uint32_t Unpacker::RemainingBits() const
    {
        return (_length * 8) - _index;
    }

    const uint8_t* Unpacker::Peek()
    {
        return _pdata + (_index / 8);
    }

    uint32_t Unpacker::Get( uint_fast8_t nbits, bool bigEndian )
    {
        _TRACE_ASSERT_( nbits > 0 && nbits <= 32 );

        if ( _pdata == nullptr )
        {
            _DEBUG_ASSERT_( false );
            return 0;
        }

        uint32_t result = 0;
        uint_fast8_t bitsRead = 0;

        while ( nbits > 0 )
        {
            if ( _index / 8 >= _length )
            {
                _DEBUG_ASSERT_( false );
                return result; // Buffer overflow
            }

            uint_fast8_t bitPosInByte = _index % 8;
            uint_fast8_t bitsAvailable = 8 - bitPosInByte;
            uint_fast8_t bitsToRead = (nbits < bitsAvailable) ? nbits : bitsAvailable;

            // Create a mask with the lower bitsToRead bits set to 1
            uint8_t mask = (1u << bitsToRead) - 1;

            // Extract bits from buffer: Intel reads from low end, Motorola from high end.
            // This only makes a difference when the read isn't byte-aligned.
            uint_fast8_t shift = bigEndian ? (bitsAvailable - bitsToRead) : bitPosInByte;
            uint8_t bitsValue = (_pdata[_index / 8] >> shift) & mask;

            // Place bits into result
            if ( bigEndian )
            {
                // For big-endian, shift existing result left and add new bits
                result = (result << bitsToRead) | bitsValue;
            }
            else
            {
                // For little-endian, place bits at current offset
                result |= (uint32_t)bitsValue << bitsRead;
                bitsRead += bitsToRead;
            }

            nbits -= bitsToRead;
            _index += bitsToRead;
        }

        return result;
    }

    uint64_t Unpacker::GetULong( uint_fast8_t nbits, bool bigEndian )
    {
        _TRACE_ASSERT_( nbits > 0 && nbits <= 64 );

        uint64_t ret = 0;
        if ( _pdata != nullptr )
        {
            if ( nbits <= 32 )
            {
                ret = (uint64_t)Get( nbits, bigEndian );
            }
            else
            {
                if ( bigEndian )
                {
                    ret = (uint64_t)Get( 32, bigEndian ) << (nbits - 32);
                    ret |= (uint64_t)Get( nbits - 32, bigEndian );
                }
                else
                {
                    ret = (uint64_t)Get( 32, bigEndian );
                    ret |= (uint64_t)Get( nbits - 32, bigEndian ) << 32;
                }
            }
        }
        else
        {
            _DEBUG_ASSERT_( false );
        }

        return ret;
    }

    float Unpacker::GetFloat( bool bigEndian )
    {
        static_assert(sizeof( float ) == sizeof( uint32_t ), "Assuming 4 byte floats");
        float value = 0;
        // Copy the uint32_t pulled from the bits into the memory location of the float
        uint32_t data = Get( sizeof( float ) * 8, bigEndian );
        memcpy( &value, &data, sizeof( float ) );
        return value;
    }

    double Unpacker::GetDouble( bool bigEndian )
    {
        static_assert(sizeof( double ) == sizeof( uint64_t ), "Assuming 8 byte doubles");
        double value = 0;
        // Copy the uint64_t pulled from the bits into the memory location of the double
        uint64_t data = GetULong( sizeof( double ) * 8, bigEndian );
        memcpy( &value, &data, sizeof( double ) );
        return value;
    }

}