/// Win32 TCP Client implementation
///

#include "HJInternetComms/Extensions/Win32TCPClient.h"
#include "HJInternetComms/Extensions/Win32TCPService.h"
#include "HJInternetComms/InternetStack.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Utilities/StringHelper.h"
#include "HamRTime/Threading/ThreadHelper.h"
#include <WS2tcpip.h>

using namespace HamJet::Comms::Internet;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Threading;

LPFN_CONNECTEX Win32TCPClient::_pconnectEx = nullptr;

/// Forward declare the function for running the WSAEvent checking thread
void RunThread( void *parg );

Win32TCPClient::Win32TCPClient( Event& socketEvent, TCPSocket remoteSocket, DataSentHandler* pdataSentHandler,
                                DataReceivedHandler* pdataReceivedHandler,
                                ClientDisconnectedHandler *pclientDisconnectedHandler /*= nullptr*/,
                                SOCKET acceptedSocket /*= INVALID_SOCKET*/ )
    : TCPClient( remoteSocket, pdataSentHandler, pdataReceivedHandler, pclientDisconnectedHandler ),
    _socketEvent( socketEvent ),
    _wsaSocket( INVALID_SOCKET ), _state( ConnectionStatus::NotConnected ),
    _allowReconnect( true ), _localDisconnectPending( false ),
    _closeNeeded( false ), _abortNeeded( false )
{

    if ( acceptedSocket == 0 )
    {
        CreateSocket();
    }
    else
    {
        _wsaSocket = acceptedSocket;
        _state = ConnectionStatus::Connected;
    }

    if ( _pconnectEx == nullptr )
    {
        InitialiseConnectEx();
    }

    ZeroMemory( &_receiveOverlapped, sizeof( _receiveOverlapped ) );
    _receiveOverlapped.hEvent = WSACreateEvent();
    if ( _receiveOverlapped.hEvent == WSA_INVALID_EVENT )
    {
        _DEBUG_ASSERT_( false );
        Trace::WriteLine( "Failed to get event - %d", WSAGetLastError() );
    }

    ZeroMemory( &_connectOverlapped, sizeof( _connectOverlapped ) );
    _connectOverlapped.hEvent = WSACreateEvent();
    if ( _connectOverlapped .hEvent == WSA_INVALID_EVENT )
    {
        _DEBUG_ASSERT_( false );
        Trace::WriteLine( "Failed to get event - %d", WSAGetLastError() );
    }

    _receiveWSABuffer.buf = (CHAR*) _receiveBuffer;
    _receiveWSABuffer.len = _ReceiveBufferSize;

    DWORD checkEventsThreadId;
    static_assert( sizeof( _events ) >= (_MaxSendItems+2), "_events is not big enough" );
    uint32_t i = 0;
    for ( ; i < _MaxSendItems; i++ )
    {
        _transferItems[i].WSAOverlapped.hEvent = WSACreateEvent();
        if ( _transferItems[i].WSAOverlapped.hEvent == WSA_INVALID_EVENT )
        {
            _DEBUG_ASSERT_( false );
            Trace::WriteLine( "Failed to get event - %d", WSAGetLastError() );
        }
        else
        {
            _events[i] = _transferItems[i].WSAOverlapped.hEvent;
        }
    }
    _events[i] = _receiveOverlapped.hEvent;
    _events[i+1] = _connectOverlapped.hEvent;
    _threadHandle = CreateThread( 0, 0, (LPTHREAD_START_ROUTINE)RunThread, this, 0, &checkEventsThreadId );
}

Win32TCPClient::~Win32TCPClient()
{
    if ( _receiveOverlapped.hEvent != nullptr )
    {
        WSACloseEvent( _receiveOverlapped.hEvent );
    }
    WaitThreadStopped();
}

