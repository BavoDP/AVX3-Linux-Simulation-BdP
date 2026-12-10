//////////////////////////////////////////////////////////////////////////////////////////////
///
///	System Access Test Helpers
///
/// This class contains routines to help with testing System Access
///
/// @file	SystemAccessTestHelpers.cpp
/// @author PLJ
///

#include <stdio.h>
#include <Windows.h>
#include <ShlObj.h>
#include <cxxtest/TestSuite.h>

#include "SystemAccessTestHelpers.h"

//////////////////////////////////////////////////////////////////////////////////////////////
//	Macro Definitions
//
#define DATE_STRING_LENGTH       12
#define MAXIMUM_PATH_LENGTH      500
#define DATA_BUFFER_CAPACITY     32767

BOOL EnsurePathExists(const char * traceLogPath, int * errorCode);

//////////////////////////////////////////////////////////////////////////////////////////////
//	Routines
//
void SystemAccessTestHelpers::DateToday(char * currentDate)
{
    SYSTEMTIME time;
   
    GetLocalTime( &time );

    sprintf_s( currentDate, DATE_STRING_LENGTH, "%04d_%02d_%02d", time.wYear, time.wMonth, time.wDay );

} // DateToday

void SystemAccessTestHelpers::GetDiagnosticFolderPath( char * path, size_t pathCapacity )
{
    wchar_t folderPath[MAX_PATH];
   	char    currentDate[DATE_STRING_LENGTH];
    wchar_t userNameBuffer[DATA_BUFFER_CAPACITY];
    DWORD   userNameBufferCapacity;
    wchar_t computerNameBuffer[DATA_BUFFER_CAPACITY];
    DWORD   computerNameBufferCapacity;
    int     errorCode;

    errorCode = -1;

    if ( SUCCEEDED( SHGetFolderPath( NULL, 
                                     CSIDL_LOCAL_APPDATA|CSIDL_FLAG_CREATE, 
                                     NULL, 
                                     0, 
                                     folderPath ) ) ) 
    {
        // Get the name of the computer. 
        computerNameBufferCapacity = DATA_BUFFER_CAPACITY;

        if ( !GetComputerName( computerNameBuffer, &computerNameBufferCapacity ) )
        {
    		swprintf( computerNameBuffer, computerNameBufferCapacity, L"unknown" );		
        }
 
        // Get the current user name. 
        userNameBufferCapacity = DATA_BUFFER_CAPACITY;

        if( !GetUserName( userNameBuffer, &userNameBufferCapacity ) )
        {
    		swprintf( userNameBuffer, userNameBufferCapacity, L"unknown" );		
        }

        DateToday( currentDate );
        sprintf_s(path, pathCapacity, "%S\\CWF_Hamilton_&_Co_Ltd\\AVX\\Diagnostics_%S_%S\\%s_%S_%S", 
                                      folderPath, computerNameBuffer, userNameBuffer, 
                                      currentDate, computerNameBuffer, userNameBuffer );

        EnsurePathExists( path, &errorCode );
    }

} // GetDiagnosticFolderPath

void  SystemAccessTestHelpers::CombinePathAndFileName( wchar_t * pathAndFileNameBuffer,
                                                       int       pathAndFileNameBufferCapacity,
                                                       const char * traceLogPath, 
                                                       const char * traceLogName )
{
	const char * extensionPtr;
	const char * backSlashPtr;

    *pathAndFileNameBuffer = '\0';

	extensionPtr = strrchr(traceLogName, '.');
	backSlashPtr = strrchr(traceLogPath, '\\');

	if ( strlen(backSlashPtr) != 1 ) 
	{
		// No trailing \ so append with \ in between
		swprintf( pathAndFileNameBuffer, pathAndFileNameBufferCapacity, L"%S\\%S", traceLogPath, traceLogName);
	}
	else 
	{
		// Trailing \ so just append
		swprintf( pathAndFileNameBuffer, pathAndFileNameBufferCapacity, L"%S%S", traceLogPath, traceLogName);		
	}

	if (extensionPtr == NULL) 
	{
		// No file extension so add a default extension of .txt
		swprintf( pathAndFileNameBuffer, pathAndFileNameBufferCapacity, L"%s.txt", pathAndFileNameBuffer);		
	}

} // CombinePathAndFileName

void SystemAccessTestHelpers::GetSystemAccessLogPath( wchar_t * pathAndFileNameBuffer,
                                                      int       pathAndFileNameBufferCapacity )
{
    char path[MAXIMUM_PATH_LENGTH];
        
    SystemAccessTestHelpers::GetDiagnosticFolderPath( path, MAXIMUM_PATH_LENGTH );
    SystemAccessTestHelpers::CombinePathAndFileName(pathAndFileNameBuffer, (pathAndFileNameBufferCapacity/sizeof(wchar_t)), path, "SystemAccessLog.txt");

} // GetSystemAccessLogPath
                                                       
BOOL SystemAccessTestHelpers::SystemAccessLogExists( void )
{
	wchar_t     pathAndFileName[MAXIMUM_PATH_LENGTH];

    SystemAccessTestHelpers::GetSystemAccessLogPath( pathAndFileName, MAXIMUM_PATH_LENGTH );

    return GetFileAttributes(pathAndFileName) != INVALID_FILE_ATTRIBUTES;   

} // SystemAccessLogExists

BOOL SystemAccessTestHelpers::RemoveSystemAccessLog( void )
{
	wchar_t     pathAndFileName[MAXIMUM_PATH_LENGTH];

    SystemAccessTestHelpers::GetSystemAccessLogPath( pathAndFileName, MAXIMUM_PATH_LENGTH );

    return DeleteFile(pathAndFileName);

} // RemoveSystemAccessLog


//////////////////////////////////////////////////////////////////////////////////////////////
// Private Routines
//////////////////////////////////////////////////////////////////////////////////////////////

static BOOL EnsurePathExists(const char * traceLogPath, int * errorCode)
{
	wchar_t path[MAXIMUM_PATH_LENGTH];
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

} // EnsurePathExists




