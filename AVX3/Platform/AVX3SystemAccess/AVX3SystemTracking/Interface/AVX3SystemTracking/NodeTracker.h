/// NodeTracker
///
/// Tracks the nodes seen by this node.
///

#pragma once

// Includes
#include "HamRTime/Collections/Vector.h"
#include "HamRTime/Utilities/LeakyBucket.h"

#include "AVX3Protocol/Protocol.h"
#include "ISO11783Protocol/Protocol.h"
#include "HJNetworkComms/NetworkPort.h"

#include "AVX3SystemModel/Physical/Nodes/Node.h"

#include "AVX3SystemModel/UnitHeap.h"
#include "AVX3SystemModel/SystemModel.h"

#include "AVX3SystemTracking/AddressBook.h"


namespace HamJet::SystemAccess::AVX3
{
    /// NodeTracker uses NetworkPortReferences as the identifier for NodeNetworkInfo NetworkIDs.
    /// This means that the NodeNetworkInfo::NetworkID must be at least as big as NetworkPortReference.
    static_assert( sizeof( HamJet::Models::SystemModels::AVX3::NodeNetworkInfo::NetworkID ) >=
                   sizeof( HamJet::Comms::Network::NetworkPortReference ),
                   "AVX3SystemModel NodeNetworkInfo::NetworkID is too small for HJNetworkComms NetworkPortReference" );

    class NodeTracker
    {
    public:
        using NodeTable = HamJet::RTE::Collections::Vector<HamJet::Models::SystemModels::AVX3::Node>;

        /// Initialise the Node Tracker.
        /// It is valid to not have a System Model, but to use the NodeTracker you MUST supply
        /// a Node Table and a Unit Heap.
        ///
        static void Init( HamJet::Models::SystemModels::AVX3::UnitHeap& unitHeap,
                          NodeTable& nodeTable,
                          HamJet::Models::SystemModels::AVX3::SystemModel* psystemModel =nullptr );

        /// Users may optionally supply an Address Book for the NodeTracker to fill in, which will make
        /// calls to Find(address, network) an O(1) operation rather than O(n), at the expense of the storage
        /// for the Address Book. This should be done during startup, but is not part of Init to make it simpler.
        ///
        static void EnableAddressBookOptimisation( AddressBook& addressBook );

        static const HamJet::Protocols::ISO11783Protocol::Address LocalAddress = HamJet::Protocols::ISO11783Protocol::Address::AddressNull;
        static const HamJet::Comms::Network::NetworkPortReference LocalNetworkPortReference = HamJet::Comms::Network::LocalNetwork;

        /// Clear all tracked nodes when a new Node Record is loaded
        /// Not hooked up to a trigger as the order is important: it should be called by the UnitHeap.
        /// If the Unit Owner is a System Model this must be called before the UnitHeap Rebuilds, else
        /// the System Model's re-population of the node table will be wiped.
        ///
        static void Clear();

        /// Find the Node with the address. Will return nullptr if none found.
        /// Call the Node's Type() function to determine what the pointer may be cast to
        /// to access Node specific fields.
        ///
        static HamJet::Models::SystemModels::AVX3::Node* Find( HamJet::Protocols::ISO11783Protocol::Address address,
                                                               HamJet::Comms::Network::NetworkPortReference sourceNetwork );

        /// Find the first Node that satisfies the given criteria. Will return nullptr if none found.
        /// Call the Node's Type() function to determine what the pointer may be cast to
        /// to access Node specific fields.
        ///
        using FindNodeCriteria = bool( const HamJet::Models::SystemModels::AVX3::Node& );
        static const HamJet::Models::SystemModels::AVX3::Node* Find( FindNodeCriteria* ppredicate );

        /// Check if the Node with this address is Trusted or not (i.e. - whether or not its
        /// reported System Key matches this System's System Key).
        /// Returns 'true' if the Node IS Trusted.
        ///
        static bool IsTrusted( HamJet::Protocols::ISO11783Protocol::Address address,
                               HamJet::Comms::Network::NetworkPortReference sourceNetwork );

        /// Find the Trusted Node with the address. Will return nullptr if none found.
        /// Call the Node's Type() function to determine what the pointer may be cast to
        /// to access Node specific fields.
        ///
        static HamJet::Models::SystemModels::AVX3::Node* FindTrusted( HamJet::Protocols::ISO11783Protocol::Address address,
                                                                      HamJet::Comms::Network::NetworkPortReference sourceNetwork );

        /// Search the Node Table for any Node from a Unit with the given GUID and return that
        /// Unit.
        /// Will return nullptr if none found.
        ///
        static HamJet::Models::SystemModels::AVX3::Unit* FindUnit( HamJet::Types::HJTypes::GUID28 unitGUID );

