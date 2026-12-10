//////////////////////////////////////////////////////////////////////////////////////////////
///
/// Wifi Connection - Log
///
/// This file implements the Wifi driver routines that record entries in a trace log
/// to allow the driver activity to be viewed an analysed in the event of a problem.
///
/// @file   WifiConnectionLog.c
/// @date   12/09/2016
///

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header files
//
#include <stdio.h>
#include <Windows.h>
#include <wlanapi.h>

#include "TraceLog/TraceLogApi.h"

//////////////////////////////////////////////////////////////////////////////////////////////
// Macro Definitions
//

//////////////////////////////////////////////////////////////////////////////////////////////
// Type Definitions
//

//////////////////////////////////////////////////////////////////////////////////////////////
// Private Routine Declarations
//
LPTSTR ConvertErrorCodeToString(DWORD errorCode);
void ConvertWlanErrorCodeToString(DWORD errorCode, PWCHAR stringInto, DWORD stringIntoLength);

//////////////////////////////////////////////////////////////////////////////////////////////
// Private Data
//
TraceLogHandle _wifiConnectionLog = NULL;


//////////////////////////////////////////////////////////////////////////////////////////////
//  Public Routines
//////////////////////////////////////////////////////////////////////////////////////////////

/// WifiConnectionLogOpen
///
int WifiConnectionLogOpen( char* logFolderName, char* userId )
{
    int errorCode = 0;

    _wifiConnectionLog = TraceLogOpen( (const char*)logFolderName, (const char*)userId, "WifiConnectionLog", &errorCode );

    return errorCode;

} // WifiConnectionLogOpen


/// WifiConnectionLogClose
///
void WifiConnectionLogClose()
{
    if (_wifiConnectionLog != NULL)
    {
        TraceLogClose(_wifiConnectionLog);
        _wifiConnectionLog = NULL;
    }

} // WifiConnectionLogClose


/// WifiConnectionLogRecordEntry
///
void WifiConnectionLogRecordEntry(const char * source,
    const char * format, ...)
{
    char    textBuffer[1000];
    wchar_t wideTextBuffer[1000];
    int     length;
    va_list argList;

    va_start(argList, format);

    length = vsprintf_s(textBuffer, sizeof(textBuffer), format, argList);

    va_end(argList);

    length = swprintf_s(wideTextBuffer, (sizeof(wideTextBuffer) / sizeof(wchar_t)), L"%S", textBuffer);

    if (_wifiConnectionLog != NULL)
    {
        TraceLogRecordEntry(_wifiConnectionLog, source, wideTextBuffer);
    }

    //wprintf(L"%s\r\n", wideTextBuffer);

} // WifiConnectionLogRecordEntry


/// WifiConnectionLogRecordError
///
void WifiConnectionLogRecordError(const char * source,
    DWORD errorCode)
{
    wchar_t text[MAX_LOG_MESSAGE_LENGTH];

    // PENDING - Does this leak?
    swprintf_s(text, (sizeof(text) / sizeof(wchar_t)), L"ERROR (%d): %s", errorCode, ConvertErrorCodeToString(errorCode));

    if (_wifiConnectionLog != NULL)
    {
        TraceLogRecordEntry(_wifiConnectionLog, source, text);
    }

    //wprintf(L"%s\r\n",text);

} // WifiConnectionLogRecordError

/// WifiConnectionLogRecordError
///
void WifiConnectionLogRecordWlanError(const char * source,
    DWORD errorCode)
{
    wchar_t text[MAX_LOG_MESSAGE_LENGTH];

    WCHAR errorString[500] = { 0 };
    ConvertWlanErrorCodeToString(errorCode, errorString, 500);
    swprintf_s(text, (sizeof(text) / sizeof(wchar_t)), L"ERROR (%d): %s", errorCode, errorString);

    if (_wifiConnectionLog != NULL)
    {
        TraceLogRecordEntry(_wifiConnectionLog, source, text);
    }

} // WifiConnectionLogRecordError


/// ConvertErrorCodeToString
///
static LPTSTR ConvertErrorCodeToString(DWORD errorCode)
{
    LPTSTR errorString;

    if (FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM,
        NULL, errorCode, 0, (LPTSTR)&errorString, 0, NULL) == 0)
    {
        errorString = L"Unknown error code.";
    }

    return errorString;

} // ConvertErrorCodeToString

/// ConvertWlanErrorCodeToString
///
static void ConvertWlanErrorCodeToString(DWORD errorCode, PWCHAR stringInto, DWORD stringIntoLength)
{
    DWORD result = WlanReasonCodeToString(errorCode, stringIntoLength, stringInto, NULL);
    if (result != ERROR_SUCCESS)
    {
        swprintf_s(stringInto, stringIntoLength, L"Unknown WLAN reason");
    }

} // ConvertErrorCodeToString
