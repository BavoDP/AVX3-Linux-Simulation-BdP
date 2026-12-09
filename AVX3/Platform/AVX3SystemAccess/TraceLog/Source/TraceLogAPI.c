//////////////////////////////////////////////////////////////////////////////////////////////
///
/// TraceLog API
///
/// TraceLog provides a way of logging information to a file so that it can be examined
/// for diagnostic purposes.
///
/// @file   TraceLogAPI.c
/// @date   29/07/10
///

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header files
//
#include <stdio.h>
#include <string.h>
#include <Windows.h>
#include <sys/types.h>
#include <sys/timeb.h>
#include <time.h>
#include <stddef.h>
#include <stdlib.h>
#include <wchar.h>
#include <ShlObj.h>
#include <Shlwapi.h>

#include "TraceLog/TraceLogAPI.h"

//////////////////////////////////////////////////////////////////////////////////////////////
//  Macro Definitions
//
#define TIME_STRING_LENGTH           100
#define DATE_STRING_LENGTH           12
#define MAXIMUM_COMPUTER_NAME_LENGTH 15
#define MAXIMUM_LOG_ENTRY_LENGTH     10000
#define DATA_BUFFER_CAPACITY         32767

// LogFileName is <logname>_<timestamp>_<computername>_<userid>
//     logname max length = 19 chars
//     timestamp length = 14 chars
//     computername max length = 15 chars
//     userid length = 24 chars
//
//     headroom = 5 chars
//
// => Max LogFileName length = 19 + 1 + 14 + 1 + 15 + 1 + 24 = 75 chars + 5 chars = 80 chars

#define MAXIMUM_LOG_FILENAME_LENGTH 80

//////////////////////////////////////////////////////////////////////////////////////////////
// Type Definitions
//
typedef struct
{
    HANDLE fileHandle;
    HANDLE mutexHandle;

} TraceLogReferences;

//////////////////////////////////////////////////////////////////////////////////////////////
// Private Routine Declarations
//
BOOL   EnsurePathExists( const char* traceLogPath, int * errorCode );
void   CombinePathAndFileName( wchar_t*    pathAndFileNameBuffer,
                               int          pathAndFileNameBufferCapacity,
                               const char* traceLogPath,
                               const char* traceLogName );
void   TimeNow( char* currentTime );
void   TimeNow2( char* currentTime );
void   DateToday( char* currentDate );
LPTSTR ConvertErrorCodeToString( DWORD errorCode );
void   RemoveTrailingCRLFs( char buffer[], size_t bufferSize );
void   Truncate( LPTSTR text, size_t sizeOfTruncation );
void   GetLogFilePath( char* logFilePath, size_t logFilePathCapacity, const char* logFolderName );
void   GetLogFileName(char* logFileName, size_t logFileNameCapacity, const char* logName, const char* userId );
void   ConvertToTargetIfShortcut( char* localRepositoryFolderPathBuffer, DWORD localRepositoryFolderPathBufferCapacity );

//////////////////////////////////////////////////////////////////////////////////////////////
//  Private Data
//
static FILE* _traceLogFile;

//////////////////////////////////////////////////////////////////////////////////////////////
//  Public Routines
//////////////////////////////////////////////////////////////////////////////////////////////

