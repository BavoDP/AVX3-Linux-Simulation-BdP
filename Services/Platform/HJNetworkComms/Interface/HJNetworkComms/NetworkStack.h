///
/// The NetworkStack builds HJNetworkComms and HJDataLinkComms objects into a stack,
/// and provides them to be used by the NetworkService. This has a node specific implementation.
///

#pragma once

// Includes
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Collections/MinBufferQueue.h"
#include "HamRTime/Collections/Vector.h"

#include "BaseProtocol/ProtocolName.h"
#include "HJDataLinkComms/BusPort.h"
#include "HJDataLinkComms/BusBridge.h"
#include "HJNetworkComms/NetworkPort.h"
#include "HJNetworkComms/FrameTunnel.h"
#include "HJNetworkComms/LoopbackPort.h"
#include "HJDataLinkComms/CANFramePool.h"
#include "HJDataLinkComms/DatablockPool.h"
#include "ISO11783Comms/PDUPool.h"


// Defines & Macros

// Types
namespace HamJet::Comms::Network
{
// Forward declare the enums here.
// These will be provided in the Node specific NetworkMap.h
enum class BusPortID : uint32_t;
enum class BusBridgeID : uint32_t;
enum class NetworkPortID : uint32_t;
enum class FrameTunnelID : uint32_t;

class NetworkStack
{
public:
    /// Build the Network Stack.
    /// The event group given will have the Network Port TXFramesWaiting events added to it.
    /// Will return an error if the Stack couldn't be built.
    /// Will have no effect and will return ErrorExists if the Stack has already been built.
    ///
    static ErrorNo Init( HamJet::RTE::Blocking::EventGroup* peventGroup );

    // These counts are defined in the Node specific NetworkStack.cpp
    static const uint32_t NetworkPortCount;
    static const uint32_t BusBridgeCount;
    static const uint32_t BusPortCount;
    static const uint32_t FrameTunnelCount;

    // These capacities are defined in the Node specific NetworkPools.cpp
    static const uint32_t TXCANFramePoolCapacity;

    static ErrorNo Status() { return _status; }

    /// Get a pointer to the BusPort corresponding to the given BusPortID.
    /// If the Status is ErrorOK and the BusPortID is valid, the pointer will be valid.
    /// If not, it will return nullptr.
    ///
    static HamJet::Comms::DataLink::BusPort* BusPort( BusPortID id );

    /// Get a reference to the CANFrameBufferPortDiagnostics corresponding to the given BusPortID.
    /// If the Status is ErrorOK and the BusPortID is valid, the reference will be valid.
    /// If not, it will return the default reference.
    ///
    static const HamJet::Comms::DataLink::CANFrameBufferPortDiagnostics& CANFrameBufferPortDiagnostics( BusPortID id );

    /// Get a reference to the BusPortDiagnostics corresponding to the given BusPortID.
    /// If the Status is ErrorOK and the BusPortID is valid, the reference will be valid.
    /// If not, it will return the default reference.
    ///
    static const HamJet::Comms::DataLink::BusPortDiagnostics& BusPortDiagnostics( BusPortID id );

    /// Get a pointer to the BusBridge corresponding to the given BusBridgeID.
    /// If the Status is ErrorOK and the BusBridgeID is valid, the pointer will be valid.
    /// If not, it will return nullptr.
    ///
    static HamJet::Comms::DataLink::BusBridge* BusBridge( BusBridgeID id );

    /// Get a reference to the CANFrameBufferPortDiagnostics corresponding to the given BusBridgeID.
    /// If the Status is ErrorOK and the BusBridgeID is valid, the reference will be valid.
    /// If not, it will return the default reference.
    ///
    static const HamJet::Comms::DataLink::CANFrameBufferPortDiagnostics& CANFrameBufferPortDiagnostics( BusBridgeID id );

    /// Get a reference to the BusBridgeDiagnostics corresponding to the given BusBridgeID.
    /// If the Status is ErrorOK and the BusBridgeID is valid, the reference will be valid.
    /// If not, it will return the default reference.
    ///
    static const HamJet::Comms::DataLink::BusBridgeDiagnostics& BusBridgeDiagnostics( BusBridgeID id );

    /// Get a pointer to the NetworkPort corresponding to the given NetworkPortID.
    /// If the Status is ErrorOK and the NetworkPortID is valid, the pointer will be valid.
    /// If not, it will return nullptr.
    ///
    static HamJet::Comms::Network::NetworkPort* NetworkPort( NetworkPortID id );

    /// Get a pointer to the LoopbackPort. If there isn't one, this will return 'nullptr'.
    ///
    static HamJet::Comms::Network::LoopbackPort* LoopbackPort() { return _ploopback; }


    /// Get the NetworkPortReference corresponding to the given NetworkPortID.
    /// If the Status is ErrorOK and the NetworkPortID is valid, the NetworkPortReference will be valid.
    /// If not, this function will return Network::NoNetwork
    ///
    static HamJet::Comms::Network::NetworkPortReference NetworkReference( NetworkPortID id );

    /// Attempt to get the NetworkPortID corresponding to the given NetworkPortReference.
    /// If this cannot be determined, this function will return false and leave 'id' unchanged.
    ///
    static bool NetworkID( HamJet::Comms::Network::NetworkPortReference network, NetworkPortID& id );

