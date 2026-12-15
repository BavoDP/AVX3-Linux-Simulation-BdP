/// Provides a FrameTunnel that allows CANFrameBuffers to be sent directly on a TunnelledNetworkPort's
/// CANFrameBufferPort. Translates addresses using AddressProxys.
///
/// @file   FrameTunnel.h
/// @date   26/10/2016
///

#pragma once

// Includes
#include "HJDataLinkComms/CANFrameBuffer.h"
#include "HJNetworkComms/NetworkPort.h"
#include "ISO11783Protocol/ProtocolDefinitions.h"
#include "HamRTime/Collections/List.h"
#include "AddressProxy.h"

// Defines

// Types

// Global data

// Macros

// Functions

namespace HamJet {
namespace Comms {
namespace Network
{
    class TunnelledNetworkPort;

    class FrameTunnel
    {
    public:
        /// Provides a FrameTunnel that allows CANFrameBuffers to be sent directly on a TunnelledNetworkPort's
        /// CANFrameBufferPort. Translates addresses using AddressProxys.
        ///
        /// @param  tunnelledNetwork           The TunnelledNetworkPort instance to tunnel frames on.
        /// @param  tunnelledNetworkReference  The Network ID of the TunnelledNetworkPort that frames are being tunnelled to.
        /// @param  nameData                   Address claim name data to pass to any AddressProxys created by
        ///                                    this FrameTunnel.
        /// @param maxAddressProxies           The maximum number of addresses to claim by proxy.
        ///
        FrameTunnel( TunnelledNetworkPort& tunnelledNetwork,
            HamJet::Comms::Network::NetworkPortReference tunnelledNetworkReference,
            HamJet::Comms::ISO11783::AddressClaimNameData& nameData, const uint32_t maxAddressProxies );

        /// Send a CANFrameBuffer to the tunnelled network.
        /// NOTE that it is up to the caller to release the claim on the CANFrameBuffer.
        ///
        /// @param  frameBuffer    The CANFrameBuffer to send.
        /// @param  sourceNetwork  The source network that the frameBuffer is coming from.
        /// @return                Returns true if the frameBuffer was sent successfully, false otherwise.
        ///
        bool Send( HamJet::Comms::DataLink::CANFrameBuffer& frameBuffer, HamJet::Comms::Network::NetworkPortReference sourceNetwork );

        /// Determines whether an AddressProxy exists for the given source network and address.
        /// If it does exist it restarts the expiry timer for that AddressProxy, otherwise it adds
        /// a new AddressProxy to the list.
        ///
        /// @param  sourceNetwork  The source network to check against in the list of AddressProxys.
        /// @param  sourceAddress  The source address to check against in the list of AddressProxys.
        ///
        void AddressSeen( HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        HamJet::RTE::Collections::List<AddressProxy>& AddressProxyList() { return _addressProxyList; }

        /// Returns the Network ID of the TunnelledNetworkPort that frames are being tunnelled to.
        ///
        HamJet::Comms::Network::NetworkPortReference TunnelledNetworkReference() { return _tunnelledNetworkReference; }

        /// Finds an AddressProxy with the given claimed network and address.
        /// This is used for checking any address claim clashes between the AddressProxys and the received frame.
        /// And also to translate a claimed address to the original address.
        ///
        /// @param  claimedNetwork  The claimed network to check against in the list of AddressProxys.
        /// @param  claimedAddress  The claimed address to check against in the list of AddressProxys.
        /// @return                 Returns the matching AddressProxy if found, otherwise nullptr.
        ///
        AddressProxy* FindAddressProxy( HamJet::Comms::Network::NetworkPortReference claimedNetwork,
            HamJet::Protocols::ISO11783Protocol::Address claimedAddress );

        /// Called by FrameTunnelManager to age address proxies
        ///
        void Tick();

        const uint32_t MaxAddressProxies;

    private:
        TunnelledNetworkPort* _ptunnelledNetwork;
        HamJet::Comms::Network::NetworkPortReference _tunnelledNetworkReference;
        HamJet::Comms::ISO11783::AddressClaimNameData* _pnameData;

        // List of AddressProxies existing on this FrameTunnel
        HamJet::RTE::Collections::List<AddressProxy> _addressProxyList;
    };

}
}
}
