
/// The Network Stack for a PCUBackupControl
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/NetworkStackGen/Source/NetworkStackGen.py
/// XML Model:
///     BuildTools/CodeGen/NetworkStackGen/Source/NetworkStackModel.py
/// Generator Command Line:
///     -t ../../Platform/HJNetworkComms/Templates/NetworkStack.cpp.tmpl -o Source/Generated/NetworkStack.cpp Definitions/PCUBackupControlNetworkStack.xml
///
///
/// Diagram:
/// +-----------------------------------+  +-----------------------------------+ +-------------------------------------------+
/// | Tunnelled Network Port (System0)  |  | Tunnelled Network Port (System1)  | | Tunnelled Network Port (Private [Backup]) |
/// +-----------------------------------+  +-----------------------------------+ +-------------------------------------------+
/// | Bus Port                          |  | Bus Port                          | | Bus Port                                  |
/// +-----------------------------------+  +-----------------------------------+ +-------------------------------------------+
/// | CAN over NIL Driver               |  | CAN over NIL Driver               | | Physical CAN Driver                       |
/// +-----------------------------------+  +-----------------------------------+ |                                           |
/// | NIL over USART Driver             |  | NIL over USART Driver             | |                                           |
/// +-----------------------------------+  +-----------------------------------+ |                                           |
/// | USART Driver                      |  | USART Driver                      | |                                           |
/// +-----------------------------------+  +-----------------------------------+ +-------------------------------------------+
/// | <USART LINK TO PCUPropulsionLine> |  | <USART LINK TO PCUPropulsionLine> | | <BACKUP BUS>                              |
/// +-----------------------------------+  +-----------------------------------+ +-------------------------------------------+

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
#include "AVX3Protocol/Protocol.h"
#include "HJProtocol/Protocol.h"

using namespace HamJet::Protocols;
using namespace HamJet::Comms;
using namespace HamJet::Drivers;
using namespace HamJet::RTE;


// Local data

namespace
{
ISO11783::AddressClaimNameData* pnameDatas[3] = { nullptr, nullptr, nullptr };
}

namespace HamJet::Comms::Network
{
const uint32_t NetworkStack::BusPortCount = 3;
DataLink::BusPort* NetworkStack::_pports[BusPortCount] = { nullptr, nullptr, nullptr };
const uint32_t NetworkStack::BusBridgeCount = 0;
// Really [0] but we can't have a zero-size array
DataLink::BusBridge* NetworkStack::_pbridges[1] = { nullptr };
const uint32_t NetworkStack::NetworkPortCount = 3;
NetworkPort* NetworkStack::_pnetworks[NetworkPortCount] = { nullptr, nullptr, nullptr };
NetworkPortReference NetworkStack::_networkPortReferences[NetworkPortCount] = { NoNetwork, NoNetwork, NoNetwork };
const uint32_t NetworkStack::FrameTunnelCount = 3;
Network::FrameTunnel* NetworkStack::_ptunnels[FrameTunnelCount] = { nullptr, nullptr, nullptr };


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


