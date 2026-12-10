/// A ICMP Ping client using the lwIP stack
///
/// Note that there is currently NO TCP/IP stack abstraction for this (e.g. no
/// base PingClient) because the only intended use case for this is in HWV which
/// is embedded-only. If you need it on another platform, consider adding a
/// generic PingClient.
///

#pragma once

#include <cstddef>

#include "lwIP/raw.h"
#include "lwIP/pbuf.h"

#include "HamRTime/Patterns/Highlander.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HJTypes/Types.h"

namespace HamJet::Comms::Internet
{

/// Functor to be called when a ping response is received, or the request failed
/// First argument is true on success, false otherwise
/// Second is the response time in ticks
///
using PingResponseHandler = HamJet::RTE::Patterns::IFunctor<void, bool, uint32_t>;

class lwIPPingClient : public HamJet::RTE::Patterns::Highlander<lwIPPingClient>
{
public:
    lwIPPingClient();

    /// Request to send a ping to the given target with a given timeout. May be
    /// called from ANY thread - the ping is scheduled and sent on the next call
    /// to Tick.
    /// Optionally specify a number of pings to send, with any value less than zero indicating infinite
    /// If sending more than one ping can also specify the interval (in ms) and "cancellation token" -
    /// a pointer to a boolean which will cause sending pings to stop when set to true.
    /// Returns false if a ping request is already in progress.
    ///
    bool Ping( HamJet::Types::HJTypes::IPv4Address target, uint32_t time, PingResponseHandler& responseHandler,
               int32_t sendCount = 1, uint32_t pingInterval = _DefaultPingInterval, const bool* pcancel = nullptr );

    /// Tick the client to check timer expiries
    /// MUST only be called from the thread calling InternetStack
    ///
    void Tick();

    /// Is the ping client currently in use?
    /// Don't try and call Ping if this returns true!
    ///
    bool InUse();

private:
    static const uint32_t _PingDataSize = 32;
    // Default ping interval
    static const uint32_t _DefaultPingInterval = 5;

    // Identifier for use in Ping header. Technically this should be unique per
    // client, but since we only expect to one one client on a given host its ok
    // to have it fixed.
    static const uint16_t _Identifer = 0xF0F0;

    void HandleTimerExpiry();
    void SendPing();
    void Reset();
    bool AwaitingResponse();

    HamJet::RTE::Timing::ExpiryTimer _timer;

    PingResponseHandler* _presponseHandler;

    HamJet::Types::HJTypes::IPv4Address _target;
    uint32_t _timeout;
    uint32_t _pingSendTime;
    int32_t _sendCount;
    uint32_t _pingInterval;
    const bool* _pcancel;
    raw_pcb* _ppcb;


public:
    // Should be private but needs to be public to route lwIP callbacks
    bool lwIPRawReceive( raw_pcb* ppcb, pbuf* ppbuf, const ip_addr_t* paddr );

};
}