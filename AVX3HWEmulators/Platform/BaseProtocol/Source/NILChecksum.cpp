/// Computes a Checksum for use by NIL (NIL isn't LIN) frames according to the
/// LIN specification.
///

// Includes
#include "BaseProtocol/NILChecksum.h"


// Defines & Macros

// Types

// External data

// Local data

// Constant data

// Global data

// External Functions

// Local Functions

namespace HamJet {
namespace Protocols {
namespace BaseProtocol
{

void NILChecksum::ComputeHash(const void* pdata, uint32_t length, uint32_t skip /*=0*/)
{
    if (skip <= length)
    {
        const uint8_t* p = static_cast<const uint8_t*>(pdata);
        const uint8_t* pend = p + length;
        // Pull _csum out explicitly as GCC can't optimise it
        uint32_t csum = _csum;

        p += skip;

        // Comparing with the end pointer is quicker as only p has to
        // be incremented in each loop.
        while (p != pend)
        {
            // LIN Checksum is: "inverted eight bit sum with carry".
            // "Eight bit sum with carry is equivalent to sum all values
            // and subtract 255 every time the sum is greater or equal
            // to 256 (which is not the same as modulo-255 or modulo-256)."

            // Here, we just sum all values. We do the tricky stuff
            // ONCE in the call to Result().
            csum += *p++;
        }

        _csum = csum;
    }
}

} // namespace BaseProtocol
} // namespace Protocols
} // namespace HamJet
