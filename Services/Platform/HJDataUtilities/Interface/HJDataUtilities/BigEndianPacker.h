/// A BIG-endian message packer.
/// Designed for the case where byte ordering is big-endian, but bit ordering is little-endian.
///
/// ** deprecated: use the 'bigEndian = true' support in the Packer class instead **
///
/// To be deleted once users of this class have been switch to use Ppacker
///
#pragma once

// Includes
#include <stdint.h>
#include "HJDataUtilities/Packer.h"


// Defines

// Types
namespace HamJet::Data::Utilities
{
    /// A simple BIG-endian stream packer.
    ///
    class BigEndianPacker : public Packer
    {
    public:
        /// Create a new packer around a buffer.
        /// capacity (in bytes) is the available space before buffer overflow
        ///
        BigEndianPacker( uint8_t *pinto, uint32_t capacity ) :
            Packer( pinto, capacity )
        { }

        /// Add data to the buffer in BIG-endian format.
        ///
        /// @param data       The data to add. Only the LSBs are used.
        /// @param nbits      The number of bits of data to add.
        ///
        void Add( uint32_t data, uint_fast8_t nbits ) override { Packer::Add( data, nbits, true ); }

        /// Add long data to the buffer in BIG-endian format.
        ///
        /// @param data   The data to add. Only the LSBs are used.
        /// @param nbits  The number of bits of data to add.
        ///
        void AddULong( uint64_t data, uint_fast8_t nbits ) override { Packer::AddULong( data, nbits, true ); }

    };

}

// Global data

// Macros

// Functions
