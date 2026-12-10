
/// The Network Stack for an ESIUControlInterface
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NetworkStackGen/Source/NetworkStackGen.py
/// XML Model:
///     BuildTools/CodeGen/NetworkStackGen/Source/NetworkStackModel.py
/// Generator Command Line:
///     -t ../../Platform/HJNetworkComms/Templates/NetworkStack.cpp.tmpl -o Source/Generated/NetworkStack.cpp Definitions/ESIUControlInterfaceNetworkStack.xml
///
///
/// Diagram:
/// +---------------------------------+  +---------------------------------+ +-----------------------------------+-----------------------------------+
/// | Network Port (System Network0)  |  | Network Port (System Network1)  | | Network Port (External Network 0) | Network Port (External Network 1) |
/// +---------------------------------+  +---------------------------------+ +-----------------------------------+-----------------------------------+
/// | Bus Port                        |  | Bus Port                        | | Bus Port                          | Bus Port                          |
/// +---------------------------------+  +---------------------------------+ +-----------------------------------+-----------------------------------+
/// | CAN over NIL Driver             |  | CAN over NIL Driver             | |                                   |                                   |
/// +---------------------------------+  +---------------------------------+ +                                   +                                   +
/// | NIL over USART Driver           |  | NIL over USART Driver           | | Physical CAN Driver               | Physical CAN Driver               |
/// +---------------------------------+  +---------------------------------+ +                                   +                                   +
/// | USART Driver                    |  | USART Driver                    | |                                   |                                   |
/// +---------------------------------+  +---------------------------------+ +-----------------------------------+-----------------------------------+
/// | <USART LINK TO ESIUBusGuardian> |  | <USART LINK TO ESIUBusGuardian> | | <NMEA2K A BUS>                    | <NMEA2K B BUS>                    |
/// +---------------------------------+  +---------------------------------+ +-----------------------------------+-----------------------------------+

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
#include "XCTypes/Types.h"
#include "ESIUControlInterfaceParameters.h"

using namespace HamJet::Protocols;
using namespace HamJet::Comms;
using namespace HamJet::Drivers;
using namespace HamJet::RTE;


// Local data

namespace
{
ISO11783::AddressClaimNameData* pnameDatas[4] = { nullptr, nullptr, nullptr, nullptr };
}

namespace HamJet::Comms::Network
{
const uint32_t NetworkStack::BusPortCount = 4;
DataLink::BusPort* NetworkStack::_pports[BusPortCount] = { nullptr, nullptr, nullptr, nullptr };
const uint32_t NetworkStack::BusBridgeCount = 0;
// Really [0] but we can't have a zero-size array
DataLink::BusBridge* NetworkStack::_pbridges[1] = { nullptr };
const uint32_t NetworkStack::NetworkPortCount = 4;
NetworkPort* NetworkStack::_pnetworks[NetworkPortCount] = { nullptr, nullptr, nullptr, nullptr };
NetworkPortReference NetworkStack::_networkPortReferences[NetworkPortCount] = { NoNetwork, NoNetwork, NoNetwork, NoNetwork };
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


        // Create XCI name data for XCI address claim
        // Specific XCI Name Data format
        static ISO11783::AddressClaimNameData xciNameData( HamJet::Characteristics::Identity::NodeIdentity::UnitGUID(),
                                                            static_cast<uint8_t>( HamJet::Types::XCTypes::Function::ElectricalSystemInterface ),
                                                            static_cast<uint8_t>( AVX3::ESIUControlInterfaceParameters::XCIInstance() ),
                                                            AVX3::ESIUControlInterfaceParameters::AddressClaimMode() );


        // All Internal Networks need to add their reference to this one
        NetworkPortReference internalNetworkReferences = NoNetwork;

        // SystemNetwork0:
        // Create MainAMicro  bus port containing MainAMicroLink CAN driver
        HWMap::CANPort MainAMicroCANPort = HWMap::CANPort::MainAMicroLink;


        static DataLink::BusPort MainAMicroBusPort( *HAL::CANPort( MainAMicroCANPort ) );
        _pports[static_cast<uint32_t>( BusPortID::MainAMicro )] = &( MainAMicroBusPort );

        // Create SystemNetwork0 network port containing MainAMicro BusPort
        static Blocking::Event txFramesWaitingOnSystemNetwork0Event = peventGroup->MakeEvent();
        static ISO11783::AddressClaimSTM SystemNetwork0AddressClaimSTM( hjNameData,
                                                                     ISO11783Protocol::Address::AddressGlobal );
        ISO11783::AddressClaimSTM* pSystemNetwork0AddressClaimSTM = &SystemNetwork0AddressClaimSTM;
        pnameDatas[static_cast<uint_fast8_t>( NetworkPortID::SystemNetwork0 )] = &hjNameData;

