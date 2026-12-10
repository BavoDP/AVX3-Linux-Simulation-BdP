/// Manages the FrameTunnels for the PCUBackupControl Node.
///

// Includes
#include "AVX3Protocol/Protocol.h"
#include "HJNetworkComms/NetworkPort.h"

#include "HJNetworkComms/FrameTunnel.h"

// Defines

// Types

// Global data

// Macros

// Functions

namespace AVX3
{

    class FrameTunnelManager
    {
    public:
        /// Initialise FrameTunnelManager with information about the FrameTunnels
        ///
        /// @param  psystemNetwork0Tunnel    FrameTunnel to System Network 0
        /// @param  psystemNetwork1Tunnel    FrameTunnel to System Network 1
        /// @param  pbackupTunnel            FrameTunnel to Backup Network
        ///
        static void Init( HamJet::Comms::Network::FrameTunnel* psystemNetwork0Tunnel,
                          HamJet::Comms::Network::FrameTunnel* psystemNetwork1Tunnel,
                          HamJet::Comms::Network::FrameTunnel* pbackupTunnel );

        /// @attribute Handler(SystemNetwork0Established, Function)
        ///
        static void HandleSystemNetwork0Established( HamJet::Comms::Network::NetworkPortReference networkReference );

        /// @attribute Handler(SystemNetwork1Established, Function)
        ///
        static void HandleSystemNetwork1Established( HamJet::Comms::Network::NetworkPortReference networkReference );

        /// @attribute Handler(PrivateNetworkEstablished, Function)
        ///
        static void HandleBackupNetworkEstablished( HamJet::Comms::Network::NetworkPortReference networkReference );

        /// @attribute Handler(MainPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNHeartbeat)
        ///
        static void HandleHeartbeat( HamJet::Protocols::AVX3Protocol::Heartbeat& message,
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
        static HamJet::Comms::Network::FrameTunnel* Network0Tunnel() { return _psystemNetwork0Tunnel; }
        static HamJet::Comms::Network::FrameTunnel* Network1Tunnel() { return _psystemNetwork1Tunnel; }
        static HamJet::Comms::Network::FrameTunnel* BackupNetworkTunnel() { return _pbackupTunnel; }

    private:
        // Private constructor as this is a static class
        FrameTunnelManager() = delete;

        static HamJet::Comms::Network::NetworkPortReference _systemNetwork0Reference;
        static HamJet::Comms::Network::NetworkPortReference _systemNetwork1Reference;
        static HamJet::Comms::Network::NetworkPortReference _backupNetworkReference;
        static HamJet::Comms::Network::FrameTunnel* _psystemNetwork0Tunnel;
        static HamJet::Comms::Network::FrameTunnel* _psystemNetwork1Tunnel;
        static HamJet::Comms::Network::FrameTunnel* _pbackupTunnel;

    };

}