/// This function opens a trace log. If the log does not exist it is created.
/// If the log already exists it is opened such that new entries are appended
/// to the existing entries.
///
/// @param  logFolderName - the name of the folder to store the log file
/// @param  userId - the id of the user creating the log file
/// @param  logName - the name of the log
/// @param  errorCode - error code value to be set within the function
/// @return if the log is opened successfully then a handle to the log file that
///         has been opened is returned otherwise the handle is NULL
///
/// @date   29/06/10
///
TraceLogHandle TraceLogOpen( const char* logFolderName,
                             const char* userId,
                             const char* logName,
                             int*        errorCode )
{
    TraceLogHandle      traceLog = NULL;
    char                logFilePath[MAX_PATH];
    char                logFileName[MAXIMUM_LOG_FILENAME_LENGTH];
    wchar_t             logPathAndFileName[MAX_PATH];
    HANDLE              fileHandle;
    OVERLAPPED          overlapParameters;
    TraceLogReferences* references = (TraceLogReferences *)malloc(sizeof(TraceLogReferences));

    *errorCode = -1;

    if ( ( references == NULL) || (logFolderName == NULL ) || (userId == NULL ) )
    {
        *errorCode = 16001;

        if ( references != NULL )
        {
            free( references );
        }

        return NULL;
    }

    GetLogFilePath( logFilePath, MAX_PATH, logFolderName);
    GetLogFileName( logFileName, MAXIMUM_LOG_FILENAME_LENGTH, logName, userId);

    references->mutexHandle = CreateMutex( NULL,   // default security attributes
                                           FALSE,  // initially not owned
                                           NULL);  // unnamed mutex

    if ( references->mutexHandle != NULL )
    {
        if ( EnsurePathExists( logFilePath, errorCode ) == TRUE )
        {
            CombinePathAndFileName( logPathAndFileName, (sizeof(logPathAndFileName)/sizeof(wchar_t)), logFilePath, logFileName );

            overlapParameters.Internal = 0;
            overlapParameters.InternalHigh = 0;
            overlapParameters.Offset = 0xFFFFFFFF;
            overlapParameters.OffsetHigh = 0xFFFFFFFF;
            overlapParameters.hEvent = 0;

            if ( ( fileHandle = CreateFile( logPathAndFileName,
                                            GENERIC_WRITE,
                                            FILE_SHARE_READ,
                                            NULL,
                                            OPEN_ALWAYS,
                                            FILE_ATTRIBUTE_NORMAL,
                                            &overlapParameters) ) == INVALID_HANDLE_VALUE )
            {
                // Unable to open file
                *errorCode = GetLastError();
            }
            else
            {
                // File was opened successfully
                *errorCode = 0;
                references->fileHandle = fileHandle;
                traceLog = (void *)references;
            }
        }
    }
    else
    {
        *errorCode = 16002;
    }

    if ( traceLog == NULL )
    {
        // An error has occurred and traceLog has not pointing to references - need to free references
        free( references );
    }

    return traceLog;
}


/// This function closes a trace log. If the log does not exist it does nothing,
/// if the log exists but is not open it does nothing. If the log exists and is
/// open it closes the log.
///
/// @param  traceLog a handle to an open trace log
/// @return no return value
///
/// @date   29/06/10
///
void TraceLogClose( TraceLogHandle traceLog )
{
    TraceLogReferences * references = (TraceLogReferences *)traceLog;

    if ( traceLog != NULL )
    {
        if ( CloseHandle( references->fileHandle ) == FALSE )
        {
            // Generate exception here!!!
            //printf( "TRACELOG: The trace log file was not closed\r\n" );
        }
        else
        {
            //printf( "TRACELOG: The trace log file was closed successfully\r\n" );
        }

        if ( CloseHandle( references->mutexHandle ) == FALSE )
        {
            // Generate exception here!!!
            //printf( "TRACELOG: The trace log file mutex was not closed\r\n" );
        }

        free( references );
   }
}


/// This function appends an entry to an open trace log. If the trace log is not open
/// it does nothing.
///
/// @param  traceLog a handle to an open trace log
/// @param  traceLogEntry the entry to append to the trace log
/// @return no return value
///
/// @date   29/06/10
///
void TraceLogRecordEntry( TraceLogHandle traceLog,
                          const char* source,
                          LPTSTR text )
{
    char                currentTime[TIME_STRING_LENGTH];
    char                fileBuffer[MAXIMUM_LOG_ENTRY_LENGTH];
    size_t              fileBufferSize;
    size_t              outputSize;
    TraceLogReferences* references = (TraceLogReferences *)traceLog;
    DWORD               waitResult;
    DWORD               bytesWritten;
    OVERLAPPED          overlapParameters;

    if ( references != NULL )
    {
        waitResult = WaitForSingleObject( references->mutexHandle, 3000);  // 3 second timeout

        if (waitResult == WAIT_OBJECT_0)
        {
            __try
            {
                TimeNow(currentTime);

                outputSize = strlen( currentTime) + strlen(source) + (wcslen( text )*sizeof(wchar_t));

                if ( outputSize > MAXIMUM_LOG_ENTRY_LENGTH )
                {
                    Truncate(text, (outputSize - MAXIMUM_LOG_ENTRY_LENGTH));
                    outputSize = strlen( currentTime) + strlen(source) + (wcslen( text )*sizeof(wchar_t));
                }

                fileBufferSize = sprintf_s( fileBuffer, (sizeof(fileBuffer)/sizeof(char)), "%s - %s > %S", currentTime, source, text);

                RemoveTrailingCRLFs(fileBuffer, fileBufferSize);

                fileBufferSize = sprintf_s( fileBuffer, (sizeof(fileBuffer)/sizeof(char)), "%s\r\n", fileBuffer );

                overlapParameters.Internal = 0;
                overlapParameters.InternalHigh = 0;
                overlapParameters.Offset = 0xFFFFFFFF;
                overlapParameters.OffsetHigh = 0xFFFFFFFF;
                overlapParameters.hEvent = 0;

                if ( WriteFile( references->fileHandle, fileBuffer, fileBufferSize, &bytesWritten, &overlapParameters ) == FALSE )
                {
                    // Generate exception here!!!
                }
            }
            __finally
            {
                // Release ownership of the mutex object
                if (! ReleaseMutex( references->mutexHandle ))
                {
                    // Generate exception here!!!
                }
            }
        }
    }
}