    /// Get a reference to the NetworkPortDiagnostics corresponding to the given NetworkPortID.
    /// If the Status is ErrorOK and the NetworkPortID is valid, the reference will be valid.
    /// If not, it will return the default reference.
    ///
    static const HamJet::Comms::Network::NetworkPortDiagnostics& NetworkPortDiagnostics( NetworkPortID id );

    /// Get a pointer to the FrameTunnel corresponding to the given FrameTunnelID.
    /// If the Status is ErrorOK and the FrameTunnelID is valid, the pointer will be valid.
    /// If not, it will return nullptr.
    ///
    static HamJet::Comms::Network::FrameTunnel* FrameTunnel( FrameTunnelID id );

    using PDUQueue = HamJet::RTE::Collections::MinBufferQueue<HamJet::Comms::ISO11783::PDUBuffer>;

    /// Get the vector of Queue(s) suitable for inter-task PDU transmission.
    /// Generated from the NetworkStack definition - and there is ALWAYS at least one Queue here to serve as the 'Primary'.
    /// Initialises the Queue(s) with a new event from the given EventGroup, which the queue will trigger when a PDU is Enqueued.
    /// This function will only initialise on the first call.
    ///
    static HamJet::RTE::Collections::Vector<PDUQueue>& InterTaskPDUQueues( HamJet::RTE::Blocking::EventGroup& enqueueEventGroup );


    /// Get a pointer to a Queue suitable for loopback.
    /// Generated from the NetworkStack definition to be a queue with the same size as the Loopback PDUPool.
    /// Initialises the Queue with a new event from the given EventGroup, which the queue will trigger when a PDU is Enqueued.
    /// If the NetworkStack is not configured for Loopback, this will have no effect and return nullptr.
    ///
    static PDUQueue* LoopbackPDUQueue( HamJet::RTE::Blocking::EventGroup& enqueueEventGroup );

    /// Returns whether or not the specified protocol is supported on the network
    /// referred to by NetworkPortReference. Will always return false if the passed
    /// NetworkPortReference refers to more than one network (i.e. more than one bit is set)
    /// EVEN if one of the networks support that protocol. If for some reason you need to check
    /// multiple networks, decompose your reference into references to single networks.
    ///
    static bool ProtocolIsSupported( HamJet::Comms::Network::NetworkPortReference network,
                                     HamJet::Protocols::BaseProtocol::ProtocolName name );

    /// Get access to the NAME Data being used for a particular Network.
    /// Mess with at your peril!!! You have been warned!!! NOTE that multiple Networks may share the same NameData.
    /// Returns 'nullptr' if 'network' is somehow invalid or the Network does not use AddressClaim.
    ///
    static HamJet::Comms::ISO11783::AddressClaimNameData* NameData( HamJet::Comms::Network::NetworkPortReference network );

private:
    /// Triggers (not all will be fired by all Network Stacks):

    /// @attribute Trigger(SystemNetworkEstablished, Function)
    ///
    static void SystemNetworkEstablished( HamJet::Comms::Network::NetworkPortReference networkReference );

    /// @attribute Trigger(SystemNetwork0Established, Function)
    ///
    static void SystemNetwork0Established( HamJet::Comms::Network::NetworkPortReference networkReference );

    /// @attribute Trigger(SystemNetwork1Established, Function)
    ///
    static void SystemNetwork1Established( HamJet::Comms::Network::NetworkPortReference networkReference );

    /// @attribute Trigger(PrivateNetworkEstablished, Function)
    ///
    static void PrivateNetworkEstablished( HamJet::Comms::Network::NetworkPortReference networkReference );

    /// Internal Networks are both System Networks and any Private Networks (like Backup or Hand-held Remote)
    /// OR whatever subset of those that are contained in the stack...
    ///
    /// @attribute Trigger(AllInternalNetworksEstablished, Function)
    ///
    static void AllInternalNetworksEstablished( HamJet::Comms::Network::NetworkPortReference networkReference );

    /// @attribute Trigger(ExternalNetworkEstablished, Function)
    ///
    static void ExternalNetworkEstablished( HamJet::Comms::Network::NetworkPortReference networkReference );

    /// @attribute Trigger(ExternalNetwork0Established, Function)
    ///
    static void ExternalNetwork0Established( HamJet::Comms::Network::NetworkPortReference networkReference );

    /// @attribute Trigger(ExternalNetwork1Established, Function)
    ///
    static void ExternalNetwork1Established( HamJet::Comms::Network::NetworkPortReference networkReference );

    /// @attribute Trigger(SupportNetworkEstablished, Function)
    ///
    static void SupportNetworkEstablished( HamJet::Comms::Network::NetworkPortReference networkReference );

    static ErrorNo _status;

    static HamJet::Comms::DataLink::BusPort* _pports[];
    static HamJet::Comms::DataLink::BusBridge* _pbridges[];
    static HamJet::Comms::Network::NetworkPort* _pnetworks[];
    static HamJet::Comms::Network::NetworkPortReference _networkPortReferences[];
    static HamJet::Comms::Network::FrameTunnel* _ptunnels[];
    static HamJet::Comms::Network::LoopbackPort* _ploopback;

};

}
// namespace HamJet::Comms::Network
