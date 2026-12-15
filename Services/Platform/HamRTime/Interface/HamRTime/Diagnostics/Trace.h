/// Provides helper functions for logging information.
///

#pragma once

// Includes
#include <stdint.h>
#include <cstdarg>

#include "HamRTime/Patterns/Functor.h"
#include "HamRTime/Compatibility.h"

// Types
namespace HamJet::RTE::Diagnostics
{
#if defined TOOLCHAIN_IS_RCWARM
    /// We use PC register (i.e. executable address) for Assertion References.
    /// Calling it a uint32_t* means we can look at the address pointed to decide
    /// whether it points to a char (in which case print a string) or to print the
    /// address directly.
    typedef const uint32_t* AssertionReferenceType;
    /// This is used in setting the source code line number on failure of Assert()
    /// or Require() (via __LINE__). Meant to help on locating the offending code.
    /// For Reset-inducing Faults, this holds the Link Register (lr).
    typedef uint32_t AssertionLineType;

#endif // TOOLCHAIN_IS_RCWARM

#if defined TOOLCHAIN_IS_MSVS || defined TOOLCHAIN_LINUX_GCC

    /// Win32 & Linux use __FILE__ (i.e. a string) for Assertion references
    typedef const char* AssertionReferenceType;
    typedef uint32_t AssertionLineType;

#endif // TOOLCHAIN_IS_MSVS || TOOLCHAIN_LINUX_GCC


    typedef HamJet::RTE::Patterns::IFunctor2<int, const uint8_t *, uint32_t > WriterFunc;
    typedef HamJet::RTE::Patterns::IFunctor0<void> FlusherFunc;
    using GetMicrosecondsFunc = HamJet::RTE::Patterns::IFunctor0<uint32_t>;

    class Trace
    {
    public:
        /// Stores a pointer to a write function so we don't have to know
        /// about the object it belongs to.
        ///
        /// @param pwriteFunc       Pointer to a write function such as USART::Write()
        /// @param pflushFunc       Pointer to a flush function such as USART::Flush()
        /// @param pgetMicroseconds Pointer to a function that returns the number of microseconds since the app was started.
        /// @param overrideConsole  Option to complement (false) or override (true) the
        ///                         normal output to 'Console'
        ///
        static void Init(WriterFunc* pwriteFunc =nullptr, FlusherFunc* pflushFunc =nullptr, GetMicrosecondsFunc* pgetMicroseconds =nullptr, bool overrideConsole =false);

        /// After a failure of Assert(), reports a reference to allow
        /// the location of the offending code to be determined. What the reference
        /// points to is platform-dependent. It may be the source code filename
        /// (via __FILE__), the executable address, or something else altogether.
        static AssertionReferenceType AssertionReference()
        {
            return _assertionReference;
        }

        /// Reports the source code line number of an Assert() failure
        /// (via __LINE__). Meant to help on locating the offending code.
        static AssertionLineType AssertionLine()
        {
            return _assertionLine;
        }

        static uint32_t ConfigurableFaultStatusRegister()
        {
            return _cfsr;
        }

        static AssertionReferenceType AbortLinkReference()
        {
            return _abortLinkReference;
        }

        static void ClearAssertionRecord()
        {
            SetAssertionRecord( nullptr, 0, 0 );
        }

        /// Set the Assert() or Reset failure record.
        static void SetAssertionRecord( AssertionReferenceType ref, uint32_t line, uint32_t cfsr )
        {
            _assertionReference = ref;
            _assertionLine = line;
            _cfsr = cfsr;
        }

        static void SetAbortLinkReference( AssertionReferenceType ref )
        {
            _abortLinkReference = ref;
        }

        /// Checks the condition and halts the application if false.
        ///
        static void Assert(bool condition,
                   AssertionReferenceType ref =nullptr,
                   uint32_t line =0,
                   const char* message =nullptr);

