/// Stub implementations of helper functions for debuggering code.
///
/// @file   StubDebug.cpp
/// @date   24/07/07
///

// Includes
#include "HamRTime/Diagnostics/Debug.h"
//#include <HamRTime/???/Environment.h>

// Defines

// Types

// External data

namespace HamJet {
namespace RTE {
namespace Diagnostics
{
    // Local data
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
    void Debug::WriteLine(const char* format, ...)
    {
        (void)format;
    }

    void Debug::WriteLineIf(bool condition, const char* format, ...)
    {
        (void)condition;
        (void)format;
    }

    void Debug::Print(const char *format, ...)
    {
        (void)format;
    }

    void Debug::PrintIf(bool condition, const char *format, ...)
    {
        (void)condition;
        (void)format;
    }

    void Debug::Flush()
    {
    }

} // namespace Diagnostics
} // namespace RTE
} // namespace HamJet
