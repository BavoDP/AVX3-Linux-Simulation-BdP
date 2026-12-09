/// TCP Client using the lwIP stack
/// There are two "modes" the client can be established in depending on which
/// constructor is called:
///   * Connection to a remote server. In this case, a connection is only
///     established when the application tries to Send. After that we don't close the
///     connection unless the Client is closed. After two hours of inactivity, lwIP
///     will send KeepAlive packets to determine if the remote is still connected. If
///     the connection is lost due to the remote sending a RST or not ACKing sent
///     packets, we will try and re-establish the connection whenever the user tries
///     to Send. If the remote closes their side of the connection by sending a FIN
///     we will close our connection, then try and re-establish the next time the
///     user calls Send.
///   * Connection from a remote client, with us as the server. In this case the
///     connection is already established. If the remote closes the connection, we
///     don't attempt to re-establish the connection, but inform the application
///     using the ClientDisconnectedHandler.
/// In both cases, we don't set the state of the client to "Dead" (Which signals
/// to the TCPService that it can be de-allocated) until the application has
/// called Close or Abort to indicate they're done with the client.
///

#include "HJInternetComms/Extensions/lwIPTCPClient.h"
#include "HJInternetComms/Extensions/lwIPTCPService.h"
#include "HJInternetComms/InternetStack.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Threading/ThreadHelper.h"
#include "HamRTime/Timing/SystemTick.h"

using namespace HamJet::Comms::Internet;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Threading;
using namespace HamJet::RTE::Timing;


// lwIP callbacks
// You can't create C function pointers to a C++ object instance method, so
// instead we define file-scope extern functions and pass those. They in turn
// use a file-scope pointer to a functor to find the lwIPTCPClient to route the
// callback to (equivalently we could just use a file-scope pointer to the
// lwIPTCPService instance but then we'd have to expose the Client method). The
// disadvantage of this method is the callback methods of lwIPTCPClient are
// exposed in the interface, but I don't think that's the end of the world.
extern "C"
{
    err_t lwIPTCPConnectedCallback(void *parg, struct tcp_pcb *ppcb, err_t err)
    {

        lwIPTCPClient* pclient = lwIPTCPService::Client(parg);
        if (pclient == nullptr)
        {
            _DEBUG_ASSERT_(false);
            return ERR_ARG;
        }
        return pclient->lwIPConnectedCallback(ppcb, err);
    }

    void lwIPTCPErrorCallback(void *parg, err_t err)
    {
        lwIPTCPClient* pclient = lwIPTCPService::Client(parg);
        if (pclient == nullptr)
        {
            _DEBUG_ASSERT_(false);
            return;
        }
        return pclient->lwIPErrorCallback(err);
    }

    err_t lwIPTCPSentCallback(void *parg, struct tcp_pcb *ppcb, uint16_t len)
    {
        lwIPTCPClient* pclient = lwIPTCPService::Client(parg);
        if (pclient == nullptr)
        {
            _DEBUG_ASSERT_(false);
            return ERR_ARG;
        }
        return pclient->lwIPSentCallback(ppcb, len);
    }

    err_t lwIPTCPReceiveCallback(void *parg, struct tcp_pcb *ppcb, pbuf* ppbuf, err_t err)
    {
        lwIPTCPClient* pclient = lwIPTCPService::Client(parg);
        if (pclient == nullptr)
        {
            _DEBUG_ASSERT_(false);
            return ERR_ARG;
        }
        return pclient->lwIPReceiveCallback(ppcb, ppbuf, err);
    }

}

