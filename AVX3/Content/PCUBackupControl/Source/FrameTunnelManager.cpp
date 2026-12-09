/// Manages the FrameTunnels for the PCUBackupControl Node.
///
/// @file   FrameTunnelManager.cpp
/// @date   31/10/2016
///

// Includes
#include "AVX3Types/Types.h"
#include "FrameTunnelManager.h"

using namespace HamJet::Comms::Network;
using namespace HamJet::Types;
using namespace HamJet::Protocols;

// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

namespace AVX3
{
    NetworkPortReference FrameTunnelManager::_systemNetwork0Reference( NoNetwork );
    NetworkPortReference FrameTunnelManager::_systemNetwork1Reference( NoNetwork );
    NetworkPortReference FrameTunnelManager::_backupNetworkReference( NoNetwork );
    FrameTunnel* FrameTunnelManager::_psystemNetwork0Tunnel = nullptr;
    FrameTunnel* FrameTunnelManager::_psystemNetwork1Tunnel = nullptr;
    FrameTunnel* FrameTunnelManager::_pbackupTunnel = nullptr;


    void FrameTunnelManager::Init( FrameTunnel* psystemNetwork0Tunnel,
                                   FrameTunnel* psystemNetwork1Tunnel,
                                   FrameTunnel* pbackupTunnel )
    {
        _TRACE_ASSERT_( psystemNetwork0Tunnel != nullptr );
        _TRACE_ASSERT_( psystemNetwork1Tunnel != nullptr );
        _TRACE_ASSERT_( pbackupTunnel != nullptr );

        _psystemNetwork0Tunnel = psystemNetwork0Tunnel;
        _psystemNetwork1Tunnel = psystemNetwork1Tunnel;
        _pbackupTunnel = pbackupTunnel;
    }

    void FrameTunnelManager::HandleSystemNetwork0Established( NetworkPortReference networkReference )
    {
        _systemNetwork0Reference = networkReference;
    }

    void FrameTunnelManager::HandleSystemNetwork1Established( NetworkPortReference networkReference )
    {
        _systemNetwork1Reference = networkReference;
    }

    void FrameTunnelManager::HandleBackupNetworkEstablished( NetworkPortReference networkReference )
    {
        _backupNetworkReference = networkReference;
    }

    void FrameTunnelManager::HandleHeartbeat( AVX3Protocol::Heartbeat& message,
                                              ISO11783Protocol::Address sourceAddress,
                                              NetworkPortReference sourceNetwork )
    {
        // AddressProxys are created based on seeing heartbeats on certain networks.
        // If a BIUConsole heartbeat is seen on the backup network, an AddressProxy is created
        // on both system networks. If a support node heartbeat is seen on a system network,
        // an address proxy is created on the backup network.
        if (sourceNetwork == _backupNetworkReference)
        {
            if (message.NodeType == AVX3Types::NodeType::BIUConsole)
            {
                _psystemNetwork0Tunnel->AddressSeen( sourceNetwork, sourceAddress );
                _psystemNetwork1Tunnel->AddressSeen( sourceNetwork, sourceAddress );
            }
        }
        else if (sourceNetwork == _systemNetwork0Reference)
        {
            // Add Support to address proxy for System Analysis Diagnostics.
            // Add SDUDisplay to address proxy for System Discovery and Software Compatibility Check.
            // Add SDUSupport to command NV format for Unit Replacement.
            if ( ( message.NodeType == AVX3Types::NodeType::Support ) ||
                 ( message.NodeType == AVX3Types::NodeType::SDUDisplay ) ||
                 ( message.NodeType == AVX3Types::NodeType::SDUSupport ) )
            {
                _pbackupTunnel->AddressSeen( sourceNetwork, sourceAddress );

            }
        }
        else if (sourceNetwork == _systemNetwork1Reference)
        {
            // Add Support to address proxy for System Analysis Diagnostics.
            // Add SDUDisplay to address proxy for System Discovery and Software Compatibility Check.
            // Add SDUSupport to command NV format for Unit Replacement.
            if ( ( message.NodeType == AVX3Types::NodeType::Support ) ||
                 ( message.NodeType == AVX3Types::NodeType::SDUDisplay ) ||
                 ( message.NodeType == AVX3Types::NodeType::SDUSupport ) )
            {
                _pbackupTunnel->AddressSeen( sourceNetwork, sourceAddress );
            }
        }
        else
        {
            // Message has an invalid sourceNetwork
            _DEBUG_ASSERT_( false );
        }
    }

    void FrameTunnelManager::HandleBootMessage( const HJProtocol::BootMessage & message,
                                                NetworkPortReference sourceNetwork,
                                                ISO11783Protocol::Address sourceAddress )
    {
        // Allow bootloaders communicating from the backup bus.
        // This enables the SDU talking to bootloaders living on the backup bus.
        if ( sourceNetwork == _backupNetworkReference )
        {
            _psystemNetwork0Tunnel->AddressSeen( sourceNetwork, sourceAddress );
            _psystemNetwork1Tunnel->AddressSeen( sourceNetwork, sourceAddress );
        }
        else
        {
            // Don't care the other way.
        }
    }

    /// Has attribute Handler(MainTick, 50)
    ///
    void FrameTunnelManager::TickFrameTunnels()
    {
        // Age all AddressProxys for each FrameTunnel
        _psystemNetwork0Tunnel->Tick();
        _psystemNetwork1Tunnel->Tick();
        _pbackupTunnel->Tick();
    }

}
