/// UDP Client using the Win32 Winsock2 UDP stack.
///

#include "HJInternetComms/Extensions/Win32UDPClient.h"
#include "HJInternetComms/InternetStack.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Threading/ThreadHelper.h"

using namespace HamJet::Comms::Internet;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Threading;
using HamJet::RTE::Collections::Span;

namespace
{
    uint32_t Fetch( SOCKET socket, uint8_t* pbuffer, uint32_t bufferSize )
    {
        int count = recvfrom( socket, reinterpret_cast<char*>( pbuffer ), bufferSize, 0, nullptr, 0 );
        if ( count <= 0 )
        {
            HamJet::RTE::Diagnostics::Trace::WriteLine( "Socket failed to Fetch: %ld\n", WSAGetLastError() );
            return 0;
        }
        return count;
    }

    bool HasDataToFetch( SOCKET socket )
    {
        unsigned long n = 0;
        int32_t result = ioctlsocket( socket, FIONREAD, &n );
        return ( ( result == 0 ) && ( n > 0 ) );
    }
}

bool HamJet::Comms::Internet::Win32UDPClient::OpenPort( UDPSocket socket, DataReceivedHandler* pdataReceivedHandler )
{
    // Has no effect if not open, so just call it and it will clean up first if needed:
    ClosePort();

    // Open a new Port:
    _originalSocket = socket;
    _pdataReceivedHandler = pdataReceivedHandler;
    // Initialize Winsock
    WSADATA wsaData;
    int iResult = WSAStartup( MAKEWORD( 2, 2 ), &wsaData );
    if ( iResult != NO_ERROR )
    {
        HamJet::RTE::Diagnostics::Trace::WriteLine( "Winsock WSAStartup error!" );
        _socket = INVALID_SOCKET;
        return false;
    }

    // Initialize socket
    _socket = ::socket( AF_INET, SOCK_DGRAM, 0 );

    if ( _socket == INVALID_SOCKET )
    {
        HamJet::RTE::Diagnostics::Trace::WriteLine( "Winsock error creating socket, port=%d error=%d\n", socket.Port, WSAGetLastError() );
        return false;
    }

    // It's important to set 're-use address' socket option, so that other processes can open this socket too,
    // and we get the 'bus' behaviour we want in Simulation
    int reuse = 1;
    if ( setsockopt( _socket, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char*>( &reuse ), sizeof( reuse ) ) < 0 )
    {
        HamJet::RTE::Diagnostics::Trace::WriteLine( "Winsock setsockopt error on port=%d! error=%d\n", socket.Port, WSAGetLastError() );
        closesocket( _socket );
        _socket = INVALID_SOCKET;
        return false;
    }

    // Enable non-blocking socket
    u_long mode = 1;
    ioctlsocket( _socket, FIONBIO, &mode );

    // Bind for receive
    sockaddr_in addr = { AF_INET };
    addr.sin_addr.s_addr = htonl( 0x7F000001 );
    addr.sin_port = htons( socket.Port );
    if ( bind( _socket, reinterpret_cast<sockaddr*>( &addr ), sizeof( addr ) ) == SOCKET_ERROR )
    {
        HamJet::RTE::Diagnostics::Trace::WriteLine( "Winsock bind failed!" );
        closesocket( _socket );
        _socket = INVALID_SOCKET;
        return false;
    }

    // Set up our send address 127.255.255.255 is the localhost broadcast address
    _addrSend = { AF_INET };
    _addrSend.sin_addr.s_addr = htonl( 0x7FFFFFFF );
    _addrSend.sin_port = htons( socket.Port );
    return true;
}

void HamJet::Comms::Internet::Win32UDPClient::ClosePort()
{
    if ( _socket != INVALID_SOCKET )
    {
        closesocket( _socket );
        _socket = INVALID_SOCKET;
        _pdataReceivedHandler = nullptr;
    }
}

ErrorNo Win32UDPClient::Send( uint8_t* pdata, uint16_t dataLength )
{
    // PENDING: Using InternetStack here adds an unnecessary coupling that could
    // be avoided by e.g. passing in the thread ID or a functor... or just making the client
    // thread safe
    _TRACE_ASSERT_( ThreadHelper::ID() == InternetStack::ThreadID() );

    if ( _socket == INVALID_SOCKET )
    {
        return ErrorNo::ErrorNotInitialised;
    }

    // Simulate the Internet Stack being Disabled: If we don't do this then a misconfigured Application may work in Win32
    // but not on real Hardware!
    if ( InternetStack::IsDisabled() )
    {
        // This echoes what the lwIP UDP Server does in this case: it responds to ERR_RTE (no route to host) as ErrorNoDevice.
        // ERR_RTE is triggered when the InternetStack is Disabled and it tries to send.
        return ErrorNo::ErrorNoDevice;
    }

    // Send It
    sendto( _socket,
            reinterpret_cast<const char*>( pdata ),
            dataLength, 0,
            reinterpret_cast<const sockaddr*>( &_addrSend ), sizeof( _addrSend ) );

    return ErrorNo::ErrorOK;
}

void HamJet::Comms::Internet::Win32UDPClient::Poll()
{
    if ( ( _socket != INVALID_SOCKET ) && HasDataToFetch( _socket ) )
    {
        uint32_t count = Fetch( _socket, _rxBuffer, RxBufferSize );
        if ( _pdataReceivedHandler != nullptr )
        {
            ( *_pdataReceivedHandler )( _originalSocket, _rxBuffer, count );
        }
    }
}
