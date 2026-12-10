//////////////////////////////////////////////////////////////////////////////////////////////
///
/// System Access - Windows Sockets Wrapper
///
/// This file defines the routines that wrap the Windows socket functions.
///
/// @file   WindowsSocketsWrapper.h
///

#ifndef __WINDOWSSOCKETSWRAPPER_H__
#define __WINDOWSSOCKETSWRAPPER_H__

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header dependencies
//////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////
//  Windows Socket Routines
//////////////////////////////////////////////////////////////////////////////////////////////

int WindowsSocketsInitialise( void );
int WindowsSocketOpenUDP( void );
int WindowsSocketOpenTCP( void );
int WindowsSocketClose( int socket );
int WindowsSocketConnect( int socket, int remoteIPAddress, int remoteTCPPort );
int WindowsSocketBind( int socket, int localUDPPort );
int WindowsSocketSetTimeout( int socket, int timeout );
int WindowsSocketSend( int socket, unsigned char * dataBuffer, int dataLength );
int WindowsSocketReceive( int socket, unsigned char * dataBuffer, int bufferCapacity );
int WindowsSocketSendTo( int socket, unsigned char * dataBuffer, int dataLength, int remoteIPAddress, int remoteUDPPort );
int WindowsSocketReceiveFrom( int socket, unsigned char * dataBuffer, int bufferCapacity, unsigned int * remoteIPAddress, int * remoteUDPPort );
int WindowsSocketErrorNumber( void );

#endif /* __WINDOWSSOCKETSWRAPPER_H__ */