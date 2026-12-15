///
/// Implements an EndPoint for communicating with devices or other processes via UDP.
///
/// All datagrams are prepended with a little endian-packed u32 containing the process ID.
/// This allows the UDPEndPoint to filter its own messages when receiving.
///

#include "HamRTime/Extensions/Comms/LinuxUDPEndPoint.h"
#include "HamRTime/Extensions/Comms/LinuxPipe.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"

#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#include <iterator>

namespace
{
    void PackU32LE( uint8_t* buffer, uint32_t data )
    {
        buffer[0] = data;
        buffer[1] = ( data >> 8 );
        buffer[2] = ( data >> 16 );
        buffer[3] = ( data >> 24 );
    }

    uint32_t UnpackU32LE( const uint8_t* buffer )
    {
        uint32_t val = 0;
        val |= (uint32_t)buffer[0];
        val |= (uint32_t)buffer[1] << 8;
        val |= (uint32_t)buffer[2] << 16;
        val |= (uint32_t)buffer[3] << 24;
        return val;
    }
}

namespace HamJet::RTE::Comms
{
    UDPEndPoint::UDPEndPoint( const uint16_t port, DataHandler* pdataHandler )
        : _socket( -1 ),
        _addrSend(),
        _rxBuffer(),
        _pdataHandler( pdataHandler ),
        _messageCount( 0 )
    {
        int fd = socket( AF_INET, SOCK_DGRAM | SOCK_NONBLOCK | SOCK_CLOEXEC, 0 );
        if ( fd < 0 )
        {
            Diagnostics::Trace::WriteLine( "Socket error creating socket, port=%d error=%d\n", port, errno );
            return;
        }

        // It's important to set 're-use address' socket option, so that other processes can open this socket too,
        // and we get the 'bus' behaviour we need for emulating CAN
        int enable = 1;
        if ( setsockopt( fd, SOL_SOCKET, SO_REUSEADDR, &enable, sizeof( enable ) ) < 0 ||
             setsockopt( fd, SOL_SOCKET, SO_BROADCAST, &enable, sizeof( enable ) ) < 0 )
        {
            Diagnostics::Trace::WriteLine( "Socket setsockopt error on port=%d! error=%d\n", port, errno );
            close( fd );
            return;
        }

        // Bind for receive. Unlike Windows, a Linux socket bound to 127.0.0.1 never sees datagrams
        // sent to the loopback broadcast address, so bind to all interfaces.
        struct sockaddr_in addr = {};
        addr.sin_family = AF_INET;
        addr.sin_addr.s_addr = htonl( INADDR_ANY );
        addr.sin_port = htons( port );
        if ( bind( fd, reinterpret_cast<struct sockaddr*>( &addr ), sizeof( addr ) ) == -1 )
        {
            Diagnostics::Trace::WriteLine( "Socket bind failed on port=%d! error=%d\n", port, errno );
            close( fd );
            return;
        }

        _socket = fd;
        Diagnostics::Trace::WriteLine( "Socket initialised!" );

        // Setup our send address 127.255.255.255 is the localhost broadcast address
        _addrSend.sin_family = AF_INET;
        _addrSend.sin_addr.s_addr = htonl( 0x7FFFFFFF );
        _addrSend.sin_port = htons( port );
    }

    UDPEndPoint::~UDPEndPoint()
    {
        if ( _socket != -1 )
        {
            close( _socket );
            _socket = -1;
        }
    }

    bool UDPEndPoint::Write( const uint8_t* pbuffer, uint32_t count )
    {
        if ( _socket != -1 )
        {
            uint8_t buf[128];

            if ( count > std::size( buf ) - 4 )
            {
                Diagnostics::Trace::WriteLine( "UDPEndPoint::Write() buffer exceeds maximum size" );
                return false;
            }

            // We've implemented little-endian packing/unpacking of the pid here because the
            // Packer/Unpacker classes are in HJDataUtilities, which is not a dependency of HamRTime.
            PackU32LE( buf, static_cast<uint32_t>( getpid() ) );
            memcpy( buf + 4, pbuffer, count );

            ssize_t sent = sendto( _socket, buf, count + 4, 0,
                                   reinterpret_cast<const struct sockaddr*>( &_addrSend ), sizeof( _addrSend ) );
            if ( sent >= 0 && Pipe::VerboseMessages )
            {
                LogMessage( "TX", "UDP", pbuffer, count );
            }
            return sent >= 0;
        }
        return false;
    }

    int UDPEndPoint::MessageCount() const
    {
        return _messageCount;
    }

    void UDPEndPoint::HandleEvent()
    {
        if ( _socket == -1 )
        {
            return;
        }

        // Drain every pending datagram; the socket is non-blocking.
        for ( ;; )
        {
            ssize_t received = recvfrom( _socket, _rxBuffer, sizeof( _rxBuffer ), 0, nullptr, nullptr );
            if ( received < 0 )
            {
                if ( errno != EAGAIN && errno != EWOULDBLOCK && errno != EINTR )
                {
                    Diagnostics::Trace::WriteLine( "Error in UDPEndPoint::HandleEvent() - errno=%d", errno );
                }
                return;
            }

            uint32_t count = static_cast<uint32_t>( received );
            if ( count < 4 )
            {
                Diagnostics::Trace::WriteLine(
                    "Error in UDPEndPoint::HandleEvent(), expected at least 4 bytes, %d bytes received",
                    count );
                continue;
            }

            // If no handler is provided, the data is discarded.
            if ( _pdataHandler != nullptr && UnpackU32LE( _rxBuffer ) != static_cast<uint32_t>( getpid() ) )
            {
                _messageCount++;
                if ( Pipe::VerboseMessages )
                {
                    LogMessage( "RX", "UDP", _rxBuffer + 4, count - 4 );
                }
                if ( !_pdataHandler->Dispatch( this, _rxBuffer + 4, count - 4 ) )
                {
                    Diagnostics::Trace::WriteLine( "Error in UDPEndPoint::Dispatch()" );
                }
            }
        }
    }
}
