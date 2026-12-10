#include "HJInternetComms/Extensions/Win32TCPService.h"
#include "HJInternetComms/InternetStack.h"
#include "HamRTime/Threading/ThreadHelper.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HJDataUtilities/DataHelpers.h"
#include <new>

using namespace HamJet::Comms::Internet;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Threading;

namespace
{
    const char* GetWSAErrorString( int errorCode )
    {
        static char buffer[256];
        DWORD result = FormatMessageA(
            FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
            nullptr,
            errorCode,
            MAKELANGID( LANG_NEUTRAL, SUBLANG_DEFAULT ),
            buffer,
            sizeof( buffer ),
            nullptr
        );

        if ( result == 0 )
        {
            snprintf( buffer, sizeof( buffer ), "Error %d", errorCode );
        }
        else
        {
            // Remove trailing newline
            size_t len = strlen( buffer );
            if ( len > 0 && buffer[len - 1] == '\n' )
            {
                buffer[len - 1] = '\0';
                if ( len > 1 && buffer[len - 2] == '\r' )
                {
                    buffer[len - 2] = '\0';
                }
            }
        }

        return buffer;
    }
}

/// PENDING - Should be running a thread to check for client connected
/// and setting the event if needed. Things seem to work well enough without this
/// as ProcessEvents gets called periodically anyway

Win32TCPService::Win32TCPService( EventGroup& eventGroup )
    : TCPService(), _tcpEvent( eventGroup.MakeEvent() )
{
    static_assert( NUM_ELEMS( _listenerEvents ) >= NUM_ELEMS( _listeners ), "Listener events array is too small!" );
    for ( uint32_t i = 0; i < NUM_ELEMS( _listeners ); i++ )
    {
        _listeners[i].WSAOverlapped.hEvent = WSACreateEvent();
        if ( _listeners[i].WSAOverlapped.hEvent == WSA_INVALID_EVENT )
        {
            Trace::WriteLine( "Failed to create event for listener - %d", WSAGetLastError() );
            _DEBUG_ASSERT_( false );
        }
        else
        {
            _listenerEvents[i] = _listeners[i].WSAOverlapped.hEvent;
        }
    }
}

Win32TCPService::~Win32TCPService()
{
    // Explicitly free up any open sockets so that we don't have to wait for the OS to time out old connections when we restart
    for ( uint32_t i = 0; i < NUM_ELEMS( _listeners ); i++ )
    {
        _listeners[i].Reset();
        if ( _listeners[i].WSAOverlapped.hEvent != WSA_INVALID_EVENT )
        {
            WSACloseEvent( _listeners[i].WSAOverlapped.hEvent );
            _listeners[i].WSAOverlapped.hEvent = WSA_INVALID_EVENT;
        }
    }
}

ErrorNo Win32TCPService::Init()
{
    return ErrorOK;
}

TCPClient* Win32TCPService::CreateClient( TCPSocket remoteSocket,
                                          TCPClient::DataSentHandler* pdatasentHandler,
                                          TCPClient::DataReceivedHandler* preceivedHandler )
{
    return CreateClient( remoteSocket, pdatasentHandler, preceivedHandler, nullptr, 0 );
}

TCPClient* Win32TCPService::CreateClient( TCPSocket remoteSocket,
                                          TCPClient::DataSentHandler* pdatasentHandler,
                                          TCPClient::DataReceivedHandler* preceivedHandler,
                                          TCPClient::ClientDisconnectedHandler* pclientDisconnectedHandler,
                                          SOCKET acceptedSocket )
{
    // PENDING: Using InternetStack here adds an unnecessary coupling that could
    // be avoided by e.g. passing in the thread ID or a functor... or just making the client
    // thread safe
    _TRACE_ASSERT_( ThreadHelper::ID() == InternetStack::ThreadID() );

    if ( pdatasentHandler == nullptr || preceivedHandler == nullptr )
    {
        return nullptr;
    }

    Win32TCPClient* pclient = nullptr;
    for ( uint32_t i = 0; ( i < _MaxClients ) && ( pclient == nullptr ); i++ )
    {
        if ( _pclients[i] == nullptr )
        {
            // The client only needs an Event to signal to MainTask when an event has occurred that needs handling
            // and MainTask only waits on any event, so we can safely give all clients a reference to the same event
            pclient = new( &_clientDataPool[i * sizeof( Win32TCPClient )] ) Win32TCPClient( _tcpEvent, remoteSocket,
                                                                                            pdatasentHandler, preceivedHandler,
                                                                                            pclientDisconnectedHandler, acceptedSocket );
            _pclients[i] = pclient;
        }
    }

    return pclient;
}

