///
/// Defines NetworkPort that allows the sending and fetching of PDUs (Protocol Data Units)
///

#pragma once

// Includes
#include "HamRTime/Blocking/ISettable.h"
#include "HamRTime/Collections/Vector.h"

#include "HJDataLinkComms/ICANFrameBufferPort.h"
#include "ISO11783Comms/IPDUBufferPort.h"
#include "ISO11783Comms/PDUBuffer.h"
#include "ISO11783Comms/AddressClaimSTM.h"

#include "NMEA2000Comms/PDUForge.h"

#include "HJNetworkComms/NetworkPortDiagnostics.h"
#include "HJProtocol/Protocol.h"
#include "HJHAL/HAL.h"


namespace HamJet::Comms::Network
{
    // Types

    using NetworkPortReference = uint8_t;
    // Sending to 0 sends to no network
    static const NetworkPortReference NoNetwork = 0;
    // 0 is also used to refer to local sources
    // This lets SourceManagers be updated by local sources calling
    // PGHandlers with network=LocalNetwork and address=AddressNull
    static const NetworkPortReference LocalNetwork = 0;

    /// Defines a NetworkPort that allows the sending and fetching of PDUs (Protocol Data Units)
    ///
    class NetworkPort : public HamJet::Comms::ISO11783::IPDUBufferPort, public NetworkPortDiagnostics
    {
    public:
        using AddressClaimVector = HamJet::RTE::Collections::Vector<HamJet::Comms::ISO11783::AddressClaimSTM>;

        /// Create a new NetworkPort
        ///
        /// @param  paddressClaim   A pointer to the 'Main' Address Claim State Machine. May be nullptr for no Address Claim.
        ///
        NetworkPort( HamJet::Comms::ISO11783::AddressClaimSTM* paddressClaim );

        /// Set the network port reference. Should be set by the network service on add.
        void SetNetworkReference( NetworkPortReference reference );

        /// Get whether the Network Port Reference given matches the one set earlier
        ///
        bool NetworkReferenceMatches( NetworkPortReference other );

        /// Do any periodic actions.
        /// If re-implemented in the inheriting class, this base class method should be chained.
        /// Expected every 50ms.
        ///
        virtual void Tick();


        /// 'Attach' a bunch of Address Claim STMs to this Port. They will then get included in all Address Claim operations of the Port, but
        /// their overall management (including 'Start') is expected to be handled elsewhere. They are all assumed to be 'Stopped' at this point.
        /// Sending from these Addresses will require use of 'SendFrom()'.
        ///
        void AttachAddressClaims( AddressClaimVector& addressClaims );

        /// @return  The current claimed address for this network port.
        ///
        HamJet::Protocols::ISO11783Protocol::Address LocalAddress();

        /// Attempt to set an "initial address" to claim for this network port.
        /// Returns 'true' on success - NOTE Address Claim must be 'Stopped' for this to succeed.
        ///
        bool SetLocalAddress( HamJet::Protocols::ISO11783Protocol::Address address );

        /// Attempt to set the valid range for ALL Address Claims on this network port.
        /// Returns 'true' on success of ALL of them - NOTE Address Claim must be 'Stopped' for this to succeed.
        ///
        bool SetLocalAddressRange( HamJet::Protocols::ISO11783Protocol::Address first,
                                   HamJet::Protocols::ISO11783Protocol::Address last );

        /// Check to see if the target Address matches ANY Address claimed by this Port.
        /// NOTE: if 'target' is Broadcast / Global-Address this will return 'true'
        ///
        bool AddressMatches( HamJet::Protocols::ISO11783Protocol::Address target );


        /// @return  True if there is an action required to flush a queue, False otherwise.
        ///
        virtual bool RequiresFlush() = 0;

        /// @return  True if there is still an action required to flush a queue, False otherwise.
        ///
        virtual bool Flush() = 0;


        /// @return  True if the port is established (has claimed an address),
        ///               or when address claim is disabled, False otherwise.
        ///
        bool IsCommsEstablished();

        /// Start the 'Main' Address Claim state-machine
        ///
        void StartAddressClaim();

        /// Stop ALL Address Claim state-machines on this Port
        ///
        void StopAddressClaim();

        /// Respond to a Request for Address Claimed for the specified target Address
        /// If this is Broadcast / Address-Global then it is for ALL Address Claim state-machines on this Port
        /// Returns 'true' if the Request was 'Handled' (and no 'ACK' should be sent)
        ///
        bool HandleAddressClaimedRequest( HamJet::Protocols::ISO11783Protocol::Address target );

        /// Check if the passed-in Address Claim state-machine matches this Port's 'Main' State-Machine.
        ///
        bool IsThisPortsMachine( const HamJet::Comms::ISO11783::AddressClaimSTM* pother )
        {
            return (pother != nullptr) && (pother == _paddressClaim);
        }

        /// Dump Counters to the Debug USART.
        /// Inheriting classes should chain their own counters.
        ///
        virtual void DumpCounters() const;

        /// Return true if connected mode is in progress.
        ///
        virtual bool ConnectedModeInProgress() const { return false; }

