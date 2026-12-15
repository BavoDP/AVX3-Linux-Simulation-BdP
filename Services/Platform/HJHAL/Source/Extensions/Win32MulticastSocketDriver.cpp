/// Win32 Implementation of a Multicast Socket.
/// Hardcoded to be UDP for now as that's the most useful thing in this environment.
///

// Includes
#include "HJHAL/Extensions/Win32MulticastSocketDriver.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HJDataUtilities/Packer.h"
#include "HJDataUtilities/Unpacker.h"

#pragma comment(lib, "Ws2_32.lib")

using namespace HamJet::Drivers;
using namespace HamJet::Data::Utilities;

// Types

// Class Implementation
Win32MulticastSocketDriver::Win32MulticastSocketDriver( uint16_t port )
    : Win32SocketDriver( port )
{
    // It's important to set 're-use address' socket option, so that other processes can open this socket too,
    // and we get the 'bus' behaviour we need for emulating CAN
    int reuse = 1;
    if ( setsockopt( _socket, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char*>( &reuse ), sizeof( reuse ) ) < 0 )
    {
        HamJet::RTE::Diagnostics::Trace::WriteLine( "Winsock setsockopt error on port=%d! error=%d\n", port, WSAGetLastError() );
        closesocket( _socket );
        _socket = INVALID_SOCKET;
        return;
    }

    // Enable non-blocking socket
    u_long mode = 1;
    ioctlsocket( _socket, FIONBIO, &mode );

    // Bind for receive
    sockaddr_in addr = { AF_INET };
    addr.sin_addr.s_addr = htonl( 0x7F000001 );
    addr.sin_port = htons( port );
    if ( bind( _socket, reinterpret_cast<sockaddr*>( &addr ), sizeof( addr ) ) == SOCKET_ERROR )
    {
        HamJet::RTE::Diagnostics::Trace::WriteLine( "Winsock bind failed!" );
        closesocket( _socket );
        _socket = INVALID_SOCKET;
        return;
    }

    // Setup our send address 127.255.255.255 is the localhost broadcast address
    _addrSend = { AF_INET };
    _addrSend.sin_addr.s_addr = htonl( 0x7FFFFFFF );
    _addrSend.sin_port = htons( port );
}
