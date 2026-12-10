//////////////////////////////////////////////////////////////////////////////////////////////
///
/// System Access - Windows Sockets Wrapper
///
/// This file implements the routines that wrap the Windows socket functions.
///
/// @file   WindowsSocketsWrapper.c
/// @author PLJ
///

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header files
//
#include <winsock2.h>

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

int WindowsSocketsInitialise( void )
{
    WSADATA winsockVersion;

    return WSAStartup( MAKEWORD(2,2), &winsockVersion );

} // WindowsSocketsInitialise


int WindowsSocketOpenUDP( void )
{
    return socket( AF_INET, SOCK_DGRAM, IPPROTO_UDP );

} // WindowsSocketOpenUDP


int WindowsSocketOpenTCP( void )
{
    return socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

} // WindowsSocketOpenTCP


int WindowsSocketClose( int socket )
{
    return closesocket( socket );

} // WindowsSocketClose


int WindowsSocketConnect( int socket, int remoteIPAddress, int remoteTCPPort )
{

    struct sockaddr_in remoteAddress;

    memset(&remoteAddress, 0, sizeof(remoteAddress));

    remoteAddress.sin_family      = AF_INET;
    remoteAddress.sin_addr.s_addr = (ULONG)remoteIPAddress; //inet_addr("10.11.12.1") set in LinkManagement.c
    remoteAddress.sin_port        = (USHORT)htons( remoteTCPPort );

    return connect( socket, (struct sockaddr *)&remoteAddress, sizeof(remoteAddress) );

} // WindowsSocketConnect


int WindowsSocketBind( int socket, int localUDPPort )
{
    struct sockaddr_in localAddress;

    memset(&localAddress, 0, sizeof(localAddress));

    localAddress.sin_family      = AF_INET;
    localAddress.sin_addr.s_addr = INADDR_ANY;
    localAddress.sin_port        = (USHORT)htons(localUDPPort);

    return bind( socket, (struct sockaddr *)&localAddress, sizeof(localAddress) );

} // WindowsSocketBind


int WindowsSocketSetTimeout( int socket, int timeout )
{
    return setsockopt( socket, SOL_SOCKET, SO_RCVTIMEO, (char *)&timeout, sizeof(timeout) );

} // WindowsSocketSetTimeout


int WindowsSocketSend( int socket, unsigned char * dataBuffer, int dataLength )
{
    return send( socket, (char *)dataBuffer, dataLength, 0);

} // WindowsSocketSend


int WindowsSocketReceive( int socket, unsigned char * dataBuffer, int bufferCapacity )
{
    return recv(socket, (char *)dataBuffer, bufferCapacity, 0);

} // WindowsSocketReceive


int WindowsSocketSendTo( int socket, unsigned char * dataBuffer, int dataLength, int remoteIPAddress, int remoteUDPPort )
{
    struct sockaddr_in remoteAddress;
    int                bytesSent = 0;

    memset(&remoteAddress, 0, sizeof(remoteAddress));

    remoteAddress.sin_family      = AF_INET;
    remoteAddress.sin_addr.s_addr = (ULONG)remoteIPAddress; //inet_addr("127.0.0.1") set in LinkManagement.c
    remoteAddress.sin_port        = (USHORT)htons(remoteUDPPort);

    return sendto( socket, (char *)dataBuffer, dataLength, 0, (struct sockaddr *)&remoteAddress, sizeof(remoteAddress) );

} // WindowsSocketSendTo


int WindowsSocketReceiveFrom( int socket, unsigned char * dataBuffer, int bufferCapacity, unsigned int * remoteIPAddress, int * remoteUDPPort )
{
    struct sockaddr_in remoteAddress;
    int                remoteAddressLength;
    int                bytesReceived = 0;

    remoteAddressLength = sizeof(remoteAddress);

    memset(&remoteAddress, 0, remoteAddressLength);

    remoteAddress.sin_family = AF_INET;

    if ( (bytesReceived = recvfrom( socket, (char *)dataBuffer, bufferCapacity, 0,
                                    (struct sockaddr *)&remoteAddress, &remoteAddressLength )) >= 0)
    {
        *remoteIPAddress = remoteAddress.sin_addr.s_addr;
        *remoteUDPPort = (int)htons(remoteAddress.sin_port);
    }
    else
    {
        *remoteIPAddress = 0;
        *remoteUDPPort = 0;
    }

    return bytesReceived;

} // WindowsSocketReceiveFrom


int WindowsSocketErrorNumber( void )
{
    return (int)GetLastError();

} // WindowsSocketErrorNumber