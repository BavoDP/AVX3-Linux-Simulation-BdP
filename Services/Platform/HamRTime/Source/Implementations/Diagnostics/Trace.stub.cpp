/// Stub implementation of the Trace class helper functions.
///
/// @file   Trace.stub.cpp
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

// Global data

// External Functions

// Local Functions

namespace HamJet {
namespace RTE {
namespace Diagnostics
{
    WriterFunc* Trace::_pwriteFunc;
    FlusherFunc* Trace::_pflushFunc;
    bool Trace::_consoleOverridden;

    AssertionReferenceType Trace::_assertionReference;
    AssertionLineType Trace::_assertionLine;

    void Trace::Init( WriterFunc* pwriteFunc /*=nullptr*/, FlusherFunc* pflushFunc /*=nullptr*/, bool overrideConsole /*=false*/ )
    {
        // We don't need writer or flusher functions for Stub
        (void)pwriteFunc;
        (void)pflushFunc;
        (void)overrideConsole;

        {
            _assertionReference = nullptr;
            _assertionLine = 0;
        }
    }

    void Trace::WriteLine(const char* format, ...)
    {
        (void)format;
    }

    void Trace::WriteLineIf(bool condition, const char* format, ...)
    {
        (void)condition;
        (void)format;
    }

    void Trace::Print(const char *format, ...)
    {
        (void)format;
    }

    void Trace::PrintIf(bool condition, const char *format, ...)
    {
        (void)condition;
        (void)format;
    }

    void Trace::VWriteLine( const char* format, va_list args )
    {
        (void)format;
        (void)args;
    }

    void Trace::VPrint( const char *format, va_list args )
    {
        (void)format;
        (void)args;
    }

    void Trace::Flush()
    {
    }

} // namespace Diagnostics
} // namespace RTE
} // namespace HamJet
