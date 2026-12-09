//////////////////////////////////////////////////////////////////////////////////////////////
///
/// System Access - Sockets Wrapper
///
/// This file implements the routines that wrap the lwIP and Windows socket functions so that
/// the correct function can be called depending on the system access mode - lwIP for Normal
/// and Windows for Simulation.
///
/// @file   SocketsWrapper.c
///

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header files
//
#include "Simulation/Simulation.h"
#include "WindowsSocketsWrapper.h"
#include "lwIPSocketsWrapper.h"
#include "SocketsWrapper.h"

//////////////////////////////////////////////////////////////////////////////////////////////
// Macro Definitions
//
#ifndef SOCKET_ERROR
#define SOCKET_ERROR -1
#endif

#define NOT_INITIALISED 10093

//////////////////////////////////////////////////////////////////////////////////////////////
// Type Definitions
//

//////////////////////////////////////////////////////////////////////////////////////////////
// Private Routine Declarations
//

//////////////////////////////////////////////////////////////////////////////////////////////
// Private Data
//
static int _socketsInitialiseErrorCode = -1;

//////////////////////////////////////////////////////////////////////////////////////////////
//  Public Routines
//////////////////////////////////////////////////////////////////////////////////////////////

int SocketsInitialise( void )
{
    _socketsInitialiseErrorCode = WindowsSocketsInitialise();
    // PENDING - we may want to move back to using lwIP in release 2
    //if ( InSimulationMode() )
    //{
    //    _socketsInitialiseErrorCode = WindowsSocketsInitialise();
    //}
    //else
    //{
    //    _socketsInitialiseErrorCode = lwIPSocketsInitialise();
    //}

    return _socketsInitialiseErrorCode;

} // SocketsInitialise


BOOL SocketsInitialised( void )
{
    return ( _socketsInitialiseErrorCode == 0 );

} // SocketsInitialise


int SocketOpenUDP( void )
{
    if ( _socketsInitialiseErrorCode == 0 )
    {
        return WindowsSocketOpenUDP();
        // PENDING - we may want to move back to using lwIP in release 2
        //if ( InSimulationMode() )
        //{
        //    return WindowsSocketOpenUDP();
        //}
        //else
        //{
        //    return lwIPSocketOpenUDP();
        //}
    }
    else
    {
        return SOCKET_ERROR;
    }

} // SocketOpenUDP


int SocketOpenTCP( void )
{
    if ( _socketsInitialiseErrorCode == 0 )
    {
        return WindowsSocketOpenTCP();
        // PENDING - we may want to move back to using lwIP in release 2
        //if ( InSimulationMode() )
        //{
        //    return WindowsSocketOpenTCP();
        //}
        //else
        //{
        //    return lwIPSocketOpenTCP();
        //}
    }
    else
    {
        return SOCKET_ERROR;
    }

} // SocketOpenTCP


int SocketClose( int socket )
{
    if ( _socketsInitialiseErrorCode == 0 )
    {
        return WindowsSocketClose( socket );
        // PENDING - we may want to move back to using lwIP in release 2
        //if ( InSimulationMode() )
        //{
        //    return WindowsSocketClose( socket );
        //}
        //else
        //{
        //    return lwIPSocketClose( socket );
        //}
    }
    else
    {
        return SOCKET_ERROR;
    }

} // SocketClose


int SocketConnect( int socket, int remoteIPAddress, int remoteTCPPort )
{
    if ( _socketsInitialiseErrorCode == 0 )
    {
        return WindowsSocketConnect( socket, remoteIPAddress, remoteTCPPort );
        // PENDING - we may want to move back to using lwIP in release 2
        //if ( InSimulationMode() )
        //{
        //    return WindowsSocketConnect( socket, remoteIPAddress, remoteTCPPort );
        //}
        //else
        //{
        //    return lwIPSocketConnect( socket, remoteIPAddress, remoteTCPPort );
        //}
    }
    else
    {
        return SOCKET_ERROR;
    }

} // SocketConnect


int SocketBind( int socket, int localUDPPort )
{
    if ( _socketsInitialiseErrorCode == 0 )
    {
        return WindowsSocketBind( socket, localUDPPort );
        // PENDING - we may want to move back to using lwIP in release 2
        //if ( InSimulationMode() )
        //{
        //    return WindowsSocketBind( socket, localUDPPort );
        //}
        //else
        //{
        //    return lwIPSocketBind( socket, localUDPPort );
        //}
    }
    else
    {
        return SOCKET_ERROR;
    }

} // SocketBind


