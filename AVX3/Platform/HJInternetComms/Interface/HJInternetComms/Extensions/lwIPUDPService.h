/// The lwIP implementation of the UDPService
///
/// Usage: create an instance somewhere in the Application that is lwIP-specific:
/// static lwIPUDPService instance;
/// Then, implementation agnostic application code can use:
/// UDPService::Instance().Open( ... );
///

#pragma once

#include "HJInternetComms/UDPService.h"
#include "HJInternetComms/Extensions/lwIPUDPClient.h"
#include "HJInternetComms/UDPClientPool.h"

namespace HamJet::Comms::Internet
{
    class lwIPUDPService : public UDPService
    {
    public:
#ifndef  MEMP_NUM_UDP_PCB
#error "Must have lwIP configured for a certain number of UDP pcbs"
#endif // ! MEMP_NUM_UDP_PCB

        static_assert( UDPService::MaximumOpenPortCount <= MEMP_NUM_UDP_PCB,
                       "UDPService offers more UDP Sockets than lwIP is configured to support" );

        lwIPUDPService() = default;

        UDPClient* Open( UDPSocket socket, UDPClient::DataReceivedHandler* pdataReceivedHandler ) override
        {
            return _pool.Open( socket, pdataReceivedHandler );
        }

        void Close( UDPClient* pclient ) override
        {
            // This downcast is safe as long as the pserver given to us came from us.
            // If not, we have warned the user in the UDPService interface documentation that the behaviour may be undefined.
            // This should be very difficult to do accidentally, as currently only one Extension is linked per Platform,
            // and the UDPService is implemented via a virtual Highlander (there can only be one).
            _pool.Close( static_cast<lwIPUDPClient*>( pclient ) );
        }

        UDPClientPool<lwIPUDPClient, UDPService::MaximumOpenPortCount> _pool;
    };
}