/// Send some data to a remote host identified by address and port
/// psentCallback will be called on successful transmission of all of the data,
/// or on error
///
ErrorNo lwIPTCPClient::Send( uint8_t* pdata, uint16_t dataLength )
{
    // PENDING: Using InternetStack here adds an unnecessary coupling that could
    // be avoided by e.g. passing in the thread ID or a functor... or just making the client
    // thread safe
    _TRACE_ASSERT_( ThreadHelper::ID() == InternetStack::ThreadID() );

    if ( _state == ConnectionStatus::Dead || _state == ConnectionStatus::LocalDisconnected )
    {
        // The application has told us to close, or there was an Abort (and they
        // have been told); they shouldn't be trying to send more data!
        _DEBUG_ASSERT_(false);
        return ErrorIllegal;
    }
    if (_ppcb == nullptr)
    {
        // This can happen following a Remote Disconnect
        CreatePCB();
        if (_ppcb == nullptr)
        {
            return ErrorInternal;
        }
    }
    if ( _localDisconnectPending )
    {
        // A local disconnect is pending - don't send any more data
        return (_allowReconnect) ? ErrorAgain : ErrorIllegal;
    }
    uint16_t sendBufferSize = tcp_sndbuf(_ppcb);
    if ( dataLength > sendBufferSize )
    {
        // lwIP has no space right now - try again later
        // NOTE that this just checks there is enough buffer memory... but since
        // we use zero-copy sending we don't actually use the buffer up, but we do use up
        // pbufs. For zero-copy sending ROM pbufs are used, the number of which is controlled by MEMP_NUM_PBUF
        // So even if this test succeeds, the call to tcp_write may still return ERR_MEM
        return ErrorNoMem;
    }
    if (_sendQueue.IsFull())
    {
        // The "send queue" is simply the lwIPTCPClients
        // way of book-keeping outgoing messages so it can call the
        // application callback at an appropriate point. It should be big enough
        // so that it never fills up if lwIP can accept more traffic
        return ErrorNoSpace;
    }
    ErrorNo status = ErrorOK;

    if ( _state == ConnectionStatus::NotConnected )
    {
        ip_addr_t address;
        IP4_ADDR( &address,
                  _remoteSocket.Address.Address0,
                  _remoteSocket.Address.Address1,
                  _remoteSocket.Address.Address2,
                  _remoteSocket.Address.Address3
        );
        err_t connectResult = tcp_connect( _ppcb, &address, _remoteSocket.Port, ::lwIPTCPConnectedCallback );
        if ( connectResult != ERR_OK )
        {
            // Didn't manage to connect. Annoyingly lwIP doesn't expose the
            // method to free PCBs. So we'll leave this connection set up - it may get recycled later
            // but with the PCB in place
            status = ErrorAgain;
        }
        else
        {
            _state = ConnectionStatus::Connecting;
        }

    }

    if (status == ErrorOK)
    {
        _DEBUG_ASSERT_( _state == ConnectionStatus::Connecting ||
                        _state == ConnectionStatus::Connected );

        // We are either opening or open. Even if we're only opening, it's ok
        // to write data - it will automatically get sent after the final ACK of the
        // three-way handshake
        // PENDING - Setting apiflags = 0. The flags are
        //  -> TCP_WRITE_FLAG_COPY (0x01) data will be copied into memory belonging to the stack
        //  -> TCP_WRITE_FLAG_MORE (0x02) for TCP connection, PSH flag will not be set on last segment sent,
        // So we're requiring pdata is valid until the transmission is complete and the callback is called.
        // Need to consider if this is what we want.
        err_t result = tcp_write( _ppcb, pdata, dataLength, 0 );
        if ( result == ERR_OK)
        {
            TransferItem *pitem = _sendQueue.Head();
            if ( pitem == nullptr )
            {
                // Shouldn't happen as we checked above that we had space
                //_DEBUG_ASSERT_(false);
            }
            else
            {
                pitem->pData = pdata;
                pitem->RemainingBytes = dataLength;
                pitem->TimeEnqueued = SystemTick::GetTickCount();
                _sendQueue.Enqueue();
            }
            if (_state == ConnectionStatus::Connected)
            {
                // Kick lwIP to actually send
                // If the connection is still opening this will happen automatically
                // when the connection opens
                // PENDING - not sure we need to (or even should) call this manually. The documentation says "It waits in
                // the expectation of more data being sent soon (as it can send them more efficiently by
                // combining them together). To prompt the system to send data now, call tcp_output()
                // after calling tcp_write().". But what else triggers the send?
                tcp_output(_ppcb);
            }
        }
        else if ( result == ERR_MEM )
        {
            status = ErrorNoMem;
        }
        else
        {
            // Shouldn't happen as we checked above that we had space
            _DEBUG_ASSERT_( false );
            status = ErrorUnknown;
        }
    }

    return status;
}

uint32_t lwIPTCPClient::BytesCanSend()
{
    if ( _state == ConnectionStatus::Dead ||
         _state == ConnectionStatus::LocalDisconnected ||
         _ppcb == nullptr )
    {
        return 0;
    }
    return tcp_sndbuf(_ppcb);
}

void lwIPTCPClient::Close()
{
    // PENDING - If _state is LocalDisconnected:
    //           - an error has occurred and lwIP has already aborted the PCB (in which case we can go to Dead here) OR
    //           - a Close ocurred and we're waiting for RemoteDisconnect (in which case we have to wait for lwIP to call the callback - we CAN'T got to Dead)
    //           - this is a client initiated from a Listener, the remote client disconnected and we're waiting for the application to call Close (OK to go to Dead)
    //           We don't know if it's ok to go to Dead or not!
    if ( _state == ConnectionStatus::Dead ||
         _state == ConnectionStatus::LocalDisconnected )
    {
        // Already dead or closed
        _state = ConnectionStatus::Dead;
        return;
    }
    _closeNeeded = true;
    _allowReconnect = false;
}

