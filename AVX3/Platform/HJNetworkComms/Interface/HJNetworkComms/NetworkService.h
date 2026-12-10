///
/// The NetworkService provides a way of interacting with the NetworkPorts
/// the node communicates on.
///

#pragma once

// Includes
#include "HJDataLinkComms/CANFrameBuffer.h"

#include "BaseProtocol/IParameterGroup.h"

#include "ISO11783Comms/PDUBuffer.h"
#include "NMEA2000Protocol/Protocol.h"
#include "HJProtocol/Protocol.h"
#include "HJHAL/HAL.h"
#include "HamRTime/Collections/Vector.h"
#include "HJNetworkComms/NetworkPort.h"
#include "HJNetworkComms/LoopbackPort.h"


// Defines & Macros

// Types
namespace HamJet::Comms::Network
{

    /// The NetworkService provides a way of interacting with the NetworkPorts
    /// the node communicates on.
    ///
    class NetworkService
    {
    public:
        // Clear everything back to the starting state.
        // For use by C# and other Windows Applications that need to re-initialise the Comms Stack...
        static void Init()
        {
            _networkPorts.Clear();
            _ploopbackPort = nullptr;
            _pdusUnsent = 0;
        }

        /// Add a network port so that it can be used for sending parameter groups
        ///
        /// @param networkPort  The network port being added.
        ///
        /// @return     The network port reference (1 << 0:31) given to the just added network.
        ///             Will be 0 if add failed.
        ///
        static NetworkPortReference AddNetworkPort( NetworkPort& networkPort );

        static bool AddLoopbackPort( LoopbackPort& port );

        /// Send a parameter group to a particular network or to all the networks
        /// owned by the NetworkService. This purpose of this function is to
        /// convert a parameter group into a PDU containing an encoded parameter
        /// group and then to send that PDU.
        ///
        /// @param pparameterGroup      Pointer to the parameter group to send.
        /// @param networkReference     A reference to the network port to use to send
        ///                             the parameter group. Several NetworkPortReferences may be
        ///                             bitwise or'd to send on multiple ports. By default it sends to
        ///                             all network ports owned.
        /// @param destinationAddress   The address of the destination in the specified
        ///                             network to send the parameter group to. By default
        ///                             the destination is all nodes - the global address.
        ///
        /// @return  True if the parameter group has been sent successfully on all network ports specified, False otherwise.
        ///
        //PENDING:(WLF:) MAKE THIS USE A REFERENCE!!!
        static bool Send( const HamJet::Protocols::BaseProtocol::IParameterGroup* pparameterGroup,
                          NetworkPortReference networkReference = AllNetworks,
                          HamJet::Protocols::ISO11783Protocol::Address destinationAddress = HamJet::Protocols::ISO11783Protocol::AddressGlobal );

        /// Similar to the Send function however sends from a specific source address,
        /// regardless if it has been claimed or not.
        /// NOTE that it is illegal to send from the broadcast or 'Global' address.
        /// Calling this function with GlobalAddress as the sourceAddress will have the same
        /// effect as calling Send().
        ///
        /// @param pparameterGroup      Pointer to the parameter group to send.
        /// @param sourceAddress        The address that the parameterGroup is sent from.
        /// @param networkReference     A reference to the network port to use to send
        ///                             the parameter group. Several NetworkPortReferences may be
        ///                             bitwise or'd to send on multiple ports. By default it sends to
        ///                             all network ports owned.
        /// @param destinationAddress   The address of the destination in the specified
        ///                             network to send the parameter group to. By default
        ///                             the destination is all nodes - the global address.
        ///
        /// @return  True if the parameter group has been sent successfully on all network ports specified, False otherwise.
        ///
        //PENDING:(WLF:) MAKE THIS A REFERENCE!!!
        static bool SendFrom( const HamJet::Protocols::BaseProtocol::IParameterGroup* pparameterGroup,
                              HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                              NetworkPortReference networkReference = AllNetworks,
                              HamJet::Protocols::ISO11783Protocol::Address destinationAddress = HamJet::Protocols::ISO11783Protocol::AddressGlobal);

        /// It is recommended to static assert on this to detect bad Loopbacks at compile time.
        ///
        static constexpr bool LoopbackIsSupported( uint32_t pgn, uint32_t maxEncodedSize )
        {
            // Can only loop-back Single-Frame PDUs that are NON-destination-addressable (either 11-bit Standard Frames or PDU2-style)
            return ( ( HamJet::Protocols::BaseProtocol::CANFrame::IsStandardIdentifier( pgn ) ||
                       HamJet::Protocols::ISO11783Protocol::CANFrame::IsPDU2( pgn ) )
                     && ( maxEncodedSize <= 8 ) );
        }

        static bool Loopback( const HamJet::Protocols::BaseProtocol::IParameterGroup& parameterGroup );

        /// Indicates, to any handlers, that a port is established.
        ///
        /// @attribute Trigger(CommsEstablished, Function)
        ///
        static void CommsEstablished();

        /// Indicates, to any handlers, that no ports are established.
        ///
        /// @attribute Trigger(CommsLost, Function)
        ///
        static void CommsLost();