        /// Search the Node Table for the node with the given NodeGUID and return that
        /// Will return nullptr if none found.
        ///
        static const HamJet::Models::SystemModels::AVX3::Node* FindNode( HamJet::Types::HJTypes::GUID32 nodeGUID );

        /// Search the Node Table for any Node from a Unit with the given Design Reference and return that
        /// Unit.
        /// NOTE that only TRUSTED Units have valid Design References.
        /// Will return nullptr if none found.
        ///
        static HamJet::Models::SystemModels::AVX3::Unit* FindTrustedUnit( HamJet::Types::AVX3Types::DesignReference target );

        /// Search the Node Table for the vessel Leader node and return that.
        /// The node returned will be both Trusted and leading (either the Active or StandDown leader, with Active being preferred)
        /// Will return nullptr if no vessel leading node found.
        ///
        static HamJet::Models::SystemModels::AVX3::Node* FindVesselLeaderNode();

        /// Check to see if the supplied Node is the currently 'latched' Leader for its Propulsion-Line.
        /// Only applies for PCUPropulsionLine and CCUControl Nodes, and is only intended for use by Vessel Group members. Propulsion-Line Group
        /// members can use their own MembershipManager.
        /// Will update the latching state and get whether the Node given is the one we're latched to based on historical latching and present
        /// LeadershipState.
        /// There is one Leader PCUPropulsionLine or CCUControl Node per Propulsion-Line.
        /// NOTE: IsPropulsionLineLeader( nullptr ) will ALWAYS return `false`.
        ///
        static bool IsPropulsionLineLeader( HamJet::Models::SystemModels::AVX3::Node* pnode );


        /// Get a read-only iterable View of all of the Nodes in the Node Table.
        /// IMPORTANT: This should only be used in the Command Task context (as it may be modified by any of the CommandPG and CommandTick handers).
        ///
        static const auto Nodes()
        {
            return HamJet::RTE::Collections::VectorView
                <HamJet::Models::SystemModels::AVX3::Node>( _pnodeTable->cbegin(), _pnodeTable->cend() );
        }

        static uint32_t NodeCount() { return _pnodeTable->Count(); }

        /// Count the number of nodes that satisfy the condition
        ///
        static uint32_t Count( HamJet::RTE::Patterns::IFunctor<bool, const HamJet::Models::SystemModels::AVX3::Node&>& condition );

        /// Get whether the NodeTracker failed to insert a Node it saw into the Node Table, since the last call to Clear(),
        /// due to the Node Table not being large enough. This is not set when it failed to acquire from
        /// the Unit Heap despite having space in the Node Table, it is up to the actual owner of the Unit Heap to report that.
        ///
        static bool FailedToTrack() { return _failedToTrack; }