ErrorNo Win32TCPClient::Send( uint8_t* pdata, uint16_t dataLength )
{
    // PENDING: Using InternetStack here adds an unnecessary coupling that could
    // be avoided by e.g. passing in the thread ID or a functor... or just making the client
    // thread safe
    _TRACE_ASSERT_( ThreadHelper::ID() == InternetStack::ThreadID() );

    if ( !CheckSocket() )
    {
        if ( !CreateSocket() )
        {
            return ErrorInternal;
        }
    }
    if ( _state == ConnectionStatus::Dead || _state == ConnectionStatus::LocalDisconnected )
    {
        // The application has told us to close, they shouldnt
        // be trying to send more data!
        _DEBUG_ASSERT_( false );
        return ErrorIllegal;
    }
    if ( _localDisconnectPending )
    {
        // A local disconnect is pending - don't send any more data
        return ( _allowReconnect ) ? ErrorAgain : ErrorIllegal;
    }
    TransferItem* pitem = FreeTransferItem();
    if ( pitem == nullptr )
    {
        return ErrorNoMem;
    }
    ErrorNo status = ErrorOK;

    if ( _state == ConnectionStatus::NotConnected )
    {
        if ( _pconnectEx == nullptr )
        {
            status = ErrorInternal;
        }
        else
        {
            sockaddr_in remoteAddress = { 0 };
            const uint32_t ipAddressStringLength = 16;
            char ipAddressString[ipAddressStringLength];
            StringHelper::Format( ipAddressString, ipAddressStringLength, "%u.%u.%u.%u",
                                  _remoteSocket.Address.Address0, _remoteSocket.Address.Address1,
                                  _remoteSocket.Address.Address2, _remoteSocket.Address.Address3 );

            memset( &( remoteAddress.sin_zero ), 0, 8 );
            remoteAddress.sin_family = AF_INET;
            remoteAddress.sin_port = htons( _remoteSocket.Port );
            int result = inet_pton( remoteAddress.sin_family, ipAddressString, &remoteAddress.sin_addr.s_addr );
            if ( result == 1 )
            {
                // Successfully created the address structure
                // PENDING - Potential race conditions if this is called on the Command Task
                // while ProcessEvents is generally called on Main
                _state = ConnectionStatus::Connecting;
                bool connectResult = _pconnectEx( _wsaSocket, ( sockaddr* )&remoteAddress, sizeof( remoteAddress ),
                                                  nullptr, 0, nullptr, &_connectOverlapped );
                if ( connectResult )
                {
                    Connected();
                }
                else
                {
                    int32_t error = WSAGetLastError();
                    if ( error != ERROR_IO_PENDING )
                    {
                        status = ErrorAgain;
                        ConnectionFailed( error );
                    }
                    // else will connect non-blocking
                }
            }
            else
            {
                // PENDING: Handle result == 0:
                // pAddrBuf parameter points to a string that is not a valid IPv4 dotted-decimal string
                // PENDING: Handle result < 0:
                // The extended error code returned by WSAGetLastError can be one of the following values:
                // WSAEAFNOSUPPORT:
                // The address family specified in the Family parameter is not supported.
                // This error is returned if the Family parameter specified was not AF_INET or AF_INET6.
                //
                // WSAEFAULT:
                // The pszAddrString or pAddrBuf parameters are NULL or are not part of the user address space.
                status = ErrorInternal;
                int32_t error = WSAGetLastError();
                ConnectionFailed( error );
            }
        }
    }

    if ( status == ErrorOK )
    {
        _DEBUG_ASSERT_( _state == ConnectionStatus::Connecting ||
            _state == ConnectionStatus::Connected );

        if ( pitem == nullptr )
        {
            _DEBUG_ASSERT_( false );
        }
        else
        {
            // Enqueue... not sure if we need to do this - the rationale is
            // that I think you need to be connected before sending.
            pitem->WSABuffer.buf = (CHAR*)pdata;
            pitem->WSABuffer.len = dataLength;

            DWORD bytesSent;
            int32_t sendResult = WSASend( _wsaSocket, &( pitem->WSABuffer ), 1,
                                          &bytesSent, 0, &( pitem->WSAOverlapped ), nullptr );

            if ( sendResult == 0 )
            {
                if ( bytesSent != dataLength )
                {
                    Trace::WriteLine( "WARNING - Sent %u bytes not %u", bytesSent, dataLength );
                }

                // Sent immediately - no need to enqueue
                ( *_pdataSentHandler )( _remoteSocket, pdata, ErrorOK );
                pitem->Reset();

            }
            else if ( sendResult == SOCKET_ERROR )
            {
                int32_t error = WSAGetLastError();
                if ( error != WSAEWOULDBLOCK )
                {
                    if ( error == WSAECONNRESET || error == WSAECONNABORTED || error == WSAENETRESET )
                    {
                        HandleRemoteAbort();
                    }
                    else if ( error != WSAENOTCONN )
                    {
                        // Unexpected error
                        _DEBUG_ASSERT_( false );
                        Trace::WriteLine( "Failed to send - %d", error );
                    }
                    // else not connected yet... just fail
                    status = ErrorInternal;
                    pitem->Reset();
                }
                // else will send asynchronously
            }
            else
            {
                Trace::WriteLine( "Unexpected return from WSASend %d", sendResult );
                _DEBUG_ASSERT_( false );
            }
        }
    }

    return status;
}