        /// @return  True if any port is established, False otherwise.
        ///
        static bool IsCommsEstablished();

        /// @return  True if any other (than the passed-in port) is established, False otherwise.
        ///
        static bool IsAnyOtherPortsCommsEstablished(NetworkPort* pnetworkPort);

        /// Check the AddressClaim expiry timers for each network port instance to see if they
        /// have timed out (Expiry = 250 msec)
        ///
        /// Check the Fast-Packet Receive Timeout expiry timers for each network port PDU Maker
        /// instance to see if they have timed out (Timeout = 750 msec).
        ///
        /// Check the Fast-Packet Frame Maker for each network port PDU Maker instance to see
        /// if they should send another batch of frames.
        ///
        /// @attribute Handler(MainTick, 50)
        ///
        static void TickPorts();

        /// Handle a request for an AddressClaimed message.
        ///
        /// @param sourceNetwork        the network on which the request was received
        /// @param destinationAddress   the Address the Request was directed at (usually 'Global')
        /// @param ack                  an Acknowledgement message that can be filled out by the function
        ///
        /// @return     Whether or not to send the Acknowledgement ('true' means 'Send ACK/NACK').
        ///
        /// @attribute Handler(Request, HamJet::Protocols::ISO11783Protocol::PGNumber::PGNAddressClaimed)
        ///
        static bool HandleAddressClaimedRequest( NetworkPortReference sourceNetwork,
                                                 HamJet::Protocols::ISO11783Protocol::Address destinationAddress,
                                                 HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack );


        /// @attribute Handler(AddressClaimSTMSignal, Function)
        ///
        static void HandleAddressClaimSignal( const HamJet::Comms::ISO11783::AddressClaimSTM* psignallingAddressClaimSTM,
                                              HamJet::Comms::ISO11783::AddressClaimSTM::Signal signal );

        /// Get a pointer to a network port. This is NOT the intended usual method for sending messages
        /// - please use the Send method.
        ///
        /// @param reference      The network port reference (1 << 0:31) for the desired port.
        ///
        /// @return pnetworkPort  The network port. Will be nullptr if it doesn't exist.
        ///                       If multiple ports are specified, the one with the lowest reference
        ///                       will be returned.
        ///
        static NetworkPort* Port( NetworkPortReference reference );

        // Metrics
        /// Total number of PDUBuffers that have been successfully Fetched.
        static uint32_t PDUsFetched();
        /// Total number of PDUBuffers that have been successfully Sent.
        static uint32_t PDUsSent();
        /// Number of times we could not claim a PDUBuffer on Send.
        static uint16_t PDUsUnsent() { return _pdusUnsent; }
        /// Number of times we could not claim a PDUBuffer on Receive.
        static uint16_t PDUsUnfetched();
        /// Dump the counters for ALL Network Ports.
        static void DumpCounters();

    private:
        /// This function looks to see if _any_ of the network ports set in the network
        /// reference can be used to send messages. The condition is met if:
        ///    - There is no address claim configured, or
        ///    - Address claim is configured, and we have claimed an address
        ///
        /// @param networkReference  A reference to the NetworkPort to use to send the PDU
        ///
        /// @return  True if any referenced network port:
        ///                      - has a claimed address, or
        ///                      - has no address claim configured,
        ///          False otherwise
        ///
        static bool HasCommsEstablished( NetworkPortReference networkReference );

        /// Initialisation code to set-up the PDUBuffer for the Parameter Group being sent.
        /// Decides whether we need to use a destination specific proprietary parameter group
        /// or not. Populates the PDUBuffer accordingly and also Encodes it into it's data buffer.
        ///
        /// @param ppduBuffer                         The PDUBuffer to initialise.
        /// @param pparameterGroup                    The parameter group to populate the PDU with.
        /// @param destinationAddress                 The destination address to send the parameter group to.
        ///
        /// @return  True if the parameter group has been successfully encoded into the PDUBuffer, False otherwise.
        ///
        static bool InitialiseAndEncodePDU( HamJet::Comms::ISO11783::PDUBuffer& ppduBuffer,
            const HamJet::Protocols::BaseProtocol::IParameterGroup& pparameterGroup,
            HamJet::Protocols::ISO11783Protocol::Address destinationAddress );

        static const uint32_t _MaximumNetworkPorts = 4;
        static_assert( ( sizeof( NetworkPortReference ) * 8 ) > _MaximumNetworkPorts, "NetworkPortReference is too small for _MaximumNetworkPorts!");

        // PENDING: Would like to use using here but SWIG isn't having it!
        typedef HamJet::RTE::Collections::ReferenceVector<NetworkPort, _MaximumNetworkPorts> NetworkPorts;
        static NetworkPorts _networkPorts;
        static LoopbackPort* _ploopbackPort;

        // Metrics
        /// Number of times we could not claim a PDUBuffer on Send.
        static uint16_t _pdusUnsent;

    public:
        static const NetworkPortReference AllNetworks = (1 << _MaximumNetworkPorts ) - 1;
        static const NetworkPortReference NetworkNone = 0;
    };

}
// namespace HamJet::Comms::Network
