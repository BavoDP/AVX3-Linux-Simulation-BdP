/// Compute the SHA-256 Hash.
///
/// @file   SHA256.h
/// @date   29/03/2017
///

#ifndef __SHA256_H__
#define __SHA256_H__

// Includes
#include <stdint.h>

// Defines

// Types
namespace HamJet {
namespace RTE {
namespace Utilities
{
class SHA256
{
public:
    /// Create a new SHA-256 instance and update using the given data.
    /// If the length is greater than MaximumDataLength, the input data will
    /// be truncated.
    /// 
    /// @param pdata   the data to hash
    /// @param length  length of the data in bytes
    ///
    SHA256( const uint8_t* pdata, uint32_t length );

    /// The current computed CRC value.
    ///
    const uint8_t* Hash() const { return _hash; }

    /// The length of the computed hash
    ///
    static const uint32_t HashLength = ( 256 / 8 );

    /// Some implementations have limits on the maximum amount of data that
    /// can be passed in, for practical reasons. 
    /// This limit is applied to ALL implementations
    /// so that all implementations will have the same behaviour.
    /// The real theoretical limit of SHA256 is UINT64_MAX.
    ///
    static const uint32_t MaximumDataLength = 200;

private:
    uint8_t _hash[HashLength];
};


// Global data

// Macros

// Functions


} // namespace Utilities
} // namespace RTE
} // namespace HamJet

#endif // __SHA256_H__
