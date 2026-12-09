/// Provides helper functions for logging information.
///

// Includes
#include <stdint.h>
#include <stdlib.h>
#include <cstdio>

#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Diagnostics/Debugger.h"
#include "HamRTime/Utilities/StringHelper.h"

// Defines & Macros

// Types

// External data

// Local data
namespace HamJet::RTE::Diagnostics
{

    WriterFunc* Trace::_pwriteFunc;
    FlusherFunc* Trace::_pflushFunc;
    GetMicrosecondsFunc* Trace::_pgetMicroseconds;
    bool Trace::_consoleOverridden;

#if defined TOOLCHAIN_MSVS_v120 || defined TOOLCHAIN_MSVS_v141 || defined TOOLCHAIN_MSVS_v142 || defined TOOLCHAIN_MSVS_v143
    // MSVS won't let me put these in the ".non_init" section. Apparently because they're private. I'm not sure...
    // But it doesn't really matter for this platform anyway...
    AssertionReferenceType Trace::_assertionReference;
    AssertionLineType Trace::_assertionLine;
    uint32_t Trace::_cfsr;
    AssertionReferenceType Trace::_abortLinkReference;
#else
    LOCATE_IN_SECTION( AssertionReferenceType Trace::_assertionReference, .non_init );
    LOCATE_IN_SECTION( AssertionLineType Trace::_assertionLine, .non_init );
    LOCATE_IN_SECTION( uint32_t Trace::_cfsr, .non_init );
    LOCATE_IN_SECTION( AssertionReferenceType Trace::_abortLinkReference, .non_init );
#endif

}


// Constant data

// Global data

// Macros

// External Functions
extern "C"
{
    void HamJet_RTE_Diagnostics_Trace_WriteLine( const char* format, ... )
    {
        va_list args;
        va_start(args, format);
        HamJet::RTE::Diagnostics::Trace::VWriteLine( format, args );
        va_end(args);
    }

    void HamJet_RTE_Diagnostics_Trace_Assert( int condition,
                   const char* ref,
                   uint32_t line,
                   const char* message )
    {
         HamJet::RTE::Diagnostics::Trace::Assert( condition, (HamJet::RTE::Diagnostics::AssertionReferenceType) ref, line, message );
    }
}


// Local Functions
namespace HamJet::RTE::Diagnostics
{

    void Trace::Init(WriterFunc* pwriteFunc /*=nullptr*/, FlusherFunc* pflushFunc /*=nullptr*/, GetMicrosecondsFunc* pgetMicroseconds /*=nullptr*/, bool overrideConsole /*=false*/)
    {
        _pwriteFunc = pwriteFunc;
        _pflushFunc = pflushFunc;
        _pgetMicroseconds = pgetMicroseconds;
        _consoleOverridden = overrideConsole;

        WriteLine("\n<======= STARTED =======>");
    }

    void Trace::Assert(bool condition,
                       AssertionReferenceType ref /*=nullptr*/,
                       uint32_t line /*=0*/,
                       const char* message /*=nullptr*/)
    {
        if ( !condition )
        {
            if ( message != nullptr )
            {
                Trace::Print( "%s\n", message );
            }
            // Else print no message and carry on

            // Set the reference address and line into the AssertionRecord--a ".non_init" region of memory (preserved on soft-boot).
            // We also set the CFSR register to 0xFF.. to indicate that the record contains a Trace::Assert.
            SetAssertionRecord( ref, line, 0xFFFFFFFF );

            switch ( sizeof( *_assertionReference ) )
            {
            case 1:
                // Assume pointer to char - i.e. a string
                Trace::Print( "Assertion failed in file %s at line %u\n", ref, line );
                break;
            default:
                // Print the actual address
                Trace::Print( "Assertion failed at address 0x%08X (line %u)\n", ref, line );
                break;
            }

            Flush();
            // Attempt to break to a Debugger - for ARM GCC targets this will trigger an assert()
            Debugger::Break();
            // Abort the Application - the actual behaviour is environment-dependent
            abort();
        }
    }

    void Trace::WriteLine( const char* format, ... )
    {
        va_list args;
        va_start( args, format );
        VWriteLine( format, args );
        va_end( args );
    }

    void Trace::WriteLineIf( bool condition, const char* format, ... )
    {
        if ( condition )
        {
            va_list args;
            va_start( args, format );
            VWriteLine( format, args );
            va_end( args );
        }
    }

    void Trace::Print( const char *format, ... )
    {
        va_list args;
        va_start( args, format );
        VPrint( format, args );
        va_end( args );
    }

    void Trace::PrintIf( bool condition, const char *format, ... )
    {
        if ( condition )
        {
            va_list args;
            va_start( args, format );
            VPrint( format, args );
            va_end( args );
        }
    }

    void Trace::VWriteLine( const char* format, va_list args )
    {
        char formattedString[MaximumLineLength];

        uint32_t lineCount = 0;
        uint32_t lineRemaining = MaximumLineLength;

        if ( _pgetMicroseconds != nullptr )
        {
            uint32_t microseconds = ( *_pgetMicroseconds )( );
            uint32_t seconds = microseconds / 1'000'000;
            uint32_t microsecondsPart = microseconds % 1'000'000;

            uint32_t timestampLength = snprintf( formattedString, lineRemaining, "[%4d.%06d] ", seconds, microsecondsPart );
            lineRemaining -= timestampLength;
            lineCount += timestampLength;
        }

        VPrint( formattedString, lineCount, lineRemaining, format, args );

        // Check to see if we have a write function to call
        if ( _pwriteFunc != nullptr )
        {
            ( *_pwriteFunc )( (const uint8_t *)( pendOfLine), endOfLineLength );
        }
        if ( !_consoleOverridden )
        {
            ConsoleWrite( (const char *)pendOfLine );
        }
    }

    void Trace::VPrint( char *pinto, uint32_t count, uint32_t remaining, const char* format, va_list args )
    {
        char* pbuffer = pinto + count;
        int formattedLength = count;

        formattedLength += HamJet::RTE::Utilities::StringHelper::VFormat( pbuffer, remaining, format, args );

        if ( formattedLength < 0 )
        {
            // Some error occurred in formatting the string.
        }
        else
        {
            if ( static_cast<uint32_t>( formattedLength ) >= MaximumLineLength )
            {
                // FormatString had to truncate the string.
                // Just set the total length to a valid length so we can continue.
                formattedLength = MaximumLineLength - 1;
            }
            pbuffer[formattedLength] = '\0';

            // Check to see if we have a write function to call
            if ( _pwriteFunc != nullptr )
            {
                ( *_pwriteFunc )( (uint8_t*)pinto, formattedLength );
            }
            if ( !_consoleOverridden )
            {
                ConsoleWrite( pinto );
            }
        }
    }

    void Trace::VPrint( const char* format, va_list args )
    {
        char formattedString[MaximumLineLength];
        VPrint( formattedString, 0, MaximumLineLength, format, args );
    }

}
