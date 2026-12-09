//////////////////////////////////////////////////////////////////////////////////////////////
///
/// System Access Service - System Connection
///
/// This file contains the types and routines that make up the System Connection.
///
/// @file   SystemConnection.h
///

#ifndef __SYSTEMCONNECTION_H__
#define __SYSTEMCONNECTION_H__

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header Dependencies
//////////////////////////////////////////////////////////////////////////////////////////////
#include "WifiConnection/WifiConnectionAPI.h"

//////////////////////////////////////////////////////////////////////////////////////////////
//  Vessel Connection Macro Definitions
//////////////////////////////////////////////////////////////////////////////////////////////
#define IDENTIFIER_CAPACITY   100
#define AUTH_KEY_MAX_LENGTH   64

//////////////////////////////////////////////////////////////////////////////////////////////
//  System Connection Type Definitions
//////////////////////////////////////////////////////////////////////////////////////////////

typedef enum
{
    Initial = 0,
    EstablishingWifi = 1,
    EstablishingLink = 2,
    LinkStopping = 3,
    LinkEstablished = 4

} SystemConnectionState;

typedef enum
{
    False = 0,
    True = 1

} Boolean;

typedef struct
{
    int                   Instance;
    char                  VesselIdentifier[IDENTIFIER_CAPACITY];
    char                  AccessPointIdentifier[IDENTIFIER_CAPACITY];
    char                  AccessPointAuthKey[AUTH_KEY_MAX_LENGTH];
    SystemConnectionState State;
    WifiConnectionHandle  WifiConnection;
    Boolean               WifiFailed;
    int                   LinkDescriptor;
    unsigned int          LocalIPAddress;
    unsigned int          RemoteIPAddress;
    Boolean               IsCANConnection;
    Boolean               SimulationTokenCreated;

} SystemConnection;

//////////////////////////////////////////////////////////////////////////////////////////////
//  Vessel Connection Routines
//////////////////////////////////////////////////////////////////////////////////////////////

void               InitialiseConnections( void );
int                ReestablishExistingConnection( void );
void               CloseConnections( void );
void               WaitForConnectionsToClose( void );
void               GetSerialisedActiveConnections( char * serialisedDataBuffer,
                                                   int    serialisedDataBufferCapacity );
void               GetActiveSimulatedConnections( char * dataBuffer,
                                                  int    bufferCapacity );
void               GetSerialisedConnection( char * sduIdentifier,
                                            char * serialisedDataBuffer,
                                            int    serialisedDataBufferCapacity );
SystemConnection * GetInactiveConnection( void );
SystemConnection * GetConnectionByWifiHandle( WifiConnectionHandle wifiConnection );
SystemConnection * GetConnectionByIdentifier( char * sduIdentifier );
SystemConnection * GetCANConnection( void );
Boolean            ConnectionIsNotActive( char * sduIdentifier );
void               ClearConnection( SystemConnection * connection );
void               ConnectionUp( SystemConnection * connection );
void               ConnectionDown( SystemConnection * connection );
void               ConnectionOpened( SystemConnection * connection );
void               ConnectionClosed( SystemConnection * connection );
void               ConnectionFailed( SystemConnection * connection );

#endif /* __SYSTEMCONNECTION_H__ */