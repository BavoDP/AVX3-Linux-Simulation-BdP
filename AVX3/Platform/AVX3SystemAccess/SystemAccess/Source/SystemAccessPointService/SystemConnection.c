//////////////////////////////////////////////////////////////////////////////////////////////
///
/// System Access - System Connection
///
/// This file implements the routines that manage connection structures.
///
/// @file   SystemConnection.c
///

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header files
//
#include <stdio.h>
#include <Windows.h>

#include "SystemAccessLog/SystemAccessLog.h"

#include "Simulation/Simulation.h"
#include "SDUAccessService/SDUAccessService.h"
#include "CANTunnelService/CANTunnel.h"
#include "SystemAccessNotificationService/NotificationService.h"

#include "ConnectionStateMachine.h"
#include "SystemConnection.h"

//////////////////////////////////////////////////////////////////////////////////////////////
// Macro Definitions
//
#define SYSTEM_CONNECTION_CAPACITY 16
#define MAX_SERIALISED_DATA_LENGTH 1000

//////////////////////////////////////////////////////////////////////////////////////////////
// Type Definitions
//

//////////////////////////////////////////////////////////////////////////////////////////////
// Private Routine Declarations
//
SystemConnection* GetActiveConnection(void);
void              AssignAccessPointIdentifier( SystemConnection* connection );
int               SerialiseCANConnection( SystemConnection* connection,
                                          char*             serialisedDataBuffer,
                                          int               bufferCapacity );
int               SerialiseSDUConnection( SystemConnection* connection,
                                          char*             serialisedDataBuffer,
                                          int               bufferCapacity );

//////////////////////////////////////////////////////////////////////////////////////////////
//  Private Data
//
static SystemConnection  _connections[SYSTEM_CONNECTION_CAPACITY];
static SystemConnection* _canConnection;
static int               _activeConnectionCount;
static int               _openConnectionCount;
static int               _simulatedSDUCount;

//////////////////////////////////////////////////////////////////////////////////////////////
//  Public Routines
//////////////////////////////////////////////////////////////////////////////////////////////

void InitialiseConnections( void )
{
    int index;

    _simulatedSDUCount = 0;

    _activeConnectionCount = 0;

    _canConnection = NULL;

    for ( index = 0; index < SYSTEM_CONNECTION_CAPACITY; index++ )
    {
        _connections[index].Instance = index;
        _connections[index].VesselIdentifier[0] = '\0';
        sprintf_s(_connections[index].AccessPointIdentifier, sizeof(_connections[index].AccessPointIdentifier), "Unassigned");
        _connections[index].State = Initial;
        _connections[index].WifiConnection = NULL;
        _connections[index].WifiFailed = False;
        _connections[index].LinkDescriptor = -1;
        _connections[index].LocalIPAddress = 0;
        _connections[index].RemoteIPAddress = 0;
        _connections[index].IsCANConnection = False;
        _connections[index].SimulationTokenCreated = False;
    }

} // InitialiseConnections

int ReestablishExistingConnection()
{
    BOOL success = FALSE;
    char connectedSSID[IDENTIFIER_CAPACITY] = "";
    WifiConnectionHandle handle = WifiGetConnectedSSID(connectedSSID, IDENTIFIER_CAPACITY);

    // If there is an existing connection, record this and
    // trigger a WifiConnected event to establish a link and put the ConnectionStateMachine
    // into the correct state.
    if ( connectedSSID[0] != '\0' )
    {
        SystemConnection* connection = GetInactiveConnection();
        if (connection != NULL)
        {
            sprintf_s( connection->AccessPointIdentifier, sizeof( connection->AccessPointIdentifier ), connectedSSID );
            connection->State = EstablishingWifi;
            connection->WifiConnection = handle;
            TriggerConnectionEvent(connection, WifiConnectedEvent);
            success = TRUE;
        }
    }
    return success;
} // ReestablishExistingConnection


void CloseConnections(void)
{
    int index;
    SystemConnection* connection;

    for ( index = 0; index < SYSTEM_CONNECTION_CAPACITY; index++ )
    {
        connection = &_connections[index];

        TriggerConnectionEvent( connection, CloseConnectionEvent );
    }

} // CloseConnections


void WaitForConnectionsToClose(void)
{
    while ( _openConnectionCount > 0 )
    {
        Sleep(200);

        LOG( ( "WaitForConnectionsToClose", "OpenConnectionCount: %d", _openConnectionCount ) );
    }

} // WaitForConnectionsToClose


SystemConnection* GetInactiveConnection(void)
{
    int index;
    SystemConnection* connection = NULL;

    for ( index = 0; index < SYSTEM_CONNECTION_CAPACITY; index++ )
    {
        if ( (&_connections[index])->State == Initial )
        {
            connection = &_connections[index];
            break;
        }
    }

    return connection;

} // GetInactiveConnection


