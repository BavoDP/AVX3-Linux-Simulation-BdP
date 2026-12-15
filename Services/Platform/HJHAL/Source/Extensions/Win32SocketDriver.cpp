/// Win32 Implementation of a Socket.
/// Hardcoded to be UDP for now as that's the most useful thing in this environment.
///

// Includes
#include "HJHAL/Extensions/Win32SocketDriver.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HJDataUtilities/Packer.h"
#include "HJDataUtilities/Unpacker.h"

#pragma comment(lib, "Ws2_32.lib")

using namespace HamJet::Drivers;
using namespace HamJet::Data::Utilities;

uint32_t Win32SocketDriver::_socketIndex = 0;

// Types

// Class Implementation
Win32SocketDriver::Win32SocketDriver( uint16_t port )
{
    // Initialize Winsock
    WSADATA wsaData;
    int iResult = WSAStartup( MAKEWORD( 2, 2 ), &wsaData );
    if ( iResult != NO_ERROR )
    {
        HamJet::RTE::Diagnostics::Trace::WriteLine( "Winsock WSAStartup error!" );
        _socket = INVALID_SOCKET;
        return;
    }

    // Initialize socket
    _socket = socket( AF_INET, SOCK_DGRAM, 0 );

    if ( _socket == INVALID_SOCKET )
    {
        HamJet::RTE::Diagnostics::Trace::WriteLine( "Winsock error creating socket, port=%d error=%d\n", port, WSAGetLastError() );
        return;
    }

    // Ticket #7786. To support NodeApp with  multiple CAN on the same UDP port (i.e AVXExpress SingleJet), the message header is
    //  replaced with uniqueID rather than just the nodeapp processID.
    _uniqueID = ( GetCurrentProcessId() << 4 ) | ( _socketIndex++ & _SocketIndexMask );

    HamJet::RTE::Diagnostics::Trace::WriteLine( "Winsock initialised!, port=%d, uniqueID: %u, ", port, _uniqueID );

    // must not be more that 15.
    _DEBUG_ASSERT_( ( _socketIndex & ~_SocketIndexMask ) == 0 );
}

Win32SocketDriver::~Win32SocketDriver()
{
    closesocket( _socket );
    _socket = INVALID_SOCKET;
}

void Win32SocketDriver::Send( uint8_t* pbuffer, uint32_t bufferSize, ISendProcessFunctor& process )
{
    _DEBUG_ASSERT_( bufferSize >= _HeaderSize );
    Packer packer( pbuffer, bufferSize );
    packer.Add( _uniqueID, _HeaderSize * 8 );
    // Run the process functor starting after the header and allowing it to use the rest of the buffer:
    uint32_t count = process( &( pbuffer[_HeaderSize] ), bufferSize - _HeaderSize );

    // Send It
    sendto( _socket, reinterpret_cast<const char*>( pbuffer ), count + _HeaderSize, 0,
            reinterpret_cast<const sockaddr*>( &_addrSend ), sizeof( _addrSend ) );
}

uint32_t Win32SocketDriver::Fetch( uint8_t* pbuffer, uint32_t bufferSize, IFetchProcessFunctor& process )
{
    if ( !HasDataToFetch() )
    {
        return 0;
    }

    int n = recvfrom( _socket, reinterpret_cast<char*>( pbuffer ), bufferSize, 0, nullptr, 0 );
    if ( n <= 0 )
    {
        HamJet::RTE::Diagnostics::Trace::WriteLine( "Socket failed to Fetch: %ld\n", WSAGetLastError() );
        return 0;
    }

    Unpacker unpacker( pbuffer, n );
    uint32_t sendingProcessId = unpacker.Get( 32 );

    if ( sendingProcessId == _uniqueID )
    {
        // Swallow the data we sent!
        return 0;
    }

    // Process just the data remaining after the header
    uint32_t dataCount = n - _HeaderSize;
    process( &( pbuffer[_HeaderSize] ), dataCount );
    return dataCount;
}

bool Win32SocketDriver::HasDataToFetch()
{
    unsigned long n = 0;
    int32_t result = ioctlsocket( _socket, FIONREAD, &n );
    return ( ( result == 0 ) && ( n > 0 ) );
}
