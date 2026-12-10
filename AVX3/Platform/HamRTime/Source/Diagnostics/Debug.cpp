/// Helper functions for debuggering code.
///
/// @file   Debug.cpp
/// @date   04/03/2015
///

// Includes
#include <stdint.h>

#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Diagnostics/Debug.h"

// Defines

// Types

// External data

namespace HamJet {
namespace RTE {
namespace Diagnostics
{
    // Local data
    // TODO: Review the use of these
    bool Debug::Quiet;
    bool Debug::TestMode;
#if !defined DEBUG
    bool Debug::InteractiveDebug;
#endif

    // Constant data

    // Global data

    // Macros

    // External Functions

    // Local Functions

    // Class Implementation

#if defined(DEBUG) || defined(TESTING)
    // Currently supported in DEBUG or TESTING

    void Debug::Assert(bool condition,
                       AssertionReferenceType ref /*=nullptr*/,
                       uint32_t  line /*=0*/,
                       const char* message /*=nullptr*/)
    {
        Trace::Assert(condition, ref, line, message);
    }

    void Debug::WriteLine(const char* format, ...)
    {
        if (!Quiet)
        {
            va_list args;
            va_start(args, format);
            Trace::VWriteLine( format, args );
            va_end(args);
        }
    }

    void Debug::WriteLineIf(bool condition, const char* format, ...)
    {
        if (condition && !Quiet)
        {
            va_list args;
            va_start(args, format);
            Trace::VWriteLine(format, args);
            va_end(args);
        }
    }

    void Debug::Print(const char *format, ...)
    {
        if (!Quiet)
        {
            va_list args;
            va_start(args, format);
            Trace::VPrint(format, args);
            va_end(args);
        }
    }

    void Debug::PrintIf(bool condition, const char *format, ...)
    {
        // Must be inline so that this can be optimised out
        if (condition && !Quiet)
        {
            va_list args;
            va_start(args, format);
            Trace::VPrint(format, args);
            va_end(args);
        }
    }

    void Debug::Flush()
    {
        Trace::Flush();
    }

#endif  // DEBUG || TESTING

} // namespace Diagnostics
} // namespace RTE
} // namespace HamJet

