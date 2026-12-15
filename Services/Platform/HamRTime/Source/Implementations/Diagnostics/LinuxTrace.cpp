/// Linux implementation of the Trace class helper functions.
///
/// @file   LinuxTrace.cpp
/// @date   03/11/2015
///

// Includes
#include <cstdio>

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

    const uint8_t * Trace::pendOfLine = (const uint8_t *)"\n";
    const uint8_t Trace::endOfLineLength = 1;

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
        fputs( pstring, stderr );
        fflush( stderr );
    }

    void Trace::Flush()
    {
        fflush( stderr );
        if ( _pflushFunc != nullptr )
        {
            (*_pflushFunc)();
        }
    }

} // namespace Diagnostics
} // namespace RTE
} // namespace HamJet