void lwIPTCPClient::Abort()
{
    if ( _state == ConnectionStatus::Dead )
    {
        // Already dead
        return;
    }
    // PENDING - See the PENDING in the Close method about LocalDisconnected. It isn't really safe to do an Abort in ANY of those cases as ppcb will be nullptr
    _abortNeeded = true;
    _allowReconnect = false;
}

void lwIPTCPClient::CreatePCB()
{
    if (_ppcb != nullptr)
    {
        // Should NEVER call this when we already have a PCB!
        _DEBUG_ASSERT_(false);
        return;
    }
    _ppcb = tcp_new();
    if (_ppcb != nullptr)
    {
        SetPCBCallbacks();
    }
}

void lwIPTCPClient::SetPCBCallbacks()
{
    if (_ppcb != nullptr)
    {
        // Set up callbacks
        tcp_arg(_ppcb, this);
        tcp_err(_ppcb, ::lwIPTCPErrorCallback);
        tcp_recv(_ppcb, ::lwIPTCPReceiveCallback);
        tcp_sent(_ppcb, ::lwIPTCPSentCallback);
    }
}

void lwIPTCPClient::ClearPCBCallbacks()
{
    if (_ppcb != nullptr)
    {
        // Clear callbacks
        tcp_arg(_ppcb, nullptr);
        tcp_err(_ppcb, nullptr);
        tcp_recv(_ppcb, nullptr);
        tcp_sent(_ppcb, nullptr);
    }
}


err_t lwIPTCPClient::lwIPConnectedCallback(tcp_pcb *ppcb, err_t err)
{
   _state = ConnectionStatus::Connected;
    return ERR_OK;
}

void lwIPTCPClient::lwIPErrorCallback(err_t err)
{
    // If a connection is aborted because of an error, the application is
    // alerted of this event by the err callback. Errors that might abort a
    // connection are when there is a shortage of memory. The callback function
    // to be called is set using the tcp_err() function.

    // err: Error code to indicate why the pcb has been closed ERR_ABRT: aborted
    // through tcp_abort or by a TCP timer ERR_RST: the connection was reset by
    // the remote host

    // The corresponding PCB is already freed when this callback is called!
    _ppcb = nullptr;

    // PENDING - Our ErrorNo doesn't have a way of expressing "remote device error"
    //           Use ErrorDevice as the closest
    ErrorNo error = (err == ERR_ABRT) ? ErrorTimeout : ErrorDevice;

    HandleConnectionAborted( error );
}

err_t lwIPTCPClient::lwIPSentCallback(tcp_pcb *ppcb, uint16_t len)
{
    if (_sendQueue.IsEmpty())
    {
        _DEBUG_ASSERT_(false);
        // Weren't expecting to send any data.
        // PENDING - what to return here?
        return ERR_OK;
    }

    while( !_sendQueue.IsEmpty() && ( len > 0 ) )
    {
        TransferItem* poldestTransfer = _sendQueue.Tail();
        if (poldestTransfer->RemainingBytes <= len)
        {
            if (_pdataSentHandler != nullptr )
            {
                (*_pdataSentHandler)( _remoteSocket, poldestTransfer->pData, ErrorOK );
            }
            _sendQueue.Dequeue();
            len -= poldestTransfer->RemainingBytes;
        }
        else
        {
            poldestTransfer->RemainingBytes -= len;
            len = 0;
        }
    }

    if (len != 0)
    {
        // Can't account for all the data
        // PENDING - do something about it?
        _DEBUG_ASSERT_(false);
    }

    return ERR_OK;
}

err_t lwIPTCPClient::lwIPReceiveCallback(tcp_pcb *ppcb, pbuf *ppbuf, err_t err)
{
    if ( ppcb == nullptr || _pdataReceivedHandler == nullptr || ppcb != _ppcb )
    {
        // Something is wrong, however still return ERR_OK to "accept"
        // the data otherwise lwIP will keep on trying to give it to us,
        // and it's unlikely the reason we got here will magically correct itself
        _DEBUG_ASSERT_(false);
        pbuf_free(ppbuf);
        return ERR_OK;
    }

    if ( ppbuf == nullptr )
    {
        // This indicates that the remote host has closed their side of connection
        HandleRemoteDisconnect();
    }
    else
    {
        pbuf* pnext = ppbuf;
        while ( pnext != nullptr )
        {
            (*_pdataReceivedHandler)( _remoteSocket, static_cast<uint8_t*>(pnext->payload), pnext->len );
            pnext = pnext->next;
        }
        tcp_recved( _ppcb, ppbuf->tot_len );
        pbuf_free(ppbuf);
    }

    return ERR_OK;
}