        static bool NetworkFaultDetected() { return _networkFault.IsFaulty(); }

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNHeartbeat)
        ///
        static void HandleHeartbeat( const HamJet::Protocols::AVX3Protocol::Heartbeat& message,
                                     HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                     HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNLeadershipStatus)
        ///
        static void HandleLeadershipStatus( const HamJet::Protocols::AVX3Protocol::LeadershipStatus& message,
                                            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNSystemCredentials)
        ///
        static void HandleSystemCredentials( const HamJet::Protocols::AVX3Protocol::SystemCredentials& message,
                                             HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                             HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNNodeFaults)
        ///
        static void HandleNodeFaults( const HamJet::Protocols::AVX3Protocol::NodeFaults& message,
                                      HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                      HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNExtendedNodeFaults)
        ///
        static void HandleNodeFaults( const HamJet::Protocols::AVX3Protocol::ExtendedNodeFaults& message,
                                      HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                      HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNLinearJetFeedback)
        ///
        static void HandleJetFeedback( const HamJet::Protocols::AVX3Protocol::LinearJetFeedback& message,
                                       HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                       HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionLineStatus)
        ///
        static void HandlePropulsionLineStatus( const HamJet::Protocols::AVX3Protocol::PropulsionLineStatus& message,
                                                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNLocalPropulsionDemand)
        ///
        static void HandleLocalPropulsionDemand( const HamJet::Protocols::AVX3Protocol::LocalPropulsionDemand& message,
                                                 HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                 HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Attempt to detect a change of Address for any Nodes we are tracking.
        /// If we miss this, we will still catch-up when the old Address expires.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::ISO11783Protocol::PGNumber::PGNAddressClaimed)
        ///
        static void HandleAddressClaimed( const HamJet::Protocols::ISO11783Protocol::AddressClaimed& message,
                                     HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                     HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        static_assert( HamJet::Models::SystemModels::AVX3::NodeNetworkInfo::TickPeriod == 50,
                       "Must keep the expected Tick Period aligned with code-gen" );
        /// @attribute Handler(CommandTick, 50)
        ///
        static void Tick();

        /// @attribute Handler(SystemKeyUpdated, Function)
        ///
        static void HandleSystemKeyUpdated( HamJet::Types::HJTypes::Key32 newKey );

        // Exposed for unit tests:
        // A node is no longer counted as present after 2000 ms
        static constexpr uint32_t ExpiryAgeInTicks = 2200 / HamJet::Models::SystemModels::AVX3::NodeNetworkInfo::TickPeriod;
        // If we see multiple addresses for a Node, only swap to the new one if the old one expires
        static constexpr uint32_t AddressExpiryAgeInTicks = 1500 / HamJet::Models::SystemModels::AVX3::NodeNetworkInfo::TickPeriod;

    private:
        static constexpr bool _Trace = false;

        // Needs to be a pointer 'cos it's static, but will ALWAYS point to a valid Unit Heap
        // after Init()
        static HamJet::Models::SystemModels::AVX3::UnitHeap* _punitHeap;
        static HamJet::Models::SystemModels::AVX3::SystemModel* _psystemModel;

        static bool _failedToTrack;
        static HamJet::RTE::Utilities::LeakyBucket _networkFault;
        static NodeTable* _pnodeTable;
        static AddressBook* _paddressBook;

        static HamJet::Types::HJTypes::Key32 _currentSystemKey;

        // Increment every time we see a Node somewhere we shouldn't by just more than TWICE what we Decrement by every time we correctly see a Node
        // that we are tracking. That way the problem child/children will eventually win...
        // I have fine-tuned these numbers on a Twin-jet Single-Station AVX System and they work pretty well for JCUs and CIUs, MBUs, SDUConsoles.
        static constexpr uint_fast8_t _NetworkFaultIncrement = 50;
        static constexpr uint_fast8_t _NetworkFaultDecrement = 20;
        static constexpr uint_fast8_t _NetworkFaultPresentLevel = 200;
        static constexpr uint_fast8_t _NetworkFaultHealLevel = 100;

        /// Update the Node Table with new information from a Heartbeat.
        /// Will either update an already existing entry or it will add a new one
        /// (complete with ALL Nodes for that Unit).
        ///
        static void UpdateNodeTable( const HamJet::Protocols::AVX3Protocol::Heartbeat& message,
                                     HamJet::Comms::Network::NetworkPortReference network,
                                     HamJet::Protocols::ISO11783Protocol::Address address );

        /// Create a new Unit of the specified Type (which will bind it to the System Model if
        /// possible), and add ALL of it's Nodes to the Node Table.
        /// To be called the first time we see a Node from the Unit.
        ///
        static HamJet::Models::SystemModels::AVX3::Unit* AddNewUnit( HamJet::Types::HJTypes::GUID28 unitGUID,
                                                                     HamJet::Types::AVX3Types::UnitType unitType );

        /// Update a Node by reference from a Heartbeat
        ///
        static void UpdateNode( HamJet::Models::SystemModels::AVX3::Node& node,
                                const HamJet::Protocols::AVX3Protocol::Heartbeat& message,
                                HamJet::Comms::Network::NetworkPortReference network,
                                HamJet::Protocols::ISO11783Protocol::Address address );

        /// Forget a Node by reference. Called when we have to re-use an Address where a Node hasn't already re-assigned itself.
        /// Be sure to call this before assigning the new node to this Address.
        /// Note that this is intentionally not called "RemoveNode":
        /// This does not remove the Node from the NodeTable nor does it free any memory from the UnitHeap.
        ///
        static void ForgetNode( HamJet::Models::SystemModels::AVX3::Node& node,
                                HamJet::Comms::Network::NetworkPortReference network,
                                HamJet::Protocols::ISO11783Protocol::Address address );

        static HamJet::Models::SystemModels::AVX3::Unit* AddNewACU( HamJet::Types::HJTypes::GUID28 unitGUID );
        static HamJet::Models::SystemModels::AVX3::Unit* AddNewBIU( HamJet::Types::HJTypes::GUID28 unitGUID );
        static HamJet::Models::SystemModels::AVX3::Unit* AddNewCCU( HamJet::Types::HJTypes::GUID28 unitGUID );
        static HamJet::Models::SystemModels::AVX3::Unit* AddNewDLU( HamJet::Types::HJTypes::GUID28 unitGUID );
        static HamJet::Models::SystemModels::AVX3::Unit* AddNewDPIU( HamJet::Types::HJTypes::GUID28 unitGUID );
        static HamJet::Models::SystemModels::AVX3::Unit* AddNewESIU( HamJet::Types::HJTypes::GUID28 unitGUID );
        static HamJet::Models::SystemModels::AVX3::Unit* AddNewFFCU( HamJet::Types::HJTypes::GUID28 unitGUID );
        static HamJet::Models::SystemModels::AVX3::Unit* AddNewHJU( HamJet::Types::HJTypes::GUID28 unitGUID );
        static HamJet::Models::SystemModels::AVX3::Unit* AddNewHRIU( HamJet::Types::HJTypes::GUID28 unitGUID );
        static HamJet::Models::SystemModels::AVX3::Unit* AddNewHRJU( HamJet::Types::HJTypes::GUID28 unitGUID );
        static HamJet::Models::SystemModels::AVX3::Unit* AddNewHTU( HamJet::Types::HJTypes::GUID28 unitGUID );
        static HamJet::Models::SystemModels::AVX3::Unit* AddNewHWU( HamJet::Types::HJTypes::GUID28 unitGUID );
        static HamJet::Models::SystemModels::AVX3::Unit* AddNewJCU( HamJet::Types::HJTypes::GUID28 unitGUID );
        static HamJet::Models::SystemModels::AVX3::Unit* AddNewMBU( HamJet::Types::HJTypes::GUID28 unitGUID );
        static HamJet::Models::SystemModels::AVX3::Unit* AddNewMJU( HamJet::Types::HJTypes::GUID28 unitGUID );
        static HamJet::Models::SystemModels::AVX3::Unit* AddNewSMJU( HamJet::Types::HJTypes::GUID28 unitGUID );
        static HamJet::Models::SystemModels::AVX3::Unit* AddNewNTU( HamJet::Types::HJTypes::GUID28 unitGUID );
        static HamJet::Models::SystemModels::AVX3::Unit* AddNewPCU( HamJet::Types::HJTypes::GUID28 unitGUID );
        static HamJet::Models::SystemModels::AVX3::Unit* AddNewLCU( HamJet::Types::HJTypes::GUID28 unitGUID );
        static HamJet::Models::SystemModels::AVX3::Unit* AddNewPCXU( HamJet::Types::HJTypes::GUID28 unitGUID );
        static HamJet::Models::SystemModels::AVX3::Unit* AddNewSDU( HamJet::Types::HJTypes::GUID28 unitGUID );
        static HamJet::Models::SystemModels::AVX3::Unit* AddNewSJU( HamJet::Types::HJTypes::GUID28 unitGUID );
        static HamJet::Models::SystemModels::AVX3::Unit* AddNewSTU( HamJet::Types::HJTypes::GUID28 unitGUID );
        static HamJet::Models::SystemModels::AVX3::Unit* AddNewVCU( HamJet::Types::HJTypes::GUID28 unitGUID );
        static HamJet::Models::SystemModels::AVX3::Unit* AddNewVDRIU( HamJet::Types::HJTypes::GUID28 unitGUID );
        static HamJet::Models::SystemModels::AVX3::Unit* AddNewXCIU( HamJet::Types::HJTypes::GUID28 unitGUID );
        static HamJet::Models::SystemModels::AVX3::Unit* AddNewXIU( HamJet::Types::HJTypes::GUID28 unitGUID );

        /// A templated helper function for AddNewxxxx functions
        /// The implementation is provided in the cpp file as this is not intended to be used outside of this class.
        /// Takes a function pointer to acquire the object from the unit heap (as the function name is different based on unit type,
        /// so cannot be handled automatically without a redesign of the UnitOwner interface).
        ///
        template <typename UnitT>
        static HamJet::Models::SystemModels::AVX3::Unit* AddNew( HamJet::Types::HJTypes::GUID28 unitGUID, UnitT*( *acquireFunction )( void ) );

        /// Notify other classes that a Node's Faults have changed
        /// @attribute Trigger(NodeFaultsChanged, Function)
        ///
        static void NodeFaultsChanged( const HamJet::Models::SystemModels::AVX3::Node& node,
                                       HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                       HamJet::Comms::Network::NetworkPortReference sourceNetwork );

        /// Notify other classes that a Node's Address has changed
        /// @attribute Trigger(NodeAddressChanged, Function)
        ///
        static void NodeAddressChanged( const HamJet::Models::SystemModels::AVX3::Node& node,
                                        HamJet::Protocols::ISO11783Protocol::Address newAddress,
                                        HamJet::Comms::Network::NetworkPortReference sourceNetwork );

        /// Notify other classes that the Node Table has been cleared
        /// @attribute Trigger(NodeTrackerCleared, Function)
        ///
        static void NodeTrackerCleared();

    };

}
// namespace HamJet::SystemAccess::AVX3
