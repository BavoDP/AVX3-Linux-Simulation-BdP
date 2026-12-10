/// A ICMP Ping client using the lwIP stack
///
/// The implementation is shamelessly heavily inpired by
/// https://github.com/goertzenator/lwip/blob/master/contrib-1.4.0/apps/ping/ping.c
///

#include "lwip/icmp.h"
#include "lwip/inet_chksum.h"

#include "HJInternetComms/Extensions/lwIPPingClient.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Timing/SystemTick.h"

using namespace HamJet::Comms::Internet;
using namespace HamJet::RTE::Timing;

// lwIP callback
extern "C"
{
    u8_t lwIPRawReceiveCallback(void *parg, struct raw_pcb *ppcb, struct pbuf* ppbuf, const ip_addr_t* paddr)
    {
        // Blindly cast and hope for the best!
        lwIPPingClient* pclient = static_cast<lwIPPingClient*>( parg );
        if (pclient == nullptr)
        {
            _DEBUG_ASSERT_(false);
            return 0;
        }
        return pclient->lwIPRawReceive( ppcb, ppbuf, paddr );
    }
}

lwIPPingClient::lwIPPingClient() :
    _presponseHandler( nullptr ),
    _timeout(0), _pingSendTime(0), _sendCount(0), _pcancel(nullptr),
    _ppcb( nullptr)
{
    // Don't try and initialise the PCB yet as that way this class can be created before lwIP is Init'ed
    // We'll try and get a pcb the first time we need one
}

bool lwIPPingClient::Ping( HamJet::Types::HJTypes::IPv4Address target, uint32_t timeout, PingResponseHandler& responseHandler,
                           int32_t sendCount /*=1*/, uint32_t pingInterval /*=_DefaultPingInterval*/,
                           const bool* pcancel /*= nullptr*/ )
{

    if ( InUse() || ( target == HamJet::Types::HJTypes::IPv4Address::Invalid ) )
    {
        // Ping request in process, or invalid target
        return false;
    }

    _presponseHandler = &responseHandler;
    _timeout = timeout;
    _target = target;
    _sendCount = sendCount;
    _pingInterval = pingInterval;
    _pcancel = pcancel;
    return true;
}

void lwIPPingClient::Tick()
{
    if ( !InUse() )
    {
        // Nothing to do
        return;
    }
    if ( (_pcancel != nullptr) && (*_pcancel) )
    {
        // We've been canceled
        Reset();
    }
    else if ( _timer.IsExpired() )
    {
        HandleTimerExpiry();
    }
    else if ( !_timer.IsRunning() )
    {
        // If we're In-Use and not waiting for something
        // to happen it must be time to send a ping!
        SendPing();
    }
    // else nothing to do
}

void lwIPPingClient::SendPing()
{
    if (_sendCount > 0)
    {
        _sendCount--;
    }
    if ( _ppcb == nullptr )
    {
        _ppcb = raw_new( IP_PROTO_ICMP );
        _DEBUG_ASSERT_( _ppcb != nullptr );
        if ( _ppcb != nullptr )
        {
            raw_recv( _ppcb, lwIPRawReceiveCallback, this );
            raw_bind( _ppcb, IP_ADDR_ANY );
        }
    }
    bool sent = false;

    if ( _ppcb != nullptr )
    {
        ip_addr_t address;
        IP4_ADDR( &address,
                    _target.Address0,
                    _target.Address1,
                    _target.Address2,
                    _target.Address3
        );

        size_t ping_size = sizeof(icmp_echo_hdr) + _PingDataSize;

        // Allocate a chain of pbuffers
        pbuf* ppbuf = pbuf_alloc(PBUF_IP, (u16_t)ping_size, PBUF_RAM);

        if ( ppbuf != nullptr )
        {
            // For convenience sake, only handle the case where the entire ping
            // can be contained in one pbuf. This will always be the case as long
            // as the buffer sizes in lwipopts are big enough
            _DEBUG_ASSERT_( (ppbuf->len == ppbuf->tot_len) && (ppbuf->next == nullptr) );
            if ( (ppbuf->len == ppbuf->tot_len) && (ppbuf->next == nullptr) )
            {
                icmp_echo_hdr* pechoHeader = (icmp_echo_hdr*)ppbuf->payload;

                _pingSendTime = SystemTick::GetTickCount();

                ICMPH_TYPE_SET(pechoHeader, ICMP_ECHO);
                ICMPH_CODE_SET(pechoHeader, 0);
                pechoHeader->id = _Identifer;
                pechoHeader->seqno = htons(_pingSendTime & 0xFFFF);
                pechoHeader->chksum = 0;

                // Fill the additional data buffer with some data
                for ( uint32_t i = 0; i < _PingDataSize; i++ )
                {
                    ((uint8_t*)(ppbuf->payload))[sizeof(icmp_echo_hdr) + i] = (uint8_t) i;
                }

                sent = ( raw_sendto( _ppcb, ppbuf, &address ) == ERR_OK );
            }
            pbuf_free( ppbuf );
        }
    }
    if ( sent )
    {
        _timer.Start( _timeout );
    }
    else
    {
        if ( _presponseHandler != nullptr )
        {
            (*_presponseHandler)( false, 0 );
        }
        if ( _sendCount == 0 )
        {
            Reset();
        }
        else
        {
            // Wait for a bit then try again
            _timer.Start( _pingInterval );
            _pingSendTime = 0;
        }
    }
}

void lwIPPingClient::HandleTimerExpiry()
{
    _timer.Stop();
    if ( AwaitingResponse() )
    {
        if ( _presponseHandler != nullptr )
        {
            (*_presponseHandler)( false, _timeout );
        }
        if (_sendCount == 0)
        {
            Reset();
        }
    }
    else
    {
        // The timer expired but we weren't awaiting a response
        // so we must have been waiting to try to send again
        // No action required, we'll send the ping next tick
    }
}

bool lwIPPingClient::lwIPRawReceive( raw_pcb* ppcb, pbuf* ppbuf, const ip_addr_t* paddr )
{
    (void)ppcb;
    (void)paddr;

    if ( !InUse() || ( ppbuf == nullptr ))
    {
        return 0;
    }

    bool accept = false;
    icmp_echo_hdr* pechoHeader = (icmp_echo_hdr*)( ((uint8_t*)ppbuf->payload) + PBUF_IP_HLEN);
    if ( ( pechoHeader->type == 0 ) &&
         ( pechoHeader->code == 0 ) &&
         ( pechoHeader->id == _Identifer ) &&
         ( pechoHeader->seqno = (_pingSendTime && 0xFFFF) ) )
    {
        uint32_t responseTime = SystemTick::GetTickCount() - _pingSendTime;
        accept = true;
        if ( _presponseHandler != nullptr )
        {
            (*_presponseHandler)( true, responseTime );
        }
        if ( _sendCount == 0 )
        {
            Reset();
        }
        else
        {
            // Stop the timer - this will trigger a new Ping to be sent next tick
            _timer.Start( _pingInterval );
            _pingSendTime = 0;
        }
    }

    if (accept)
    {
        pbuf_free( ppbuf );
    }

    return accept;
}

void lwIPPingClient::Reset()
{
    _timeout = 0;
    _pingSendTime = 0;
    _presponseHandler = nullptr;
    _pcancel = nullptr;
    _sendCount = 0;
    _pingInterval = 0;
    _target = HamJet::Types::HJTypes::IPv4Address::Invalid;
    _timer.Stop();
}

bool lwIPPingClient::InUse()
{
    return (_timeout != 0);
}

bool lwIPPingClient::AwaitingResponse()
{
    return (_pingSendTime != 0);
}