bool Win32TCPClient::TryReceive()
{
    if ( ( _state != ConnectionStatus::Connected ) || _receiveInProgress )
    {
        return false;
    }

    DWORD bytesReceived = 0;
    DWORD flags = 0;

    // Start a receive.
    //  - If there is data available:
    //       - WSARecv will return 0 (OK) and write the data into the buffer
    //         IF the buffer can fit all the data
    //       - If the buffer isn't big enough it will write as much as it can
    //         take and return SOCKET_ERROR with WSAGetLastError = WSAEMSGSIZE
    //  - If there isn't data available WSARecv will return SOCKET_ERROR with
    //    WSAGetLastError = WSA_IO_PENDING, then the receive will happen in the
    //    background when data becomes available, and the _receiveOverlapped event
    //    will be set.
    //  - In any case receiving 0 bytes = remote disconnected
    int32_t receiveResult = WSARecv( _wsaSocket, &( _receiveWSABuffer ), 1,
        &bytesReceived, &flags, &( _receiveOverlapped ), nullptr );

    bool received = false;
    if ( receiveResult == SOCKET_ERROR )
    {
        int32_t error = WSAGetLastError();
        if ( error == WSAEMSGSIZE )
        {
            received = true;
            Trace::WriteLine( "WSARecv message larger than buffer", error );
        }
        else if ( error == WSA_IO_PENDING )
        {
            _receiveInProgress = true;
        }
    }
    else if ( receiveResult == 0 )
    {
        received = true;
    }
    else
    {
        Trace::WriteLine( "Unexpected result from WSARecv %d", receiveResult );
        _DEBUG_ASSERT_( false );
    }

    if ( received )
    {
        if ( bytesReceived == 0 )
        {
            received = false;
            Trace::WriteLine( "Received zero bytes - treating as remote disconnect" );
            HandleRemoteDisconnect();
        }
        else
        {
            // Received straight away - dispatch
            ( *_pdataReceivedHandler )( _remoteSocket, _receiveBuffer, bytesReceived );
            _receiveInProgress = false;
        }
    }
    else
    {
        _receiveInProgress = true;
    }

    // We received something... signal there may be more to receive
    // The next call will either receive more or start a new overlapped receive
    return received;
}

uint32_t Win32TCPClient::BytesCanSend()
{
    if ( FreeTransferItem() == nullptr )
    {
        return 0;
    }
    else
    {
        // There's really no limit to how much we
        // can send at once here, so long as the application
        // has a big enough buffer. But we'll say 4 kB because
        // that is the size of the lwIP pbuf pool size
        // PENDING: Magic number
        return 4096;
    }
}

void Win32TCPClient::Close()
{
    // Set the flag and let the actual Close be carried out next time we're
    // ticked - this means Close can be called from any thread
    _closeNeeded = true;
}

void Win32TCPClient::Abort()
{
    // Set the flag and let the actual Abort be carried out next time we're
    // ticked - this means Abort can be called from any thread
    _abortNeeded = true;
}

