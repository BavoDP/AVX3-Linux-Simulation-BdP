//////////////////////////////////////////////////////////////////////////////////////////////
///
///	System Access API Tests
///
/// This class contains the test cases for testing the System Access API
///
/// @file	SystemAccessAPITests.cpp
/// @author PLJ
///

#include <stdio.h>
#include <Windows.h>
#include <cxxtest/TestSuite.h>

#include "SystemAccessAdminServiceAPI.h"
#include "SystemAccessPointServiceAPI.h"
#include "CANTunnelServiceAPI.h"
#include "SystemAccessNotificationServiceAPI.h"
#include "..\CANTunneler\CANTunnelerAdminServiceAPI.h"

#include "SystemAccessTestHelpers.h"

class SystemAccessAPITests : public CxxTest::TestSuite 
{
	public:
	    // Must be able to start the System Access Service
		void TestStartSystemAccess( void )
        {
			int errorCode;

            // Setup test

			// Assert precondition

			// Execute test case
            TS_ASSERT_THROWS_NOTHING( StartSystemAccess( Simulation, &errorCode ) )

            // Assert result
            TS_ASSERT( errorCode == 0 );
            TS_ASSERT( SystemAccessTestHelpers::SystemAccessLogExists() == TRUE )

            // Teardown test
            StopSystemAccess();
            TS_ASSERT( SystemAccessTestHelpers::RemoveSystemAccessLog() == TRUE )
            TS_ASSERT( SystemAccessTestHelpers::SystemAccessLogExists() == FALSE )

        } // TestStartSystemAccess
    

		// Must be able to stop the System Access Service
		void TestStopSystemAccess( void )
        {
            int errorCode;

		    // Setup test
            StartSystemAccess( Simulation, &errorCode );

		    // Assert precondition
            TS_ASSERT( errorCode == 0 );

		    // Execute test case and assert result
            TS_ASSERT_THROWS_NOTHING(StopSystemAccess());

		    // Teardown test

        } // TestStopSystemAccess


        // Must be able to receive data from the CAN bus
		//void TestReceiveFromCANBus( void )
  //      {
  // //         SystemAccessNotificationType notification = NoNotification;
  // //         char notificationDataBuffer[1000];
  //          unsigned char dataBuffer[1000];
  //          int bytesReceived;
  //          int count = 0;
		//	//// Setup test
  //          int errorCode;
		//    StartSystemAccess( Simulation, &errorCode );
  // //         OpenConnection("sdu-1234");

  // //         while ( notification != CANConnectionEstablished )
  // //         {
  // //             notification = AwaitConnectionNotification( notificationDataBuffer, sizeof(notificationDataBuffer) );
  // //         }

  // //         // Assert precondition
  // //         TS_ASSERT_EQUALS(notification, CANConnectionEstablished);

		//	//// Execute test case
  //          StartCANTunneler();

  //          Sleep(2000);

  //          TestCANTunneler();

  //          Sleep(360000);

  //          //bytesReceived = ReceiveFromCANTunnel(0, dataBuffer, sizeof(dataBuffer));

  //          //while ( count < 50000 )
  //          //{
  //          //    bytesReceived = ReceiveFromCANTunnel(0, dataBuffer, sizeof(dataBuffer));

  //          //    count++;
  //          //}

  //          //// Assert result
  //          //TS_ASSERT( bytesReceived > 0 );

		//	// Teardown test
  //          StopCANTunneler();
  //          StopSystemAccess();

  //      } // TestReceiveFromCANBus

        // Must be able to ???
//		void XXX( void )
//        {
			// Setup test
		
			// Assert precondition

			// Execute test case

			// Assert result

			// Teardown test
//        }

private:

};
