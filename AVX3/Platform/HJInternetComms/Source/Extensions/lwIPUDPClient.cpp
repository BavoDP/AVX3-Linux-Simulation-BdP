/// UDP Server using the lwIP stack
///

#include <string.h>
#include "HJInternetComms/Extensions/lwIPUDPClient.h"
#include "HJInternetComms/InternetStack.h"
#include "HJTypes/Convert.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Threading/ThreadHelper.h"
#include "HamRTime/Timing/SystemTick.h"
#include "HJInternetComms/Extensions/lwIPAddress.h"

using namespace HamJet::Comms::Internet;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Threading;
using namespace HamJet::RTE::Timing;
using HamJet::RTE::Collections::Span;


// lwIP callbacks
// You can't create C function pointers to a C++ object instance method, so
// instead we define file-scope extern functions and pass those. They in turn
// use a file-scope pointer to a functor to find the lwIPUDPClient to route the
// callback to (equivalently we could just use a file-scope pointer to the
// lwIPUDPService instance but then we'd have to expose the Client method). The
// disadvantage of this method is the callback methods of lwIPUDPClient are
// exposed in the interface, but I don't think that's the end of the world.
extern "C"
{
    void lwIPUDPReceiveCallback( void* parg, struct udp_pcb* ppcb, struct pbuf* ppbuf, const ip_addr_t* paddr, u16_t port )
    {
        if ( parg == nullptr )
        {
            _DEBUG_ASSERT_( false );
            return;
        }
        // We know parg is an lwIPUDPClient as when the Server is constructed it sets the callback via udp_recv up with
        // its this pointer. So this downcast is safe.
        return static_cast<lwIPUDPClient*>( parg )->lwIPReceiveCallback( ppcb, ppbuf, paddr, port );
    }

}

ErrorNo lwIPUDPClient::Send( uint8_t* pdata, uint16_t dataLength )
{
    // PENDING: Using InternetStack here adds an unnecessary coupling that could
    // be avoided by e.g. passing in the thread ID or a functor... or just making the client
    // thread safe
    _TRACE_ASSERT_( ThreadHelper::ID() == InternetStack::ThreadID() );

    if ( _ppcb == nullptr )
    {
        // Shouldn't really happen
        _DEBUG_ASSERT_( false );
        return ErrorNo::ErrorNotInitialised;
    }

    pbuf* pbuffer = pbuf_alloc(PBUF_TRANSPORT, dataLength, PBUF_RAM);
    memcpy( pbuffer->payload, pdata, dataLength ) ;

    ip_addr_t address = ConvertToIPAddr( _socket.Address );
    err_t result = udp_sendto( _ppcb, pbuffer, &address, _socket.Port );
    pbuf_free( pbuffer );

    if ( result == ERR_OK )
    {
        return ErrorNo::ErrorOK;
    }
    else if ( result == ERR_MEM )
    {
        return ErrorNo::ErrorNoMem;
    }
    else if ( result == ERR_RTE )
    {
        // Could not find route to destination address.
        return ErrorNo::ErrorNoDevice;
    }
    else if ( result == ERR_VAL )
    {
        // No PCB or PCB is dual-stack
        return ErrorNo::ErrorInvalid;
    }
    else
    {
        Trace::WriteLine( "udp_send unexpected error %d", result );
        _DEBUG_ASSERT_( false );
        return ErrorNo::ErrorUnknown;
    }
}

bool lwIPUDPClient::OpenPort( UDPSocket socket, DataReceivedHandler* pdataReceivedHandler )
{
    // Has no effect if not open, so just call it and it will clean up first if needed:
    ClosePort();

    // Open a new Port:
    _ppcb = udp_new();
    if ( _ppcb == nullptr )
    {
        // Failed to open. Leave closed.
        return false;
    }

    _socket = socket;
    _pdataReceivedHandler = pdataReceivedHandler;
    // Bind on the lwIPEthernetInterface's netif
    udp_bind( _ppcb, IP4_ADDR_ANY, _socket.Port );
    udp_recv( _ppcb, ::lwIPUDPReceiveCallback, static_cast<void*>( this ) );
    return true;
}

void lwIPUDPClient::ClosePort()
{
    if ( _ppcb != nullptr )
    {
        udp_recv( _ppcb, nullptr, nullptr );
        udp_disconnect( _ppcb );
        udp_remove( _ppcb );
        _ppcb = nullptr;
    }
}

void lwIPUDPClient::lwIPReceiveCallback( udp_pcb* ppcb, pbuf* ppbuf, const ip_addr_t* paddr, u16_t port )
{
    if ( ppcb == nullptr|| _pdataReceivedHandler == nullptr || ppcb != _ppcb )
    {
        // This Port has likely been closed, but the handler hasn't been de-registered.
        // This could just be a race condition, but we do attempt to de-register the callback first,
        // so it is more likely to be a bug (such as copying a UDPClient to another memory location after it has been opened).
        // Drop the packet, however still free the buffer before returning so we don't leak memory.
        _DEBUG_ASSERT_( false );
        pbuf_free( ppbuf );
        return;
    }

    if ( ppbuf != nullptr )
    {
        pbuf* pnext = ppbuf;
        while ( pnext != nullptr )
        {
            const UDPSocket remoteSocket{ ConvertFromIPAddr( paddr ), port };
            ( *_pdataReceivedHandler )( remoteSocket, static_cast<const uint8_t*>( pnext->payload ), pnext->len );
            pnext = pnext->next;
        }
        pbuf_free( ppbuf );
    }
}