void HamJet::Comms::Internet::Win32TCPClient::Tick()
{
    if ( _abortNeeded )
    {
        _closeNeeded = false;
        _abortNeeded = false;

        if ( _state == ConnectionStatus::Dead )
        {
            // Already dead
            return;
        }

        _allowReconnect = false;
        _state = ConnectionStatus::Dead;

        CloseSocket();
        // Leave the TCPService to close our event, since it created it
        // Since we set SO_DONTLINGER all transfers should be aborted - but is it
        // ok to clear the event now?
    }
    else if ( _closeNeeded )
    {
        _closeNeeded = false;
        if ( _state == ConnectionStatus::Dead ||
            _state == ConnectionStatus::LocalDisconnected )
        {
            // Already dead or closed
            return;
        }
        if ( _state == ConnectionStatus::NotConnected )
        {
            // Not actually connected, so just abort
            if ( closesocket( _wsaSocket ) == SOCKET_ERROR )
            {
                Trace::WriteLine( "Failed to close socket" );
                _DEBUG_ASSERT_( false );
            }
            // Leave the TCPService to close out event, since it created it
            // Need to wait until and sends and receives complete before cleaning the WSAOverlapped structures
            // and the events
            _state = ConnectionStatus::Dead;
        }
        else
        {
            _allowReconnect = false;
            TryLocalDisconnect();
        }
    }
}

void HamJet::Comms::Internet::Win32TCPClient::CloseSocket()
{
    if ( _wsaSocket == INVALID_SOCKET )
    {
        return;
    }
    BOOL dontLinger = TRUE;
    // Set "Don't Linger" to force closesocket to return immediately and all pending transfers to be cancelled
    if ( setsockopt( _wsaSocket, SOL_SOCKET, SO_DONTLINGER, (const char*)&dontLinger, sizeof( dontLinger ) ) != 0 )
    {
        Trace::WriteLine( "Set socket option failed - %d", WSAGetLastError() );
        _DEBUG_ASSERT_( false );
    }
    if ( closesocket( _wsaSocket ) != 0 )
    {
        Trace::WriteLine( "Close socket failed - %d", WSAGetLastError() );
        _DEBUG_ASSERT_( false );
    }
    _wsaSocket = INVALID_SOCKET;
    _receiveInProgress = false;
}

bool Win32TCPClient::CreateSocket()
{
    _wsaSocket = WSASocket( AF_INET, SOCK_STREAM, IPPROTO_TCP, nullptr, 0, WSA_FLAG_OVERLAPPED );

    if ( !CheckSocket() )
    {
        Trace::WriteLine( "Failed to create socket - %d", WSAGetLastError() );
        _DEBUG_ASSERT_( false );
        return false;
    }

    // Bind socket - this is necessary for using ConnectEx rather than WSAConnect
    struct sockaddr_in localAddress;
    ZeroMemory( &localAddress, sizeof( localAddress ) );
    localAddress.sin_family = AF_INET;
    localAddress.sin_addr.s_addr = INADDR_ANY;
    localAddress.sin_port = 0;
    int32_t result = bind( _wsaSocket, (SOCKADDR*)&localAddress, sizeof( localAddress ) );

    if ( result != NO_ERROR )
    {
        Trace::WriteLine( "bind failed: %d", WSAGetLastError() );
    }
    else
    {
        // Set the socket to be non-blocking
        u_long mode = 1;
        result = ioctlsocket( _wsaSocket, FIONBIO, &mode );
        if ( result != NO_ERROR )
        {
            Trace::WriteLine( "ioctlsocket failed with error: %d", result );
        }
    }

    return true;
}

bool Win32TCPClient::CheckSocket()
{
    if ( _wsaSocket == INVALID_SOCKET )
    {
        return false;
    }
    return true;
}

