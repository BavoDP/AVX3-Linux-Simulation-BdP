//////////////////////////////////////////////////////////////////////////////////////////////
///
/// System Access - CAN Tunnel
///
/// This file implements the routines that implement a CAN tunnel to an SDU.
///
/// @file   CANTunnel.c
///

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header files
//
#include <Windows.h>

#include "SocketsWrappers/SocketsWrapper.h"
#include "SystemAccessPointService/SystemConnection.h"
#include "SystemAccessLog/SystemAccessLog.h"
#include "CANTunnel.h"

//////////////////////////////////////////////////////////////////////////////////////////////
// Macro Definitions
//
#define CAN_TUNNEL_0_LOCAL_UDP_PORT  47658
#define CAN_TUNNEL_1_LOCAL_UDP_PORT  47659

#define CAN_TUNNEL_COUNT             2

//////////////////////////////////////////////////////////////////////////////////////////////
// Type Definitions
//
typedef struct
{
    BOOL initialised;
    int  localSocket;
    int  remoteUDPPort;

} CANTunnel;

//////////////////////////////////////////////////////////////////////////////////////////////
// Private Routine Declarations
//
void InitialiseCANTunnels();
int OpenCANTunnelSocket( int localUDPPort );

//////////////////////////////////////////////////////////////////////////////////////////////
// Private Data
//
static CANTunnel _tunnels[CAN_TUNNEL_COUNT];

//////////////////////////////////////////////////////////////////////////////////////////////
//  Public Routines
//////////////////////////////////////////////////////////////////////////////////////////////

void CANTunnelInitialise()
{
    const char * routineName = "CANTunnelInitialise";

    if ( SocketsInitialised() )
    {
        _tunnels[0].localSocket = INVALID_UDP_SOCKET;
        _tunnels[0].remoteUDPPort = INVALID_UDP_PORT;
        _tunnels[0].initialised = TRUE;

        _tunnels[1].localSocket = INVALID_UDP_SOCKET;
        _tunnels[1].remoteUDPPort = INVALID_UDP_PORT;
        _tunnels[1].initialised = TRUE;

        LOG( (routineName, "CAN tunnel initialisation successful.") );
    }
    else
    {
        LOG( (routineName, "CAN tunnel initialisation failed.") );
    }

} // CANTunnelInitialise


/// CANTunnelSend
///
int CANTunnelSend( int             instance,
                   unsigned char * dataBuffer,
                   int             dataLength )
{
    const char *       routineName = "CANTunnelSend";
    int                bytesSent = 0;
    SystemConnection * connection = GetCANConnection();

    if ( connection == NULL )
    {
        return 0;
    }

    if ( connection->State != LinkEstablished )
    {
        return 0;
    }

    if ( _tunnels[instance].initialised )
    {
        if ( ( _tunnels[instance].localSocket != INVALID_UDP_SOCKET ) &&
             ( _tunnels[instance].remoteUDPPort != INVALID_UDP_PORT ) )
        {
            if ( ( bytesSent = SocketSendTo( _tunnels[instance].localSocket, dataBuffer, dataLength,
                                             connection->RemoteIPAddress, _tunnels[instance].remoteUDPPort ) ) < 0 )
            {
                LOG( (routineName, "ERROR (%d): Send failure.", SocketErrorNumber()) );
            }
            else
            {
                //LOG( (routineName, "Bytes sent = %d\r\n", bytesSent) );
            }
        }
    }
    return bytesSent;

} // CANTunnelSend


/// CANTunnelReceive
///
int CANTunnelReceive( int             instance,
                      unsigned char * dataBuffer,
                      int             bufferCapacity )
{
    const char *       routineName = "CANTunnelReceive";
    int                bytesReceived = 0;
    unsigned int       remoteIPAddress = 1;
    SystemConnection * connection = GetCANConnection();

    if ( connection == NULL )
    {
        return 0;
    }

    if ( connection->State != LinkEstablished )
    {
        return 0;
    }

    //LOG( (routineName, "CAN connection remote IP address: %d.", connection->remoteIPAddress) );

    if ( _tunnels[instance].initialised )
    {
        if ( _tunnels[instance].localSocket == INVALID_UDP_SOCKET )
        {
            LOG( (routineName, "Opening socket for CAN tunnel %d.", instance) );

            _tunnels[instance].localSocket = OpenCANTunnelSocket( CAN_TUNNEL_0_LOCAL_UDP_PORT + instance );
        }

        if ( _tunnels[instance].localSocket != INVALID_UDP_SOCKET )
        {
            if ( ( bytesReceived = SocketReceiveFrom( _tunnels[instance].localSocket, dataBuffer, bufferCapacity,
                                                      &remoteIPAddress, &( _tunnels[instance].remoteUDPPort ) ) ) < 0 )
            {
                LOG( (routineName, "ERROR (%d): Receive failure for tunnel %d", SocketErrorNumber(), instance) );
            }
            else
            {
                if ( remoteIPAddress != connection->RemoteIPAddress )
                {
                    LOG( (routineName, "ERROR (%d): CAN data received over non-CAN connection.", 9999) );
                    LOG( (routineName, "Bytes received = %d\r\n", bytesReceived) );

                    bytesReceived = 0;
                }
            }
        }
    }

    return bytesReceived;

} // CANTunnelReceive


/// ResetCANTunnels
///
/// This will reset the tunnel fields and close the socket. This must be done when a
/// vessel connection goes down.
///
void ResetCANTunnels( void )
{
    const char * routineName = "ResetCANTunnels";

    if ( _tunnels[0].localSocket != INVALID_UDP_SOCKET )
    {
        LOG( (routineName, "Closing socket for CAN tunnel 0.") );

        SocketClose( _tunnels[0].localSocket );

        _tunnels[0].localSocket = INVALID_UDP_SOCKET;
        _tunnels[0].remoteUDPPort = INVALID_UDP_PORT;
    }

    if ( _tunnels[1].localSocket != INVALID_UDP_SOCKET )
    {
        LOG( (routineName, "Closing socket for CAN tunnel 1.") );

        SocketClose( _tunnels[1].localSocket );

        _tunnels[1].localSocket = INVALID_UDP_SOCKET;
        _tunnels[1].remoteUDPPort = INVALID_UDP_PORT;
    }

} // ResetCANTunnels


static int OpenCANTunnelSocket( int localUDPPort )
{
    const char * routineName = "OpenCANTunnelSocket";
    int          localSocket = INVALID_UDP_SOCKET;

    if ( ( localSocket = SocketOpenUDP() ) < 0)
    {
        LOG( (routineName, "ERROR (%d): Unable to open socket.", SocketErrorNumber()) );
    }
    else
    {
        SocketSetTimeout( localSocket, 20000 ); // 20 seconds

        // Bind local socket to a local UDP port - data can be recieved from any IP address
        // as long as it has been sent to the local UDP port.

        if ( SocketBind( localSocket, localUDPPort ) < 0)
        {
            LOG( (routineName, "ERROR (%d): Unable to bind INADDR_ANY address to socket.", SocketErrorNumber()) );

            SocketClose( localSocket );

            localSocket = INVALID_UDP_SOCKET;
        }
        else
        {
            LOG( (routineName, "Successfully opened socket for UDP port %d.", localUDPPort) );
        }
    }

    return localSocket;

} // OpenCANTunnelSocket

