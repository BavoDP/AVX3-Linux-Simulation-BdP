/// Computes a Checksum for use by NIL (NIL isn't LIN) frames according to the
/// LIN specification.
///

#pragma once

// Includes
#include <stdint.h>


// Defines

// Types

namespace HamJet {
namespace Protocols {
namespace BaseProtocol
{
/// Computes a Checksum for use by NIL (NIL isn't LIN) frames according to the
/// LIN specification.
///
/// Refer LIN spec 2.0 (LIN-2.0.pdf) :
///     Protocol Specification :
///         Section 2.1.5 - Checksum
/// Or LIN spec 2.1 (LIN-2.1.pdf) :
///     Protocol Specification :
///         Section 2.3.1.5 - Checksum
/// "The checksum contains the inverted eight bit sum with carry over all data
/// bytes or all data bytes and the protected identifier.
/// Checksum calculation over the data bytes only is called classic checksum
/// and it is used for communication with LIN 1.x slaves.
/// Checksum calculation over the data bytes and the protected identifier byte
/// is called enhanced checksum and it is used for communication with LIN 2.x
/// slaves."
///
/// All HamJet LIN incarnations use ENHANCED Checksum.
///
/// Note: Eight bit sum with carry is equivalent to sum all values and
/// subtract 255 every time the sum is greater or equal to 256 (which is not
/// the same as modulo-255 or modulo-256).
///
/// For an example:
/// Refer LIN spec 2.0 (LIN-2.0.pdf) :
///     Protocol Specification (Appendices) :
///         Section 7.3 - Example of checksum calculation
/// Or LIN spec 2.1 (LIN-2.1.pdf) :
///     Protocol Specification (Appendices) :
///         Section 2.8.3 - Example of checksum calculation
///
class NILChecksum
{
public:
    /// Create a new NIL Checksum instance. Update later using Compute().
    NILChecksum() : _csum(0) { }

    /// Create a new NIL Checksum instance and update using the given data.
    ///
    /// @param pdata   the data to Checksum
    /// @param length  length of the data in bytes
    /// @param skip    number of bytes to skip at the start of the data
    //
    NILChecksum(const void* pdata, uint32_t length, uint32_t skip = 0)
        : _csum(0)
        { ComputeHash(pdata, length, skip); }

    /// Clear the accumulated Checksum.
    ///
    void Clear() { _csum = 0; }

    /// Update the Checksum with new data.
    ///
    /// @param pdata   the data to Checksum
    /// @param length  length of the data in bytes
    /// @param skip    number of bytes to skip at the start of the data
    //
    void ComputeHash(const void* pdata, uint32_t length, uint32_t skip = 0);

    /// Read the current computed Checksum value.
    ///
    uint8_t Hash() const
    {
        // LIN Checksum is: "inverted eight bit sum with carry".
        // "Eight bit sum with carry is equivalent to sum all values
        // and subtract 255 every time the sum is greater or equal
        // to 256 (which is not the same as modulo-255 or modulo-256)."

        // This is where we do the tricky stuff... (i.e. do it ONCE).
        // Rather than check and subtract each time a new data gets
        // added, we leave that information in the running total and do
        // a bulk subtract here.
        return (uint8_t)~(_csum + ((_csum + (_csum >> 8)) >> 8));
    }

    /// Update the Checksum with a single byte of new data.
    ///
    /// @param data    the data to Checksum
    //
    void ComputeOne(uint8_t data) { _csum += data; }

private:
    uint32_t _csum;
};

}
}
}

