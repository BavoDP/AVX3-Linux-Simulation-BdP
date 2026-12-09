//////////////////////////////////////////////////////////////////////////////////////////////
///
/// System Access - Sockets Wrapper
///
/// This file defines the routines that wrap the lwIP and Windows socket functions so that
/// the correct function can be called depending on the system access mode - lwIP for Normal
/// and Windows for Simulation.
///
/// @file   SocketsWrapper.h
///

#ifndef __SOCKETSWRAPPER_H__
#define __SOCKETSWRAPPER_H__

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header dependencies
//////////////////////////////////////////////////////////////////////////////////////////////
#include <Windows.h>

//////////////////////////////////////////////////////////////////////////////////////////////
// Macro Definitions
//////////////////////////////////////////////////////////////////////////////////////////////

#define INVALID_UDP_SOCKET           -1
#define INVALID_UDP_PORT             -1

//////////////////////////////////////////////////////////////////////////////////////////////
//  Socket Routines
//////////////////////////////////////////////////////////////////////////////////////////////

int SocketsInitialise( void );
BOOL SocketsInitialised( void );
int SocketOpenUDP( void );
int SocketOpenTCP( void );
int SocketClose( int socket );
int SocketConnect( int socket, int remoteIPAddress, int remoteTCPPort );
int SocketBind( int socket, int localUDPPort );
int SocketSetTimeout( int socket, int timeout );
int SocketSend( int socket, unsigned char * dataBuffer, int dataLength );
int SocketReceive( int socket, unsigned char * dataBuffer, int bufferCapacity );
int SocketSendTo( int socket, unsigned char * dataBuffer, int dataLength, int remoteIPAddress, int remoteUDPPort );
int SocketReceiveFrom( int socket, unsigned char * dataBuffer, int bufferCapacity, unsigned int * remoteIPAddress, int * remoteUDPPort );
int SocketErrorNumber( void );

#endif /* __SOCKETSWRAPPER_H__ */