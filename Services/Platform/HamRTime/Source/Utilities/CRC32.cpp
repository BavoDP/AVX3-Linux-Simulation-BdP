/// Compute the CRC-32 CRC.
///
/// Note that this IS NOT the CRC-32 used in STM32 built-in CRC calculation unit,
/// but the one used in the PPP/Ethernet as described by RFC 1662,
/// which uses the same polynomial (0x04C11DB7) but the reflected form
/// of the CRC algorithm.
///
/// Equivalent behaviour (but different interface) to CRC<uint32_t, 0x04C11DB7, true, true, 0x00000000>,
/// which is also known as JAMCRC: https://reveng.sourceforge.io/crc-catalogue/all.htm
/// https://web.archive.org/web/20070221144121/http://www.msc.rl.ac.uk/europractice/vendors/dscrc.pdf
///

// Includes
#include <stdint.h>

#include "HamRTime/Utilities/CRC32.h"
#include "HamRTime/Utilities/CRC.h"
#include "HamRTime/Diagnostics/Debug.h"

namespace HamJet::RTE::Utilities
{
    /// Create a new CRC instance.
    ///
    CRC32::CRC32()
        : _hash( Seed )
    {}

    /// Create a new CRC instance and update using the given data.
    ///
    CRC32::CRC32( const void* pdata, uint32_t  length, uint32_t  skip )
        : _hash( Seed )
    {
        ComputeHash( pdata, length, skip );
    }

    /// Clear the accumulated CRC.
    ///
    void CRC32::Clear()
    {
        _hash = Seed;
    }

    /// Update the CRC with new data.
    ///
    void CRC32::ComputeHash( const void* pdata, uint32_t  length, uint32_t  skip )
    {
        _DEBUG_ASSERT_( skip <= length );
        if ( skip <= length )
        {
            const uint8_t* p = static_cast<const uint8_t*>( pdata );

            ComputeHash( p, length, skip );
        }
    }

    /// Update the CRC with new data.
    ///
    void CRC32::ComputeHash( const uint8_t* pdata, uint32_t  length, uint32_t  skip )
    {
        _DEBUG_ASSERT_( skip <= length );
        if ( skip <= length )
        {
            const uint8_t* pend = pdata + length;

            pdata += skip;

            // Pull _hash out explicitly as GCC can't optimise it
            uint32_t hash = _hash;

            // Comparing with the end pointer is quicker as only p has to
            // be incremented in each loop.
            // Casting is cheaper than anding on the ARM.
            while ( pdata != pend )
            {
                // Note: The CRC Lookup table reflects the polynomial for us, so we need to give it the UnreflectedPoly,
                // not the Poly as declared in the header, which has already been reflected.
                hash = CRCLookupTable<uint32_t, UnreflectedPoly, true>.UpdateHash( hash, *pdata++ );
            }

            _hash = hash;
        }
    }

}
