/// Compute a Jenkins-96 Hash from a block of bytes.
///
/// Note that this MUST match the C# implementation in HJDataUtilities (HamJet.Data.Utilities.DataHelpers)
///

// Includes
#include "HamRTime/Utilities/Jenkins96.h"

#include "HamRTime/Diagnostics/Debug.h"
#include <string.h>


// Local Functions
namespace HamJet {
namespace RTE {
namespace Utilities
{

Jenkins96::Jenkins96()
{
    Clear();
}


Jenkins96::Jenkins96( const void* pdata, uint32_t length, uint32_t skip /*=0*/ )
{
    Clear();
    ComputeHash( pdata, length, skip );
}

void Jenkins96::Clear()
{
    _a = _b = _Seed;
    _hash = 0;
}


void Jenkins96::ComputeHash( const void* pdata, uint32_t length, uint32_t skip /*=0*/ )
{
    _DEBUG_ASSERT_( skip <= length );
    if ( skip <= length )
    {
        ComputeHash( static_cast<const uint8_t*>(pdata), length, skip );
    }
}

void Jenkins96::ComputeHash( const uint8_t* pdata, uint32_t length, uint32_t skip /*=0*/ )
{
    _DEBUG_ASSERT_( skip <= length );
    uint32_t i = skip;
    if ( skip <= length )
    {
        while ( i + _HashLength <= length )
        {
            _a +=  (uint32_t)pdata[i] |
                       ( (uint32_t)pdata[i + 1] << 8) |
                       ( (uint32_t)pdata[i + 2] << 16) |
                       ( (uint32_t)pdata[i + 3] << 24);
            i += 4;
            _b +=  (uint32_t)pdata[i] |
                       ( (uint32_t)pdata[i + 1] << 8) |
                       ( (uint32_t)pdata[i + 2] << 16) |
                       ( (uint32_t)pdata[i + 3] << 24);
            i += 4;
            _hash +=  (uint32_t)pdata[i] |
                       ( (uint32_t)pdata[i + 1] << 8) |
                       ( (uint32_t)pdata[i + 2] << 16) |
                       ( (uint32_t)pdata[i + 3] << 24);
            i += 4;
            Mix();
        }
        _hash += (uint32_t)length;
        if ( i < length )
        {
            _a += pdata[i++];
        }
        if ( i < length )
        {
            _a += (uint32_t)pdata[i++] << 8;
        }
        if ( i < length )
        {
            _a += (uint32_t)pdata[i++] << 16;
        }
        if ( i < length )
        {
            _a += (uint32_t)pdata[i++] << 24;
        }
        if ( i < length )
        {
            _b += (uint32_t)pdata[i++];
        }
        if ( i < length )
        {
            _b += (uint32_t)pdata[i++] << 8;
        }
        if ( i < length )
        {
            _b += (uint32_t)pdata[i++] << 16;
        }
        if ( i < length )
        {
            _b += (uint32_t)pdata[i++] << 24;
        }
        if ( i < length )
        {
            _hash += (uint32_t)pdata[i++] << 8;
        }
        if ( i < length )
        {
            _hash += (uint32_t)pdata[i++] << 16;
        }
        if ( i < length )
        {
            _hash += (uint32_t)pdata[i++] << 24;
        }
        Mix();
    }
}


void Jenkins96::Mix()
{
    _a -= _b;
    _a -= _hash;
    _a ^= (_hash >> 13);
    _b -= _hash;
    _b -= _a;
    _b ^= (_a << 8);
    _hash -= _a;
    _hash -= _b;
    _hash ^= (_b >> 13);
    _a -= _b;
    _a -= _hash;
    _a ^= (_hash >> 12);
    _b -= _hash;
    _b -= _a;
    _b ^= (_a << 16);
    _hash -= _a;
    _hash -= _b;
    _hash ^= (_b >> 5);
    _a -= _b;
    _a -= _hash;
    _a ^= (_hash >> 3);
    _b -= _hash;
    _b -= _a;
    _b ^= (_a << 10);
    _hash -= _a;
    _hash -= _b;
    _hash ^= (_b >> 15);
}

}
}
}
// namespace HamJet::RTE::Utilities