SystemConnection* GetConnectionByWifiHandle( WifiConnectionHandle wifiConnection )
{
    int index;
    SystemConnection* connection = NULL;

    if ( wifiConnection != NULL )
    {
        for ( index = 0; index < SYSTEM_CONNECTION_CAPACITY; index++ )
        {
            if ( ( &_connections[index] )->WifiConnection == wifiConnection )
            {
                connection = &_connections[index];
                break;
            }
        }
    }

    return connection;

} // GetConnectionByWifiHandle


SystemConnection* GetConnectionByIdentifier(char* accessPointIdentifier)
{
    int               index;
    SystemConnection* connection = NULL;

    LOG( ( "GetConnectionByIdentifier", "Getting %s connection", accessPointIdentifier ) );

    if ( accessPointIdentifier != NULL )
    {
        for ( index = 0; index < SYSTEM_CONNECTION_CAPACITY; index++ )
        {
            LOG( ( "GetConnectionByIdentifier", "Index %d - %s", index, ( &_connections[index] )->AccessPointIdentifier ) );

            if ( strcmp( ( &_connections[index] )->AccessPointIdentifier, accessPointIdentifier ) == 0 )
            {
                LOG( ("GetConnectionByIdentifier", "Got connection" ) );

                connection = &_connections[index];
                break;
            }
        }
    }

    return connection;

} // GetConnectionByIdentifier

Boolean ConnectionIsNotActive(char* accessPointIdentifier)
{
    SystemConnection* connection = GetConnectionByIdentifier( accessPointIdentifier );

    if ( connection == NULL )
    {
        return True;
    }
    else
    {
        if ( connection->State == Initial )
        {
            return True;
        }
        else
        {
            return False;
        }
    }

} // ConnectionIsNotActive

SystemConnection* GetCANConnection( void )
{
    return _canConnection;

} // GetCANConnection


void ClearConnection(SystemConnection* connection)
{
    if ( connection != NULL )
    {
        connection->VesselIdentifier[0] = '\0';
        sprintf_s(connection->AccessPointIdentifier, sizeof(connection->AccessPointIdentifier), "Unassigned");
        connection->AccessPointAuthKey[0] = '\0';
        connection->WifiConnection = NULL;
        connection->WifiFailed = False;
        connection->LinkDescriptor = -1;
        connection->LocalIPAddress = 0;
        connection->RemoteIPAddress = 0;
        connection->IsCANConnection = False;
        connection->SimulationTokenCreated = False;
    }
    
} // ClearConnection


// A connection has left the Initial state
//
void ConnectionOpened( SystemConnection* connection )
{
    _openConnectionCount++;

} // ConnectionOpened


// A connection has entered the Initial state
//
void ConnectionClosed( SystemConnection* connection )
{
    _openConnectionCount--;

} // ConnectionClosed


// A connection has entered the LinkEstablished state
//
void ConnectionUp( SystemConnection* connection )
{
    const char* routineName = "ConnectionUp";
    char serialisedData[MAX_SERIALISED_DATA_LENGTH];
    int serialisedDataLength;

    if ( connection != NULL )
    {
        if ( strcmp( connection->AccessPointIdentifier, "Unassigned" ) == 0 )
        {
            AssignAccessPointIdentifier( connection );
        }

        serialisedDataLength = SerialiseSDUConnection( connection, serialisedData, sizeof( serialisedData ) );

        Notify( SDUConnectionEstablished, serialisedData, serialisedDataLength );

        if ( serialisedDataLength > 0 )
        {
            LOG( ( routineName, "%s connection up", connection->AccessPointIdentifier ) );
        }

        if ( _activeConnectionCount == 0 )
        {
            _canConnection = connection;

            connection->IsCANConnection = True;

            serialisedDataLength = SerialiseCANConnection( _canConnection, serialisedData, sizeof( serialisedData ) );

            if ( serialisedDataLength > 0 )
            {
                Notify( CANTunnelEstablished, serialisedData, serialisedDataLength );
            }

            LOG( ( routineName, "CAN tunnel established to %s.", connection->AccessPointIdentifier ) );
        }

        _activeConnectionCount++;
    }
    else
    {
        LOG( ( routineName, "Connection is NULL" ) );
    }

} // ConnectionUp


