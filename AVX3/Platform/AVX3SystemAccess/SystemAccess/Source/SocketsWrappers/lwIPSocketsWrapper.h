//////////////////////////////////////////////////////////////////////////////////////////////
///
/// System Access - lwIP Sockets Wrapper
///
/// This file defines the routines that wrap the lwIP socket functions.
///
/// @file   lwIPSocketsWrapper.h
///

#ifndef __LWIPSOCKETSWRAPPER_H__
#define __LWIPSOCKETSWRAPPER_H__

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header dependencies
//////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////
//  lwIP Socket Routines
//////////////////////////////////////////////////////////////////////////////////////////////

int lwIPSocketsInitialise( void );
int lwIPSocketOpenUDP( void );
int lwIPSocketOpenTCP( void );
int lwIPSocketClose( int socket );
int lwIPSocketConnect( int socket, int remoteIPAddress, int remoteTCPPort );
int lwIPSocketBind( int socket, int localUDPPort );
int lwIPSocketSetTimeout( int socket, int timeout );
int lwIPSocketSend( int socket, unsigned char * dataBuffer, int dataLength );
int lwIPSocketReceive( int socket, unsigned char * dataBuffer, int bufferCapacity );
int lwIPSocketSendTo( int socket, unsigned char * dataBuffer, int dataLength, int remoteIPAddress, int remoteUDPPort );
int lwIPSocketReceiveFrom( int socket, unsigned char * dataBuffer, int bufferCapacity, unsigned int * remoteIPAddress, int * remoteUDPPort );
int lwIPSocketErrorNumber( void );

#endif /* __LWIPSOCKETSWRAPPER_H__ */