bool Win32TCPClient::ProcessEvents()
{
    if ( _wsaSocket == INVALID_SOCKET )
    {
        _DEBUG_ASSERT_( ( _state == ConnectionStatus::Dead ) ||
                        ( _state == ConnectionStatus::LocalDisconnected ) ||
                        ( _state == ConnectionStatus::NotConnected ) );
        return false;
    }

    if ( _localDisconnectPending )
    {
        TryLocalDisconnect();
    }

    bool moreToDo = false;

    DWORD bytesReceived = 0;
    DWORD flags = 0;

    if ( _state == ConnectionStatus::Connecting )
    {
        if ( !WSAGetOverlappedResult( _wsaSocket, &_connectOverlapped, &bytesReceived, FALSE, &flags ) )
        {
            int32_t error = WSAGetLastError();
            if ( error != WSA_IO_INCOMPLETE )
            {
                ConnectionFailed( error );
            }
            // else nothing received yet
        }
        else
        {
            Connected();
        }

    }
    else if ( _state == ConnectionStatus::Connected || _state == ConnectionStatus::LocalDisconnected )
    {
        if ( _receiveInProgress )
        {
            // Check Recv event
            if ( !WSAGetOverlappedResult( _wsaSocket, &_receiveOverlapped, &bytesReceived, FALSE, &flags ) )
            {
                int32_t error = WSAGetLastError();
                if ( error == WSAECONNRESET || error == WSAECONNABORTED || error == WSAENETRESET )
                {
                    HandleRemoteAbort();
                }
                else if ( error != WSA_IO_INCOMPLETE )
                {
                    Trace::WriteLine( "Error with WSAGetOverlappedResult for receive! %d", error );
                }
                // else nothing received yet
            }
            else
            {
                // Data received!
                _receiveInProgress = false;
                ( *_pdataReceivedHandler )( _remoteSocket, _receiveBuffer, bytesReceived );
                WSAResetEvent( _receiveOverlapped.hEvent );
                moreToDo |= TryReceive();
            }
        }
        else
        {
            moreToDo |= TryReceive();
        }
    }

    // Check Send Events
    for( auto& item : _transferItems )
    {
        if ( item.SendInProgress() )
        {
            DWORD bytesTransferred = 0;
            DWORD flags = 0;
            if ( !WSAGetOverlappedResult( _wsaSocket, &(item.WSAOverlapped), &bytesTransferred, FALSE, &flags ) )
            {
                int32_t error = WSAGetLastError();
                if ( error != WSA_IO_INCOMPLETE )
                {
                    Trace::WriteLine( "Error with WSAGetOverlappedResult for receive! %d", error );
                    item.Reset();
                }
                // else not sent yet
            }
            else
            {
                // Data sent!
                ( *_pdataSentHandler )( _remoteSocket, reinterpret_cast<uint8_t*>(item.WSABuffer.buf), ErrorOK );
                item.Reset();
            }
        }
    }

    return moreToDo;
}

void HamJet::Comms::Internet::Win32TCPClient::Connected()
{
    _state = ConnectionStatus::Connected;

    Trace::WriteLine( "Connection established (socket %d)", _wsaSocket );

    int32_t result = setsockopt( _wsaSocket, SOL_SOCKET, SO_UPDATE_CONNECT_CONTEXT, nullptr, 0 );
    if ( result != 0 ) {
        _DEBUG_ASSERT_( false );
        Trace::WriteLine( "SO_UPDATE_CONNECT_CONTEXT failed: %d", WSAGetLastError() );
    }

    TryReceive();
}

void Win32TCPClient::HandleRemoteDisconnect()
{
    if ( _state == ConnectionStatus::LocalDisconnected )
    {
        // The application has closed our side already, so we're ready to close the socket
        Abort();
    }
    else
    {
        _state = ConnectionStatus::RemoteDisconnected;
        if ( _pclientDisconnectedHandler != nullptr )
        {
            // A callback is set, so inform the application
            ( *_pclientDisconnectedHandler )( this, false );
        }
        else
        {
            // Our side of the connection is open, so we'll close the connection
            // and try and re-open it
            TryLocalDisconnect();
        }
    }
}

void Win32TCPClient::HandleRemoteAbort()
{
    Trace::WriteLine( "Connection aborted (socket %d)", _wsaSocket );
    if ( _state == ConnectionStatus::LocalDisconnected )
    {
        // The application has closed our side already, so we're ready to close the socket
        Abort();
    }
    else
    {
        if ( _pclientDisconnectedHandler != nullptr )
        {
            // A callback is set, so inform the application and
            // got to LocalDisconnected so that no more data may be sent
            _state = ConnectionStatus::LocalDisconnected;
            _allowReconnect = false;
            ( *_pclientDisconnectedHandler )( this, true );
        }
        else
        {
            _state = ConnectionStatus::NotConnected;
        }
        CloseSocket();
    }
}