        /// Writes a line to the console for Win32 applications and writes
        /// a line to the debugger log/debug UART for embedded applications
        /// depending on build configuration.
        static void WriteLine(const char* format, ...);

        /// Calls WriteLine() if condition is true.
        static void WriteLineIf(bool condition, const char* format, ...);

        /// Writes a formatted line to the console for Win32 applications and writes
        /// a line to the debugger log/debug UART for embedded applications
        /// depending on build configuration.
        static void Print(const char *format, ...);

        /// Calls Print() if condition is true.
        static void PrintIf(bool condition, const char *format, ...);

        /// Flushes the output buffer and causes any buffered data to be written
        /// to the console for Win32 applications and debugger log/debug UART for
        /// embedded applications.
        static void Flush();

        /// Implementation for WriteLine that takes the variable arguments as
        /// a 'va_list' type. Public so that the C interop interface can access it.
        static void VWriteLine( const char* format, va_list args );

    private:
        /// Maximum length of a trace output line
        static const uint32_t MaximumLineLength = 512;

        /// Private constructor as this is a static class
        Trace();

        /// Give 'Debug' access to the implementation functions.
        friend class Debug;

        /// Implementation for Print that takes the variable arguments as a
        /// 'va_list' type.
        static void VPrint( const char *format, va_list args );

        /// Implementation for Print that can write into a partially filled buffer.
        static void VPrint( char *pinto, uint32_t count, uint32_t remaining, const char* format, va_list args );

        /// Function to write a string to a console window. Under simulation this will be the node app window. On
        /// hardware this will be the CrossWorks debug console window.
        static void ConsoleWrite( const char* pstring );

        /// Pointer to a write function which is provided by the application
        static WriterFunc* _pwriteFunc;
        /// Pointer to a write function which is provided by the application
        static FlusherFunc* _pflushFunc;
        /// Get the number of microseconds since application startup. Used for prepending a timestamp on log messages.
        static GetMicrosecondsFunc* _pgetMicroseconds;
        /// Flag for whether the 'write' function complements or overrides
        /// the normal 'Console' output
        static bool _consoleOverridden;

        static AssertionReferenceType _assertionReference;
        static AssertionLineType _assertionLine;
        static uint32_t _cfsr;
        static AssertionReferenceType _abortLinkReference;

        /// End-of-Line Configuration
        static const uint8_t *pendOfLine;
        static const uint8_t endOfLineLength;
    };

}
// namespace HamJet::RTE::Diagnostics


// Macros
#if defined TOOLCHAIN_IS_RCWARM
    // RCWARM Build
    #define _TRACE_ASSERT_(expr)              \
    {                                         \
        _TRACE_ASSERT_INFO_(expr, nullptr)    \
    }

    #define _TRACE_ASSERT_INFO_(expr, msg)    \
    {                                         \
        const uint32_t* pc;          \
        asm("mov %0, pc" : "=r" (pc));        \
        HamJet::RTE::Diagnostics::Trace::Assert(expr, pc, __LINE__, msg); \
    }
#endif // TOOLCHAIN_IS_RCWARM

#if defined TOOLCHAIN_IS_MSVS
    #define _TRACE_ASSERT_(expr)   _TRACE_ASSERT_INFO_(expr, "Assert: "#expr)
    #define _TRACE_ASSERT_INFO_(expr, msg)   HamJet::RTE::Diagnostics::Trace::Assert(expr, __FILE__, __LINE__, msg)
#endif // TOOLCHAIN_IS_MSVS

#if defined TOOLCHAIN_LINUX_GCC
    // Linux Build
    #define _TRACE_ASSERT_(expr)   _TRACE_ASSERT_INFO_(expr, "Assert: "#expr)
    #define _TRACE_ASSERT_INFO_(expr,msg)   HamJet::RTE::Diagnostics::Trace::Assert(expr, __FILE__, __LINE__, msg)
#endif // TOOLCHAIN_LINUX_GCC