//////////////////////////////////////////////////////////////////////////////////////////////
// Private Routines
//////////////////////////////////////////////////////////////////////////////////////////////

static BOOL EnsurePathExists(const char* traceLogPath, int* errorCode)
{
    wchar_t path[MAX_PATH];
    BOOL    createDirectoryResult;
    BOOL    directoryOk = TRUE;

    // Ensure that path exists
    swprintf(path, (sizeof(path)/sizeof(wchar_t)), L"%S", traceLogPath);

    createDirectoryResult = CreateDirectory( (LPCTSTR)path, NULL);

    if ( createDirectoryResult == FALSE )
    {
        *errorCode = GetLastError();

        if ( *errorCode != ERROR_ALREADY_EXISTS )
        {
            directoryOk = FALSE;
        }
    }

    return directoryOk;
}


static void  CombinePathAndFileName( wchar_t*    pathAndFileNameBuffer,
                                     int         pathAndFileNameBufferCapacity,
                                     const char* traceLogPath,
                                     const char* traceLogName )
{
    const char* extensionPtr;
    const char* backSlashPtr;

    *pathAndFileNameBuffer = '\0';

    extensionPtr = strrchr(traceLogName, '.');
    backSlashPtr = strrchr(traceLogPath, '\\');

    if ( strlen(backSlashPtr) != 1 )
    {
        // No trailing \ so append with \ in between
        if (extensionPtr == NULL)
        {
            // No file extension so add a default extension of .txt
            swprintf(pathAndFileNameBuffer, pathAndFileNameBufferCapacity, L"%S\\%S.txt", traceLogPath, traceLogName);
        }
        else
        {
            swprintf(pathAndFileNameBuffer, pathAndFileNameBufferCapacity, L"%S\\%S", traceLogPath, traceLogName);
        }
    }
    else
    {
        // Trailing \ so just append
        if (extensionPtr == NULL)
        {
            // No file extension so add a default extension of .txt
            swprintf(pathAndFileNameBuffer, pathAndFileNameBufferCapacity, L"%S%S.txt", traceLogPath, traceLogName);
        }
        else
        {
            swprintf(pathAndFileNameBuffer, pathAndFileNameBufferCapacity, L"%S%S", traceLogPath, traceLogName);
        }
    }
}


static void TimeNow( char* currentTime )
{
    SYSTEMTIME time;

    GetLocalTime( &time );

    sprintf_s( currentTime, TIME_STRING_LENGTH, "%02d_%02d_%04d %02d:%02d:%02d.%03d", time.wDay, time.wMonth, time.wYear, time.wHour, time.wMinute, time.wSecond, time.wMilliseconds);
}


static void TimeNow2( char* currentTime )
{
    SYSTEMTIME time;

    GetLocalTime(&time);

    sprintf_s(currentTime, TIME_STRING_LENGTH, "%04d%02d%02d%02d%02d%02d", time.wYear, time.wMonth, time.wDay, time.wHour, time.wMinute, time.wSecond );
}


static void DateToday(char* currentDate)
{
    SYSTEMTIME time;

    GetLocalTime( &time );

    sprintf_s( currentDate, DATE_STRING_LENGTH, "%04d_%02d_%02d", time.wYear, time.wMonth, time.wDay );
}


static LPTSTR ConvertErrorCodeToString(DWORD errorCode)
{
    LPTSTR errorString;

    if ( FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM,
                        NULL, errorCode, 0, (LPTSTR)&errorString, 0, NULL) == 0 )
    {
        errorString = L"Unknown error code.";
    }

    return errorString;
}


