/// Create a new TunnelledNetworkPort that allows tunnelling of frames from the network this port
/// exists on to a FrameTunnel that contains another TunnelledNetworkPort.
///
///

#pragma once

// Includes
#include "HJNetworkComms/NetworkOverCANPort.h"
#include "HamRTime/Collections/Vector.h"

// Defines

namespace HamJet {
namespace Comms {
namespace Network
{
    class FrameTunnel;

    class TunnelledNetworkPort : public HamJet::Comms::Network::NetworkOverCANPort
    {
    public:
        /// Create a new TunnelledNetworkPort that allows tunnelling of frames from the network this port
        /// exists on to a FrameTunnel that contains another TunnelledNetworkPort.
        /// @param  paddressClaimSTM       Pointer to the Address Claim STM. May be nullptr to claim no address (listen only).
        /// @param  framePort              Frame port that is wrapped by this class and used to read and write data.
        /// @param  txFramesWaitingEvent   Event to set when there are frames waiting to be sent.
        /// @param  txQueueCapacity        Capcaity of the CAN Frame Tx Queue for this Port.
        /// @param fastPacketFormat        The format for encoding and decoding NMEA2000 Standard or
        ///                                NMEA2000-ish HJ Fast-Packets
        /// @param  ptunnelledPGNs         Pointer to the PGNs to tunnel on this from this network.
        /// @param  tunnelledPGNCount      The number of PGNs in the array.
        ///
        TunnelledNetworkPort( HamJet::Comms::ISO11783::AddressClaimSTM* paddressClaimSTM,
                              HamJet::Comms::DataLink::ICANFrameBufferPort& framePort,
                              HamJet::RTE::Blocking::ISettable& txFramesWaitingEvent,
                              uint32_t txQueueCapacity,
                              HamJet::Comms::NMEA2000::FastPacketFormat fastPacketFormat = NMEA2000::FastPacketFormat::HJ,
                              uint32_t* ptunnelledPGNs = nullptr,
                              uint32_t tunnelledPGNCount = 0 );

        /// Similar to NetworkPort::Fetch() however also provides forwards the frame to the FrameTunnel.
        ///
        HamJet::Comms::ISO11783::PDUBuffer* Fetch() override;

        /// Takes a CANFrameBuffer (originating from a different network) coming from a FrameTunnel and translates the
        /// destination address to the tunnelled network destination address by finding the matching AddressProxy.
        /// The CANFrameBuffer is then sent on the tunnelled network.
        /// NOTE that it is up to the caller to release the claim on the CANFrameBuffer.
        ///
        /// @param  frameBuffer    The frame to be tunnelled. This frame has its source address translated already
        ///                        to the source address the AddressProxy has claimed on the tunnelled network.
        ///                        The destination address is still the address claimed on the source network
        ///                        and this function will provide the translation of the destination address.
        /// @param  sourceNetwork  The network ID of the TunnelledNetworkPort that the frameBuffer came from.
        ///                        This is used in conjunction with the frameBuffer's destination address to find
        ///                        the address proxy to allow the translation of the destination address.
        ///
        /// @return                Returns true if the frame was tunnelled successfully, false otherwise.
        ///
        bool TunnelFrame( HamJet::Comms::DataLink::CANFrameBuffer& frameBuffer,
                          HamJet::Comms::Network::NetworkPortReference sourceNetwork );

        /// Called in a FrameTunnel to let the TunnelledNetworkPort which FrameTunnel it belongs to.
        ///
        void SetSourceFrameTunnel( FrameTunnel& frameTunnel ) { _psourceFrameTunnel = &frameTunnel; }

        /// Add a FrameTunnel to this TunnelledNetworkPort.
        ///
        void AddFrameTunnel( FrameTunnel& frameTunnel );

        /// Create an Address Proxy from the given data, specific to this Port.
        ///
        AddressProxy CreateAddressProxy( HamJet::Comms::ISO11783::AddressClaimNameData& nameData,
                                         HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                         HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

    private:
        static constexpr bool _Trace = false;
        static constexpr uint32_t _MaxFrameTunnels = 2;

        uint32_t _numFrameTunnels;

        // We can receive frames from this source frame tunnel. We never send on this tunnel
        FrameTunnel* _psourceFrameTunnel;

        // Outgoing frame tunnels. We only ever send on these tunnels. Never receive
        HamJet::RTE::Collections::ReferenceVector<FrameTunnel, _MaxFrameTunnels> _frameTunnels;

        // Pointer to the PGNs that are allowed to be tunnelled
        uint32_t* _ptunnelledPGNs;
        const uint32_t _TunnelledPGNCount;
    };

// Global data

// Macros

// Functions

}
}
}
