
/// The Network Stack for a LCULocalControl
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NetworkStackGen/Source/NetworkStackGen.py
/// XML Model:
///     BuildTools/CodeGen/NetworkStackGen/Source/NetworkStackModel.py
/// Generator Command Line:
///     -t ../../Platform/HJNetworkComms/Templates/NetworkStack.cpp.tmpl -o Source/Generated/NetworkStack.cpp Definitions/LCULocalControlNetworkStack.xml
///
///
/// Diagram:
/// +-----------------------------------+  +-----------------------------------+
/// | Network Port (System 0 Network)   |  | Network Port (System 1 Network)   |
/// +-----------------------------------+  +-----------------------------------+
/// | Bus Port                          |  | Bus Port                          |
/// +-----------------------------------+  +-----------------------------------+
/// | CAN over NIL Driver               |  | CAN over NIL Driver               |
/// +-----------------------------------+  +-----------------------------------+
/// | NIL over USART Driver             |  | NIL over USART Driver             |
/// +-----------------------------------+  +-----------------------------------+
/// | USART Driver                      |  | USART Driver                      |
/// +-----------------------------------+  +-----------------------------------+
/// | <USART LINK TO PCUPropulsionLine> |  | <USART LINK TO PCUPropulsionLine> |
/// +-----------------------------------+  +-----------------------------------+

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
        // Create PCUMainAMicro  bus port containing PCUMainAMicroLink CAN driver
        HWMap::CANPort PCUMainAMicroCANPort = HWMap::CANPort::PCUMainAMicroLink;


        static DataLink::BusPort PCUMainAMicroBusPort( *HAL::CANPort( PCUMainAMicroCANPort ) );
        _pports[static_cast<uint32_t>( BusPortID::PCUMainAMicro )] = &( PCUMainAMicroBusPort );

        // Create SystemNetwork0 network port containing PCUMainAMicro BusPort
        static Blocking::Event txFramesWaitingOnSystemNetwork0Event = peventGroup->MakeEvent();
        static ISO11783::AddressClaimSTM SystemNetwork0AddressClaimSTM( hjNameData,
                                                                     ISO11783Protocol::Address::AddressGlobal );
        ISO11783::AddressClaimSTM* pSystemNetwork0AddressClaimSTM = &SystemNetwork0AddressClaimSTM;
        pnameDatas[static_cast<uint_fast8_t>( NetworkPortID::SystemNetwork0 )] = &hjNameData;

        // Internal and Private networks use HJ formatted Fast-Packets.
        // There can't be more frames on the TXQueue than in the TXPool.
        static NetworkOverCANPort SystemNetwork0Port( pSystemNetwork0AddressClaimSTM,
                PCUMainAMicroBusPort,
                txFramesWaitingOnSystemNetwork0Event,
                TXCANFramePoolCapacity,
                NMEA2000::FastPacketFormat::HJ );
        _pnetworks[static_cast<uint32_t>( NetworkPortID::SystemNetwork0 )] = &( SystemNetwork0Port );
        // Add SystemNetwork0 network port to Network Service
        NetworkPortReference SystemNetwork0Reference = NetworkService::AddNetworkPort( SystemNetwork0Port );
        _networkPortReferences[static_cast<uint32_t>( NetworkPortID::SystemNetwork0 )] = SystemNetwork0Reference;

        internalNetworkReferences |= SystemNetwork0Reference;


        // SystemNetwork1:
        // Create PCUMainBMicro  bus port containing PCUMainBMicroLink CAN driver
        HWMap::CANPort PCUMainBMicroCANPort = HWMap::CANPort::PCUMainBMicroLink;


        static DataLink::BusPort PCUMainBMicroBusPort( *HAL::CANPort( PCUMainBMicroCANPort ) );
        _pports[static_cast<uint32_t>( BusPortID::PCUMainBMicro )] = &( PCUMainBMicroBusPort );

        // Create SystemNetwork1 network port containing PCUMainBMicro BusPort
        static Blocking::Event txFramesWaitingOnSystemNetwork1Event = peventGroup->MakeEvent();
        static ISO11783::AddressClaimSTM SystemNetwork1AddressClaimSTM( hjNameData,
                                                                     ISO11783Protocol::Address::AddressGlobal );
        ISO11783::AddressClaimSTM* pSystemNetwork1AddressClaimSTM = &SystemNetwork1AddressClaimSTM;
        pnameDatas[static_cast<uint_fast8_t>( NetworkPortID::SystemNetwork1 )] = &hjNameData;

        // Internal and Private networks use HJ formatted Fast-Packets.
        // There can't be more frames on the TXQueue than in the TXPool.
        static NetworkOverCANPort SystemNetwork1Port( pSystemNetwork1AddressClaimSTM,
                PCUMainBMicroBusPort,
                txFramesWaitingOnSystemNetwork1Event,
                TXCANFramePoolCapacity,
                NMEA2000::FastPacketFormat::HJ );
        _pnetworks[static_cast<uint32_t>( NetworkPortID::SystemNetwork1 )] = &( SystemNetwork1Port );
        // Add SystemNetwork1 network port to Network Service
        NetworkPortReference SystemNetwork1Reference = NetworkService::AddNetworkPort( SystemNetwork1Port );
        _networkPortReferences[static_cast<uint32_t>( NetworkPortID::SystemNetwork1 )] = SystemNetwork1Reference;

        internalNetworkReferences |= SystemNetwork1Reference;


        
        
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
    static Collections::MinBufferQueueN<ISO11783::PDUBuffer, 8 + 6 + 3 + 3> primaryRxQueue( &primaryEnqueueEvent );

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

