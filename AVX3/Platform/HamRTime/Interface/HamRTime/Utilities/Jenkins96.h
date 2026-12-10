/// Compute a Jenkins-96 Hash from a block of bytes.
///
/// Note that this MUST match the C# implementation in HJDataUtilities (HamJet.Data.Utilities.DataHelpers)
///

#pragma once

// Includes
#include <stdint.h>


namespace HamJet {
namespace RTE {
namespace Utilities
{

// Types
class Jenkins96
{
public:
    /// Create a new Jenkins-96 instance.
    /// Update later using ComputeHash().
    ///
    Jenkins96();

    /// Create a new Jenkins-96 instance and update using the given data.
    /// 
    /// @param pdata   the data to hash
    /// @param length  length of the data in bytes
    /// @param skip    number of bytes to skip at the start of the data
    ///
    Jenkins96( const void* pdata, uint32_t length, uint32_t skip = 0 );

    /// Clear the accumulated Hash.
    ///
    void Clear();

    /// Update the Jenkins-96 Hash with new data.
    ///
    /// @param pdata   the data to Hash
    /// @param length  length of the data in bytes
    /// @param skip    number of bytes to skip at the start of the data
    ///
    void ComputeHash( const void* pdata, uint32_t length, uint32_t skip = 0 );

    /// Update the Jenkins-96 hash with new data (SWIG-friendly form).
    ///
    /// @param pdata   the data to Hash
    /// @param length  length of the data in bytes
    /// @param skip    number of bytes to skip at the start of the data
    ///
    void ComputeHash( const uint8_t* pdata, uint32_t length, uint32_t skip = 0 );

    /// The current computed Hash value.
    ///
    const uint32_t Hash() const { return _hash; }

private:
    static const uint32_t _Seed = 0x9e3779b9;

    /// The length of the computed Hash in bytes
    ///
    static const uint32_t _HashLength = (96 / 8);

    void Mix();

    uint32_t _a;
    uint32_t _b;
    uint32_t _hash;

};

}
}
}
// namespace HamJet::RTE::Utilities
