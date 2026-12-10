/// Manages the FrameTunnels for the HRIUExternalInterface Node.
///

#pragma once

// Includes
#include "AVX3Protocol/Protocol.h"
#include "HJNetworkComms/NetworkPort.h"

#include "HJNetworkComms/FrameTunnel.h"


// Types

namespace AVX3
{

    class HRUFrameTunnelManager
    {
    public:
        /// Initialise HRUFrameTunnelManager with information about the FrameTunnels
        ///
        /// @param  systemNetworkTunnel         FrameTunnel to System Network
        /// @param  handheldRemoteNetworkTunnel FrameTunnel to Handheld Remote Network
        ///
        static void Init( HamJet::Comms::Network::FrameTunnel& systemNetworkTunnel,
                          HamJet::Comms::Network::FrameTunnel& handheldRemoteNetworkTunnel );

        /// @attribute Handler(SystemNetworkEstablished, Function)
        ///
        static void HandleSystemNetworkEstablished( HamJet::Comms::Network::NetworkPortReference networkReference );

        /// @attribute Handler(PrivateNetworkEstablished, Function)
        ///
        static void HandleHandlheldRemoteNetworkEstablished( HamJet::Comms::Network::NetworkPortReference networkReference );

        /// @attribute Handler(MainPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNHeartbeat)
        ///
        static void HandleHeartbeat( const HamJet::Protocols::AVX3Protocol::Heartbeat& message,
                                     HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                     HamJet::Comms::Network::NetworkPortReference sourceNetwork );

        /// @attribute Handler(CommandPG, HamJet::Protocols::HJProtocol::PGNumber::PGNBootMessage)
        ///
        static void HandleBootMessage( const HamJet::Protocols::HJProtocol::BootMessage& message,
                                       HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                       HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(MainTick, 50)
        ///
        static void TickFrameTunnels();

        /// Expose stored tunnels
        ///
        static HamJet::Comms::Network::FrameTunnel* SystemTunnel() { return _psystemNetworkTunnel; }
        static HamJet::Comms::Network::FrameTunnel* HandheldRemoteTunnel() { return _phandheldRemoteNetworkTunnel; }

    private:
        // Private constructor as this is a static class
        HRUFrameTunnelManager() = delete;

        static HamJet::Comms::Network::NetworkPortReference _systemNetworkReference;
        static HamJet::Comms::Network::NetworkPortReference _handheldRemoteNetworkReference;
        static HamJet::Comms::Network::FrameTunnel* _psystemNetworkTunnel;
        static HamJet::Comms::Network::FrameTunnel* _phandheldRemoteNetworkTunnel;

    };

}
// namespace AVX3