        // Internal and Private networks use HJ formatted Fast-Packets.
        // There can't be more frames on the TXQueue than in the TXPool.
        static NetworkOverCANPort SystemNetwork0Port( pSystemNetwork0AddressClaimSTM,
                MainAMicroBusPort,
                txFramesWaitingOnSystemNetwork0Event,
                TXCANFramePoolCapacity,
                NMEA2000::FastPacketFormat::HJ );
        _pnetworks[static_cast<uint32_t>( NetworkPortID::SystemNetwork0 )] = &( SystemNetwork0Port );
        // Add SystemNetwork0 network port to Network Service
        NetworkPortReference SystemNetwork0Reference = NetworkService::AddNetworkPort( SystemNetwork0Port );
        _networkPortReferences[static_cast<uint32_t>( NetworkPortID::SystemNetwork0 )] = SystemNetwork0Reference;

        internalNetworkReferences |= SystemNetwork0Reference;


        // SystemNetwork1:
        // Create MainBMicro  bus port containing MainBMicroLink CAN driver
        HWMap::CANPort MainBMicroCANPort = HWMap::CANPort::MainBMicroLink;


        static DataLink::BusPort MainBMicroBusPort( *HAL::CANPort( MainBMicroCANPort ) );
        _pports[static_cast<uint32_t>( BusPortID::MainBMicro )] = &( MainBMicroBusPort );

        // Create SystemNetwork1 network port containing MainBMicro BusPort
        static Blocking::Event txFramesWaitingOnSystemNetwork1Event = peventGroup->MakeEvent();
        static ISO11783::AddressClaimSTM SystemNetwork1AddressClaimSTM( hjNameData,
                                                                     ISO11783Protocol::Address::AddressGlobal );
        ISO11783::AddressClaimSTM* pSystemNetwork1AddressClaimSTM = &SystemNetwork1AddressClaimSTM;
        pnameDatas[static_cast<uint_fast8_t>( NetworkPortID::SystemNetwork1 )] = &hjNameData;

        // Internal and Private networks use HJ formatted Fast-Packets.
        // There can't be more frames on the TXQueue than in the TXPool.
        static NetworkOverCANPort SystemNetwork1Port( pSystemNetwork1AddressClaimSTM,
                MainBMicroBusPort,
                txFramesWaitingOnSystemNetwork1Event,
                TXCANFramePoolCapacity,
                NMEA2000::FastPacketFormat::HJ );
        _pnetworks[static_cast<uint32_t>( NetworkPortID::SystemNetwork1 )] = &( SystemNetwork1Port );
        // Add SystemNetwork1 network port to Network Service
        NetworkPortReference SystemNetwork1Reference = NetworkService::AddNetworkPort( SystemNetwork1Port );
        _networkPortReferences[static_cast<uint32_t>( NetworkPortID::SystemNetwork1 )] = SystemNetwork1Reference;

        internalNetworkReferences |= SystemNetwork1Reference;


        // ExternalNetwork0:
        // Create NMEA2000  bus port containing NMEA_A CAN driver
        HWMap::CANPort NMEA2000CANPort = HWMap::CANPort::NMEA_A;


        constexpr uint32_t NMEA2000SendQueueCapacity = 16;
        static DataLink::BusPort NMEA2000BusPort( *HAL::CANPort( NMEA2000CANPort ), NMEA2000SendQueueCapacity );
        _pports[static_cast<uint32_t>( BusPortID::NMEA2000 )] = &( NMEA2000BusPort );

        // Create ExternalNetwork0 network port containing NMEA2000 BusPort
        static Blocking::Event txFramesWaitingOnExternalNetwork0Event = peventGroup->MakeEvent();
        static ISO11783::AddressClaimSTM ExternalNetwork0AddressClaimSTM( xciNameData,
                                                                     (ISO11783Protocol::Address)AVX3::ESIUControlInterfaceParameters::PreferredAddress(),
                                                                     (ISO11783Protocol::Address)AVX3::ESIUControlInterfaceParameters::LowestAddress(),
                                                                     (ISO11783Protocol::Address)AVX3::ESIUControlInterfaceParameters::HighestAddress() );
        ISO11783::AddressClaimSTM* pExternalNetwork0AddressClaimSTM = &ExternalNetwork0AddressClaimSTM;
        pnameDatas[static_cast<uint_fast8_t>( NetworkPortID::ExternalNetwork0 )] = &xciNameData;

