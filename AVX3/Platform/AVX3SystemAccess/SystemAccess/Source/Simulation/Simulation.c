//////////////////////////////////////////////////////////////////////////////////////////////
///
/// System Access - Simulation
///
/// This file implements the routines that allow access to an AVX vessel simulation running
/// on the local PC.
///
/// @file   Simulation.c
///

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header files
//
#include <stdio.h>
#include <stdlib.h>
#include <Windows.h>
#include <Shlwapi.h>

#include "WifiConnection/WifiConnectionAPI.h"

#include "SystemAccess/SystemAccessAdminServiceAPI.h"
#include "SystemAccessLog/SystemAccessLog.h"
#include "SystemAccessPointService/SystemConnection.h"
#include "SystemAccessPointService/ConnectionStateMachine.h"
#include "Simulation.h"

//////////////////////////////////////////////////////////////////////////////////////////////
// Macro Definitions
//
#define MAXIMUM_PATH_LENGTH        200
#define ACTIVE_CONNECTION_CAPACITY 1220

//////////////////////////////////////////////////////////////////////////////////////////////
// Type Definitions
//

//////////////////////////////////////////////////////////////////////////////////////////////
// Private Routine Declarations
//
void AcceptSimulatedConnections( void );
BOOL AcceptSimulatedConnection( void );
BOOL SimulationIsRunning( void );
void DetectLostConnections( void );
BOOL ConnectionTokenMissing( char * sduIdentifier );
BOOL DetectLostConnection( char * dataBuffer, int bufferCapacity );

//////////////////////////////////////////////////////////////////////////////////////////////
// Private Data
//
static const char * _connectionTokenPath = "C:\\projects\\";

static BOOL    _inSimulationMode = FALSE;
static HANDLE _connectionAcceptThread;
static HANDLE _lostConnectionDetectThread;
static BOOL   _keepListening;

//////////////////////////////////////////////////////////////////////////////////////////////
//  Public Routines
//////////////////////////////////////////////////////////////////////////////////////////////

void SetSystemAccessMode( SystemAccessMode mode )
{
    _inSimulationMode = (mode == Simulation);
}

/// SimulationStartListening
///
void SimulationStartListening()
{
    DWORD  threadId1;
    DWORD  threadId2;
    void * arg = NULL;

    _connectionAcceptThread = CreateThread(0, 0, (LPTHREAD_START_ROUTINE)AcceptSimulatedConnections, arg, 0, &threadId1);
    _lostConnectionDetectThread = CreateThread(0, 0, (LPTHREAD_START_ROUTINE)DetectLostConnections, arg, 0, &threadId2);

} // SimulationStartListening


/// SimulationStopListening
///
void SimulationStopListening( void )
{
    _keepListening = FALSE;

} // SimulationStopListening


/// InSimulationMode
///
BOOL InSimulationMode( void )
{
    return _inSimulationMode;

} // InSimulationMode


/// CreateConnectionToken
///
void CreateConnectionToken( char * sduIdentifier )
{
    wchar_t     pathAndFileName[MAXIMUM_PATH_LENGTH];
    HANDLE      fileHandle;
    OVERLAPPED  overlapParameters;

    swprintf( pathAndFileName, MAXIMUM_PATH_LENGTH, L"%Sconnection_%S.txt", _connectionTokenPath, sduIdentifier );

    if ( (fileHandle = CreateFile( pathAndFileName, 
                                   GENERIC_WRITE, FILE_SHARE_READ, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, 
                                   &overlapParameters)) != INVALID_HANDLE_VALUE )
    {
        CloseHandle( fileHandle );
    }

} // CreateConnectionToken


