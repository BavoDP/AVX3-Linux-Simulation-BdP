//////////////////////////////////////////////////////////////////////////////////////////////
///
/// System Access Point Service API
///
/// This file implements the routines that make up the System Access Point Service API.
///
/// @file   SystemAccessPointServiceAPI.c
/// @author PLJ
///

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header files
//
#include <stdio.h>

#include "SystemAccessLog/SystemAccessLog.h"

#include "SystemConnection.h"
#include "SystemAccessNotificationService/NotificationService.h"
#include "ConnectionStateMachine.h"

#include "SystemAccess/SystemAccessPointServiceAPI.h"

//////////////////////////////////////////////////////////////////////////////////////////////
// Macro Definitions
//

//////////////////////////////////////////////////////////////////////////////////////////////
// Type Definitions
//

//////////////////////////////////////////////////////////////////////////////////////////////
// Private Routine Declarations
//

//////////////////////////////////////////////////////////////////////////////////////////////
// Private Data
//

//////////////////////////////////////////////////////////////////////////////////////////////
//  Public Routines
//////////////////////////////////////////////////////////////////////////////////////////////

/// SystemAccessPointServiceStart
///
void SystemAccessPointServiceStart( void )
{
    InitialiseConnections();

    InitiateStateMachine();

    InitiateNotifications();

} // SystemAccessPointServiceStart

int ReestablishExistingAccessPointConnection()
{
    return ReestablishExistingConnection();
}


/// SystemAccessPointServiceStop
///
void SystemAccessPointServiceStop( int closeConnections )
{
    if (closeConnections == TRUE)
    {
        CloseConnections();
        WaitForConnectionsToClose();
    }

    TerminateNotifications();

    TerminateStateMachine();

} // SystemAccessPointServiceStop


/// DeviceIsAvailable
///
int DeviceIsAvailable( void )
{
    return WifiDeviceIsAvailable();

} // DeviceIsAvailable


/// StartSystemAccessPointScan
///
int StartSystemAccessPointScan()
{
    if ( WifiStartAccessPointScan() == OperationSuccessful )
    {
        return TRUE;
    }
    else
    {
        return FALSE;
    }

} // StartSystemAccessPointScan


/// GetSystemAccessPointIdentifierList
///
void GetSystemAccessPointIdentifierList( UINT8*  serialisedDataBuffer,
                                         int    bufferCapacity )
{
    WifiGetAccessPointIdentifierList( serialisedDataBuffer, bufferCapacity );

} // GetSystemAccessPointIdentifierList


/// OpenConnection
///
int OpenConnection( char * accessPointIdentifier, char * accessPointAuthKey )
{
    BOOL initiatedConnection = FALSE;

    if ( ConnectionIsNotActive( accessPointIdentifier ) )
    {
        SystemConnection * connection = GetInactiveConnection();

        if ( connection != NULL )
        {
            sprintf_s( connection->AccessPointIdentifier, ( sizeof( connection->AccessPointIdentifier ) / sizeof( char ) ), accessPointIdentifier );
            sprintf_s( connection->AccessPointAuthKey, ( sizeof( connection->AccessPointAuthKey ) / sizeof( char ) ), accessPointAuthKey );

            TriggerConnectionEvent( connection, OpenConnectionEvent );
            initiatedConnection = TRUE;
        }
    }
    return initiatedConnection;

} // OpenConnection


/// CloseConnection
///
int CloseConnection( char * accessPointIdentifier )
{
    SystemConnection * connection = GetConnectionByIdentifier( accessPointIdentifier );

    if ( connection != NULL )
    {
        TriggerConnectionEvent( connection, CloseConnectionEvent );
        return TRUE;
    }
    else
    {
        return FALSE;
    }

} // CloseConnection


/// GetSystemAccessPointConnectionList - on return serialisedDataBuffer will contain a NULL
///                                      terminated string representing a list of active
///                                      connections. An empty string indicates that there
///                                      are no active connections.
///
void GetSystemAccessPointConnectionList( char * serialisedDataBuffer,
                                         int    bufferCapacity )
{
    GetSerialisedActiveConnections( serialisedDataBuffer, bufferCapacity );

} // GetConnectionList


/// GetConnection - on return serialisedDataBuffer will contain a NULL terminated string
///                 representing the connection to the access point specified. An empty string
///                 indicates the connection is not active.
///
void GetConnection( char * accessPointIdentifier,
                    char * serialisedDataBuffer,
                    int    bufferCapacity )
{
    GetSerialisedConnection( accessPointIdentifier, serialisedDataBuffer, bufferCapacity );

} // GetConnection