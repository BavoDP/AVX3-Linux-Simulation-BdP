/// A high performance, high memory cost lookup of Nodes by Address.
/// This is an optimisation for the case where the number of Nodes is very high,
/// so that the lookup in the Node Table has a measureable impact on processing time.
///
/// It costs about the same amount of memory as increasing the PDU Pool + Queue Capacity by ~42 PDUs, so if
/// the added performance results in that much lower Maximum PDU Pool usage (through quicker clearing
/// of the queue by the Command Task), it's paying for itself.
///
/// Required to be injected into the Node Tracker as it may not be the right choice for all Node Apps.
///

#pragma once

#include "ISO11783Protocol/ProtocolDefinitions.h"
#include "HJNetworkComms/NetworkPort.h"
#include "AVX3SystemModel/Physical/Nodes/Node.h"

namespace HamJet {
namespace SystemAccess {
namespace AVX3
{
    /// Implementation note: this has been reduced to supporting Dual Networks only because that's where it's needed.
    /// An alternative implementation could have an abstract AddressBook interface with differing implementations.
    /// The interface has been written to leave that possibility open.
    class AddressBook
    {
    public:
        /// Create an Address Book to record the Addresses of Nodes on two Networks.
        ///
        AddressBook( HamJet::Comms::Network::NetworkPortReference network0,
                     HamJet::Comms::Network::NetworkPortReference network1 );

        /// Clear out the Address Book.
        ///
        void Clear();

        /// Record a Node that has been seen on a given Network at the given Address.
        /// If this Node has already been seen, RecordNodeAddressChanged should be called
        /// to avoid duplicate entries.
        ///
        void RecordNodeAddress( HamJet::Models::SystemModels::AVX3::Node& node,
                                HamJet::Protocols::ISO11783Protocol::Address address,
                                HamJet::Comms::Network::NetworkPortReference network );

        /// Record a Node that has changed Address (or potentially Networks)
        ///
        void RecordNodeAddressChanged( HamJet::Models::SystemModels::AVX3::Node& node,
                                       HamJet::Protocols::ISO11783Protocol::Address priorAddress,
                                       HamJet::Comms::Network::NetworkPortReference priorNetwork,
                                       HamJet::Protocols::ISO11783Protocol::Address currentAddress,
                                       HamJet::Comms::Network::NetworkPortReference currentNetwork );

        /// Remove a single Node Address out of the Address Book.
        ///
        void RemoveNodeAddress( HamJet::Protocols::ISO11783Protocol::Address address,
                                HamJet::Comms::Network::NetworkPortReference network );

        /// Check whether the Address Book contains the given Network.
        /// This should be done on Lookup so sensible action can be taken,
        /// but should not be checked when recording Node Addresses, as we still
        /// want to keep track if a Node changes to a Network we're not tracking.
        ///
        bool Contains( HamJet::Comms::Network::NetworkPortReference network );

        /// O(1) Lookup of the Node at the given Address.
        /// This is where the optimisation comes from.
        ///
        HamJet::Models::SystemModels::AVX3::Node* Lookup( HamJet::Protocols::ISO11783Protocol::Address address,
                                                          HamJet::Comms::Network::NetworkPortReference network );

    private:
        uint32_t NetworkIndex( HamJet::Comms::Network::NetworkPortReference network );

        static constexpr uint32_t _AddressCapacity = HamJet::Protocols::ISO11783Protocol::Address::AddressLast + 1;
        static constexpr uint32_t _NetworkCapacity = 2;
        const HamJet::Comms::Network::NetworkPortReference _Network0;
        const HamJet::Comms::Network::NetworkPortReference _Network1;
        HamJet::Models::SystemModels::AVX3::Node* _nodeLookup[_NetworkCapacity][_AddressCapacity];

    };
}
}
}