    protected:
        /// After a PDU has been fetched for this Node, pass it through this function.
        /// Performs logging for Diagnostics, sets the Network Port Reference,
        /// passes it to the Address Claim STM and Extracts any Proprietary Single Frame/Fast Packet PDUs.
        /// Is safe and encouraged to pass nullptr where the PDU couldn't be fetched properly.
        /// Warning: May return something different than what you gave it!
        ///
        HamJet::Comms::ISO11783::PDUBuffer* HandleFetchedPDU( HamJet::Comms::ISO11783::PDUBuffer* ppduBuffer );

        HamJet::Comms::ISO11783::AddressClaimSTM* _paddressClaim;
        AddressClaimVector* _pextraAddressClaims;
        NetworkPortReference _networkReference;

        // Implementation of IParameterGroupSendFunctor provided by this class
        // Signature = bool Function( IParameterGroup& toSend, Address destination, Address source );
        // @see HamJet::Comms::ISO11783::IParameterGroupSendFunctor
        using ParameterGroupSendFunctor = HamJet::RTE::Patterns::Functor<NetworkPort, bool, HamJet::Protocols::BaseProtocol::IParameterGroup&,
                                                                                            HamJet::Protocols::ISO11783Protocol::Address,
                                                                                            HamJet::Protocols::ISO11783Protocol::Address>;
        // And IParameterGroupBroadcastFunctor
        // Signature = bool Function( IParameterGroup& toSend, Address source );
        // @see HamJet::Comms::ISO11783::IParameterGroupBroadcastFunctor
        using ParameterGroupBroadcastFunctor = HamJet::RTE::Patterns::Functor<NetworkPort, bool, HamJet::Protocols::BaseProtocol::IParameterGroup&,
                                                                                                 HamJet::Protocols::ISO11783Protocol::Address>;
        // Signature = void Function( uint32_t packetedPgn, Address peerAddress );
        // @see HamJet::Comms::ISO11783::IConnectedModeActivityFunctor
        using ConnectedModeReceiverActivityFunctor = HamJet::RTE::Patterns::Functor<NetworkPort, void, uint32_t,
                                                                                                  HamJet::Protocols::ISO11783Protocol::Address>;

        ParameterGroupSendFunctor _pgSendFunctor;
        ParameterGroupBroadcastFunctor _pgBroadcastFunctor;
        ConnectedModeReceiverActivityFunctor _connectedModeReceiverActivityFunctor;

    private:
        /// Check the address claim expiry timer for this network port to see if it has timed out.
        /// If it has it fires a TimerExpired event in the Address Claim state-machine.
        /// Expiry time = 250 ms.
        ///
        void CheckAddressClaimExpiry();

        /// Takes an existing PDU Buffer containing a Destination Addressable Proprietary Parameter Group
        /// and returns a new PDU Buffer containing the corresponding Broadcast Proprietary Parameter Group
        /// (0xFF00-0xFFFF and 0x1FF00-0x1FFFF) with the destination address stored in the PDU.
        ///
        /// @param pduBuffer  Reference to a PDU Buffer which contains a Destination Addressable Proprietary Parameter Group.
        ///
        /// @return            Pointer to a PDU Buffer containing a Broadcast Proprietary Parameter Group with destination address
        ///                    stored in PDU. May be nullptr if the PDUPool has been exhausted.
        ///
        HamJet::Comms::ISO11783::PDUBuffer* ExtractProprietaryPDU( HamJet::Comms::ISO11783::PDUBuffer& pduBuffer );

        /// Implementation for ConnectedModeReceiverActivityFunctor that is invoked when the
        /// Connected Mode Receiver successfully sends a CTS for an incoming transfer.
        /// It is private as it is not intended to be part of the interface of this class.
        /// Access to those who need it is provided by wrapping it up in a functor which is provided to those who this class deems need it.
        ///
        void HandleConnectedModeReceiverCTSActivity( uint32_t pgn,
                                                     HamJet::Protocols::ISO11783Protocol::Address peerAddress );

        /// Implementation for ParameterGroupSendFunctor that can be used by the Connected Mode PDU & Frame makers to send PGs.
        /// It is private as it is not intended to be part of the interface of this class.
        /// Access to those who need it is provided by wrapping it up in a functor which is provided to those who this class deems need it.
        ///
        bool SendPG( HamJet::Protocols::BaseProtocol::IParameterGroup& toSend,
                     HamJet::Protocols::ISO11783Protocol::Address destination,
                     HamJet::Protocols::ISO11783Protocol::Address source );

        /// Implementation for ParameterGroupBroadcastFunctor that can be used by the Address Claim STM to broadcast PGs from the claimed Address.
        /// It is private as it is not intended to be part of the interface of this class.
        /// Access to those who need it is provided by wrapping it up in a functor which is provided to those who this class deems need it
        ///
        bool BroadcastPG( HamJet::Protocols::BaseProtocol::IParameterGroup& toBroadcast,
                          HamJet::Protocols::ISO11783Protocol::Address source );

    };

}

// Global data

// Macros

// Functions
