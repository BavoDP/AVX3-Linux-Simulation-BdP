/// Linux Implementation of a Multicast Socket.
/// Hardcoded to be UDP for now as that's the most useful thing in this environment.
///

// Includes
#include "HJHAL/Extensions/LinuxMulticastSocketDriver.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Extensions/Comms/LinuxPipe.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HJDataUtilities/Packer.h"
#include "HJDataUtilities/Unpacker.h"

#include <arpa/inet.h>
#include <errno.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <unistd.h>

using namespace HamJet::Drivers;
using namespace HamJet::Data::Utilities;

uint32_t LinuxMulticastSocketDriver::_socketIndex = 0;

// Class Implementation
LinuxMulticastSocketDriver::LinuxMulticastSocketDriver( uint16_t port )
    : _socket( -1 ),
    _addrSend(),
    _uniqueID( 0 )
{
    int fd = socket( AF_INET, SOCK_DGRAM | SOCK_NONBLOCK | SOCK_CLOEXEC, 0 );
    if ( fd < 0 )
    {
        HamJet::RTE::Diagnostics::Trace::WriteLine( "Socket error creating socket, port=%d error=%d\n", port, errno );
        return;
    }

    // It's important to set 're-use address' socket option, so that other processes can open this socket too,
    // and we get the 'bus' behaviour we need for emulating CAN
    int enable = 1;
    if ( setsockopt( fd, SOL_SOCKET, SO_REUSEADDR, &enable, sizeof( enable ) ) < 0 ||
         setsockopt( fd, SOL_SOCKET, SO_BROADCAST, &enable, sizeof( enable ) ) < 0 )
    {
        HamJet::RTE::Diagnostics::Trace::WriteLine( "Socket setsockopt error on port=%d! error=%d\n", port, errno );
        close( fd );
        return;
    }

    // Bind for receive. Unlike Windows, a Linux socket bound to 127.0.0.1 never sees datagrams
    // sent to the loopback broadcast address, so bind to all interfaces.
    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl( INADDR_ANY );
    addr.sin_port = htons( port );
    if ( bind( fd, reinterpret_cast<sockaddr*>( &addr ), sizeof( addr ) ) < 0 )
    {
        HamJet::RTE::Diagnostics::Trace::WriteLine( "Socket bind failed on port=%d! error=%d\n", port, errno );
        close( fd );
        return;
    }

    _socket = fd;

    // Setup our send address 127.255.255.255 is the localhost broadcast address
    _addrSend.sin_family = AF_INET;
    _addrSend.sin_addr.s_addr = htonl( 0x7FFFFFFF );
    _addrSend.sin_port = htons( port );

    // Ticket #7786. To support NodeApp with multiple CAN on the same UDP port, the message header is
    // the uniqueID rather than just the process ID.
    _uniqueID = ( static_cast<uint32_t>( getpid() ) << 4 ) | ( _socketIndex++ & _SocketIndexMask );

    HamJet::RTE::Diagnostics::Trace::WriteLine( "Socket initialised!, port=%d, uniqueID: %u, ", port, _uniqueID );

    // must not be more that 15.
    _DEBUG_ASSERT_( ( _socketIndex & ~_SocketIndexMask ) == 0 );
}

LinuxMulticastSocketDriver::~LinuxMulticastSocketDriver()
{
    if ( _socket != -1 )
    {
        close( _socket );
        _socket = -1;
    }
}

void LinuxMulticastSocketDriver::Send( uint8_t* pbuffer, uint32_t bufferSize, ISendProcessFunctor& process )
{
    if ( _socket == -1 )
    {
        return;
    }

    _DEBUG_ASSERT_( bufferSize >= _HeaderSize );
    Packer packer( pbuffer, bufferSize );
    packer.Add( _uniqueID, _HeaderSize * 8 );
    // Run the process functor starting after the header and allowing it to use the rest of the buffer:
    uint32_t count = process( &( pbuffer[_HeaderSize] ), bufferSize - _HeaderSize );

    // Send It
    ssize_t sent = sendto( _socket, pbuffer, count + _HeaderSize, 0,
                           reinterpret_cast<const sockaddr*>( &_addrSend ), sizeof( _addrSend ) );
    if ( sent >= 0 && HamJet::RTE::Comms::Pipe::VerboseMessages )
    {
        HamJet::RTE::Comms::LogMessage( "TX", "UDP", pbuffer + _HeaderSize, count );
    }
}

uint32_t LinuxMulticastSocketDriver::Fetch( uint8_t* pbuffer, uint32_t bufferSize, IFetchProcessFunctor& process )
{
    if ( !HasDataToFetch() )
    {
        return 0;
    }

    ssize_t n = recvfrom( _socket, pbuffer, bufferSize, 0, nullptr, nullptr );
    if ( n < static_cast<ssize_t>( _HeaderSize ) )
    {
        if ( n < 0 && errno != EAGAIN && errno != EWOULDBLOCK )
        {
            HamJet::RTE::Diagnostics::Trace::WriteLine( "Socket failed to Fetch: %d\n", errno );
        }
        return 0;
    }

    Unpacker unpacker( pbuffer, static_cast<uint32_t>( n ) );
    uint32_t sendingProcessId = unpacker.Get( 32 );

    if ( sendingProcessId == _uniqueID )
    {
        // Swallow the data we sent!
        return 0;
    }

    // Process just the data remaining after the header
    uint32_t dataCount = static_cast<uint32_t>( n ) - _HeaderSize;
    if ( HamJet::RTE::Comms::Pipe::VerboseMessages )
    {
        HamJet::RTE::Comms::LogMessage( "RX", "UDP", &( pbuffer[_HeaderSize] ), dataCount );
    }
    process( &( pbuffer[_HeaderSize] ), dataCount );
    return dataCount;
}

bool LinuxMulticastSocketDriver::HasDataToFetch()
{
    if ( _socket == -1 )
    {
        return false;
    }

    int n = 0;
    int result = ioctl( _socket, FIONREAD, &n );
    return ( ( result == 0 ) && ( n > 0 ) );
}

int32_t LinuxMulticastSocketDriver::FileDescriptor() const
{
    return _socket;
}
