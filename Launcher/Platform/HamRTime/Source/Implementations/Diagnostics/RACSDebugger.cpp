/// Helper functions for debuggering code.
///
/// @file   RACSDebugger.cpp
/// @date   09/12/2015
///

// Includes
#include <cassert>
#include <cross_studio_io.h>

#include "HamRTime/Diagnostics/Debugger.h"
#include "HamRTime/Diagnostics/Debug.h"

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

namespace HamJet {
namespace RTE {
namespace Diagnostics
{
    void Debugger::Break()
    {
        // PENDING:(WLF:) This doesn't seem to work as advertised.
        // Still, no harm in leaving it here in the hope that one day it will...
        if (debug_enabled() != 0)
        {
            debug_break();
        }
        else
        {
            // Under AVX3 for GCC-ARM, this will spin forever for DEBUG builds, or do
            // nothing for Testing/Release builds
            assert(false);
        }
    }

    bool Debugger::IsAttached()
    {
        // PENDING:(WLF:) This doesn't seem to work as advertised.
        // Still, IsAttached() is not used in GCC-ARM, so there's no harm in leaving
        // it here in the hope that one day it will...
        return debug_enabled() != 0;
    }

} // namespace Diagnostics
} // namespace RTE
} // namespace HamJet