// A connection has left the LinkEstablished state
//
void ConnectionDown( SystemConnection* connection )
{
    const char* routineName = "ConnectionDown";
    char serialisedData[MAX_SERIALISED_DATA_LENGTH];
    int serialisedDataLength;

    if ( connection != NULL )
    {
        if ( connection->IsCANConnection == True )
        {
            ResetCANTunnels();

            if ( _activeConnectionCount == 1 )
            {
                serialisedDataLength = SerialiseCANConnection( _canConnection, serialisedData, sizeof( serialisedData ) );

                _canConnection = NULL;

                Notify( CANTunnelLost, serialisedData, serialisedDataLength );

                LOG( ( routineName, "CAN tunnel lost." ) );
            }
            else
            {
                _canConnection = GetActiveConnection();

                _canConnection->IsCANConnection = True;

                serialisedDataLength = SerialiseCANConnection( _canConnection, serialisedData, sizeof( serialisedData ) );

                Notify( CANTunnelReRouted, serialisedData, serialisedDataLength );

                LOG( ( routineName, "CAN tunnel re-routed to %s.", _canConnection->AccessPointIdentifier ) );
            }

            connection->IsCANConnection = False;
        }

        serialisedDataLength = SerialiseSDUConnection( connection, serialisedData, sizeof( serialisedData ) );

        Notify( SDUConnectionLost, serialisedData, serialisedDataLength );

        LOG( ( routineName, "%s connection down", connection->AccessPointIdentifier ) );

        _activeConnectionCount--;
    }
    else
    {
        LOG( ( routineName, "Connection is NULL" ) );
    }

} // ConnectionDown


// A connection has left either the WifiEstablishing or LinkEstablishing state and
// gone to the Initial state
//
void ConnectionFailed( SystemConnection* connection )
{
    const char* routineName = "ConnectionFailed";
    char serialisedData[MAX_SERIALISED_DATA_LENGTH];
    int serialisedDataLength = SerialiseSDUConnection( connection, serialisedData, sizeof( serialisedData ) );

    if ( connection != NULL )
    {
        if ( _activeConnectionCount == 0 )
        {
            Notify( CANTunnelFailed, serialisedData, serialisedDataLength );
        }

        Notify( SDUConnectionFailed, serialisedData, serialisedDataLength );
    }
    else
    {
        LOG( ( routineName, "Connection is NULL" ) );
    }

} // ConnectionFailed


void GetSerialisedConnection( char* accessPointIdentifier,
                              char* serialisedDataBuffer,
                              int   serialisedDataBufferCapacity )
{
    SystemConnection* connection = GetConnectionByIdentifier( accessPointIdentifier );

    SerialiseSDUConnection( connection, serialisedDataBuffer, serialisedDataBufferCapacity );

} // GetSerialisedConnection


void GetSerialisedActiveConnections( char* serialisedDataBuffer,
                                     int    bufferCapacity )
{
    int                index;
    SystemConnection*  connection = NULL;
    char*              dataPt = serialisedDataBuffer;
    int                capacityRemaining = bufferCapacity;
    int                bytesPrinted;
    struct in_addr     remoteIPAddress;
    struct in_addr     localIPAddress;
    const char*        isCANConnection;

    *dataPt = '\0';

    for ( index = 0; index < SYSTEM_CONNECTION_CAPACITY; index++ )
    {
        connection = &_connections[index];

        if ( ( connection->State == LinkEstablished ) &&
             ( strlen( connection->AccessPointIdentifier ) != 0 ) )
        {
            localIPAddress.s_addr = connection->LocalIPAddress;
            remoteIPAddress.s_addr = connection->RemoteIPAddress;

            if ( connection->IsCANConnection == TRUE )
            {
                isCANConnection = "True";
            }
            else
            {
                isCANConnection = "False";
            }

            bytesPrinted = sprintf_s( dataPt, capacityRemaining, "cn%d,%s,%s,%d.%d.%d.%d,%d.%d.%d.%d,%s\r\n",
                                                                  connection->Instance,
                                                                  connection->AccessPointIdentifier,
                                                                  StateToString(connection->State),
                                                                  localIPAddress.S_un.S_un_b.s_b1,
                                                                  localIPAddress.S_un.S_un_b.s_b2,
                                                                  localIPAddress.S_un.S_un_b.s_b3,
                                                                  localIPAddress.S_un.S_un_b.s_b4,
                                                                  remoteIPAddress.S_un.S_un_b.s_b1,
                                                                  remoteIPAddress.S_un.S_un_b.s_b2,
                                                                  remoteIPAddress.S_un.S_un_b.s_b3,
                                                                  remoteIPAddress.S_un.S_un_b.s_b4,
                                                                  isCANConnection);
            capacityRemaining -= bytesPrinted;
            dataPt += bytesPrinted;
        }
    }

} // GetSerialisedActiveConnections


void GetActiveSimulatedConnections( char* dataBuffer,
                                    int    bufferCapacity )
{
    int               index;
    SystemConnection* connection = NULL;
    char*             dataPt = dataBuffer;
    int               capacityRemaining = bufferCapacity;
    int               bytesPrinted;

    *dataPt = '\0';

    for ( index = 0; index < SYSTEM_CONNECTION_CAPACITY; index++ )
    {
        connection = &_connections[index];

        if ( ( connection->State == LinkEstablished ) &&
             ( strlen( connection->AccessPointIdentifier ) != 0 ) &&
             ( connection->SimulationTokenCreated ) )
        {
            bytesPrinted = sprintf_s( dataPt, capacityRemaining, "%s,", connection->AccessPointIdentifier );
            capacityRemaining -= bytesPrinted;
            dataPt += bytesPrinted;
        }
    }

} // GetActiveSimulatedConnections


