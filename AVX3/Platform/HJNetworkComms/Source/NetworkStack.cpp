///
/// The NetworkStack builds HJNetworkComms and HJDataLinkComms objects into a stack,
/// and provides them to be used by the NetworkService. This has a node specific implementation.
///

// Includes
#include "HJNetworkComms/NetworkStack.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HJDataUtilities/Enum.h"

using namespace HamJet::Data::Utilities;
// Defines & Macros

namespace HamJet {
namespace Comms {
namespace Network
{
// Types

// External Functions & Data

// Global data

// Local data
static const HamJet::Comms::DataLink::CANFrameBufferPortDiagnostics DefaultCANFrameBufferPortDiagnostics;
static const HamJet::Comms::DataLink::BusPortDiagnostics DefaultBusPortDiagnostics;
static const HamJet::Comms::DataLink::BusBridgeDiagnostics DefaultBusBridgeDiagnostics;
static const HamJet::Comms::Network::NetworkPortDiagnostics DefaultNetworkPortDiagnostics;

LoopbackPort* NetworkStack::_ploopback = nullptr;


// Metrics

// Constant data

// Local Functions

// Class Implementation

HamJet::Comms::DataLink::BusPort* NetworkStack::BusPort( BusPortID id )
{
    if ( Enum::Value( id ) >= BusPortCount )
    {
        return nullptr;
    }
    else
    {
        return _pports[Enum::Value( id )];
    }
}

const HamJet::Comms::DataLink::CANFrameBufferPortDiagnostics& NetworkStack::CANFrameBufferPortDiagnostics( BusPortID id )
{
    if ( Enum::Value( id ) >= BusPortCount )
    {
        return DefaultCANFrameBufferPortDiagnostics;
    }
    else
    {
        return *( _pports[Enum::Value( id )] );
    }
}

const HamJet::Comms::DataLink::BusPortDiagnostics& NetworkStack::BusPortDiagnostics( BusPortID id )
{
    if ( Enum::Value( id ) >= BusPortCount )
    {
        return DefaultBusPortDiagnostics;
    }
    else
    {
        return *( _pports[Enum::Value( id )] );
    }
}

HamJet::Comms::DataLink::BusBridge* NetworkStack::BusBridge( BusBridgeID id )
{
    if ( Enum::Value( id ) >= BusBridgeCount )
    {
        return nullptr;
    }
    else
    {
        return _pbridges[Enum::Value( id )];
    }
}

const HamJet::Comms::DataLink::CANFrameBufferPortDiagnostics& NetworkStack::CANFrameBufferPortDiagnostics( BusBridgeID id )
{
    if ( Enum::Value( id ) >= BusBridgeCount )
    {
        return DefaultCANFrameBufferPortDiagnostics;
    }
    else
    {
        return *( _pbridges[Enum::Value( id )] );
    }
}

const HamJet::Comms::DataLink::BusBridgeDiagnostics& NetworkStack::BusBridgeDiagnostics( BusBridgeID id )
{
    if ( Enum::Value( id ) >= BusBridgeCount )
    {
        return DefaultBusBridgeDiagnostics;
    }
    else
    {
        return *( _pbridges[Enum::Value( id )] );
    }
}

HamJet::Comms::Network::NetworkPort* NetworkStack::NetworkPort( NetworkPortID id )
{
    if ( Enum::Value( id ) >= NetworkPortCount )
    {
        return nullptr;
    }
    else
    {
        return _pnetworks[static_cast<uint32_t>( id )];
    }
}

HamJet::Comms::Network::NetworkPortReference NetworkStack::NetworkReference( NetworkPortID id )
{
    if ( Enum::Value( id ) >= NetworkPortCount )
    {
        return NoNetwork;
    }
    else
    {
        return _networkPortReferences[static_cast<uint32_t>( id )];
    }
}

bool NetworkStack::NetworkID( NetworkPortReference network, NetworkPortID& id )
{
    for ( uint_fast8_t i = 0; i < NetworkPortCount; i++ )
    {
        if ( _networkPortReferences[i] == network )
        {
            id = static_cast<NetworkPortID>( i );
            return true;
        }
    }
    return false;
}

const HamJet::Comms::Network::NetworkPortDiagnostics& NetworkStack::NetworkPortDiagnostics( NetworkPortID id )
{
    if ( Enum::Value( id ) >= NetworkPortCount )
    {
        return DefaultNetworkPortDiagnostics;
    }
    else
    {
        return *( _pnetworks[Enum::Value( id )] );
    }

}

HamJet::Comms::Network::FrameTunnel* NetworkStack::FrameTunnel( FrameTunnelID id )
{
    if ( Enum::Value( id ) >= FrameTunnelCount )
    {
        return nullptr;
    }
    else
    {
        return _ptunnels[Enum::Value( id )];
    }
}

}
}
}
// namespace HamJet::Comms::Network
