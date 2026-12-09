/// This message packer supports both little-endian and big-endian byte order (but always little-endian bit order).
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
    /// The Packer class supports packing big-endian fields (with bigEndian = true) but defaults to little-endian as this
    /// is more common in our protocols. Big-endian here refers to BYTE order, not bit order. The bits are always
    /// packed in the same order, but the bytes are reversed when big-endian is specified.
    /// Packing big-endian if your data isn't byte aligned will result in a bit order, which is compatible with
    /// the DBC format (for example, packing 0x8765 big-endian when a nibble 0xA has already been packed will
    /// give 0xA8 0x76 0x50 - see TestAddNibbleBigEndian). The DBC format consumes bytes in the target buffer from
    /// the most-significant-bit to the least-significant-bit. This differs from the little-endian implementation
    /// which consumes bytes from the least-significant-bit to the most-significant-bit. Note that this is NOT
    /// bit-reversed big-endian nor does it result in fields being contigious in the transmission stream - they
    /// would require further work (see the original implementation at http://hamctl-reviewboard/reviews/r/9630/diff/1/
    /// for an implementation that is packs contigiously by consuming target buffer bytes from least-significant-bit
    /// to most-significant-bit - i.e. the above example would yield 0x7A 0x48 0x06)
    ///
    /// Warning!: be careful when mixing big-endian and little-endian fields in the same message. This is supported,
    ///           but you will likely want to ensure the switch between endian formats occurs on byte boundaries.
    ///
    /// The ** deprecated ** methods in this class are required by the BigEndianPacker subclass, which is also deprecated.
    /// The intention is to delete these once all consumers have moved to using the Packer methods with bigEndian parameter.
    ///
    class Packer
    {
    public:
        /// Create a new packer around a buffer.
        /// capacity (in bytes) is the available space before buffer overflow
        Packer( uint8_t* pinto, uint32_t capacity );

        /// Add data to the buffer in in the default endian format of the packer class
        /// (Packer == little-endian, BigEndianPacker == big-endian).
        ///
        /// @param data   The data to add. Only the LSBs are used.
        /// @param nbits  The number of bits of data to add.
        ///
        virtual void Add( uint32_t data, uint_fast8_t nbits ) { Add( data, nbits, false ); }

        /// Add data to the buffer in the big-endian format.
        ///
        /// @param data       The data to add. Only the LSBs are used.
        /// @param nbits      The number of bits of data to add.
        ///
        void AddBigEndian( uint32_t data, uint_fast8_t nbits ) { Add( data, nbits, true ); }

        /// Add long data to the buffer in the default endian format of the packer class
        /// (Packer == little-endian, BigEndianPacker == big-endian).
        ///
        /// @param data   The data to add. Only the LSBs are used.
        /// @param nbits  The number of bits of data to add.
        ///
        virtual void AddULong( uint64_t data, uint_fast8_t nbits ) { AddULong( data, nbits, false ); }

        /// Add long data to the buffer in the big-endian format.
        ///
        /// @param data   The data to add. Only the LSBs are used.
        /// @param nbits  The number of bits of data to add.
        ///
        void AddULongBigEndian( uint64_t data, uint_fast8_t nbits ) { AddULong( data, nbits, true ); }

        /// Add a range of data into the buffer.
        /// The buffer MUST be currently on a byte boundary.
        ///
        /// @param pdata  The data to add (may be nullptr if count == 0).
        /// @param count  The number of bytes in the data.
        ///
        void AddRange( const void* pdata, uint32_t count );

        /// Add a byte (8 bits) to the buffer.
        ///
        /// @param data   The data to add
        ///
        void AddUInt8( uint8_t data ) { Add( (uint32_t)data, 8 ); }

        /// Add a 16-bit integer to the buffer in the default endian format of the packer class
        /// (Packer == little-endian, BigEndianPacker == big-endian).
        ///
        /// @param data   The data to add
        ///
        void AddUInt16( uint16_t data ) { Add( data, 16 ); }

        /// Add a 16-bit integer to the buffer in the big-endian format.
        ///
        /// @param data   The data to add
        ///
        void AddUInt16BigEndian( uint16_t data ) { Add( data, 16, true ); }

        /// Add a 32-bit integer to the buffer in the default endian format of the packer class
        /// (Packer == little-endian, BigEndianPacker == big-endian).
        ///
        /// @param data   The data to add
        ///
        void AddUInt32( uint32_t data ) { Add( data, 32 ); }

        /// Add a 32-bit integer to the buffer in the big-endian format.
        ///
        /// @param data   The data to add
        ///
        void AddUInt32BigEndian( uint32_t data ) { Add( data, 32, true ); }

        /// Add a float to the buffer in the default endian format of the packer class
        /// (Packer == little-endian, BigEndianPacker == big-endian).
        /// Floats are assumed to be 4 bytes big.
        ///
        /// @param data   The data to add
        ///
        void AddFloat( float data );

        /// Add a float to the buffer in the big-endian format.
        /// Floats are assumed to be 4 bytes big.
        ///
        /// @param data   The data to add
        ///
        void AddFloatBigEndian( float data ) { AddFloat( data, true ); }


        /// Add a double to the buffer the default endian format of the packer class
        /// (Packer == little-endian, BigEndianPacker == big-endian).
        /// Doubles are assumed to be 8 bytes big.
        ///
        /// @param data   The data to add
        ///
        void AddDouble( double data );

        /// Add a double to the buffer in the big-endian format.
        /// Doubles are assumed to be 8 bytes big.
        ///
        /// @param data   The data to add
        ///
        void AddDoubleBigEndian( double data ) { AddDouble( data, true ); }

        /// Add an IPackable (usually a wrapped packet) to this packer
        /// this will force the IPackable to be byte-aligned
        void Add( const IPackable* ppackable );

        /// Add a number of don't care (1) bits to the buffer.
        ///
        void Skip( uint32_t nbits, bool bigEndian=false );

        /// Fill the buffer with don't care (1) bits to a byte boundary.
        /// Doesn't move if already byte aligned.
        ///
        void SkipToBoundary( bool bigEndian=false );

        /// The number of whole bytes currently used in the buffer. Note
        /// that this is rounded up so Add(2) adds two bits so Size() will
        /// return 1 byte.
        ///
        uint32_t Size() const;

        /// Return to the start of the stream.
        void Rewind();

    protected:
        void Add( uint32_t data, uint_fast8_t nbits, bool bigEndian );
        void AddULong( uint64_t data, uint_fast8_t nbits, bool bigEndian );
        void AddUInt16( uint16_t data, bool bigEndian ) { Add( (uint32_t)data, 16, bigEndian ); }
        void AddUInt32( uint32_t data, bool bigEndian ) { Add( data, 32, bigEndian ); }
        void AddFloat( float data, bool bigEndian );
        void AddDouble( double data, bool bigEndian );

        uint8_t* _pinto;
        uint32_t _capacity;
        uint32_t _index;
    };

}

// Global data

// Macros

// Functions