int SocketSetTimeout( int socket, int timeout )
{
    if ( _socketsInitialiseErrorCode == 0 )
    {
        return WindowsSocketSetTimeout( socket, timeout );
        // PENDING - we may want to move back to using lwIP in release 2
        //if ( InSimulationMode() )
        //{
        //    return WindowsSocketSetTimeout( socket, timeout );
        //}
        //else
        //{
        //    return lwIPSocketSetTimeout( socket, timeout );
        //}
    }
    else
    {
        return SOCKET_ERROR;
    }

} // SocketSetTimeout


int SocketSend( int socket, unsigned char * dataBuffer, int dataLength )
{
    if ( _socketsInitialiseErrorCode == 0 )
    {
        return WindowsSocketSend( socket, dataBuffer, dataLength );
        // PENDING - we may want to move back to using lwIP in release 2
        //if ( InSimulationMode() )
        //{
        //    return WindowsSocketSend( socket, dataBuffer, dataLength );
        //}
        //else
        //{
        //    return lwIPSocketSend( socket, dataBuffer, dataLength );
        //}
    }
    else
    {
        return SOCKET_ERROR;
    }

} // SocketSend


int SocketReceive( int socket, unsigned char * dataBuffer, int bufferCapacity )
{
    if ( _socketsInitialiseErrorCode == 0 )
    {
        return WindowsSocketReceive( socket, dataBuffer, bufferCapacity );
        // PENDING - we may want to move back to using lwIP in release 2
        //if ( InSimulationMode() )
        //{
        //    return WindowsSocketReceive( socket, dataBuffer, bufferCapacity );
        //}
        //else
        //{
        //    return lwIPSocketReceive( socket, dataBuffer, bufferCapacity );
        //}
    }
    else
    {
        return SOCKET_ERROR;
    }

} // SocketReceive


int SocketSendTo( int socket, unsigned char * dataBuffer, int dataLength, int remoteIPAddress, int remoteUDPPort )
{
    if ( _socketsInitialiseErrorCode == 0 )
    {
        return WindowsSocketSendTo( socket, dataBuffer, dataLength, remoteIPAddress, remoteUDPPort );
        // PENDING - we may want to move back to using lwIP in release 2
        //if ( InSimulationMode() )
        //{
        //    return WindowsSocketSendTo( socket, dataBuffer, dataLength, remoteIPAddress, remoteUDPPort );
        //}
        //else
        //{
        //    return lwIPSocketSendTo( socket, dataBuffer, dataLength, remoteIPAddress, remoteUDPPort );
        //}
    }
    else
    {
        return SOCKET_ERROR;
    }

} // SocketSendTo


int SocketReceiveFrom( int socket, unsigned char * dataBuffer, int bufferCapacity, unsigned int * remoteIPAddress, int * remoteUDPPort )
{
    if ( _socketsInitialiseErrorCode == 0 )
    {
        return WindowsSocketReceiveFrom( socket, dataBuffer, bufferCapacity, remoteIPAddress, remoteUDPPort );
        // PENDING - we may want to move back to using lwIP in release 2
        //if ( InSimulationMode() )
        //{
        //    return WindowsSocketReceiveFrom( socket, dataBuffer, bufferCapacity, remoteIPAddress, remoteUDPPort );
        //}
        //else
        //{
        //    return lwIPSocketReceiveFrom( socket, dataBuffer, bufferCapacity, remoteIPAddress, remoteUDPPort );
        //}
    }
    else
    {
        return SOCKET_ERROR;
    }

} // SocketReceiveFrom


int SocketErrorNumber( void )
{
    if ( _socketsInitialiseErrorCode == 0 )
    {
        return WindowsSocketErrorNumber();
        // PENDING - we may want to move back to using lwIP in release 2
        //if ( InSimulationMode() )
        //{
        //    return WindowsSocketErrorNumber();
        //}
        //else
        //{
        //    return lwIPSocketErrorNumber();
        //}
    }
    else
    {
        return NOT_INITIALISED;
    }

} // SocketErrorNumber