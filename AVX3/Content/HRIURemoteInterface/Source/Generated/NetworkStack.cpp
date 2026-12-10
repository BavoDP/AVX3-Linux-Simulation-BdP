
/// The Network Stack for an HRIURemoteInterface
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NetworkStackGen/Source/NetworkStackGen.py
/// XML Model:
///     BuildTools/CodeGen/NetworkStackGen/Source/NetworkStackModel.py
/// Generator Command Line:
///     -t ../../Platform/HJNetworkComms/Templates/NetworkStack.cpp.tmpl -o Source/Generated/NetworkStack.cpp Definitions/HRIURemoteInterfaceNetworkStack.xml
///
///
/// Diagram:
/// +------------------------------------------+  +------------------------------------------------------------+
/// | Tunnelled Network Port (System Network ) |  | Tunnelled Network Port (Private [Handheld Remote] Network) |
/// +------------------------------------------+  +------------------------------------------------------------+
/// | Bus Port                                 |  | Bus Port                                                   |
/// +------------------------------------------+  +------------------------------------------------------------+
/// | Physical CAN Driver                      |  | Physical CAN Driver                                        |
/// +------------------------------------------+  +------------------------------------------------------------+
/// | <CROSS BUS>                              |  | <HandheldRemote BUS to HRJU>                               |
/// +------------------------------------------+  +------------------------------------------------------------+

// Includes
#include "HJNetworkComms/NetworkStack.h"
#include "HJNetworkComms/NetworkService.h"
#include "HJNetworkComms/NetworkOverCANPort.h"
#include "HJNetworkComms/NetworkOverSocketPort.h"
#include "HJNetworkComms/TunnelledNetworkPort.h"
#include "HJDataLinkComms/GuardedBusPort.h"
#include "HJDataLinkComms/MonitoringBusBridge.h"
#include "HJIdentity/NodeIdentity.h"

#include "Generated/HWMap.h"
#include "Generated/NetworkMap.h"
#include "AVX3Protocol/Protocol.h"
#include "HJProtocol/Protocol.h"
#include "AVX3SystemModel/SystemConstraints.h"

using namespace HamJet::Protocols;
using namespace HamJet::Comms;
using namespace HamJet::Drivers;
using namespace HamJet::RTE;


// Local data

namespace
{
ISO11783::AddressClaimNameData* pnameDatas[2] = { nullptr, nullptr };
}

