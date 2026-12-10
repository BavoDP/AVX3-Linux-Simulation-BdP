/// Helper functions for debuggering code.
///
/// @file   RACSDebugger.cpp
/// @date   09/12/2015
///

// Includes

#include <cassert>
#include <cstdlib>

#include <execinfo.h>
#include <unistd.h>

#include "HamRTime/Diagnostics/Debugger.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros



static void show_backtrace (void)
{
    void* frames[64];
    int n = backtrace(frames, 64);
    backtrace_symbols_fd(frames, n, STDERR_FILENO);
}

namespace HamJet {
namespace RTE {
namespace Diagnostics 
{


    void Debugger::Break()
    {
    	show_backtrace();
        exit(1);
    }

    bool Debugger::IsAttached()
    {
        return false;
    }

} // namespace Diagnostics
} // namespace RTE
} // namespace HamJet