ErrorNo Win32TCPService::StartListening( TCPSocket::PortNumber localPort,
                                         ClientConnectedHandler* pclientConnectedHandler,
                                         TCPClient::ClientDisconnectedHandler* pclientDisconnectedHandler,
                                         TCPClient::DataSentHandler* pdataSentHandler,
                                         TCPClient::DataReceivedHandler* pdataReceivedHandler )
{
    // PENDING: Using InternetStack here adds an unnecessary coupling that could
    // be avoided by e.g. passing in the thread ID or a functor... or just making the client
    // thread safe
    _TRACE_ASSERT_( ThreadHelper::ID() == InternetStack::ThreadID() );

    if ( pclientConnectedHandler == nullptr || pclientDisconnectedHandler == nullptr ||
         pdataSentHandler == nullptr || pdataReceivedHandler == nullptr )
    {
        return ErrorIllegal;
    }

    const auto listenerIndex = [&]() -> int
    {
        for ( int i = 0; i < _MaxListeners; i++ )
        {
            if ( _listeners[i].Port == TCPSocket::PortInvalid || _listeners[i].Port == localPort )
            {
                return i;
            }
        }
        return -1;
    }( );

    if ( listenerIndex < 0 )
    {
        return ErrorNoMem;
    }
    Listener& listener = _listeners[listenerIndex];
    if ( listener.Port == localPort )
    {
        // Already in use
        return ErrorExists;
    }

    listener.ListenSocket = WSASocket( AF_INET, SOCK_STREAM, IPPROTO_TCP, nullptr, 0, WSA_FLAG_OVERLAPPED );

    if ( listener.ListenSocket == INVALID_SOCKET )
    {
        DWORD error = WSAGetLastError();
        Trace::WriteLine( "Could not get listen socket %d: %s", error, GetWSAErrorString( error ) );
        return ErrorNoMem;
    }

    sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl( INADDR_ANY );
    address.sin_port = htons( localPort );

    if ( bind( listener.ListenSocket, reinterpret_cast<PSOCKADDR>( &address ), sizeof( address ) ) == SOCKET_ERROR )
    {
        DWORD error = WSAGetLastError();
        Trace::WriteLine( "Failed to bind listen socket - %d: %s", error, GetWSAErrorString( error ) );
        listener.Reset();
        return ErrorInternal;
    }

    if ( listen( listener.ListenSocket, SOMAXCONN ) == SOCKET_ERROR )
    {
        DWORD error = WSAGetLastError();
        Trace::WriteLine( "Failed to call listen on socket - %d: %s", error, GetWSAErrorString( error ) );
        listener.Reset();
        return ErrorInternal;
    }

    listener.Port = localPort;
    listener.pDataSentHandler = pdataSentHandler;
    listener.pDataReceivedHandler = pdataReceivedHandler;
    listener.pClientDisconnectedHandler = pclientDisconnectedHandler;
    listener.pClientConnectedHandler = pclientConnectedHandler;
    return TryAccept( listener ) ? ErrorOK : ErrorInternal;
}

bool Win32TCPService::TryAccept( Listener& listener )
{
    listener.AcceptSocket = WSASocket( AF_INET, SOCK_STREAM, IPPROTO_TCP, nullptr, 0, WSA_FLAG_OVERLAPPED );

    if ( listener.AcceptSocket == INVALID_SOCKET )
    {
        DWORD error = WSAGetLastError();
        Trace::WriteLine( "Could not get accept socket - %d: %s", error, GetWSAErrorString( error ) );
        return false;
    }
    // Set bufferLength = 0 to indicate we don't want to receive just yet
    // bytesReceived should then always be set to 0 by AcceptEx
    DWORD bufferLength = 0;
    DWORD bytesReceived = 0;
    bool success = true;
    // PENDING - we may actually need to pass in a buffer of size 2 * ( SOCKADDR_IN 16 )
    if ( AcceptEx( listener.ListenSocket, listener.AcceptSocket, listener.AcceptBuffer, bufferLength,
                   sizeof( SOCKADDR_IN ) + 16, sizeof( SOCKADDR_IN ) + 16, &bytesReceived, &listener.WSAOverlapped ) )
    {
        // Accepted straight away!
        HandleListenSocketEvent( listener );
    }
    else
    {
        DWORD error = WSAGetLastError();
        if ( error != ERROR_IO_PENDING )
        {
            Trace::WriteLine( "Failed to call AcceptEx - %d: %s", error, GetWSAErrorString( error ) );
            success = false;
            listener.Reset();
            // PENDING - This could happen on a subsequent Accept.
            // Ideally should tell the application somehow?
        }
        // else success!

    }
    return success;
}

ErrorNo Win32TCPService::StopListening( TCPSocket::PortNumber localPort )
{
    ErrorNo status = ErrorOK;
    bool found = false;
    uint32_t i = 0;
    for ( ; i < _MaxListeners && !found; i++ )
    {
        found = ( _listeners[i].Port == localPort );
    }
    if ( !found )
    {
        status = ErrorNoEntry;
    }
    else
    {
        _listeners[i].Reset();
    }

    return status;
}

