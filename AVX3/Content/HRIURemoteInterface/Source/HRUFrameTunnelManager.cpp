/// Manages the FrameTunnels for the HRIUExternalInterface Node.
///

// Includes
#include "AVX3Types/Types.h"
#include "HRUFrameTunnelManager.h"

using namespace HamJet::Comms::Network;
using namespace HamJet::Types;
using namespace HamJet::Protocols;


// Class Implementation

namespace AVX3
{
    NetworkPortReference HRUFrameTunnelManager::_systemNetworkReference( NoNetwork );
    NetworkPortReference HRUFrameTunnelManager::_handheldRemoteNetworkReference( NoNetwork );
    FrameTunnel* HRUFrameTunnelManager::_psystemNetworkTunnel = nullptr;
    FrameTunnel* HRUFrameTunnelManager::_phandheldRemoteNetworkTunnel = nullptr;


    void HRUFrameTunnelManager::Init( FrameTunnel& systemNetworkTunnel,
                                   FrameTunnel& handheldRemoteNetworkTunnel )
    {
        _psystemNetworkTunnel = &systemNetworkTunnel;
        _phandheldRemoteNetworkTunnel = &handheldRemoteNetworkTunnel;
    }

    void HRUFrameTunnelManager::HandleSystemNetworkEstablished( NetworkPortReference networkReference )
    {
        _systemNetworkReference = networkReference;
    }

    void HRUFrameTunnelManager::HandleHandlheldRemoteNetworkEstablished( NetworkPortReference networkReference )
    {
        _handheldRemoteNetworkReference = networkReference;
    }


    void HRUFrameTunnelManager::HandleHeartbeat( const AVX3Protocol::Heartbeat& message,
                                                 ISO11783Protocol::Address sourceAddress,
                                                 NetworkPortReference sourceNetwork )
    {
        // AddressProxys are created based on seeing heartbeats on certain networks.
        // If a HRJUConsole node heartbeat is seen on the External network, an address proxy is created on the System network.
        // If a Support node or SDUDisplay node heartbeat is seen on the System network, an address proxy is created on the External network.
        if ( sourceNetwork == _handheldRemoteNetworkReference )
        {
            if ( message.NodeType == AVX3Types::NodeType::HRJUConsole )
            {
                _psystemNetworkTunnel->AddressSeen( sourceNetwork, sourceAddress );
            }
        }
        else if (sourceNetwork == _systemNetworkReference)
        {
            // Add Support to address proxy for System Analysis Diagnostics.
            // Add SDUDisplay to address proxy for System Discovery and Software Compatibility Check.
            if ( ( message.NodeType == AVX3Types::NodeType::Support ) ||
                 ( message.NodeType == AVX3Types::NodeType::SDUDisplay ) )
            {
                _phandheldRemoteNetworkTunnel->AddressSeen( sourceNetwork, sourceAddress );
            }
        }
        else
        {
            // Message has an invalid sourceNetwork
            _DEBUG_ASSERT_( false );
        }
    }

    void HRUFrameTunnelManager::HandleBootMessage( const HJProtocol::BootMessage & message,
                                                   NetworkPortReference sourceNetwork,
                                                   ISO11783Protocol::Address sourceAddress )
    {
        // Allow bootloaders communicating from the Handheld Remote bus.
        // This enables the SDU talking to bootloaders living on the Handheld Remote bus.
        if ( sourceNetwork == _handheldRemoteNetworkReference )
        {
            _psystemNetworkTunnel->AddressSeen( sourceNetwork, sourceAddress );
        }
        else
        {
            // Don't care the other way.
        }
    }

    void HRUFrameTunnelManager::TickFrameTunnels()
    {
        // Age all AddressProxys for each FrameTunnel
        _psystemNetworkTunnel->Tick();
        _phandheldRemoteNetworkTunnel->Tick();
    }

}
// namespace AVX3
