//////////////////////////////////////////////////////////////////////////////////////////////
///
/// System Access Admin Service API
///
/// This file implements the routines that make up the System Access Admin Service API.
/// They can be used to start and stop the System Access Services which manage connections
/// and provides access to an AVX system or simulation.
///
/// @file   SystemAccessAdminServiceAPI.c
///

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header files
//
//#include <stdio.h>
#include <Windows.h>

#include "WifiConnection/WifiConnectionAPI.h"

#include "Simulation/Simulation.h"
#include "SocketsWrappers/SocketsWrapper.h"
#include "SystemAccessLog/SystemAccessLog.h"
#include "SystemAccessPointService/SystemConnection.h"
#include "SystemAccessPointService/WifiEventHandler.h"
#include "SystemAccess/CANTunnelServiceAPI.h"
#include "SystemAccess/SystemAccessPointServiceAPI.h"
#include "SystemAccess/SystemAccessAdminServiceAPI.h"

//////////////////////////////////////////////////////////////////////////////////////////////
// Macro Definitions
//
#define DUPLICATE_CALL 16010

//////////////////////////////////////////////////////////////////////////////////////////////
// Type Definitions
//

//////////////////////////////////////////////////////////////////////////////////////////////
// Private Routine Declarations
//

//////////////////////////////////////////////////////////////////////////////////////////////
// Private Data
//
static BOOL _clientCount = 0;

//////////////////////////////////////////////////////////////////////////////////////////////
//  Public Routines
//////////////////////////////////////////////////////////////////////////////////////////////

/// StartSystemAccess
///
void StartSystemAccess( SystemAccessMode mode, int * errorCode, int closeConnections, char* logFolderName, char* userId )
{
    *errorCode = -1;

    SetSystemAccessMode( mode );

    if ( _clientCount == 0 )
    {
        if ( InSimulationMode() )
        {
            // Connect to a simulation

            SystemAccessLogOpen( logFolderName, userId );

            *errorCode = SocketsInitialise();

            if ( *errorCode == 0 )
            {
                SystemAccessPointServiceStart();

                CANTunnelServiceStart();

                SimulationStartListening();
            }
        }
        else
        {
            // Connect to a real vessel

            if ( WifiStart( &HandleWifiEvent, errorCode, closeConnections, logFolderName, userId ) == OperationSuccessful )
            {
                SystemAccessLogOpen( logFolderName, userId );

                *errorCode = SocketsInitialise();

                if ( *errorCode == 0 )
                {
                    SystemAccessPointServiceStart();

                    CANTunnelServiceStart();
                }
            }
        }
    }
    else
    {
        *errorCode = DUPLICATE_CALL;
    }

    _clientCount++;

} // StartSystemAccess


/// StopSystemAccess
///
void StopSystemAccess( int closeConnections )
{
    _clientCount--;

    if ( _clientCount == 0 )
    {
        if ( InSimulationMode() )
        {
            // Connected to a simulation

            SimulationStopListening();

            CANTunnelServiceStop();

            SystemAccessPointServiceStop( closeConnections );

            SystemAccessLogClose();
        }
        else
        {
            // Connected to a real vessel

            CANTunnelServiceStop();

            SystemAccessPointServiceStop( closeConnections );

            WifiStop();

            SystemAccessLogClose();
        }
    }

} // StopSystemAccess


/// ResetWifi
///
void ResetWifi( int * errorCode )
{
    WifiStop();

    *errorCode = -1;

    // No need to create a new log when restarting Wifi - so just
    // specify empty strings for logFolderName and userId
    if ( WifiStart( &HandleWifiEvent, errorCode, TRUE, "", "" ) == OperationSuccessful)
    {
        // PENDING: Log something here
    }

} // ResetWifi


void SelectWifiInterface( const char* guidData, int guidLength, int* errorCode )
{
    *errorCode = -1;
    WifiSelectInterface( guidData, guidLength, errorCode );
}