//////////////////////////////////////////////////////////////////////////////////////////////
//  Private Routines
//////////////////////////////////////////////////////////////////////////////////////////////

static SystemConnection* GetActiveConnection(void)
{
    int index;
    SystemConnection* connection = NULL;

    for ( index = 0; index < SYSTEM_CONNECTION_CAPACITY; index++ )
    {
        connection = &_connections[index];

        if ( connection->State == LinkEstablished )
        {
            break;
        }
    }

    return connection;

} // GetActiveConnection


static void AssignAccessPointIdentifier( SystemConnection* connection )
{
    const char* routineName = "AssignAccessPointIdentifier";

    if ( connection != NULL )
    {
        LOG( ( routineName, "Assigning System Access Point identifier..." ) );

        if ( InSimulationMode() )
        {
            _simulatedSDUCount++;

            sprintf_s( connection->AccessPointIdentifier, sizeof( connection->AccessPointIdentifier ), "sdu-sim%d", _simulatedSDUCount );

            LOG( ( routineName, "System Access Point identifier assigned as %s.", connection->AccessPointIdentifier ) );

            CreateConnectionToken( connection->AccessPointIdentifier );

            connection->SimulationTokenCreated = True;
        }
        else
        {
            // PENDING: Handle assigning an access point identifier when not in simulation mode
        }
    }
    else
    {
        LOG( ( routineName, "Connection is NULL" ) );
    }

} // AssignAccessPointIdentifier


static int SerialiseCANConnection( SystemConnection* connection,
                                   char*             serialisedDataBuffer,
                                   int               bufferCapacity )
{
    struct in_addr remoteIPAddress;
    struct in_addr localIPAddress;
    int            bytesPrinted = 0;

    if ( connection != NULL )
    {
        localIPAddress.s_addr = connection->LocalIPAddress;
        remoteIPAddress.s_addr = connection->RemoteIPAddress;

        bytesPrinted = sprintf_s( serialisedDataBuffer, bufferCapacity,
                                  "CAN connection: cn%d,%s,%s,%d.%d.%d.%d,%d.%d.%d.%d\r\n",
                                  connection->Instance,
                                  connection->AccessPointIdentifier,
                                  StateToString( connection->State ),
                                  localIPAddress.S_un.S_un_b.s_b1,
                                  localIPAddress.S_un.S_un_b.s_b2,
                                  localIPAddress.S_un.S_un_b.s_b3,
                                  localIPAddress.S_un.S_un_b.s_b4,
                                  remoteIPAddress.S_un.S_un_b.s_b1,
                                  remoteIPAddress.S_un.S_un_b.s_b2,
                                  remoteIPAddress.S_un.S_un_b.s_b3,
                                  remoteIPAddress.S_un.S_un_b.s_b4 );
    }

    return bytesPrinted;

} // SerialiseCANConnection


static int SerialiseSDUConnection( SystemConnection* connection,
                                   char*             serialisedDataBuffer,
                                   int               bufferCapacity )
{
    struct in_addr remoteIPAddress;
    struct in_addr localIPAddress;
    int            bytesPrinted = 0;
    const char*    isCANConnection;

    if ( connection != NULL )
    {
        localIPAddress.s_addr = connection->LocalIPAddress;
        remoteIPAddress.s_addr = connection->RemoteIPAddress;

        if ( connection->IsCANConnection == TRUE )
        {
            isCANConnection = "True";
        }
        else
        {
            isCANConnection = "False";
        }

        bytesPrinted = sprintf_s( serialisedDataBuffer, bufferCapacity,
                                  "SDU connection: cn%d,%s,%s,%d.%d.%d.%d,%d.%d.%d.%d,%s\r\n",
                                  connection->Instance,
                                  connection->AccessPointIdentifier,
                                  StateToString( connection->State ),
                                  localIPAddress.S_un.S_un_b.s_b1,
                                  localIPAddress.S_un.S_un_b.s_b2,
                                  localIPAddress.S_un.S_un_b.s_b3,
                                  localIPAddress.S_un.S_un_b.s_b4,
                                  remoteIPAddress.S_un.S_un_b.s_b1,
                                  remoteIPAddress.S_un.S_un_b.s_b2,
                                  remoteIPAddress.S_un.S_un_b.s_b3,
                                  remoteIPAddress.S_un.S_un_b.s_b4,
                                  isCANConnection );
    }

    return bytesPrinted;

} // SerialiseSDUConnection
