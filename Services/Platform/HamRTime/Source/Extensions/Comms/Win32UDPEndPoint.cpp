///
/// Implements an EndPoint for communicating with devices or other processes via UDP.
///
/// All datagrams are prepended with a little endian-packed u32 containing the process ID.
/// This allows the UDPEndPoint to filter its own messages when receiving.
///

#include "HamRTime/Extensions/Comms/Win32UDPEndPoint.h"
#include "HamRTime/Diagnostics/Debug.h"

namespace
{

    void PackU32LE( uint8_t* buffer, uint32_t data )
    {
        buffer[0] = data;
        buffer[1] = ( data >> 8 );
        buffer[2] = ( data >> 16 );
        buffer[3] = ( data >> 24 );
    }

    uint32_t UnpackU32LE( uint8_t* buffer )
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
    UDPEndPoint::UDPEndPoint( const USHORT port, DataHandler* pdataHandler )
        : _socket( INVALID_SOCKET ),
        _addrSend(),
        _rxEvent(),
        _overlappedRead(),
        _rxWsaBuffer(),
        _pdataHandler( pdataHandler ),
        _messageCount( 0 )
    {
        // Initialize Winsock
        WSADATA wsaData;
        int iResult = WSAStartup( MAKEWORD( 2, 2 ), &wsaData );
        if ( iResult != NO_ERROR )
        {
            Diagnostics::Trace::WriteLine( "Winsock WSAStartup error!" );
            _socket = INVALID_SOCKET;
            return;
        }

        // Setup out eventing/Overlapped IO structures
        _rxEvent = CreateEvent( NULL, true, false, NULL );

        _overlappedRead.hEvent = _rxEvent;
        _overlappedRead.Offset = 0;
        _overlappedRead.OffsetHigh = 0;

        _rxWsaBuffer.buf = (char*)_rxBuffer;
        _rxWsaBuffer.len = sizeof( _rxBuffer );

        // Initialize socket
        _socket = WSASocketW( AF_INET, SOCK_DGRAM, 0, NULL, 0, WSA_FLAG_OVERLAPPED );

        if ( _socket == INVALID_SOCKET )
        {
            HamJet::RTE::Diagnostics::Trace::WriteLine( "Winsock error creating socket, port=%d error=%u\n", port, WSAGetLastError() );
            return;
        }

        // It's important to set 're-use address' socket option, so that other processes can open this socket too,
        // and we get the 'bus' behaviour we need for emulating CAN
        int reuse = 1;
        if ( setsockopt( _socket, SOL_SOCKET, SO_REUSEADDR, (const char*)&reuse, sizeof( reuse ) ) < 0 )
        {
            HamJet::RTE::Diagnostics::Trace::WriteLine( "Winsock setsockopt error on port=%d! error=%u\n", port, WSAGetLastError() );
            closesocket( _socket );
            _socket = INVALID_SOCKET;
            return;
        }

        // Enable non-blocking socket
       /* u_long mode = 1;
        ioctlsocket( _socket, FIONBIO, &mode ); */

        // Bind for receive
        struct sockaddr_in addr = { AF_INET };
        addr.sin_addr.s_addr = htonl( 0x7F000001 );
        addr.sin_port = htons( port );
        if ( bind( _socket, (struct sockaddr*)( &addr ), sizeof( addr ) ) == -1 )
        {
            //wprintf(L"bind failed with error %u\n", WSAGetLastError());
            HamJet::RTE::Diagnostics::Trace::WriteLine( "Winsock bind failed!" );
            closesocket( _socket );
            _socket = INVALID_SOCKET;
            return;
        }

        HamJet::RTE::Diagnostics::Trace::WriteLine( "Winsock initialised!" );
        // Setup our send address 127.255.255.255 is the localhost broadcast address
        _addrSend = { AF_INET };
        _addrSend.sin_addr.s_addr = htonl( 0x7FFFFFFF );
        _addrSend.sin_port = htons( port );

        BeginRead();
    }

    bool UDPEndPoint::Write( const uint8_t* pbuffer, uint32_t count )
    {
        if ( _socket != INVALID_SOCKET )
        {
            uint8_t buf[128];

            if ( count > std::size( buf ) - 4 )
            {
                HamJet::RTE::Diagnostics::Trace::WriteLine( "UDPEndPoint::Write() buffer exceeds maximum size" );
                return false;
            }

            // We've implemented little-endian packing/unpacking of the pid here because the
            // Packer/Unpacker classes are in HJDataUtilities, which is not a dependency of HamRTime.
            PackU32LE( buf, GetCurrentProcessId() );
            memcpy( buf + 4, pbuffer, count );

            sendto( _socket, (const char*)buf, count + 4, 0, (struct sockaddr const*)( &_addrSend ), sizeof( _addrSend ) );
            return true;
        }
        return false;
    }

    int UDPEndPoint::MessageCount() const
    {
        return _messageCount;
    }

    void UDPEndPoint::HandleEvent()
    {
        ResetEvent( _rxEvent );

        //  Determine the status of the overlapped request
        DWORD count = 0;
        DWORD flags = 0;
        WSAGetOverlappedResult( _socket, &_overlappedRead, &count, FALSE, &flags );

        if ( count >= 4 )
        {
            if ( _pdataHandler != nullptr )
            {
                uint32_t pid = UnpackU32LE( _rxBuffer );
                if ( pid != GetCurrentProcessId() )
                {
                    _messageCount++;
                    if ( !_pdataHandler->Dispatch( this, _rxBuffer + 4, count - 4 ) )
                    {
                        HamJet::RTE::Diagnostics::Trace::WriteLine( "Error in UDPEndPoint::Dispatch()" );
                    }
                }
            }
            // else, no handler provided, discard the data
        }
        else
        {
            HamJet::RTE::Diagnostics::Trace::WriteLine(
                "Error in UDPEndPoint::HandleEvent(), expected at least 4 bytes, %d bytes received",
                count );
        }

        // Try again for the next packet
        BeginRead();
    }

    void UDPEndPoint::BeginRead()
    {
        DWORD flags = 0;
        if ( WSARecvFrom( _socket, &_rxWsaBuffer, 1, NULL, &flags, NULL, NULL, &_overlappedRead, NULL ) == SOCKET_ERROR )
        {
            if ( WSAGetLastError() != WSA_IO_PENDING )
            {
                // Error occurred
                HamJet::RTE::Diagnostics::Trace::WriteLine( "Error in UdpEndPoint::BeginRead() - WSAGetLastError=%d", WSAGetLastError() );
            }
        }
    }
}
