
/// The Network Stack for a VCUGateKeeper
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NetworkStackGen/Source/NetworkStackGen.py
/// XML Model:
///     BuildTools/CodeGen/NetworkStackGen/Source/NetworkStackModel.py
/// Generator Command Line:
///     -t ../../Platform/HJNetworkComms/Templates/NetworkStack.cpp.tmpl -o Source/Generated/NetworkStack.cpp Definitions/VCUGateKeeperNetworkStack.xml
///
///
/// Diagram:
/// +------------------------------------------------------------------------+
/// | Network Port (System Network)                                          |
/// +------------------------------------------------------------------------+
/// | Bus Bridge                                                             |
/// +----------------------------+-------------------------------------------+
/// | Guarded Bus Port           | Bus Port                                  |
/// +----------------------------+-------------------------------------------+
/// | CAN over NIL Driver        | CAN Ring Driver                           |
/// +----------------------------+---------------------+---------------------+
/// | NIL over USART Driver      | Physical CAN Driver | Physical CAN Driver |
/// +----------------------------+                     |                     |
/// | USART Driver               |                     |                     |
/// +----------------------------+---------------------+---------------------+
/// | <USART LINK TO VCUControl> | <RING BUS>          | <RING BUS>          |
/// +----------------------------+---------------------+---------------------+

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
ISO11783::AddressClaimNameData* pnameDatas[1] = { nullptr };
}

namespace HamJet::Comms::Network
{
const uint32_t NetworkStack::BusPortCount = 2;
DataLink::BusPort* NetworkStack::_pports[BusPortCount] = { nullptr, nullptr };
const uint32_t NetworkStack::BusBridgeCount = 1;
DataLink::BusBridge* NetworkStack::_pbridges[BusBridgeCount] = { nullptr };
const uint32_t NetworkStack::NetworkPortCount = 1;
NetworkPort* NetworkStack::_pnetworks[NetworkPortCount] = { nullptr };
NetworkPortReference NetworkStack::_networkPortReferences[NetworkPortCount] = { NoNetwork };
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

        // SystemNetwork:
        // Create System  bus bridge containing MainMicro bus port, SystemRing bus port

        static DataLink::BusBridge SystemBusBridge( 2 );
        // Create MainMicro Guarded bus port containing MainMicroLink CAN driver
        HWMap::CANPort MainMicroCANPort = HWMap::CANPort::MainMicroLink;
        // This is a guarded bus port to protect the ring bus from 'bad' traffic from the VCUControl link.


        static DataLink::GuardedBusPort MainMicroBusPort( *HAL::CANPort( MainMicroCANPort ), 50 );
        _pports[static_cast<uint32_t>( BusPortID::MainMicro )] = &( MainMicroBusPort );

        // Create SystemRing  bus port containing SystemRing CAN driver
        HWMap::CANPort SystemRingCANPort = HWMap::CANPort::SystemRing;
        // This driver contains two physical CAN drivers accessing the same physical bus and manages them to make them look like a single CAN driver accessing the bus.


        static DataLink::BusPort SystemRingBusPort( *HAL::CANPort( SystemRingCANPort ) );
        _pports[static_cast<uint32_t>( BusPortID::SystemRing )] = &( SystemRingBusPort );

        // Add MainMicro bus port, SystemRing bus ports to the System bus bridge
        SystemBusBridge.AddCANFrameBufferPort( MainMicroBusPort );
        SystemBusBridge.AddCANFrameBufferPort( SystemRingBusPort );
        _pbridges[static_cast<uint32_t>( BusBridgeID::System )] = &( SystemBusBridge );

        // Create SystemNetwork network port containing System BusBridge
        static Blocking::Event txFramesWaitingOnSystemNetworkEvent = peventGroup->MakeEvent();
        static ISO11783::AddressClaimSTM SystemNetworkAddressClaimSTM( hjNameData,
                                                                     ISO11783Protocol::Address::AddressGlobal );
        ISO11783::AddressClaimSTM* pSystemNetworkAddressClaimSTM = &SystemNetworkAddressClaimSTM;
        pnameDatas[static_cast<uint_fast8_t>( NetworkPortID::SystemNetwork )] = &hjNameData;

        // Internal and Private networks use HJ formatted Fast-Packets.
        // There can't be more frames on the TXQueue than in the TXPool.
        static NetworkOverCANPort SystemNetworkPort( pSystemNetworkAddressClaimSTM,
                SystemBusBridge,
                txFramesWaitingOnSystemNetworkEvent,
                TXCANFramePoolCapacity,
                NMEA2000::FastPacketFormat::HJ );
        _pnetworks[static_cast<uint32_t>( NetworkPortID::SystemNetwork )] = &( SystemNetworkPort );
        // Add SystemNetwork network port to Network Service
        NetworkPortReference SystemNetworkReference = NetworkService::AddNetworkPort( SystemNetworkPort );
        _networkPortReferences[static_cast<uint32_t>( NetworkPortID::SystemNetwork )] = SystemNetworkReference;

        internalNetworkReferences |= SystemNetworkReference;


        
        
        // Fire off the Network Established Triggers:
        SystemNetworkEstablished( SystemNetworkReference );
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

