/// Helper functions for debuggering code.
///

// Includes
#include "HamRTime/Diagnostics/Debugger.h"
#include "HamRTime/Diagnostics/Debug.h"

//#include <cstdio>
#include <windows.h>
#include <stdlib.h>
#ifdef NDEBUG
// In the Release build, temporarily undefine NDEBUG so that we ALWAYS get
// access to _wassert. This may seem like a bit of a hack, but I believe it's
// not as unusual as you may think..
#undef NDEBUG
#include <cassert>
#define NDEBUG
#else
#include <cassert>
#endif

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
    // External Functions
    extern "C" WINBASEAPI BOOL WINAPI IsDebuggerPresent();

    void Debugger::Break()
    {
        if (IsDebuggerPresent())
        {
            // This causes a breakpoint exception to occur in the current process
            DebugBreak();
        }
        else
        {
            if (Debug::InteractiveDebug)
            {
                // Calling DebugBreak() will cause a cygwin program to halt, so assert instead...
                // But only if we know there's a human there to see it...
                if (Debug::AssertionReference != NULL)
                {
                    // Bypass the macro direct to _wassert() so we can substitute in our
                    // REAL point of failure. This is mostly useful in Dynamically-Linked
                    // Libraries (such as the old LibBa2) where a helpful message box will
                    // pop up (instead of the un-helpful one we used to get).
                    size_t nconv;
                    const int SSZ = MAX_PATH + 1;
                    wchar_t string[SSZ];

                    mbstowcs_s(&nconv, string, SSZ, Debug::AssertionReference(), _TRUNCATE);
                    _wassert(L"Fail", string, Debug::AssertionLine());
                }
                else
                {
                    assert(false);
                }
            }
        }
    }

    bool Debugger::IsAttached()
    {
        return IsDebuggerPresent() != 0;
    }

}
}
}