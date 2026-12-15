/// This message unpacker supports both little-endian and big-endian byte order (but always little-endian bit order).
///
/// NOTE: Check the C# and Python implementations when there is a functional change or a bug fix.
///

#pragma once

// Includes
#include <cstdint>
#include "IPackable.h"

// Defines

// Types

namespace HamJet::Data::Utilities
{
    /// The Packer class supports unpacking big-endian fields (with bigEndian = true) but defaults to little-endian as this
    /// is more common in our protocols. Big-endian here refers to BYTE order, not bit order. The bits are always
    /// packed in the same order, but the bytes are reversed when big-endian is specified.
    ///
    /// The ** deprecated ** methods in this class are required by the BigEndianUnpacker subclass, which is also deprecated.
    /// The intention is to delete these once all consumers have moved to using the Unpacker methods with bigEndian parameter.
    ///
    class Unpacker
    {
    public:
        /// Create a new unpacker returning data from the given buffer.
        /// The buffer must live until the unpacker is disposed of.
        ///
        /// @param pdata    Pointer to data for unpacking.
        /// @param length   Length of the data in BYTES.
        ///
        Unpacker( const uint8_t* pdata, uint32_t length );

        /// Get the next set of bits (up to 32) in the default endian format of the Unpacker class
        /// (Unpacker == little-endian, BigEndianUnpacker == big-endian).
        /// Cast down to the appropriate type.
        ///
        /// @param nbits  The number of bits to read from the stream.
        ///
        virtual uint32_t Get( uint_fast8_t nbits ) { return Get( nbits, false ); }

        /// Get the next set of bits (up to 32) in the specified endian order.
        /// Cast down to the appropriate type.
        ///
        /// @param nbits      The number of bits to read from the stream.
        ///
        uint32_t GetBigEndian( uint_fast8_t nbits ) { return Get( nbits, true ); }

        /// Get the next set of bits in the default endian format of the Unpacker class, as a uint64_t.
        /// (Unpacker == little-endian, BigEndianUnpacker == big-endian).
        ///
        /// @param nbits  The number of bits to read from the stream.
        ///
        virtual uint64_t GetULong( uint_fast8_t nbits ) { return GetULong( nbits, false ); }

        /// Get the next set of bits in the specified endian order, as a uint64_t.
        ///
        /// @param nbits  The number of bits to read from the stream.
        ///
        uint64_t GetULongBigEndian( uint_fast8_t nbits ) { return GetULong( nbits, true ); }

        /// Get a range of data from the buffer.
        /// The buffer MUST be currently on a byte boundary.
        ///
        /// @param pdata  Storage for the data to get (may be nullptr if count == 0).
        /// @param count  The number of bytes to get from the buffer.
        ///
        /// @return Number of bytes actually got from the buffer.
        ///
        uint32_t GetRange( void* pdata, uint32_t count );


        /// Get the next byte (8 bits)
        ///
        uint8_t GetUInt8() { return uint8_t( Get( 8 ) ); }

        /// Get the next 16 bits in the default endian format of the unpacker class
        /// (Unpacker == little-endian, BigEndianUnpacker == big-endian).
        ///
        uint16_t GetUInt16() { return uint16_t( Get( 16 ) ); }

        /// Get the next set of bits in the specified big-endian order, as a uint16_t.
        ///
        uint16_t GetUInt16BigEndian( bool bigEndian ) { return uint16_t( Get( 16, true ) ); }

        /// Get the next 32 bits in the default endian format of the unpacker class
        /// (Unpacker == little-endian, BigEndianUnpacker == big-endian).
        ///
        uint32_t GetUInt32() { return uint32_t( Get( 32 ) ); }

        /// Get the next set of bits in the specified endian order, as a uint32_t.
        ///
        /// @param bigEndian  true to unpack in big-endian format, false for little-endian.
        ///
        uint32_t GetUInt32BigEndian() { return GetUInt32( true ); }

        /// Get the next 32 bits in the default endian format of the unpacker class as a float
        /// (Unpacker == little-endian, BigEndianUnpacker == big-endian).
        ///
        float GetFloat();

        /// Get the next set of bits in the big-endian order, as a float.
        ///
        float GetFloatBigEndian() { return GetFloat( true ); }

        /// Get the next 64 bits in the default endian format of the unpacker class as a float
        /// (Unpacker == little-endian, BigEndianUnpacker == big-endian).
        ///
        double GetDouble();

        /// Get the next set of bits in the big-endian order, as a double.
        ///
        double GetDoubleBigEndian() { return GetDouble( true ); }

        /// Fetch a packable object from the buffer
        /// It is assumed the IPackable is byte aligned (matching the Packer behaviour)
        ///
        /// @return False if the Unpack operation fails, true on success
        bool Get( IPackable* ppackable );


        /// Skip the next bits, up to the specified number.
        ///
        /// @param nbits  The number of bits to skip.
        ///
        void Skip( uint32_t nbits );

        /// Advances to a byte boundary. Doesn't move if already byte-aligned.
        ///
        void SkipToBoundary();

        /// Return to the start of the stream.
        ///
        void Rewind();

        /// The number of BYTES remaining in the stream (rounded UP - so 3 bits remaining returns as 1 byte).
        ///
        uint32_t Remaining() const;

        /// The number of BITS remaining in the stream.
        ///
        uint32_t RemainingBits() const;

        /// Returns true if all bytes have been read.
        ///
        bool IsEmpty() const { return Remaining() == 0; }

        /// Returns the current position in the stream.
        ///
        const uint8_t* Peek();

    protected:
        uint32_t Get( uint_fast8_t nbits, bool bigEndian );
        uint64_t GetULong( uint_fast8_t nbits, bool bigEndian );
        uint16_t GetUInt16( bool bigEndian ) { return uint16_t( Get( 16, bigEndian ) ); }
        uint32_t GetUInt32( bool bigEndian ) { return uint32_t( Get( 32, bigEndian ) ); }
        float GetFloat( bool bigEndian );
        double GetDouble( bool bigEndian );

        const uint8_t* _pdata;
        uint32_t _index;
        uint32_t _length;
    };

}

// Global data

// Macros

// Functions