namespace HamJet::Comms::Network
{
const uint32_t NetworkStack::BusPortCount = 2;
DataLink::BusPort* NetworkStack::_pports[BusPortCount] = { nullptr, nullptr };
const uint32_t NetworkStack::BusBridgeCount = 0;
// Really [0] but we can't have a zero-size array
DataLink::BusBridge* NetworkStack::_pbridges[1] = { nullptr };
const uint32_t NetworkStack::NetworkPortCount = 2;
NetworkPort* NetworkStack::_pnetworks[NetworkPortCount] = { nullptr, nullptr };
NetworkPortReference NetworkStack::_networkPortReferences[NetworkPortCount] = { NoNetwork, NoNetwork };
const uint32_t NetworkStack::FrameTunnelCount = 2;
Network::FrameTunnel* NetworkStack::_ptunnels[FrameTunnelCount] = { nullptr, nullptr };


ErrorNo NetworkStack::_status = ErrorNo::ErrorNotInitialised;

// Class Implementation
ErrorNo NetworkStack::Init( Blocking::EventGroup* peventGroup )
{
    if ( _status != ErrorNo::ErrorNotInitialised )
    {
        // Either we've already been initialised, or we tried before and had some error that means we shouldn't
        // try again (errors that allow us to try again don't set the _status)
        if ( _status == ErrorNo::ErrorOK )
        {
            return ErrorNo::ErrorExists;
        }
        else
        {
            return _status;
        }
    }
    else
    {
        if ( peventGroup == nullptr )
        {
            return ErrorNo::ErrorIllegal;
        }
        // Apply CAN Identifier filters to CAN drivers
        // for ( int i = 0; i < HWMap::CANPortCount; i++ )
        // {
            // PENDING: Need to determine whether filters are useful or it is too easy to filter out
            // wanted messages. As it is difficult to see what they are filtering and given that there
            // is nothing in the system at the moment that we want to filter.

            // AVX3Protocol
            //(*HAL::CANPort((HWMap::CANPort)i)).ApplyFilter(AVX3ProtocolIdentifier, AVX3ProtocolMask);

            // HJProtocol
            //(*HAL::CANPort((HWMap::CANPort)i)).ApplyFilter(HJProtocolIdentifier, HJProtocolMask);

            // ISO11783Protocol
            //(*HAL::CANPort((HWMap::CANPort)i)).ApplyFilter(ISO11783ProtocolIdentifier, HJProtocolMask);

            // NMEA2000Protocol
            //(*HAL::CANPort((HWMap::CANPort)i)).ApplyFilter(NMEA2000ProtocolIdentifier, NMEA2000ProtocolMask);
        // }

        // Create HJ name data for HJ address claim
        // Generic HJ Name Data format
        static ISO11783::AddressClaimNameData hjNameData( HamJet::Characteristics::Identity::NodeIdentity::UnitGUID(),
                                                            HamJet::Characteristics::Identity::NodeIdentity::NodeNumber(),
                                                            HamJet::Characteristics::Identity::NodeIdentity::AppType() );


        // Create HRJUProxy name data for HRJUProxy address claim
        // Specific HRJUProxy Name Data format
        static ISO11783::AddressClaimNameData hrjuproxyNameData( HamJet::Characteristics::Identity::NodeIdentity::UnitGUID(),
                                                            static_cast<uint8_t>( HamJet::Types::AVX3Types::AppType::HRJUConsoleNode ),
                                                            static_cast<uint8_t>( 0 ),
                                                            ISO11783::AddressClaimSTM::Mode::Switching );


        // Create SupportProxy name data for SupportProxy address claim
        // Specific SupportProxy Name Data format
        static ISO11783::AddressClaimNameData supportproxyNameData( HamJet::Characteristics::Identity::NodeIdentity::UnitGUID(),
                                                            static_cast<uint8_t>( HamJet::Types::AVX3Types::AppType::RemoteSupportNode ),
                                                            static_cast<uint8_t>( 1 ),
                                                            ISO11783::AddressClaimSTM::Mode::Switching );


        // All Internal Networks need to add their reference to this one
        NetworkPortReference internalNetworkReferences = NoNetwork;

        // SystemNetwork:
        const uint32_t SystemNetworkTunnelledPGNCount = 1;
        static uint32_t SystemNetworkTunnelledPGNs[SystemNetworkTunnelledPGNCount] =
        {
            HamJet::Protocols::HJProtocol::PGNBootMessage
        };
        // Create Cross  bus port containing Cross CAN driver
        HWMap::CANPort CrossCANPort = HWMap::CANPort::Cross;


        static DataLink::BusPort CrossBusPort( *HAL::CANPort( CrossCANPort ) );
        _pports[static_cast<uint32_t>( BusPortID::Cross )] = &( CrossBusPort );

        // Create SystemNetwork network port containing Cross BusPort
        static Blocking::Event txFramesWaitingOnSystemNetworkEvent = peventGroup->MakeEvent();
        static ISO11783::AddressClaimSTM SystemNetworkAddressClaimSTM( hjNameData,
                                                                     ISO11783Protocol::Address::AddressGlobal );
        ISO11783::AddressClaimSTM* pSystemNetworkAddressClaimSTM = &SystemNetworkAddressClaimSTM;
        pnameDatas[static_cast<uint_fast8_t>( NetworkPortID::SystemNetwork )] = &hjNameData;

        // Internal and Private networks use HJ formatted Fast-Packets.
        // There can't be more frames on the TXQueue than in the TXPool.
        static TunnelledNetworkPort SystemNetworkPort( pSystemNetworkAddressClaimSTM,
                CrossBusPort,
                txFramesWaitingOnSystemNetworkEvent,
                TXCANFramePoolCapacity,
                NMEA2000::FastPacketFormat::HJ,
                SystemNetworkTunnelledPGNs,
                SystemNetworkTunnelledPGNCount );
        _pnetworks[static_cast<uint32_t>( NetworkPortID::SystemNetwork )] = &( SystemNetworkPort );
        // Add SystemNetwork network port to Network Service
        NetworkPortReference SystemNetworkReference = NetworkService::AddNetworkPort( SystemNetworkPort );
        _networkPortReferences[static_cast<uint32_t>( NetworkPortID::SystemNetwork )] = SystemNetworkReference;

        internalNetworkReferences |= SystemNetworkReference;

        // Create Frame Tunnel for SystemNetwork network port
        static Network::FrameTunnel SystemNetworkTunnel( SystemNetworkPort, SystemNetworkReference, hrjuproxyNameData, 1 );
        _ptunnels[static_cast<uint32_t>( FrameTunnelID::SystemNetwork )] = &( SystemNetworkTunnel );

        // PrivateNetwork:
        const uint32_t PrivateNetworkTunnelledPGNCount = 4;
        static uint32_t PrivateNetworkTunnelledPGNs[PrivateNetworkTunnelledPGNCount] =
        {
            HamJet::Protocols::AVX3Protocol::PGNHeartbeat,
            HamJet::Protocols::AVX3Protocol::PGNSystemCredentials,
            HamJet::Protocols::AVX3Protocol::PGNNodeFaults,
            HamJet::Protocols::HJProtocol::PGNBootMessage
        };
        // Create HandheldRemote  bus port containing HandheldRemote CAN driver
        HWMap::CANPort HandheldRemoteCANPort = HWMap::CANPort::HandheldRemote;


        static DataLink::BusPort HandheldRemoteBusPort( *HAL::CANPort( HandheldRemoteCANPort ) );
        _pports[static_cast<uint32_t>( BusPortID::HandheldRemote )] = &( HandheldRemoteBusPort );

        // Create PrivateNetwork network port containing HandheldRemote BusPort
        static Blocking::Event txFramesWaitingOnPrivateNetworkEvent = peventGroup->MakeEvent();
        static ISO11783::AddressClaimSTM PrivateNetworkAddressClaimSTM( hjNameData,
                                                                     ISO11783Protocol::Address::AddressLast );
        ISO11783::AddressClaimSTM* pPrivateNetworkAddressClaimSTM = &PrivateNetworkAddressClaimSTM;
        pnameDatas[static_cast<uint_fast8_t>( NetworkPortID::HandheldRemoteNetwork )] = &hjNameData;

        // Internal and Private networks use HJ formatted Fast-Packets.
        // There can't be more frames on the TXQueue than in the TXPool.
        static TunnelledNetworkPort PrivateNetworkPort( pPrivateNetworkAddressClaimSTM,
                HandheldRemoteBusPort,
                txFramesWaitingOnPrivateNetworkEvent,
                TXCANFramePoolCapacity,
                NMEA2000::FastPacketFormat::HJ,
                PrivateNetworkTunnelledPGNs,
                PrivateNetworkTunnelledPGNCount );
        _pnetworks[static_cast<uint32_t>( NetworkPortID::HandheldRemoteNetwork )] = &( PrivateNetworkPort );
        // Add PrivateNetwork network port to Network Service
        NetworkPortReference PrivateNetworkReference = NetworkService::AddNetworkPort( PrivateNetworkPort );
        _networkPortReferences[static_cast<uint32_t>( NetworkPortID::HandheldRemoteNetwork )] = PrivateNetworkReference;

        internalNetworkReferences |= PrivateNetworkReference;

        // Create Frame Tunnel for PrivateNetwork network port
        static Network::FrameTunnel PrivateNetworkTunnel( PrivateNetworkPort, PrivateNetworkReference, supportproxyNameData, HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumSDUs + 1 );
        _ptunnels[static_cast<uint32_t>( FrameTunnelID::HandheldRemoteNetwork )] = &( PrivateNetworkTunnel );

        // Set up Network Tunnelling
        // Add frame tunnels for SystemNetwork network port
        SystemNetworkPort.AddFrameTunnel( PrivateNetworkTunnel );
        // Add frame tunnels for PrivateNetwork network port
        PrivateNetworkPort.AddFrameTunnel( SystemNetworkTunnel );

        
        // Fire off the Network Established Triggers:
        SystemNetworkEstablished( SystemNetworkReference );
        PrivateNetworkEstablished( PrivateNetworkReference );
        AllInternalNetworksEstablished( internalNetworkReferences );

        _status = ErrorNo::ErrorOK;
        return _status;
    }
}


Collections::Vector<NetworkStack::PDUQueue>& NetworkStack::InterTaskPDUQueues( Blocking::EventGroup& enqueueEventGroup )
{
    static Blocking::Event primaryEnqueueEvent = enqueueEventGroup.MakeEvent();
    // The Primary PDUQueue has the same capacity as the PDUPool to account for the absolute worst case load.
    // This way if we Claim a PDU from the Pool, we KNOW we can fit it into the Rx Queue...
    // PENDING:(WLF:) WHY have we gone to the trouble of making massive PDUPools in Win32 only to hamstring them here???
    static Collections::MinBufferQueueN<ISO11783::PDUBuffer, 7 + 6 + 3 + 4> primaryRxQueue( &primaryEnqueueEvent );

    static Collections::ReferenceVector<NetworkStack::PDUQueue, 1> queueReferences;

    queueReferences.Clear();
    queueReferences.Add( primaryRxQueue );
    return queueReferences;
}

NetworkStack::PDUQueue* NetworkStack::LoopbackPDUQueue( Blocking::EventGroup& enqueueEventGroup )
{
    // No Loopback Port, so no Loopback Queue:
    return nullptr;
}

bool NetworkStack::ProtocolIsSupported( NetworkPortReference network, BaseProtocol::ProtocolName name )
{
    if ( ( network == LocalNetwork ) ||
         ( name == BaseProtocol::ProtocolName::ISO11783 ) || ( name == BaseProtocol::ProtocolName::NMEA2000 ) )
    {
        // ISO11783 and NMEA2000 are ALWAYS supported, as are
        // ANY PGNs received on the loopback port
        return true;
    }

    bool supported = false;
    if ( network == _networkPortReferences[static_cast<uint32_t>(NetworkPortID::SystemNetwork)] )
    {
        supported = (( name == BaseProtocol::ProtocolName::HJ ) || ( name == BaseProtocol::ProtocolName::AVX3 ));
    }
    else if ( network == _networkPortReferences[static_cast<uint32_t>(NetworkPortID::HandheldRemoteNetwork)] )
    {
        supported = (( name == BaseProtocol::ProtocolName::HJ ) || ( name == BaseProtocol::ProtocolName::AVX3 ));
    }
    // else unknown NetworkPortReference. This can happen if the supplied reference
    // references more than one port - leave support as false.

    return supported;
}

ISO11783::AddressClaimNameData* NetworkStack::NameData( NetworkPortReference network )
{
    NetworkPortID id;
    if ( NetworkID( network, id ) )
    {
        return pnameDatas[static_cast<uint_fast8_t>( id )];
    }
    return nullptr;
}

}
// namespace HamJet::Comms::Network

