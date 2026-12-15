/// Provides a FrameTunnel that allows CANFrameBuffers to be sent directly on a TunnelledNetworkPort's
/// CANFrameBufferPort. Translates addresses using AddressProxys.
///
/// @file   FrameTunnel.cpp
/// @date   26/10/2016
///

// Includes
#include "HJNetworkComms/FrameTunnel.h"
#include "HJNetworkComms/TunnelledNetworkPort.h"

#include "HamRTime/Diagnostics/Trace.h"

using namespace HamJet::RTE::Diagnostics;


// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

namespace HamJet {
namespace Comms {
namespace Network
{
    FrameTunnel::FrameTunnel( TunnelledNetworkPort& tunnelledNetwork,
        HamJet::Comms::Network::NetworkPortReference tunnelledNetworkReference,
        HamJet::Comms::ISO11783::AddressClaimNameData& nameData, const uint32_t maxAddressProxies ) :
        MaxAddressProxies( maxAddressProxies ),
        _ptunnelledNetwork( &tunnelledNetwork ),
        _tunnelledNetworkReference( tunnelledNetworkReference ),
        _pnameData( &nameData ),
        _addressProxyList( HamJet::RTE::Collections::List<AddressProxy>( MaxAddressProxies ) )
    {
        Trace::WriteLine( "FrameTunnel::FrameTunnel(maxAddressProxies=%d)", maxAddressProxies );
        // Let the TunnelledNetworkPort know that we are the source tunnel
        // i.e. The tunnel that will provide all the frames to be forwarded onto the CANFrameBufferPort
        _ptunnelledNetwork->SetSourceFrameTunnel( *this );
    }


    bool FrameTunnel::Send( HamJet::Comms::DataLink::CANFrameBuffer& frameBuffer, HamJet::Comms::Network::NetworkPortReference sourceNetwork )
    {
        // Find the AddressProxy we need to send with
        for (uint32_t i = 0; i < _addressProxyList.Count(); i++)
        {
            AddressProxy* paddressProxy = _addressProxyList.Item( i );

            if ( paddressProxy->OriginalNetwork() == sourceNetwork &&
                 paddressProxy->OriginalAddress() == frameBuffer.CANContent.Source() )
            {
                // Found an address proxy match
                // Change the source address of the frame and send it through the tunnel
                if ( paddressProxy->ClaimedAddress() != HamJet::Protocols::ISO11783Protocol::AddressNull )
                {
                    frameBuffer.CANContent.SetSource( paddressProxy->ClaimedAddress() );
                    return _ptunnelledNetwork->TunnelFrame( frameBuffer, sourceNetwork );
                }
            }
        }

        Trace::WriteLine( "FrameTunnel::Send: No address proxy match" );

        return false;
    }


    void FrameTunnel::AddressSeen( HamJet::Comms::Network::NetworkPortReference sourceNetwork,
        HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        for (uint32_t i = 0; i < _addressProxyList.Count(); i++)
        {
            AddressProxy* paddressProxy = _addressProxyList.Item( i );

            if (paddressProxy->OriginalNetwork() == sourceNetwork &&
                paddressProxy->OriginalAddress() == sourceAddress)
            {
                // We already have this AddressProxy in the list. Restart the expiry timer
                paddressProxy->RestartTimer();
                return;
            }
        }

        // We haven't found a matching AddressProxy so create a new one and add it to the list
        AddressProxy addressProxy = _ptunnelledNetwork->CreateAddressProxy( *_pnameData, sourceNetwork, sourceAddress );
        bool success = _addressProxyList.Add( addressProxy );
        Trace::WriteLineIf( !success, "DANGER! _addressProxyList.Add() FAILED" );
        Trace::WriteLine( "%s(Ref=%d) Add Proxy(%d.%d) Count=%d", __FUNCTION__,
                          _tunnelledNetworkReference, sourceNetwork, sourceAddress, _addressProxyList.Count() );

    }


    AddressProxy* FrameTunnel::FindAddressProxy( HamJet::Comms::Network::NetworkPortReference claimedNetwork,
                                                 HamJet::Protocols::ISO11783Protocol::Address claimedAddress )
    {
        for (uint32_t i = 0; i < _addressProxyList.Count(); i++)
        {
            if (_addressProxyList.Item( i )->ClaimedNetwork() == claimedNetwork &&
                _addressProxyList.Item( i )->ClaimedAddress() == claimedAddress)
            {
                return _addressProxyList.Item( i );
            }
        }

        // No address proxy has claimed the address given
        return nullptr;
    }


    void FrameTunnel::Tick()
    {
        for (uint32_t i = _addressProxyList.Count(); i > 0; i--)
        {
            AddressProxy* paddressProxy = _addressProxyList.Item( i - 1 );

            // Kick state machine
            paddressProxy->CheckAddressClaimExpiry();

            // Check if the AddressProxy has expired and if so remove it.
            if (paddressProxy->IsExpired())
            {
                Trace::WriteLine( "_addressProxyList.Remove() address=%d", paddressProxy->ClaimedAddress() );
                paddressProxy->ReleaseClaimedAddress();
                _addressProxyList.Remove( *paddressProxy );

                paddressProxy = nullptr;
            }
        }

    }

}
}
}