        // J1939-based External networks HAVE NO NMEA2000!
        // There can't be more frames on the TXQueue than in the TXPool.
        static NetworkOverCANPort ExternalNetwork0Port( pExternalNetwork0AddressClaimSTM,
                NMEA2000BusPort,
                txFramesWaitingOnExternalNetwork0Event,
                TXCANFramePoolCapacity,
                NMEA2000::FastPacketFormat::Disabled );
        _pnetworks[static_cast<uint32_t>( NetworkPortID::ExternalNetwork0 )] = &( ExternalNetwork0Port );
        // Add ExternalNetwork0 network port to Network Service
        NetworkPortReference ExternalNetwork0Reference = NetworkService::AddNetworkPort( ExternalNetwork0Port );
        _networkPortReferences[static_cast<uint32_t>( NetworkPortID::ExternalNetwork0 )] = ExternalNetwork0Reference;



        // ExternalNetwork1:
        // Create NMEA2000B  bus port containing NMEA_B CAN driver
        HWMap::CANPort NMEA2000BCANPort = HWMap::CANPort::NMEA_B;


        static DataLink::BusPort NMEA2000BBusPort( *HAL::CANPort( NMEA2000BCANPort ) );
        _pports[static_cast<uint32_t>( BusPortID::NMEA2000B )] = &( NMEA2000BBusPort );

        // Create ExternalNetwork1 network port containing NMEA2000B BusPort
        static Blocking::Event txFramesWaitingOnExternalNetwork1Event = peventGroup->MakeEvent();
        ISO11783::AddressClaimSTM* pExternalNetwork1AddressClaimSTM = nullptr;
        pnameDatas[static_cast<uint_fast8_t>( NetworkPortID::ExternalNetwork1 )] = nullptr;

        // J1939-based External networks HAVE NO NMEA2000!
        // There can't be more frames on the TXQueue than in the TXPool.
        static NetworkOverCANPort ExternalNetwork1Port( pExternalNetwork1AddressClaimSTM,
                NMEA2000BBusPort,
                txFramesWaitingOnExternalNetwork1Event,
                TXCANFramePoolCapacity,
                NMEA2000::FastPacketFormat::Disabled );
        _pnetworks[static_cast<uint32_t>( NetworkPortID::ExternalNetwork1 )] = &( ExternalNetwork1Port );
        // Add ExternalNetwork1 network port to Network Service
        NetworkPortReference ExternalNetwork1Reference = NetworkService::AddNetworkPort( ExternalNetwork1Port );
        _networkPortReferences[static_cast<uint32_t>( NetworkPortID::ExternalNetwork1 )] = ExternalNetwork1Reference;



        
        // Set up Loopback Port
        static Blocking::Event loopedbackPDUsEvent = peventGroup->MakeEvent();
        static Network::LoopbackPort loopback( 10, &loopedbackPDUsEvent );
        NetworkService::AddLoopbackPort( loopback );
        _ploopback = &loopback;


        // Fire off the Network Established Triggers:
        SystemNetwork0Established( SystemNetwork0Reference );
        SystemNetwork1Established( SystemNetwork1Reference );
        ExternalNetwork0Established( ExternalNetwork0Reference );
        ExternalNetwork1Established( ExternalNetwork1Reference );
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
    static Collections::MinBufferQueueN<ISO11783::PDUBuffer, 42 + 6 + 3 + 1> primaryRxQueue( &primaryEnqueueEvent );

    static Collections::ReferenceVector<NetworkStack::PDUQueue, 1> queueReferences;

    queueReferences.Clear();
    queueReferences.Add( primaryRxQueue );
    return queueReferences;
}

NetworkStack::PDUQueue* NetworkStack::LoopbackPDUQueue( Blocking::EventGroup& enqueueEventGroup )
{
    // There is a Loopback Port:
    static Blocking::Event enqueueEvent = enqueueEventGroup.MakeEvent();
    static Collections::MinBufferQueueN<ISO11783::PDUBuffer, 10> loopbackQueue( &enqueueEvent );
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
    else if ( network == _networkPortReferences[static_cast<uint32_t>(NetworkPortID::ExternalNetwork0)] )
    {
        supported = (( name == BaseProtocol::ProtocolName::XC ));
    }
    else if ( network == _networkPortReferences[static_cast<uint32_t>(NetworkPortID::ExternalNetwork1)] )
    {
        supported = (( name == BaseProtocol::ProtocolName::InTechCCL ));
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