static void RemoveTrailingCRLFs(char buffer[], size_t bufferSize)
{
    int index;

    for (index = bufferSize-1; index > 0; index--)
    {
        if ((buffer[index] == '\r') || (buffer[index] == '\n'))
        {
            buffer[index] = '\0';
        }
        else
        {
            break;
        }
    }
}


static void Truncate( LPTSTR text, size_t sizeOfTruncation )
{
    size_t textLength;
    wchar_t * dataPt;

    textLength = wcslen( text );

    dataPt = text + (textLength - (sizeOfTruncation/sizeof(wchar_t)));

    *dataPt = '\0';

    textLength = wcslen( text );
}


static void GetLogFilePath( char* logFilePath, size_t logFilePathCapacity, const char* logFolderName )
{
    wchar_t localAppFolderPath[MAX_PATH];
    char    localRepositoryFolderPath[MAX_PATH];

    if (SUCCEEDED(SHGetFolderPath(NULL,
        CSIDL_LOCAL_APPDATA | CSIDL_FLAG_CREATE,
        NULL,
        0,
        localAppFolderPath)))
    {
        sprintf_s( localRepositoryFolderPath, MAX_PATH, "%S\\Temp\\AppLogCache",
                                                        localAppFolderPath );

        ConvertToTargetIfShortcut( localRepositoryFolderPath, MAX_PATH );

        sprintf_s( logFilePath, logFilePathCapacity, "%s\\%s",
                                                     localRepositoryFolderPath,
                                                     logFolderName);
    }
}


static void GetLogFileName(char* logFileName, size_t logFileNameCapacity, const char* logName, const char* userId )
{
    char    timeNow[TIME_STRING_LENGTH];
    wchar_t computerNameBuffer[MAXIMUM_COMPUTER_NAME_LENGTH + 1];
    DWORD   computerNameBufferCapacity;

    TimeNow2(timeNow);

    // Get the name of the computer.
    computerNameBufferCapacity = MAXIMUM_COMPUTER_NAME_LENGTH + 1;

    if ( !GetComputerName( computerNameBuffer, &computerNameBufferCapacity ) )
    {
        swprintf( computerNameBuffer, computerNameBufferCapacity, L"unknown" );
    }

    sprintf_s( logFileName, logFileNameCapacity, "%s_%s_%S_%s.txt", logName, timeNow, computerNameBuffer, userId );
}


static void ConvertToTargetIfShortcut( char* localRepositoryFolderPathBuffer, DWORD localRepositoryFolderPathBufferCapacity )
{
    HRESULT      result;
    char         linkPathBuffer[MAX_PATH];
    wchar_t      targetPathWideBuffer[MAX_PATH];
    IShellLink * shellLinkInterface;

    sprintf_s( linkPathBuffer, MAX_PATH, "%s.lnk", localRepositoryFolderPathBuffer );

    // Call CoInitializeEx and CoCreateInstance to obtain the IShellLink Interface pointer.
    CoInitializeEx(NULL, COINIT_MULTITHREADED);

    result = CoCreateInstance( &CLSID_ShellLink,
                               NULL,
                               CLSCTX_INPROC_SERVER,
                               &IID_IShellLink,
                               (LPVOID *)&shellLinkInterface);

    if ( SUCCEEDED(result) )
    {
        IPersistFile * persistFileInterface;

        result = shellLinkInterface->lpVtbl->QueryInterface( shellLinkInterface, &IID_IPersistFile,
                                                             (LPVOID *)&persistFileInterface );
        if ( SUCCEEDED(result) )
        {
            WORD linkPath[MAX_PATH];

            // Convert the given link name string to a wide character string.
            MultiByteToWideChar( CP_ACP, 0,
                                 linkPathBuffer, -1,
                                 linkPath, MAX_PATH);

            // Attempt to load the link
            result = persistFileInterface->lpVtbl->Load( persistFileInterface, linkPath, STGM_READ );

            if ( SUCCEEDED(result) )
            {
                // Link loaded - the target path
                result = shellLinkInterface->lpVtbl->GetPath( shellLinkInterface,
                                                              targetPathWideBuffer,
                                                              MAX_PATH,
                                                              NULL,
                                                              SLGP_RAWPATH );

                // Update LocalRepositoryFolder path to be the link's target path
                sprintf_s( localRepositoryFolderPathBuffer,
                           localRepositoryFolderPathBufferCapacity, "%S", targetPathWideBuffer );
            }
        }
    }
}