/// AcceptSimulatedConnections
///
static void AcceptSimulatedConnections( void )
{
    const char *       routineName = "AcceptSimulatedConnections";
    SystemConnection * connection = NULL;

    LOG( (routineName, "Waiting for incoming connections...") );

    _keepListening = TRUE;

    while ( _keepListening == TRUE )
    {
        if ( AcceptSimulatedConnection() )
        {
            LOG( (routineName, "Incoming connection accepted.") );

            connection = GetInactiveConnection();

            connection->WifiConnection = (WifiConnectionHandle)1;
    
            Sleep( 1000 );

            TriggerConnectionEvent( connection, WifiConnectedEvent );
        }
        else
        {
            _keepListening = FALSE;
        }
    }

    _connectionAcceptThread = NULL;

    LOG( (routineName, "Exiting from AcceptSimulatedConnections thread.") );

} // AcceptIncomingConnections


void Wait( int delay )
{
    Sleep( delay );
}

static BOOL AcceptSimulatedConnection( void )
{
    wchar_t pathAndFileNameWide[MAXIMUM_PATH_LENGTH];
    char    pathAndFileName[MAXIMUM_PATH_LENGTH];
    BOOL    done = FALSE;

    swprintf( pathAndFileNameWide, MAXIMUM_PATH_LENGTH, L"%SConnectionUpToken.txt", _connectionTokenPath );
    sprintf_s( pathAndFileName, MAXIMUM_PATH_LENGTH, "%sConnectionUpToken.txt", _connectionTokenPath );

    LPCWSTR ppathAndFileNameWide = pathAndFileNameWide;
    char *  ppathAndFileName = pathAndFileName;

    while ( !done )
    {
        if ( PathFileExists( ppathAndFileNameWide ) )
        {
            remove( ppathAndFileName );

            done = TRUE;
        }
        else
        {
            Sleep(2000);
        }
    }

    return TRUE;

} // AcceptSimulatedConnection


static BOOL SimulationIsRunning( void )
{
    return FALSE;

} // SimulationIsRunning


/// DetectLostConnections
///
static void DetectLostConnections( void )
{
    const char *       routineName = "DetectLostConnections";
    char               activeSimulatedConnections[ACTIVE_CONNECTION_CAPACITY];
    char *             token = NULL;
    char *             nextToken = NULL;
    char               sduIdentifier[IDENTIFIER_CAPACITY];
    SystemConnection * connection = NULL;
    int len;

    LOG( (routineName, "Waiting for lost connections...") );

    _keepListening = TRUE;

    while ( _keepListening == TRUE )
    {
        GetActiveSimulatedConnections( activeSimulatedConnections, sizeof(activeSimulatedConnections) );

        token = strtok_s( activeSimulatedConnections, ",", &nextToken );

        while ( token != NULL )
        {
            sprintf_s( sduIdentifier, sizeof( sduIdentifier ), "%s", token );
            len = strlen( sduIdentifier );
            if ( ConnectionTokenMissing( sduIdentifier ) )
            {
                LOG( ( routineName, "Lost connection detected: %s", sduIdentifier ) );

                connection = GetConnectionByIdentifier( sduIdentifier );

                if ( connection != NULL )
                {
                    TriggerConnectionEvent( connection, WifiFailedEvent );
                    Sleep(2000);
                    TriggerConnectionEvent( connection, LinkDownEvent );
                }
            }
            
            token = strtok_s( NULL, ",", &nextToken );
        }

        Sleep(2000);
    }

    _lostConnectionDetectThread = NULL;

    LOG( (routineName, "Exiting from DetectLostConnections thread.") );

} // DetectLostConnections


static BOOL ConnectionTokenMissing( char * sduIdentifier )
{
    wchar_t pathAndFileName[MAXIMUM_PATH_LENGTH];
    DWORD errorCode;

    swprintf( pathAndFileName, MAXIMUM_PATH_LENGTH, L"%Sconnection_%S.txt", _connectionTokenPath, sduIdentifier );

    if ( PathFileExists( pathAndFileName ) )
    {
        return FALSE;
    }
    else
    {
        errorCode = GetLastError();

        return TRUE;
    }

} // ConnectionTokenExists