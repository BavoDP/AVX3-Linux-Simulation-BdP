
/// The Network Stack for a CCUControl
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NetworkStackGen/Source/NetworkStackGen.py
/// XML Model:
///     BuildTools/CodeGen/NetworkStackGen/Source/NetworkStackModel.py
/// Generator Command Line:
///     -t ../../Platform/HJNetworkComms/Templates/NetworkStack.cpp.tmpl -o Source/Generated/NetworkStack.cpp Definitions/CCUControlNetworkStack.xml
///
///
/// Diagram:
/// +----------------------------------------------------------------------------+      +--------------------------------+
/// | Network Port (System Network0)                                             |      | Network Port (System Network1) |
/// +----------------------------------------------------------------------------+      +--------------------------------+
/// | Monitoring Bus Bridge                                                      |      | Bus Port                       |
/// +---------------------+---------------------+--------------------------------+      |                                |
/// | Bus Port                                  | Guarded Bus Port               |      |                                |
/// +---------------------+---------------------+--------------------------------+      +--------------------------------+
/// | CAN Bridged-Ring Driver                   | CAN Over NIL Driver (Tunnel A) |      | CAN Over NIL Driver (Tunnel B) |
/// +---------------------+---------------------+---------------+----------------+------+---------------+----------------+
/// |                     |                     |               |           NIL over USART Driver       |
/// | CAN Driver          | CAN Driver          +               +---------------------------------------+
/// |                     |                     |               |               USART Driver            |
/// +---------------------+---------------------+               +---------------------------------------+
/// | <SS CAN BUS>        | <SE CAN BUS>        |               |         <MICRO USART Link To Peer>    |
/// +---------------------+---------------------+               +---------------------------------------+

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
const uint32_t NetworkStack::BusPortCount = 3;
DataLink::BusPort* NetworkStack::_pports[BusPortCount] = { nullptr, nullptr, nullptr };
const uint32_t NetworkStack::BusBridgeCount = 1;
DataLink::BusBridge* NetworkStack::_pbridges[BusBridgeCount] = { nullptr };
const uint32_t NetworkStack::NetworkPortCount = 2;
NetworkPort* NetworkStack::_pnetworks[NetworkPortCount] = { nullptr, nullptr };
NetworkPortReference NetworkStack::_networkPortReferences[NetworkPortCount] = { NoNetwork, NoNetwork };
const uint32_t NetworkStack::FrameTunnelCount = 0;
// Really [0] but we can't have a zero-size array
Network::FrameTunnel* NetworkStack::_ptunnels[1] = { nullptr };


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


        // All Internal Networks need to add their reference to this one
        NetworkPortReference internalNetworkReferences = NoNetwork;

        // SystemNetwork0:
        // Create System0 Monitoring bus bridge containing StationBus bus port, PeerMicroTunnel0 bus port

        static DataLink::MonitoringBusBridge System0BusBridge( 2 );
        // Create StationBus  bus port containing CrossBus CAN driver
        HWMap::CANPort StationBusCANPort = HWMap::CANPort::CrossBus;
        // This driver contains two physical CAN drivers accessing the same physical bus. On single jet, both drivers are connected to the same physical bus. On multiple jet, the CAN drivers are connected in series to the to the physical bus following a ring topology.


        static DataLink::BusPort StationBusBusPort( *HAL::CANPort( StationBusCANPort ) );
        _pports[static_cast<uint32_t>( BusPortID::StationBus )] = &( StationBusBusPort );

        // Create PeerMicroTunnel0 Guarded bus port containing one of the PeerMicroLinkTunnelA or PeerMicroLinkTunnelB CAN drivers
        HWMap::CANPort PeerMicroTunnel0CANPort = HWMap::CANPort::None;
        if ((uint32_t)HamJet::Characteristics::Identity::NodeIdentity::NodeNumber() == 0)
        {
            PeerMicroTunnel0CANPort = HWMap::CANPort::PeerMicroLinkTunnelA;
        }
        else
        {
            PeerMicroTunnel0CANPort = HWMap::CANPort::PeerMicroLinkTunnelB;
        }


        static DataLink::GuardedBusPort PeerMicroTunnel0BusPort( *HAL::CANPort( PeerMicroTunnel0CANPort ), 50 );
        _pports[static_cast<uint32_t>( BusPortID::PeerMicroTunnel0 )] = &( PeerMicroTunnel0BusPort );

        // Add StationBus bus port, PeerMicroTunnel0 bus ports to the System0 bus bridge
        System0BusBridge.AddCANFrameBufferPort( StationBusBusPort, StationBusCANPort );
        System0BusBridge.AddCANFrameBufferPort( PeerMicroTunnel0BusPort, PeerMicroTunnel0CANPort );
        _pbridges[static_cast<uint32_t>( BusBridgeID::System0 )] = &( System0BusBridge );

        // Create SystemNetwork0 network port containing System0 BusBridge
        static Blocking::Event txFramesWaitingOnSystemNetwork0Event = peventGroup->MakeEvent();
        static ISO11783::AddressClaimSTM SystemNetwork0AddressClaimSTM( hjNameData,
                                                                     ISO11783Protocol::Address::AddressGlobal );
        ISO11783::AddressClaimSTM* pSystemNetwork0AddressClaimSTM = &SystemNetwork0AddressClaimSTM;
        pnameDatas[static_cast<uint_fast8_t>( NetworkPortID::SystemNetwork0 )] = &hjNameData;

        // Internal and Private networks use HJ formatted Fast-Packets.
        // There can't be more frames on the TXQueue than in the TXPool.
        static NetworkOverCANPort SystemNetwork0Port( pSystemNetwork0AddressClaimSTM,
                System0BusBridge,
                txFramesWaitingOnSystemNetwork0Event,
                TXCANFramePoolCapacity,
                NMEA2000::FastPacketFormat::HJ );
        _pnetworks[static_cast<uint32_t>( NetworkPortID::SystemNetwork0 )] = &( SystemNetwork0Port );
        // Add SystemNetwork0 network port to Network Service
        NetworkPortReference SystemNetwork0Reference = NetworkService::AddNetworkPort( SystemNetwork0Port );
        _networkPortReferences[static_cast<uint32_t>( NetworkPortID::SystemNetwork0 )] = SystemNetwork0Reference;

        internalNetworkReferences |= SystemNetwork0Reference;


        // SystemNetwork1:
        // Create PeerMicroTunnel1  bus port containing one of the PeerMicroLinkTunnelB or PeerMicroLinkTunnelA CAN drivers
        HWMap::CANPort PeerMicroTunnel1CANPort = HWMap::CANPort::None;
        if ((uint32_t)HamJet::Characteristics::Identity::NodeIdentity::NodeNumber() == 0)
        {
            PeerMicroTunnel1CANPort = HWMap::CANPort::PeerMicroLinkTunnelB;
        }
        else
        {
            PeerMicroTunnel1CANPort = HWMap::CANPort::PeerMicroLinkTunnelA;
        }


        static DataLink::BusPort PeerMicroTunnel1BusPort( *HAL::CANPort( PeerMicroTunnel1CANPort ) );
        _pports[static_cast<uint32_t>( BusPortID::PeerMicroTunnel1 )] = &( PeerMicroTunnel1BusPort );

        // Create SystemNetwork1 network port containing PeerMicroTunnel1 BusPort
        static Blocking::Event txFramesWaitingOnSystemNetwork1Event = peventGroup->MakeEvent();
        static ISO11783::AddressClaimSTM SystemNetwork1AddressClaimSTM( hjNameData,
                                                                     ISO11783Protocol::Address::AddressGlobal );
        ISO11783::AddressClaimSTM* pSystemNetwork1AddressClaimSTM = &SystemNetwork1AddressClaimSTM;
        pnameDatas[static_cast<uint_fast8_t>( NetworkPortID::SystemNetwork1 )] = &hjNameData;

        // Internal and Private networks use HJ formatted Fast-Packets.
        // There can't be more frames on the TXQueue than in the TXPool.
        static NetworkOverCANPort SystemNetwork1Port( pSystemNetwork1AddressClaimSTM,
                PeerMicroTunnel1BusPort,
                txFramesWaitingOnSystemNetwork1Event,
                TXCANFramePoolCapacity,
                NMEA2000::FastPacketFormat::HJ );
        _pnetworks[static_cast<uint32_t>( NetworkPortID::SystemNetwork1 )] = &( SystemNetwork1Port );
        // Add SystemNetwork1 network port to Network Service
        NetworkPortReference SystemNetwork1Reference = NetworkService::AddNetworkPort( SystemNetwork1Port );
        _networkPortReferences[static_cast<uint32_t>( NetworkPortID::SystemNetwork1 )] = SystemNetwork1Reference;

        internalNetworkReferences |= SystemNetwork1Reference;


        
        // Set up Loopback Port
        static Blocking::Event loopedbackPDUsEvent = peventGroup->MakeEvent();
        static Network::LoopbackPort loopback( 17, &loopedbackPDUsEvent );
        NetworkService::AddLoopbackPort( loopback );
        _ploopback = &loopback;


        // Fire off the Network Established Triggers:
        SystemNetwork0Established( SystemNetwork0Reference );
        SystemNetwork1Established( SystemNetwork1Reference );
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
    static Collections::MinBufferQueueN<ISO11783::PDUBuffer, 190 + 6 + 3 + 1> primaryRxQueue( &primaryEnqueueEvent );

    static Collections::ReferenceVector<NetworkStack::PDUQueue, 1> queueReferences;

    queueReferences.Clear();
    queueReferences.Add( primaryRxQueue );
    return queueReferences;
}

NetworkStack::PDUQueue* NetworkStack::LoopbackPDUQueue( Blocking::EventGroup& enqueueEventGroup )
{
    // There is a Loopback Port:
    static Blocking::Event enqueueEvent = enqueueEventGroup.MakeEvent();
    static Collections::MinBufferQueueN<ISO11783::PDUBuffer, 17> loopbackQueue( &enqueueEvent );
    return &loopbackQueue;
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
    if ( network == _networkPortReferences[static_cast<uint32_t>(NetworkPortID::SystemNetwork0)] )
    {
        supported = (( name == BaseProtocol::ProtocolName::HJ ) || ( name == BaseProtocol::ProtocolName::AVX3 ));
    }
    else if ( network == _networkPortReferences[static_cast<uint32_t>(NetworkPortID::SystemNetwork1)] )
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

