/// A TCP echo server.
/// Will accept connections from any client, and will echo
/// back any data the host sends, until the client disconnects at which point
/// it will also disconnect. Useful for testing, but not much else.
/// Involves a lot of copying so not useful for throughput/performance tests
///

#include "HJInternetComms/TCPEchoServer.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Math.h"

#include <string.h>

using namespace HamJet::Comms::Internet;
using namespace HamJet::RTE::Math;
using HamJet::RTE::Patterns::Function;
using HamJet::RTE::Collections::MinQueue;

ErrorNo TCPEchoServer::_status = ErrorNotInitialised;
Function<bool, TCPClient*> TCPEchoServer::_clientConnectedHandler( &TCPEchoServer::HandleClientConnected );
Function<void, TCPClient*, bool> TCPEchoServer::_clientDisconnectedHandler( &TCPEchoServer::HandleClientDisconnected );
Function<void, const TCPSocket&, uint8_t*, uint32_t> TCPEchoServer::_dataReceivedHandler( &TCPEchoServer::HandleDataReceived );
Function<void, const TCPSocket&, uint8_t*, ErrorNo> TCPEchoServer::_dataSentHandler( &TCPEchoServer::HandleDataSent );
TCPEchoServer::BufferQueue* TCPEchoServer::_pbufferQueue = nullptr;
bool TCPEchoServer::_clientDisconnected = false;
bool TCPEchoServer::_sendInProgress = false;


TCPSocket::PortNumber TCPEchoServer::_port = 7;
TCPClient* TCPEchoServer::_pclient = nullptr;

void TCPEchoServer::Init( BufferQueue& bufferQueue, TCPSocket::PortNumber port )
{
    _pbufferQueue = &bufferQueue;
    _port = port;
    if ( TCPService::Exists() )
    {
        TCPService::Instance().StartListening( _port, &_clientConnectedHandler,
                                               &_clientDisconnectedHandler, &_dataSentHandler,
                                               &_dataReceivedHandler );
    }
}

bool TCPEchoServer::HandleClientConnected( TCPClient* pclient )
{
    if ( ( _pclient != nullptr ) || ( pclient == nullptr ) )
    {
        // A client is already connected - don't accept
        // the connection
        return false;
    }
    // Accept the connection, store the client pointer
    // and await some data
    _pclient = pclient;
    return true;
}

void TCPEchoServer::HandleClientDisconnected( TCPClient* pclient, bool isAbort )
{
    if ( ( pclient != _pclient ) || ( pclient == nullptr ) || ( _pclient == nullptr ) )
    {
        _DEBUG_ASSERT_( false );
        return;
    }
    // Bye bye
    TryDisconnect();
}

void TCPEchoServer::HandleDataReceived( const TCPSocket& socket, uint8_t* pdata, uint32_t dataLength )
{
    if ( ( _pclient == nullptr ) ||
         ( socket != _pclient->RemoteSocket() ) ||
         ( pdata == nullptr ) ||
         ( _pbufferQueue == nullptr ) )
    {
        _DEBUG_ASSERT_( false );
        return;
    }
    if ( _pbufferQueue->IsFull() )
    {
        // No space
        return;
    }
    Buffer* pbuffer = _pbufferQueue->Head();
    // If the received data is longer than a buffer, just truncate
    pbuffer->Length = Min( dataLength, BufferSize );
    pbuffer->IsSending = false;
    memcpy( pbuffer->Data, pdata, pbuffer->Length );
    _pbufferQueue->Enqueue();
    TrySend();
}

void TCPEchoServer::HandleDataSent( const TCPSocket& socket, uint8_t* psentData, ErrorNo result )
{
    if ( psentData == nullptr || _pbufferQueue == nullptr ||
         _pclient == nullptr ||
         socket != _pclient->RemoteSocket() ||
         _pbufferQueue->IsEmpty() )
    {
        _DEBUG_ASSERT_( false );
        return;
    }
    if ( result != ErrorOK )
    {
        // Failed to send - never mind
    }

    if ( _pbufferQueue->Tail()->Data != psentData )
    {
        // That's odd!
        _DEBUG_ASSERT_( false );
        return;
    }
    // Reset and dequeue buffer
    _pbufferQueue->Tail()->Length = 0;
    _pbufferQueue->Tail()->IsSending = false;
    _pbufferQueue->Dequeue();

    if ( !_sendInProgress )
    {
        TrySend();
    }
}

void TCPEchoServer::TrySend()
{
    if ( _pclient == nullptr || _pbufferQueue == nullptr )
    {
        // Don't DEBUG ASSERT here - it's OK to try to send
        // even if the client is nullptr
        return;
    }

    for ( auto& buffer : *_pbufferQueue )
    {
        if ( ( !buffer.IsSending ) && ( _pclient->BytesCanSend() > buffer.Length ) )
        {
            buffer.IsSending = true;
            _sendInProgress = true;
            _pclient->Send( buffer.Data, buffer.Length );
            _sendInProgress = false;
        }
    }

    if ( _clientDisconnected )
    {
        TryDisconnect();
    }
}

void TCPEchoServer::TryDisconnect()
{
    if ( _pbufferQueue != nullptr && _pbufferQueue->IsEmpty() )
    {
        _pclient->Close();
        _pclient = nullptr;
        _clientDisconnected = false;
    }
    else
    {
        // Try later
        _clientDisconnected = true;
    }
}