void Win32TCPClient::HandleLocalDisconnect()
{
    if ( _state == ConnectionStatus::Connected ||
        _state == ConnectionStatus::Connecting )
    {
        _state = ConnectionStatus::LocalDisconnected;
    }
    else if ( _state == ConnectionStatus::RemoteDisconnected )
    {
        _state = ( _allowReconnect ) ? ConnectionStatus::NotConnected : ConnectionStatus::Dead;
        CloseSocket();
    }
}

void Win32TCPClient::TryLocalDisconnect()
{
    Trace::WriteLine( "Attempt local disconnect" );
    _localDisconnectPending = false;

    if ( _state == ConnectionStatus::NotConnected ||
        _state == ConnectionStatus::LocalDisconnected ||
        _state == ConnectionStatus::Dead )
    {
        _DEBUG_ASSERT_( false );
        return;
    }
    if ( shutdown( _wsaSocket, SD_SEND ) != SOCKET_ERROR )
    {
        HandleLocalDisconnect();
    }
    else
    {
        DWORD error = WSAGetLastError();
        Trace::WriteLine( "WSASendDisconnect failed %d", WSAGetLastError() );
        _DEBUG_ASSERT_( true );
        _localDisconnectPending = true;
    }
}

Win32TCPClient::TransferItem* Win32TCPClient::FreeTransferItem()
{
    for ( auto& item : _transferItems )
    {
        if ( !item.SendInProgress() )
        {
            return &item;
        }
    }
    return nullptr;
}

void Win32TCPClient::CheckEvents()
{
    // Time-out of 10 ms. Needed to allow the thread to be stopped.
    // The destructor will block for up to this amount of time
    // while it waits for the thread to be stopped
    // PENDING: May need to be adjusted
    static constexpr uint32_t timeout = 10;

    _threadFinished = false;

    while ( _runThread )
    {
        DWORD result = WSAWaitForMultipleEvents( sizeof( _events ), _events, FALSE, timeout, FALSE );
        if ( ( result >= WSA_WAIT_EVENT_0 ) && ( result < ( WSA_WAIT_EVENT_0 + sizeof( _events ) ) ) )
        {
            _socketEvent.Set();
        }
    }

    _threadFinished = true;
}

void Win32TCPClient::WaitThreadStopped()
{
    _runThread = false;
    while ( !_threadFinished )
    {
        Sleep( 5 );
    }
}

void Win32TCPClient::InitialiseConnectEx()
{
    DWORD dwBytes;

    // Dummy socket needed for WSAIoctl
    SOCKET dummySocket = socket( AF_INET, SOCK_STREAM, 0 );
    if ( dummySocket == INVALID_SOCKET )
    {
        return;
    }

    GUID guid = WSAID_CONNECTEX;
    WSAIoctl( dummySocket, SIO_GET_EXTENSION_FUNCTION_POINTER, &guid, sizeof( guid ),
              &_pconnectEx, sizeof( _pconnectEx ), &dwBytes, nullptr, nullptr );

    closesocket( dummySocket );

    _DEBUG_ASSERT_( _pconnectEx != nullptr );
}

void Win32TCPClient::ConnectionFailed( int32_t error )
{
    char remoteSocketDescription[TCPSocket::DescriptionLength];
    _remoteSocket.Description( remoteSocketDescription, sizeof( remoteSocketDescription ) );
    Trace::WriteLine( "Failed to establish connection to %s (socket %d) - %d", remoteSocketDescription, _wsaSocket, error );
    _state = ConnectionStatus::NotConnected;
}


void RunThread( void *parg )
{
    Win32TCPClient* pclient = static_cast<Win32TCPClient*>( parg );
    if ( pclient != nullptr )
    {
        pclient->CheckEvents();
    }
}

