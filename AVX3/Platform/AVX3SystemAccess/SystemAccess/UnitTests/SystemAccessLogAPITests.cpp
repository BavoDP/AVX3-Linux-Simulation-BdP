//////////////////////////////////////////////////////////////////////////////////////////////
///
///	System Access Log API Tests
///
/// This class contains the test cases for testing the System Access Log API
///
/// @file	SystemAccessLogAPITests.cpp
/// @author PLJ
///

#include <stdio.h>
#include <Windows.h>
#include <cxxtest/TestSuite.h>

#include "SystemAccessTestHelpers.h"

#include "SystemAccessAdminServiceAPI.h"
#include "SystemAccessLogAPI.h"

//////////////////////////////////////////////////////////////////////////////////////////////
//	Macro Definitions
//
#define DATE_STRING_LENGTH       12
#define MAXIMUM_PATH_LENGTH      500

class SystemAccessLogAPITests : public CxxTest::TestSuite 
{
	public:
        //SystemAccessTestHelpers helpers;

	    // Must be able to record an entry in the system access log
		void TestRecordSystemAccessLogEntry( void )
        {
            int  errorCode;

            // Setup test
            StartSystemAccess( Simulation, &errorCode );

			// Assert precondition
            TS_ASSERT( errorCode == 0 );
            TS_ASSERT( SystemAccessTestHelpers::SystemAccessLogExists() == TRUE )

			// Execute test case
            TS_ASSERT_THROWS_NOTHING( RecordSystemAccessLogEntryWrapper( "This is a %s %d", "test", 1 ) )

            // Assert result
            TS_ASSERT( FileContains( "This is a test 1", "SystemAccessLog.txt" ) == TRUE )

			// Teardown test
            StopSystemAccess();
            TS_ASSERT( SystemAccessTestHelpers::RemoveSystemAccessLog() == TRUE )
            TS_ASSERT( SystemAccessTestHelpers::SystemAccessLogExists() == FALSE )
        }

    private:
        void RecordSystemAccessLogEntryWrapper( const char *format, ...)
        {
            va_list argList;

            // Write to Vessel Connection Service trace log
	        va_start( argList, format );
            RecordSystemAccessLogEntry( "Unit Test Code", format, argList );
            va_end( argList );
        }

        BOOL FileContains( char * text, char * fileName )
        {
            char fileLine[200];
            FILE* fileStream;
	        wchar_t pathAndFileName[MAXIMUM_PATH_LENGTH];
            BOOL done = FALSE;
            BOOL found = FALSE;

            SystemAccessTestHelpers::GetSystemAccessLogPath( pathAndFileName, sizeof(pathAndFileName) );
            
            fileStream = _wfopen( pathAndFileName, L"r" );

            while ( done == FALSE )
            {
                if ( fgets( fileLine, 200, fileStream ) == NULL )
                {
                    done = TRUE;
                }
                else
                {
                    if ( strstr( fileLine, text ) != NULL )
                    {
                        found = TRUE;
                        done = TRUE;
                    }
                }
            }
            
            fclose( fileStream );

            return found;
        }

};