void lwIPTCPClient::Tick()
{
    if ( _abortNeeded )
    {
        _abortNeeded = false;
        _closeNeeded = false;
        DoAbort();
        _state = ConnectionStatus::Dead;
    }
    else if ( _closeNeeded )
    {
        _closeNeeded = false;
        if ( _state == ConnectionStatus::NotConnected )
        {
            // Not actually connected, so just abort
            DoAbort();
            _state = ConnectionStatus::Dead;
        }
        else
        {
            TryLocalDisconnect();
        }
    }

    if ( _localDisconnectPending )
    {
        TryLocalDisconnect();
    }

    if ( ( _state != ConnectionStatus::Dead ) &&
         ( !_sendQueue.IsEmpty() ) &&
         ( ( SystemTick::GetTickCount() - _sendQueue.Tail()->TimeEnqueued ) > _SendTimeout ) )
    {
        DoAbort();
        // Haven't got an ack from a send. Assume the worst.... half-open connection
        HandleConnectionAborted( ErrorTimeout );
    }
}

void lwIPTCPClient::HandleRemoteDisconnect()
{
    if ( _state == ConnectionStatus::LocalDisconnected )
    {
        // The application has closed our side already, so we're now dead
        // lwIP wil automatically free the pcb
        _state = ConnectionStatus::Dead;
        ClearPCBCallbacks();
    }
    else
    {
        _state = ConnectionStatus::RemoteDisconnected;
        // _pclientDisconnectedHandler is only set for clients created for
        // connections created by a listening TCP port (i.e. where we are the server)
        if (_pclientDisconnectedHandler != nullptr)
        {
            // A callback is set, so inform the application
            (*_pclientDisconnectedHandler)(this, false);
        }
        else
        {
            // Our side of the connection is open, so we'll close the connection
            // and try and re-open it
            TryLocalDisconnect();
        }
    }
}

void lwIPTCPClient::HandleLocalDisconnect()
{
    if ( _state == ConnectionStatus::Connected ||
         _state == ConnectionStatus::Connecting )
    {
        _state = ConnectionStatus::LocalDisconnected;
    }
    else if ( _state == ConnectionStatus::RemoteDisconnected )
    {
        _state = (_allowReconnect) ? ConnectionStatus::NotConnected : ConnectionStatus::Dead;
    }
}


void lwIPTCPClient::HandleConnectionAborted( ErrorNo error )
{
    // Notify the user that all transfers have failed
    while( !_sendQueue.IsEmpty() )
    {
        TransferItem item = (*_sendQueue.Tail());
        if (_pdataSentHandler != nullptr )
        {
            (*_pdataSentHandler)( _remoteSocket, item.pData, error );
        }
        _sendQueue.Dequeue();
    }

    // _pclientDisconnectedHandler is only set for clients created for
    // connections created by a listening TCP port (i.e. where we are the server)
    if (_pclientDisconnectedHandler != nullptr)
    {
        (*_pclientDisconnectedHandler)(this, true);
        // PENDING - Setting LocalDisconnected here is a little suspect because normally that is how we
        // indicate that the user is OK for us to de-allocate this TCPClient, but they haven't done so at this point - we still need them to call Close
        _state = ConnectionStatus::LocalDisconnected;
        _allowReconnect = false;
        // Don't go to Dead yet as that would cause the class to be
        // de-allocated. Have to get the client to call Close first.
    }
    else
    {
        // We'll try and get a new PCB, but we won't re-establish the connection until
        // needed by the user
        CreatePCB();
        _state = ConnectionStatus::NotConnected;
    }
}

void lwIPTCPClient::TryLocalDisconnect()
{
    if ( _state == ConnectionStatus::NotConnected ||
         _state == ConnectionStatus::LocalDisconnected ||
         _state == ConnectionStatus::Dead )
    {
        _DEBUG_ASSERT_(false);
        return;
    }

    if ( tcp_close(_ppcb) == ERR_OK )
    {
        _ppcb = nullptr;
        _localDisconnectPending = false;
        HandleLocalDisconnect();
    }
    else
    {
        _localDisconnectPending = true;
    }
}

void lwIPTCPClient::DoAbort()
{
    ClearPCBCallbacks();

    // PENDING - _ppcb should never be null here. Calling tcp_abort on a null pcb cases lwIP to trace assert.
    // That's a little over the top, and a nullptr check plus debug assert would be sufficient here.
    // However to debug the ProgramAborts seen on the rig, temporarily trace asserting here as if we see the ProgramAbort
    // on the rig again this will tell us if its us calling tcp_abort on a null pcb or lwIP itself.
    _TRACE_ASSERT_( _ppcb != nullptr );
    tcp_abort( _ppcb );
    _ppcb = nullptr;
}