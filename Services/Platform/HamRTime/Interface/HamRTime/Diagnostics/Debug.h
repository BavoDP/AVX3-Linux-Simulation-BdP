/// Helper functions for debuggering code.
///

#pragma once

// Includes
#include <stdint.h>
#include <cstdarg>

#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Compatibility.h"
#include "HamRTime/Patterns/Functor.h"


namespace HamJet::RTE::Diagnostics
{
    // Types

    class Debug
    {
    public:
        /// Set if running from a unit test.
        /// PENDING:(WLF:) CURRENTLY (22 Apr 2024) NOT USED BY *ANY* UNIT TESTS!!!
        static bool TestMode;

        /// Set if running quietly, such as from a tool.
        /// No WriteLine()s or Print()s will come out.
        static bool Quiet;

        /// Set to cause interactive debug messages on asserts and aborts (such
        /// as useful pop-ups with File and Line numbers, etc). Clear to enable
        /// running with no human intervention required.
        /// ALWAYS ON in Debug builds, but defaults to OFF in Testing and Release
        /// builds.
#if defined DEBUG
        static const bool InteractiveDebug = true;
#else
        static bool InteractiveDebug;
#endif

#if defined(DEBUG) || defined(TESTING)
        // Only supported in DEBUG or TESTING builds

        /// After a failure of Assert(), reports a reference to allow
        /// the location of the offending code to be determined. What the reference
        /// points to is platform-dependent. It may be the source code filename
        /// (via __FILE__), the executable address, or something else altogether.
        static AssertionReferenceType AssertionReference()
        {
            return Trace::AssertionReference();
        }

        /// Reports the source code line number of an Assert() or Require() failure
        /// (via __LINE__). Meant to help on locating the offending code.
        static AssertionLineType AssertionLine()
        {
            return Trace::AssertionLine();
        }

        /// Checks the condition and enters the debugger if false.
        /// Done as a function so the stack trace shows correctly in Rowley/GCC.
        static void Assert(bool condition,
                           const AssertionReferenceType ref =nullptr,
                           uint32_t line =0,
                           const char* message =nullptr);

        /// Under 'Debug' or 'Testing' build configurations:
        /// Writes a line to the console for Win32 applications and writes
        /// a line to the debugger log/debug UART for embedded applications
        /// depending on build configuration.
        static void WriteLine(const char* format, ...);

        /// Under 'Debug' or 'Testing' build configurations:
        /// Calls WriteLine() if condition is true.
        static void WriteLineIf(bool condition, const char* format, ...);

        /// Under 'Debug' or 'Testing' build configurations:
        /// Writes a formatted line to the console for Win32 applications and writes
        /// a line to the debugger log/debug UART for embedded applications
        /// depending on build configuration.
        static void Print(const char *format, ...);

        /// Under 'Debug' or 'Testing' build configurations:
        /// Calls Print() if condition is true.
        static void PrintIf(bool condition, const char *format, ...);

        /// Under 'Debug' or 'Testing' build configurations:
        /// Flushes the output buffer and causes any buffered data to be written
        /// to the console for Win32 applications and debugger log/debug UART for
        /// embedded applications.
        static void Flush();

#else
        // Not supported when NOT in DEBUG or TESTING
        static AssertionReferenceType AssertionReference() { return nullptr; }
        static AssertionLineType AssertionLine() { return 0; }

        static void Assert( bool condition,
            AssertionReferenceType ref =nullptr, uint32_t line =0)
        {
            (void)condition; (void)ref; (void)line;
        }

        static void WriteLine(const char* format, ...) { (void)format; }
        static void WriteLineIf(bool condition, const char* format, ...) { (void)condition; (void)format; }
        static void Print(const char *format, ...) { (void)format; }
        static void PrintIf(bool condition, const char *format, ...) { (void)condition; (void)format; }
        static void Flush() { }
#endif

    private:
        /// Private constructor as this is a static class
        Debug();

    };

}
// namespace HamJet::RTE::Diagnostics


// Macros

/// Definition of _DEBUG_ASSERT_() macro
/// This macro is only supported in DEBUG or TESTING.
///
#if defined(DEBUG) || defined(TESTING)

    #if defined TOOLCHAIN_IS_RCWARM
        // GCC on ARM does some jiggery-pokery to get the program address of the
        // offending line.
        #define _DEBUG_ASSERT_(expr)                  \
        {                                             \
            _DEBUG_ASSERT_INFO_(expr, nullptr)        \
        }

        #define _DEBUG_ASSERT_INFO_(expr, msg)        \
        {                                             \
            const uint32_t* pc;              \
            asm("mov %0, pc" : "=r" (pc));            \
            HamJet::RTE::Diagnostics::Debug::Assert(expr, pc, __LINE__, msg); \
        }
    #endif // TOOLCHAIN_IS_RCWARM

    #if defined TOOLCHAIN_IS_MSVS
        #define _DEBUG_ASSERT_(expr)  _DEBUG_ASSERT_INFO_(expr, "Assert: "#expr)
        #define _DEBUG_ASSERT_INFO_(expr, msg)  HamJet::RTE::Diagnostics::Debug::Assert(expr, __FILE__, __LINE__, msg)
    #endif // TOOLCHAIN_IS_MSVS

    #if defined TOOLCHAIN_LINUX_GCC
        #define _DEBUG_ASSERT_(expr)  _DEBUG_ASSERT_INFO_(expr, "Assert: "#expr)
        #define _DEBUG_ASSERT_INFO_(expr, msg) HamJet::RTE::Diagnostics::Debug::Assert(expr, __FILE__, __LINE__, msg)
    #endif // TOOLCHAIN_LINUX_GCC

#else
    #if defined TOOLCHAIN_IS_MSVS
        // In MSVS Release Builds we expose Debug Assert's as Trace::WriteLine()'s - just so we can actually see them.
        // NOTE that it DOES NOT Assert - just prints the line and then carries on...
        #define _DEBUG_ASSERT_(expr) HamJet::RTE::Diagnostics::Trace::WriteLineIf( !(expr), "DEBUG_ASSERT( "#expr" ) - ( %s, Line: %u )", __FUNCTION__, __LINE__ )
        #define _DEBUG_ASSERT_INFO_(expr, msg) HamJet::RTE::Diagnostics::Trace::WriteLineIf( !(expr), "DEBUG_ASSERT( %s )", msg )
    #else
        // PENDING: review!
        // #define _DEBUG_ASSERT_(expr)
        // or...
        #define _DEBUG_ASSERT_(expr) (void)(expr)
        #define _DEBUG_ASSERT_INFO_(expr, msg) (void)(expr)
    #endif
#endif
