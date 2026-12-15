/// Win32 Implementation of helpful platform independant wrappers for C style (char*) strings.
///
/// @file   Win32StringHelper.cpp
/// @date   03/07/2017
///

// Includes
#include <cstdio>

#include "HamRTime/Utilities/StringHelper.h"
#include "HamRTime/Diagnostics/Debug.h"

// Defines & Macros

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

namespace HamJet {
namespace RTE {
namespace Utilities
{

int32_t StringHelper::VFormat( char* pinto, uint32_t count, const char* pformat, va_list args )
{
    // Use _TRUNCATE rather than runtime asserting to match vsnprintf
    // Note that if it does truncate, it will return -1
    int written = vsnprintf_s( pinto, count, _TRUNCATE, pformat, args );
    if ( written < 0 )
    {
        // Some error: either the buffer or format is NULL, or it was truncated
        if ( ( pinto == nullptr ) || ( pformat == nullptr ) )
        {
            // Just some bad arguments, leave written as error
        }
        else
        {
            // Must have been truncated. Ideally we'd figure out how many characters it would overflow by, but we can't.
            // Note: Although only count-1 characters were actually written,
            // setting it to count will set off a ( written < count ) check for truncation.
            written = count;
            // Debug assert here so we still find out in Simulation that we're truncating
            _DEBUG_ASSERT_( false );
        }
    }
    return written;
}

}
}
}
