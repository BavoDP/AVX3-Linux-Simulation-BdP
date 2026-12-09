//////////////////////////////////////////////////////////////////////////////////////////////
///
/// System Access Log
///
/// This file implements the System Access routines that record entries in a trace log to
/// allow the service activity to be viewed an analysed in the event of a problem.
///
/// @file   SystemAccessLog.c
///

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header files
//
#include <stdio.h>
#include <Windows.h>

#include "TraceLog/TraceLogAPI.h"

#include "SystemAccessLog.h"

//////////////////////////////////////////////////////////////////////////////////////////////
// Macro Definitions
//
#define LOG_TEXT_CAPACITY  1000

//////////////////////////////////////////////////////////////////////////////////////////////
// Type Definitions
//

//////////////////////////////////////////////////////////////////////////////////////////////
// Private Routine Declarations
//

//////////////////////////////////////////////////////////////////////////////////////////////
// Private Data
//
TraceLogHandle _systemAccessLog = NULL;


//////////////////////////////////////////////////////////////////////////////////////////////
//  Public Routines
//////////////////////////////////////////////////////////////////////////////////////////////

/// SystemAccessLogOpen
///
void SystemAccessLogOpen( char* logFolderName, char* userId )
{
    int errorCode;

    _systemAccessLog = TraceLogOpen( (const char*)logFolderName, (const char*)userId, "SystemAccessLog", &errorCode );

} // SystemAccessLogOpen


/// SystemAccessLogClose
///
void SystemAccessLogClose()
{
    if ( _systemAccessLog != NULL )
    {
        TraceLogClose(_systemAccessLog);
        _systemAccessLog = NULL;
    }

} // SystemAccessLogClose

/// SystemAccessLogRecordEntryRaw
///
void SystemAccessLogRecordEntryRaw( const char * source,
                                    const char * format, ... )
{
    va_list argList;

    va_start( argList, format );

    SystemAccessLogRecordEntry( source, format, argList );

    va_end( argList );

} // SystemAccessLogRecordEntryRaw

/// SystemAccessLogRecordEntry
///
void SystemAccessLogRecordEntry( const char * source,
                                 const char * format,
                                 va_list      argList )
{
    char    textBuffer[LOG_TEXT_CAPACITY];
    wchar_t wideTextBuffer[LOG_TEXT_CAPACITY];
    int     length;

    length = vsprintf_s(textBuffer, sizeof(textBuffer), format, argList);

    length = swprintf_s(wideTextBuffer, (sizeof(wideTextBuffer)/sizeof(wchar_t)), L"%S", textBuffer);

    if ( _systemAccessLog != NULL )
    {
        TraceLogRecordEntry(_systemAccessLog, source, wideTextBuffer);
    }

} // SystemAccessLogRecordEntry

