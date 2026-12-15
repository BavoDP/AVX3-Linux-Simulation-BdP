/// Cross Studio implementation of the Trace class helper functions.
///
/// @file   RACSTrace.cpp
/// @date   03/11/2015
///

// Includes
#include <cstdio>
#include <cstring>
#include <cross_studio_io.h>

#include "HamRTime/Diagnostics/Trace.h"


// Defines & Macros

// Types

// External data

// Local data

// Constant data
namespace HamJet {
namespace RTE {
namespace Diagnostics
{

    const uint8_t * Trace::pendOfLine = (const uint8_t *)"\r\n";
    const uint8_t Trace::endOfLineLength = 2;

} // namespace Diagnostics
} // namespace RTE
} // namespace HamJet

// Global data

// Macros

// External Functions

// Local Functions

namespace HamJet {
namespace RTE {
namespace Diagnostics
{

    void Trace::ConsoleWrite( const char* pstring )
    {
#if defined(DEBUG)
      // PENDING:(WLF:)-Probably need an AutoLock in here!

// TODO!:(WLF:)-PENDING...
// DELAYED_PRINT
//    if (pstring != nullptr)
//    {
//        _printed.Add(pstring, strlen(pstring));
//    }
//    else
//    {
//        static char buffer[64];
//
//        if (!_printed.IsEmpty())
//        {
//            const uint8* p;
//            uintf got = _printed.Peek(p);
//
//            // PENDING: HACK Rowley 1.7b12 treats a fwrite() as a write string
//            // and needs the null termination...
//            uintf available = Math::Min((uintf)(sizeof(buffer) - 1), got);
//
//            memcpy(buffer, p, available);
//            _printed.Discard(available);
//
//            buffer[available] = '\0';
//
//            debug_fwrite(buffer, available+1, 1, DEBUG_STDOUT);
//        }
//    }

      // PENDING: HACK Rowley 1.7b12 treats a fwrite() as a write string
      // and needs the null termination...
      int length = strlen(pstring) + 1;

      debug_fwrite((void*)pstring, length, 1, DEBUG_STDOUT);
#endif
    }

    void Trace::Flush()
    {
#if defined(DEBUG)
        debug_fflush(DEBUG_STDOUT);
#endif
        if ( _pflushFunc != nullptr )
        {
            (*_pflushFunc)();
        }
    }

} // namespace Diagnostics
} // namespace RTE
} // namespace HamJet
