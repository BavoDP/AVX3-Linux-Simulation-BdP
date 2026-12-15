/// A simple BIG-endian stream unpacker.
/// Designed for the case where byte ordering is big-endian, but bit ordering is little-endian.
///
/// ** deprecated: use the 'bigEndian = true' support in the Unpacker class instead **
///

#pragma once

// Includes
#include <stdint.h>
#include "HJDataUtilities/Unpacker.h"


// Defines

// Types

namespace HamJet::Data::Utilities
{
    /// A simple BIG-endian stream unpacker.
    ///
    class BigEndianUnpacker : public Unpacker
    {
    public:
        /// Create a new unpacker returning data from the given buffer.
        /// The buffer must live until the unpacker is disposed of.
        ///
        BigEndianUnpacker( const uint8_t* pdata, uint32_t dataLength ) :
            Unpacker( pdata, dataLength )
        {
        }

        /// Get the next set of bits (up to 32) in BIG-endian order.
        /// Cast down to the appropriate type.
        ///
        /// @param nbits  The number of bits to read from the stream.
        ///
        uint32_t Get( uint_fast8_t nbits ) override { return Unpacker::Get( nbits, true ); }

        /// Get the next set of bits in BIG-endian order, as a uint64_t.
        ///
        /// @param nbits  The number of bits to read from the stream.
        ///
        uint64_t GetULong( uint_fast8_t nbits ) override { return Unpacker::GetULong( nbits, true ); }

    };

}

// Global data

// Macros

// Functions


