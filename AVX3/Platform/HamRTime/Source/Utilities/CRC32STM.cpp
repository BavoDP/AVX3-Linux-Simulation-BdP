/// Compute the CRC-32 CRC.
///
/// Note that this IS NOT the CRC-32 used in PPP/Ethernet as described by
/// RFC 1662, but the one used in the STM32 built-in CRC calculation unit,
/// which uses the same polynomial (0x04C11DB7) but the NON-reflected form
/// of the CRC algorithm.
/// See https://www.st.com/resource/en/application_note/an4187-using-the-crc-peripheral-in-the-stm32-family-stmicroelectronics.pdf
///
/// Equivalent behaviour (but different interface) to CRC<uint32_t, 0x04C11DB7, false, false, 0x00000000>,
/// which is also known as MPEG-2. https://reveng.sourceforge.io/crc-catalogue/all.htm
///

// Includes
#include <stdint.h>

#include "HamRTime/Utilities/CRC32STM.h"
#include "HamRTime/Utilities/CRC.h"
#include "HamRTime/Diagnostics/Debug.h"

namespace HamJet::RTE::Utilities
{
    /// Create a new CRC instance.
    ///
    CRC32STM::CRC32STM()
        : _hash( Seed )
    {}

    /// Create a new CRC instance and update using the given data.
    ///
    CRC32STM::CRC32STM( const void* pdata, uint32_t  length, uint32_t  skip )
        : _hash( Seed )
    {
        ComputeHash( pdata, length, skip );
    }

    /// Clear the accumulated CRC.
    ///
    void CRC32STM::Clear()
    {
        _hash = Seed;
    }

    /// Update the CRC with new data.
    ///
    void CRC32STM::ComputeHash( const void* pdata, uint32_t  length, uint32_t  skip )
    {
        // NOTE that we ARE NOT limited to 32-bit boundary, but the boot-block
        // version (that uses the hardware CRC unit) IS!!!

        _DEBUG_ASSERT_( skip <= length );
        if ( skip <= length )
        {
            const uint8_t* p = static_cast<const uint8_t*>( pdata );

            ComputeHash( p, length, skip );
        }
    }

    /// Update the CRC with new data.
    ///
    void CRC32STM::ComputeHash( const uint8_t* pdata, uint32_t  length, uint32_t  skip )
    {
        // NOTE that we ARE NOT limited to 32-bit boundary, but the boot-block
        // version (that uses the hardware CRC unit) IS!!!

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
                hash = CRCLookupTable<uint32_t, Poly, false>.UpdateHash( hash, *pdata++ );
            }

            _hash = hash;
        }
    }

}
