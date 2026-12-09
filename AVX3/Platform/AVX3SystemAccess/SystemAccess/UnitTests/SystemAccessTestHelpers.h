//////////////////////////////////////////////////////////////////////////////////////////////
///
///	System Access Test Helpers
///
/// This class contains routines to help with testing System Access
///
/// @file	SystemAccessTestHelpers.h
/// @author PLJ
///
#pragma once

#ifndef __SYSTEMACCESSTESTHELPERS_H__
#define __SYSTEMACCESSTESTHELPERS_H__

class SystemAccessTestHelpers
{
 	public:
        static void DateToday(char * currentDate);
        static void GetDiagnosticFolderPath( char * path, size_t pathCapacity );
        static void CombinePathAndFileName( wchar_t * pathAndFileNameBuffer,
                                            int       pathAndFileNameBufferCapacity,
                                            const char * traceLogPath, 
                                            const char * traceLogName );
        static void GetSystemAccessLogPath( wchar_t * pathAndFileNameBuffer,
                                            int       pathAndFileNameBufferCapacity );
        static BOOL SystemAccessTestHelpers::SystemAccessLogExists( void );
        static BOOL SystemAccessTestHelpers::RemoveSystemAccessLog( void );

};

#endif /* __SYSTEMACCESSTESTHELPERS_H__ */