void Win32TCPService::Tick()
{
    for ( uint32_t i = 0; i < _MaxClients; i++ )
    {
        Win32TCPClient* pclient = _pclients[i];
        if ( pclient != nullptr )
        {
            pclient->Tick();
            if ( pclient->IsDead() )
            {
                // It's dead Jim; clean up and make the memory available again
                pclient->~Win32TCPClient();
                _pclients[i] = nullptr;
            }
        }
    }
}


bool Win32TCPService::ProcessEvents()
{
    bool moreToDo = false;

    for ( auto* pclient : _pclients )
    {
        if ( pclient != nullptr )
        {
            moreToDo |= pclient->ProcessEvents();
        }
    }

    // Check listeners
    DWORD waitResult = WSAWaitForMultipleEvents( _MaxListeners, _listenerEvents, false, 0, FALSE );

    if ( ( waitResult == WSA_WAIT_IO_COMPLETION ) || ( waitResult == WSA_WAIT_TIMEOUT ) )
    {
        // No events
    }
    else if ( waitResult == WSA_WAIT_FAILED )
    {
        DWORD error = WSAGetLastError();
        Trace::WriteLine( "WSAWaitForMultipleEvents failed with code - %d: %s", error, GetWSAErrorString( error ) );
        _DEBUG_ASSERT_( false );
        // PENDING - What to do in release? Just keep trying?
    }
    else
    {
        uint32_t eventIndex = waitResult - WSA_WAIT_EVENT_0;

        WSAResetEvent( _listenerEvents[eventIndex] );

        if ( eventIndex < _MaxListeners )
        {
            Listener& listener = _listeners[eventIndex];
            HandleListenSocketEvent( listener );
        }
        else
        {
            // Unexpected event index!
            Trace::WriteLine( "Unexpected event index %u", eventIndex );
            _DEBUG_ASSERT_( false );
            // PENDING - What to do in release? Just keep trying?
        }
    }

    return moreToDo;
}

void Win32TCPService::HandleListenSocketEvent( Listener& listener )
{
    if ( listener.AcceptSocket == INVALID_SOCKET )
    {
        _DEBUG_ASSERT_( false );
        return;
    }

    DWORD flags = 0;
    DWORD bytesTransferred = 0;
    BOOL result = WSAGetOverlappedResult( listener.ListenSocket, &( listener.WSAOverlapped ), &bytesTransferred, FALSE, &flags );
    if ( result == FALSE )
    {
        DWORD error = WSAGetLastError();
        Trace::WriteLine( "WSAGetOverlappedReult for listen socket failed - %d: %s", error, GetWSAErrorString( error ) );
        return;
    }

    // Fetch address
    sockaddr_in* localAddress;
    sockaddr_in* remoteAddress;
    int localAddressLength = 0;
    int remoteAddressLength = 0;
    GetAcceptExSockaddrs( listener.AcceptBuffer, 0,
                          sizeof( SOCKADDR_IN ) + 16, sizeof( SOCKADDR_IN ) + 16,
                          (sockaddr**)&localAddress, &localAddressLength,
                          (sockaddr**)&remoteAddress, &remoteAddressLength );

    setsockopt( listener.AcceptSocket, SOL_SOCKET, SO_UPDATE_ACCEPT_CONTEXT,
                ( PCHAR ) & ( listener.ListenSocket ), sizeof( listener.ListenSocket ) );

    if ( ( localAddress == nullptr ) || ( remoteAddress == nullptr ) )

    {
        DWORD error = WSAGetLastError();
        Trace::WriteLine( "Failed to get accept socket address - %d: %s", error, GetWSAErrorString( error ) );
    }
    else
    {
        TCPSocket remoteSocket{
            { ( *remoteAddress ).sin_addr.S_un.S_un_b.s_b1,
              ( *remoteAddress ).sin_addr.S_un.S_un_b.s_b2,
              ( *remoteAddress ).sin_addr.S_un.S_un_b.s_b3,
              ( *remoteAddress ).sin_addr.S_un.S_un_b.s_b4 },
              ntohs( ( *remoteAddress ).sin_port ) };


        char description[TCPSocket::DescriptionLength] = "";
        remoteSocket.Description( description, sizeof( description ) );
        Trace::WriteLine( "New connection from %s on %d", description, listener.Port );

        TCPClient* pclient = CreateClient( remoteSocket, listener.pDataSentHandler, listener.pDataReceivedHandler,
                                           listener.pClientDisconnectedHandler, listener.AcceptSocket );
        if ( pclient == nullptr )
        {
            Trace::WriteLine( "Could not create client for incoming connection" );
            closesocket( listener.AcceptSocket );
        }
        else
        {
            bool accepted = ( *listener.pClientConnectedHandler )( pclient );
            if ( !accepted )
            {
                Trace::WriteLine( "Application refused connection from %s on %d", description, listener.Port );
                pclient->Abort();
            }

        }
        // Start accepting again
        TryAccept( listener );
    }
}
