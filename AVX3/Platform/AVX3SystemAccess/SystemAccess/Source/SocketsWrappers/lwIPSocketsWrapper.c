//////////////////////////////////////////////////////////////////////////////////////////////
///
/// System Access - lwIP Sockets Wrapper
///
/// This file implements the routines that wrap the lwIP socket functions.
///
/// @file   lwIPSocketsWrapper.c
/// @author PLJ
///

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header files
//
//#include "lwip\api.h"
//#include "lwip\sockets.h"
//#include "lwip\tcpip.h"

#include "SystemAccessLog/SystemAccessLog.h"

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

int lwIPSocketsInitialise( void )
{
    //const char * routineName = "lwIPSocketsInitialise";

    //sys_sem_t tcpIpStartSemaphore = sys_sem_new(0);
    //
    //tcpip_init(&sys_sem_signal, tcpIpStartSemaphore);
    
    //sys_sem_wait(tcpIpStartSemaphore);
    
    //LOG((routineName,"TCPIP INITIALISATION COMPLETE"));
    
    //sys_sem_free(tcpIpStartSemaphore);
    
    return 0;

} // WindowsSocketsInitialise

int lwIPSocketOpenUDP( void )
{
    return 0; //lwip_socket( AF_INET, SOCK_DGRAM, IPPROTO_UDP );

} // lwIPSocketOpenUDP


int lwIPSocketOpenTCP( void )
{
    return 0; // lwip_socket( AF_INET, SOCK_STREAM, IPPROTO_TCP );

} // lwIPSocketOpenTCP


int lwIPSocketClose( int socket )
{
    return 0; // lwip_close( socket );

} // lwIPSocketClose


int lwIPSocketConnect( int socket, int remoteIPAddress, int remoteTCPPort )
{
 //   struct sockaddr_in remoteAddress;

 //   memset(&remoteAddress, 0, sizeof(remoteAddress));

 //   remoteAddress.sin_len         = sizeof(remoteAddress);
    //remoteAddress.sin_family      = AF_INET;
    //remoteAddress.sin_addr.s_addr = (u32_t)remoteIPAddress;   
    //remoteAddress.sin_port        = (u16_t)htons( remoteTCPPort );

    return 0; // lwip_connect( socket, ( struct sockaddr * )&remoteAddress, sizeof( remoteAddress ) );

} // lwIPSocketConnect


int lwIPSocketBind( int socket, int localUDPPort )
{
 //   struct sockaddr_in localAddress;

 //   memset(&localAddress, 0, sizeof(localAddress));

    //localAddress.sin_len       = sizeof(localAddress);
    //localAddress.sin_family        = AF_INET;
    //localAddress.sin_addr.s_addr = (u32_t)INADDR_ANY;
    //localAddress.sin_port      = (u16_t)htons(localUDPPort);
    
    return 0; // lwip_bind( socket, ( struct sockaddr * )&localAddress, sizeof( localAddress ) );

} // lwIPSocketBind


int lwIPSocketSetTimeout( int socket, int timeout )
{
    return 0; // lwip_setsockopt( socket, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof( timeout ) );

} // lwIPSocketSetTimeout


int lwIPSocketSend( int socket, unsigned char * dataBuffer, int dataLength )
{
    return -1; // lwip_send( socket, dataBuffer, dataLength, 0 );

} // lwIPSocketSend


int lwIPSocketReceive( int socket, unsigned char * dataBuffer, int bufferCapacity )
{
    return -1; // lwip_recv( socket, dataBuffer, bufferCapacity, 0 );

} // lwIPSocketReceive


int lwIPSocketSendTo( int socket, unsigned char * dataBuffer, int dataLength, int remoteIPAddress, int remoteUDPPort )
{
 //     struct sockaddr_in remoteAddress;

 //   memset(&remoteAddress, 0, sizeof(remoteAddress));

    //remoteAddress.sin_len       = sizeof(remoteAddress);
    //remoteAddress.sin_family      = AF_INET;
    //remoteAddress.sin_addr.s_addr = (u32_t)(remoteIPAddress);
    //remoteAddress.sin_port        = (u16_t)htons(remoteUDPPort);

    return 0; // lwip_sendto( socket, dataBuffer, dataLength, 0, ( struct sockaddr * )&remoteAddress, sizeof( remoteAddress ) );

} // lwIPSocketSendTo


int lwIPSocketReceiveFrom( int socket, unsigned char * dataBuffer, int bufferCapacity, unsigned int * remoteIPAddress, int * remoteUDPPort )
{
    //struct sockaddr_in remoteAddress;
    //u32_t              remoteAddressLength = sizeof(remoteAddress);
    int                bytesReceived = 0;

 //   memset(&remoteAddress, 0, remoteAddressLength);
    //
 //   remoteAddress.sin_len    = remoteAddressLength;
    //remoteAddress.sin_family = AF_INET;

    //if ( (bytesReceived = lwip_recvfrom( socket, dataBuffer, bufferCapacity, 0, 
 //                                        (struct sockaddr *)&remoteAddress, &remoteAddressLength ) ) >= 0)
    //{
 //       *remoteIPAddress = remoteAddress.sin_addr.s_addr;
 //       *remoteUDPPort = htons(remoteAddress.sin_port);
 //   }
 //   else
 //   {
 //       *remoteIPAddress = 0;
 //       *remoteUDPPort = 0;
 //   }

    return bytesReceived;

} // lwIPSocketReceiveFrom


int lwIPSocketErrorNumber( void )
{
    return 0; // errno;

} // WindowsSocketErrorNumber