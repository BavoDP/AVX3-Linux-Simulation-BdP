/// A simple 2D bitset with at most 64 items
/// PENDING: What is the difference between a bitset and a bit-array?
///
#pragma once

// Includes
#include <stdint.h>

// Defines

// Types

namespace HamJet {
namespace RTE {
namespace Collections
{

class TwoDimensionalBitset
{
public:
    /// Construct a 2D Bitset with the given size for each dimension
    /// If the two sizes result in a larger than supported Bitset (64), this class
    /// will never set any bits and all calls will assert.
    ///
    TwoDimensionalBitset( uint8_t iSize, uint8_t jSize );

    /// Set a single bit, indexed by both dimensions.
    ///
    void Set( uint32_t i, uint32_t j, bool value );

    /// Get a single bit, indexed by both dimensions.
    ///
    bool Get( uint32_t i, uint32_t j ) const;

    /// Increment the given indices i and j to the next bit, constrained by the dimensional sizes
    /// given at construction.
    /// If i and j are at the end of the bitset, they will not be incremented and
    /// this function will return false
    ///
    bool IncrementIndices( uint32_t& i, uint32_t& j );

private:
    uint8_t _iSize;
    uint8_t _jSize;
    uint64_t _bits;
};

}
}
}