        // Create BackupProxy name data for BackupProxy address claim
        // Specific BackupProxy Name Data format
        static ISO11783::AddressClaimNameData backupproxyNameData( HamJet::Characteristics::Identity::NodeIdentity::UnitGUID(),
                                                            static_cast<uint8_t>( HamJet::Types::AVX3Types::AppType::BIUConsoleNode ),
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

        // SystemNetwork0:
        const uint32_t SystemNetwork0TunnelledPGNCount = 1;
        static uint32_t SystemNetwork0TunnelledPGNs[SystemNetwork0TunnelledPGNCount] =
        {
            HamJet::Protocols::HJProtocol::PGNBootMessage
        };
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
        static TunnelledNetworkPort SystemNetwork0Port( pSystemNetwork0AddressClaimSTM,
                MainAMicroBusPort,
                txFramesWaitingOnSystemNetwork0Event,
                TXCANFramePoolCapacity,
                NMEA2000::FastPacketFormat::HJ,
                SystemNetwork0TunnelledPGNs,
                SystemNetwork0TunnelledPGNCount );
        _pnetworks[static_cast<uint32_t>( NetworkPortID::SystemNetwork0 )] = &( SystemNetwork0Port );
        // Add SystemNetwork0 network port to Network Service
        NetworkPortReference SystemNetwork0Reference = NetworkService::AddNetworkPort( SystemNetwork0Port );
        _networkPortReferences[static_cast<uint32_t>( NetworkPortID::SystemNetwork0 )] = SystemNetwork0Reference;

        internalNetworkReferences |= SystemNetwork0Reference;

        // Create Frame Tunnel for SystemNetwork0 network port
        static Network::FrameTunnel SystemNetwork0Tunnel( SystemNetwork0Port, SystemNetwork0Reference, backupproxyNameData, HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumControlStations );
        _ptunnels[static_cast<uint32_t>( FrameTunnelID::SystemNetwork0 )] = &( SystemNetwork0Tunnel );

        // SystemNetwork1:
        const uint32_t SystemNetwork1TunnelledPGNCount = 1;
        static uint32_t SystemNetwork1TunnelledPGNs[SystemNetwork1TunnelledPGNCount] =
        {
            HamJet::Protocols::HJProtocol::PGNBootMessage
        };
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
        static TunnelledNetworkPort SystemNetwork1Port( pSystemNetwork1AddressClaimSTM,
                MainBMicroBusPort,
                txFramesWaitingOnSystemNetwork1Event,
                TXCANFramePoolCapacity,
                NMEA2000::FastPacketFormat::HJ,
                SystemNetwork1TunnelledPGNs,
                SystemNetwork1TunnelledPGNCount );
        _pnetworks[static_cast<uint32_t>( NetworkPortID::SystemNetwork1 )] = &( SystemNetwork1Port );
        // Add SystemNetwork1 network port to Network Service
        NetworkPortReference SystemNetwork1Reference = NetworkService::AddNetworkPort( SystemNetwork1Port );
        _networkPortReferences[static_cast<uint32_t>( NetworkPortID::SystemNetwork1 )] = SystemNetwork1Reference;

        internalNetworkReferences |= SystemNetwork1Reference;

        // Create Frame Tunnel for SystemNetwork1 network port
        static Network::FrameTunnel SystemNetwork1Tunnel( SystemNetwork1Port, SystemNetwork1Reference, backupproxyNameData, HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumControlStations );
        _ptunnels[static_cast<uint32_t>( FrameTunnelID::SystemNetwork1 )] = &( SystemNetwork1Tunnel );

        // PrivateNetwork:
        // PENDING: Add more PGNs sent by BIUConsole to the tunnelled PGNs below if needed
        const uint32_t PrivateNetworkTunnelledPGNCount = 5;
        static uint32_t PrivateNetworkTunnelledPGNs[PrivateNetworkTunnelledPGNCount] =
        {
            HamJet::Protocols::AVX3Protocol::PGNHeartbeat,
            HamJet::Protocols::AVX3Protocol::PGNSystemCredentials,
            HamJet::Protocols::AVX3Protocol::PGNNodeFaults,
            HamJet::Protocols::AVX3Protocol::PGNBackupButtonInput,
            HamJet::Protocols::HJProtocol::PGNBootMessage
        };
        // Create Backup  bus port containing Backup CAN driver
        HWMap::CANPort BackupCANPort = HWMap::CANPort::Backup;


        static DataLink::BusPort BackupBusPort( *HAL::CANPort( BackupCANPort ) );
        _pports[static_cast<uint32_t>( BusPortID::Backup )] = &( BackupBusPort );

        // Create PrivateNetwork network port containing Backup BusPort
        static Blocking::Event txFramesWaitingOnPrivateNetworkEvent = peventGroup->MakeEvent();
        static ISO11783::AddressClaimSTM PrivateNetworkAddressClaimSTM( hjNameData,
                                                                     ISO11783Protocol::Address::AddressGlobal );
        ISO11783::AddressClaimSTM* pPrivateNetworkAddressClaimSTM = &PrivateNetworkAddressClaimSTM;
        pnameDatas[static_cast<uint_fast8_t>( NetworkPortID::BackupNetwork )] = &hjNameData;

        // Internal and Private networks use HJ formatted Fast-Packets.
        // There can't be more frames on the TXQueue than in the TXPool.
        static TunnelledNetworkPort PrivateNetworkPort( pPrivateNetworkAddressClaimSTM,
                BackupBusPort,
                txFramesWaitingOnPrivateNetworkEvent,
                TXCANFramePoolCapacity,
                NMEA2000::FastPacketFormat::HJ,
                PrivateNetworkTunnelledPGNs,
                PrivateNetworkTunnelledPGNCount );
        _pnetworks[static_cast<uint32_t>( NetworkPortID::BackupNetwork )] = &( PrivateNetworkPort );
        // Add PrivateNetwork network port to Network Service
        NetworkPortReference PrivateNetworkReference = NetworkService::AddNetworkPort( PrivateNetworkPort );
        _networkPortReferences[static_cast<uint32_t>( NetworkPortID::BackupNetwork )] = PrivateNetworkReference;

        internalNetworkReferences |= PrivateNetworkReference;

        // Create Frame Tunnel for PrivateNetwork network port
        static Network::FrameTunnel PrivateNetworkTunnel( PrivateNetworkPort, PrivateNetworkReference, supportproxyNameData, (HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumSDUs + 1) * 2 );
        _ptunnels[static_cast<uint32_t>( FrameTunnelID::BackupNetwork )] = &( PrivateNetworkTunnel );

        // Set up Network Tunnelling
        // Add frame tunnels for SystemNetwork0 network port
        SystemNetwork0Port.AddFrameTunnel( PrivateNetworkTunnel );
        // Add frame tunnels for SystemNetwork1 network port
        SystemNetwork1Port.AddFrameTunnel( PrivateNetworkTunnel );
        // Add frame tunnels for PrivateNetwork network port
        PrivateNetworkPort.AddFrameTunnel( SystemNetwork0Tunnel );
        PrivateNetworkPort.AddFrameTunnel( SystemNetwork1Tunnel );

        // Set up Loopback Port
        static Blocking::Event loopedbackPDUsEvent = peventGroup->MakeEvent();
        static Network::LoopbackPort loopback( 1, &loopedbackPDUsEvent );
        NetworkService::AddLoopbackPort( loopback );
        _ploopback = &loopback;


        // Fire off the Network Established Triggers:
        SystemNetwork0Established( SystemNetwork0Reference );
        SystemNetwork1Established( SystemNetwork1Reference );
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
    static Collections::MinBufferQueueN<ISO11783::PDUBuffer, 55 + 6 + 3 + 1> primaryRxQueue( &primaryEnqueueEvent );

    static Collections::ReferenceVector<NetworkStack::PDUQueue, 1> queueReferences;

    queueReferences.Clear();
    queueReferences.Add( primaryRxQueue );
    return queueReferences;
}

NetworkStack::PDUQueue* NetworkStack::LoopbackPDUQueue( Blocking::EventGroup& enqueueEventGroup )
{
    // There is a Loopback Port:
    static Blocking::Event enqueueEvent = enqueueEventGroup.MakeEvent();
    static Collections::MinBufferQueueN<ISO11783::PDUBuffer, 1> loopbackQueue( &enqueueEvent );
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
    else if ( network == _networkPortReferences[static_cast<uint32_t>(NetworkPortID::BackupNetwork)] )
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

