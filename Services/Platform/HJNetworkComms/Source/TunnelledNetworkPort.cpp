/// Create a new TunnelledNetworkPort that allows tunnelling of frames from the network this port
/// exists on to a FrameTunnel that contains another TunnelledNetworkPort.
///
/// @file   TunnelledNetworkPort.cpp
/// @date   28/10/2016
///

// Includes
#include "HamRTime/Blocking/ISettable.h"
#include "HJDataLinkComms/CANFramePool.h"
#include "NMEA2000Protocol/Protocol.h"

#include "HJNetworkComms/FrameTunnel.h"
#include "HJNetworkComms/TunnelledNetworkPort.h"

using namespace HamJet::RTE::Blocking;
using namespace HamJet::Comms;
using namespace HamJet::Protocols;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Comms::DataLink;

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
    TunnelledNetworkPort::TunnelledNetworkPort( ISO11783::AddressClaimSTM* paddressClaimSTM,
                                                DataLink::ICANFrameBufferPort& framePort,
                                                ISettable& txFramesWaitingEvent,
                                                uint32_t txQueueCapacity,
                                                NMEA2000::FastPacketFormat fastPacketFormat, /*=FastPacketFormat::HJ*/
                                                uint32_t* ptunnelledPGNs, /*= nullptr*/
                                                uint32_t tunnelledPGNCount /*= 0 */ ) :
        NetworkOverCANPort( paddressClaimSTM, framePort, txFramesWaitingEvent, txQueueCapacity, fastPacketFormat ),
        _psourceFrameTunnel( nullptr ),
        _ptunnelledPGNs( ptunnelledPGNs ),
        _TunnelledPGNCount( tunnelledPGNCount )
    {
    }


    void TunnelledNetworkPort::AddFrameTunnel( FrameTunnel& frameTunnel )
    {
        _frameTunnels.Add( frameTunnel );
    }

    AddressProxy TunnelledNetworkPort::CreateAddressProxy( ISO11783::AddressClaimNameData& nameData,
                                                           Network::NetworkPortReference sourceNetwork,
                                                           ISO11783Protocol::Address sourceAddress )
    {
        AddressProxy addressProxy( _pgBroadcastFunctor, nameData, sourceNetwork, sourceAddress, _networkReference );
        return addressProxy;
    }


    bool TunnelledNetworkPort::TunnelFrame( DataLink::CANFrameBuffer& frameBuffer,
                                            Network::NetworkPortReference sourceNetwork )
    {
        // Send a frame directly using the frame buffer port. Only to be called by FrameTunnels using this NetworkPort
        bool sendOK = false;

        if (_pframeBufferPort->Send( frameBuffer ))
        {
            _txFramesWaitingEvent.Set();
            sendOK = true;
        }
        else
        {
            Trace::WriteLine( "TunnelledNetworkPort::TunnelFrame - Unable to send frame" );
        }

        return sendOK;
    }


    HamJet::Comms::ISO11783::PDUBuffer* TunnelledNetworkPort::Fetch()
    {
        ISO11783::PDUBuffer* ppduBuffer = nullptr;

        DataLink::CANFrameBuffer* pframeBuffer = _pframeBufferPort->Fetch();
        if (pframeBuffer != nullptr)
        {
            if ( pframeBuffer->CANContent.PGN() != ISO11783Protocol::PGNAddressClaimed )
            {
                // Check if there are any Address clashes with ANY of the Address Claim state-machines on this Port
                ISO11783Protocol::Address sourceAddress = pframeBuffer->CANContent.Source();
                if ( _paddressClaim != nullptr )
                {
                    if ( _paddressClaim->CheckIfAddressClashes( sourceAddress ) )
                    {
                        _addressClashes++;
                    }
                    if ( _pextraAddressClaims != nullptr )
                    {
                        for ( auto& iterator : *_pextraAddressClaims )
                        {
                            if ( iterator.Item().CheckIfAddressClashes( sourceAddress ) )
                            {
                                _addressClashes++;
                            }
                        }
                    }
                }
                else
                {
                    // Do nothing - All is well...
                }
                // Only check Proxy Address clash when the source address is a usable Address...
                if ( sourceAddress <= ISO11783Protocol::Address::AddressLast )
                {
                    AddressProxy* paddressProxy = _psourceFrameTunnel->FindAddressProxy( _networkReference, sourceAddress );
                    if ( paddressProxy != nullptr )
                    {
                        // This means an address proxy has claimed an address on this network port for sending and we are also receiving from an
                        // external node with the same address!
                        // Trigger a forced Address RE-claim through the AddressProxy...
                        _addressClashes++;
                        Trace::WriteLine( "PGN %d Address Proxy clash: %d", pframeBuffer->CANContent.PGN(), pframeBuffer->CANContent.Source() );
                        paddressProxy->ReClaim();
                    }
                    else
                    {
                        // Do nothing - All is well...
                    }
                }
                else
                {
                    // Do nothing - All is well...
                }
            }

            // Check if this frame is for this node
            HamJet::Protocols::ISO11783Protocol::Address destinationAddress = pframeBuffer->CANContent.Destination();

            // This now checks ALL Addresses claimed by the Port (as well as 'Broadcast')
            if ( AddressMatches( destinationAddress ) )
            {
                // Frame Buffer is for this node so process it to get a PDU
                // (This will claim a PDUBuffer from the Pool)
                ppduBuffer = _pduForge.ProcessFrameBuffer( *pframeBuffer );
            }
            else
            {
                // Frame Buffer is NOT for this node so drop it
            }

            // Check if we need to Tunnel this Frame.
            // Do this LAST as it may modify the Destination Address...
            bool doTunnel = false;
            Network::NetworkPortReference tunnelNetwork = Network::NoNetwork;

            // IF this is a Broadcast message...
            if ( destinationAddress == ISO11783Protocol::Address::AddressGlobal )
            {
                // ...Loop through the PGNs that should be tunnelled and check if there is a match
                if ( _ptunnelledPGNs != nullptr )
                {
                    for ( uint32_t i = 0; i < _TunnelledPGNCount; i++ )
                    {
                        if ( pframeBuffer->CANContent.PGN() == _ptunnelledPGNs[i] )
                        {
                            doTunnel = true;
                            break;
                        }
                    }
                }
            }
            else
            {
                // OTHERWISE, check if the destination address matches any AddressProxys that have claimed on this network
                // (AddressProxys that have claimed on this network are owned by the source FrameTunnel)
                AddressProxy* pdestinationProxy = _psourceFrameTunnel->FindAddressProxy( _networkReference, destinationAddress );
                if ( pdestinationProxy != nullptr )
                {
                    Trace::WriteLineIf( _Trace, "%s(Ref=%d): Matched Destination! %d.%d=>%d.%d", __FUNCTION__,
                                        _networkReference, _networkReference, destinationAddress,
                                        pdestinationProxy->OriginalNetwork(), pdestinationProxy->OriginalAddress() );

                    // Found the intended recipient - re-address the message
                    doTunnel = true;
                    pframeBuffer->CANContent.SetDestination( pdestinationProxy->OriginalAddress() );
                    tunnelNetwork = pdestinationProxy->OriginalNetwork();
                }
            }

            if ( doTunnel )
            {
                // Tunnel frame
                for ( const auto& iterator : _frameTunnels )
                {
                    FrameTunnel& frameTunnel = iterator.Item();
                    if ( ( ( tunnelNetwork == Network::NoNetwork ) &&
                           ( frameTunnel.AddressProxyList().Count() > 0 ) ) ||
                         ( tunnelNetwork == frameTunnel.TunnelledNetworkReference() ) )
                    {
                        // Duplicate the CAN frame buffer so the frame tunnel can modify the source address
                        // based on the original source address
                        // Claim from the RXBuffer as this is externally driven.
                        // -:TNPRXCFBOWNERCLAIM:-  Search on this text to find the matching un-claims...
                        CANFrameBuffer* pduplicatedFrameBuffer = RXCANFramePool::Claim();
                        if ( pduplicatedFrameBuffer != nullptr )
                        {
                            pduplicatedFrameBuffer->CANContent = pframeBuffer->CANContent;

                            if ( !frameTunnel.Send( *pduplicatedFrameBuffer, _networkReference ) )
                            {
                                Trace::WriteLine( "TunnelledNetworkPort: Failed to send duplicate" );
                            }
                            // -:TNPRXCFBOWNERCLAIM:- Release the initial claim we made above...
                            pduplicatedFrameBuffer->ReleaseClaim();
                        }
                        else
                        {
                            Trace::WriteLine( "TunnelledNetworkPort: Can not claim frame buffer" );
                        }
                    }
                }
            }

            // -:BPRXCFBOWNERCLAIM:-
            // -:GBPRXCFBOWNERCLAIM:-
            // All Done! Finished with the CANFrameBuffer claimed in 'Fetch()' so release it...
            pframeBuffer->ReleaseClaim();
        }

        ppduBuffer = HandleFetchedPDU( ppduBuffer );
        // Extra for Tunnelled Network Ports: Handle Address Claimed PGs on all address proxies
        if ( ppduBuffer != nullptr )
        {
            if ( ppduBuffer->PDUContent.PGN() == ISO11783Protocol::PGNAddressClaimed )
            {
                ISO11783Protocol::AddressClaimed addressClaimedPG;
                if ( addressClaimedPG.UnpackFromBytes( ppduBuffer->PDUContent.EncodedParameterGroup(),
                                                       ppduBuffer->PDUContent.EncodedParameterGroupLength() ) )
                {
                    // Call address claim handler for all address proxies
                    for (uint32_t i = 0; i < (_psourceFrameTunnel->AddressProxyList()).Count(); i++)
                    {
                        AddressProxy* paddressProxy = (_psourceFrameTunnel->AddressProxyList()).Item( i );

                        paddressProxy->HandleAddressClaim( addressClaimedPG, ppduBuffer->PDUContent.SourceAddress() );
                    }
                }
            }
        }

        return ppduBuffer;
    }

}
}
}