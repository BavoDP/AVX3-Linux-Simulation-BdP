/// Track all nodes seen by this node, maintaining a list of pointers to nodes in the System Model by CAN address
/// Uses the NodeGUID to identify the node across CAN address changes.
///

// Includes
#include "AVX3SystemTracking/NodeTracker.h"

#include "AVX3SystemModel/Caster.h"

#include "HJIdentity/NodeIdentity.h"
#include "HamRTime/Timing/SystemTick.h"
#include "HamRTime/Diagnostics/Trace.h"

#include "AVX3Types/Convert.h"

using HamJet::RTE::Timing::SystemTick;
using HamJet::RTE::Diagnostics::Trace;
using HamJet::RTE::Patterns::Function;
using HamJet::RTE::Patterns::FunctorLambda;
using HamJet::RTE::Patterns::IFunctor;
using HamJet::Protocols::ISO11783Protocol::Address;
using HamJet::Comms::Network::NetworkPortReference;

using namespace HamJet::RTE;
using namespace HamJet::Protocols;
using namespace HamJet::Types;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Characteristics::Identity;


namespace HamJet::SystemAccess::AVX3
{
    // Local data
    UnitHeap* NodeTracker::_punitHeap = nullptr;
    bool NodeTracker::_failedToTrack = false;
    NodeTracker::NodeTable* NodeTracker::_pnodeTable = nullptr;
    AddressBook* NodeTracker::_paddressBook = nullptr;
    SystemModel* NodeTracker::_psystemModel = nullptr;
    HJTypes::Key32 NodeTracker::_currentSystemKey = HJTypes::Key32::None;
    Utilities::LeakyBucket NodeTracker::_networkFault( NodeTracker::_NetworkFaultPresentLevel, NodeTracker::_NetworkFaultHealLevel,
                                                       NodeTracker::_NetworkFaultIncrement, NodeTracker::_NetworkFaultDecrement );


    // Functions

    void NodeTracker::Init( UnitHeap& unitHeap,
                            NodeTable& nodeTable,
                            SystemModel* psystemModel /*=nullptr*/ )
    {
        _punitHeap = &unitHeap;
        _pnodeTable = &nodeTable;
        _psystemModel = psystemModel;
    }

    void NodeTracker::EnableAddressBookOptimisation( AddressBook& addressBook )
    {
        _paddressBook = &addressBook;
    }

    void NodeTracker::HandleHeartbeat( const AVX3Protocol::Heartbeat& message, NetworkPortReference sourceNetwork, Address sourceAddress )
    {
        // Check we have been initialised...
        if ( _punitHeap != nullptr )
        {
            // Ignore ANYTHING from ourselves that hasn't come from the 'Local' source... This may indicate a Network fault
            if ( ( message.UnitGUID != NodeIdentity::UnitGUID() ) ||
                 ( message.NodeNumber != NodeIdentity::NodeNumber() ) ||
                 (( sourceAddress == LocalAddress ) && ( sourceNetwork == LocalNetworkPortReference )) )
            {
                UpdateNodeTable( message, sourceNetwork, sourceAddress );
            }
        }
    }

    void NodeTracker::HandleLeadershipStatus( const AVX3Protocol::LeadershipStatus& message,
        NetworkPortReference sourceNetwork, Address sourceAddress )
    {
        // Find the node that sent the LeadershipStatus message and update its LeadershipState
        Unit* punit = FindUnit( message.UnitGUID );

        if ( punit != nullptr )
        {
            Node* pnode = punit->NodeByNumber( message.NodeNumber );

            if ( pnode != nullptr )
            {
                // NOTE that LeadershipState is also updated by Heartbeat messages!!!
                // We expect them to always be the same...
                pnode->SetLeadershipState( message.LeadershipState );

                // Find the network info struct and update the seen network age.
                // This is required only so that the NodeIsLatchedLeader functions can keep track and switch to the other Leader
                // in the event it vanishes off the Network. It is not intended to update any other information.
                // The Heartbeat is the single source of truth for updating the source address for a Node.
                for ( uint32_t net = 0; net < pnode->NetworkCount(); net++ )
                {
                    const NodeNetworkInfo* pnetInfo = pnode->NetworkInfo( net );
                    _DEBUG_ASSERT_( pnetInfo != nullptr );
                    if ( pnetInfo != nullptr )
                    {
                        if ( pnetInfo->Assigned() &&
                             ( pnetInfo->NetworkID == sourceNetwork ) &&
                             ( pnetInfo->Address == sourceAddress ) )
                        {
                            pnode->RefreshNetworkAge( net );
                        }
                    }
                }
            }
            else
            {
                // Leadership Status message has come from a Node that is not being tracked (yet?), ignore it
            }
        }
    }

    void NodeTracker::HandleSystemCredentials( const AVX3Protocol::SystemCredentials& message,
            NetworkPortReference sourceNetwork, Address sourceAddress )
    {
        Unit* punit = FindUnit( message.UnitGUID );

        if ( punit != nullptr )
        {
            bool isLocal = ( ( sourceAddress == LocalAddress ) && ( sourceNetwork == LocalNetworkPortReference ) );

            // Don't trust Keys that are 'None'
            NodeSystemKeyState state = !IsValid( message.SystemKey ) ? NodeSystemKeyState::IsInvalid
                                                                     : ( message.SystemKey == _currentSystemKey ) ? NodeSystemKeyState::IsTrusted
                                                                                                                  : NodeSystemKeyState::IsUntrusted;

            Node* pnode = punit->NodeByNumber( message.NodeNumber );
            if ( pnode != nullptr )
            {
                pnode->SetSystemKeyState( state );

                if ( ( state == NodeSystemKeyState::IsTrusted ) || isLocal )
                {
                    // Only allow a Trusted unit OR the Local unit to be bound to the system model.
                    // We don't want untrusted nodes screwing up the Unit for the Trusted ones
                    if ( HamJet::Types::IsInRange( punit->DesignReference() ) &&
                         punit->DesignReferenceHasChanged() )
                    {
                        if ( _psystemModel != nullptr )
                        {
                            _psystemModel->BindSystemFunctions( pnode->BaseUnit() );
                        }
                    }
                }
            }
        }
        else
        {
            // System Credentials message has come from a Node that is not being tracked (yet?), ignore it
        }
    }

    void NodeTracker::HandleNodeFaults( const AVX3Protocol::NodeFaults& message,
            NetworkPortReference sourceNetwork, Address sourceAddress )
    {
        Node* pnode = Find(sourceAddress, sourceNetwork);
        if (pnode != nullptr)
        {
            if ( pnode->SetFaults( message.FaultFlags ) )
            {
                NodeFaultsChanged( *pnode, sourceAddress, sourceNetwork );
            }
        }
        else
        {
            // Node Faults message has come from a Node that is not being tracked (yet?), ignore it
        }
    }

    void NodeTracker::HandleNodeFaults( const AVX3Protocol::ExtendedNodeFaults& message,
                                        NetworkPortReference sourceNetwork, Address sourceAddress )
    {
        Node* pnode = Find(sourceAddress, sourceNetwork);
        if (pnode != nullptr)
        {
            if ( pnode->SetExtendedFaults( message.FaultFlags ) )
            {
                NodeFaultsChanged( *pnode, sourceAddress, sourceNetwork );
            }
        }
        else
        {
            // Node Faults message has come from a Node that is not being tracked (yet?), ignore it
        }
    }

    /// Update the 'Location' of Jet Control Units we are tracking.
    /// The Location is contained in the JetFeedback message.
    /// NOTE that we don't track each Node separately - so if they are out-of-sync the
    /// reported Location will ping-pong.
    ///
    void NodeTracker::HandleJetFeedback( const AVX3Protocol::LinearJetFeedback& message,
            NetworkPortReference sourceNetwork, Address sourceAddress )
    {
        Node* pnode = Find( sourceAddress, sourceNetwork );
        auto* pjcuNode = Caster::Cast<JetControlUnit::JCUControlNode>( pnode );
        if ( pjcuNode != nullptr )
        {
            pjcuNode->Unit().SetReportedLocation( message.Location );
        }
        // NOTE: CCU Reported Location is updated purely from PropulsionLineStatus (below). Only the leading CCU Node will send that...
    }

    /// Update the 'Location' of Propulsion Control Units we are tracking.
    /// The Location is contained in the PropulsionLineStatus message.
    /// NOTE that we don't track each Node separately - so if they are out-of-sync the
    /// reported Location will ping-pong.
    ///
    void NodeTracker::HandlePropulsionLineStatus( const AVX3Protocol::PropulsionLineStatus& message,
            NetworkPortReference sourceNetwork, Address sourceAddress )
    {
        Node* pnode = Find( sourceAddress, sourceNetwork );
        auto* ppcuNode = Caster::Cast<PropulsionControlUnit::PCUPropulsionLineNode>( pnode );
        if ( ppcuNode != nullptr )
        {
            ppcuNode->Unit().SetReportedLocation( message.Location );
        }
        // PENDING:(WLF:) ??? Remove in favour of JetFeedback??? Some other method???
        auto* pccuNode = Caster::Cast<CombinedControlUnit::CCUControlNode>( pnode );
        if ( pccuNode != nullptr )
        {
            pccuNode->Unit().SetReportedLocation( message.Location );
        }
    }

    /// Update the 'Location' of Local Control Units we are tracking.
    /// The Location is contained in the LocalPropulsionDemand message.
    ///
    void NodeTracker::HandleLocalPropulsionDemand( const AVX3Protocol::LocalPropulsionDemand& message,
            NetworkPortReference sourceNetwork, Address sourceAddress )
    {
        Node* pnode = Find( sourceAddress, sourceNetwork );
        auto* plcuNode = Caster::Cast<LocalControlUnit::LCULocalControlNode>( pnode );
        if ( plcuNode != nullptr )
        {
            plcuNode->Unit().SetReportedLocation( message.Location );
        }
    }

    /// Attempt to detect a change of Address for any Nodes we are tracking.
    /// If we miss this, we will still catch-up when the old Address expires.
    ///
    void NodeTracker::HandleAddressClaimed( const ISO11783Protocol::AddressClaimed& message,
            NetworkPortReference sourceNetwork, Address sourceAddress )
    {
        HJTypes::GUID28 unitGUID;
        HJTypes::NodeNumber nodeNumber;
        HJTypes::AppType appType;
        if ( HamJet::Comms::ISO11783::AddressClaimNameData::Deconstruct( message, unitGUID, nodeNumber, appType ) &&
             IsValid( static_cast<AVX3Types::AppType>( appType ) ) )
        {
            auto findNode( [unitGUID, nodeNumber, appType]( const Node& node )
            {
                // Address Claim NAME only carries the bottom 21 bits of Unit GUID.
                // Combining this with AppType means we *should* never get the wrong thing...
                // See AVX3::Utilities::ToFriendlySerialNumberString() for an explanation of where the GUID comes from
                return ( (node.BaseUnit().UnitGUID() & 0x1FFFFF) == unitGUID ) &&
                       ( node.NodeNumber() == nodeNumber ) &&
                       ( node.Type() == static_cast<AVX3Types::AppType>( appType ) );
            } );
            FunctorLambda<decltype( findNode ), bool, const Node&> findNodeFunctor( &findNode );

            if ( Node* pnode = ( _pnodeTable != nullptr ) ? Collections::Find( *_pnodeTable, findNodeFunctor ) : nullptr;
                 pnode != nullptr )
            {
                for ( uint32_t netIndex = 0; netIndex < pnode->NetworkCount(); netIndex++ )
                {
                    auto* pnetInfo = pnode->NetworkInfo( netIndex );
                    _DEBUG_ASSERT_( pnetInfo != nullptr );
                    if ( (pnetInfo != nullptr) && (pnetInfo->NetworkID == sourceNetwork) )
                    {
                        if ( pnetInfo->Address != sourceAddress )
                        {
                            Trace::WriteLineIf( _Trace, "%s: %s %u-%u Address Changed %u:%u => %u:%u", __FUNCTION__, ToString( pnode->Type() ),
                                                                                        pnode->BaseUnit().UnitGUID(), (uint32_t)pnode->NodeNumber(),
                                                                                        (uint32_t)sourceNetwork, (uint32_t)pnetInfo->Address,
                                                                                        (uint32_t)sourceNetwork, (uint32_t)sourceAddress );
                            if ( _paddressBook != nullptr )
                            {
                                _paddressBook->RecordNodeAddressChanged( *pnode, pnetInfo->Address, sourceNetwork, sourceAddress, sourceNetwork );
                            }
                            pnode->UpdateNetwork( netIndex, sourceNetwork, sourceAddress, true );
                            // Pull the Trigger...
                            NodeAddressChanged( *pnode, sourceAddress, sourceNetwork );
                        }
                        // This WAS the droid we were looking for...
                        break;
                    }
                }
            }
        }
    }

    void NodeTracker::Tick()
    {
        Function<void, Node&> tickNode( []( Node& node )
        {
            for ( uint32_t netIndex = 0; netIndex < node.NetworkCount(); netIndex++ )
            {
                const NodeNetworkInfo* pnetInfo = node.NetworkInfo( netIndex );
                _DEBUG_ASSERT_( pnetInfo != nullptr );
                if ( pnetInfo != nullptr )
                {
                    node.TickNetwork( netIndex );
                    // Don't Expire the local node
                    if ( pnetInfo->Assigned() &&
                         pnetInfo->Present &&
                         ( pnetInfo->NetworkID != HamJet::Comms::Network::LocalNetwork ) )
                    {
                        if ( pnetInfo->AgeInTicks >= ExpiryAgeInTicks )
                        {
                            // Expired!
                            node.ExpireNetwork( netIndex );
                            if ( _paddressBook != nullptr )
                            {
                                _paddressBook->RemoveNodeAddress( pnetInfo->Address, pnetInfo->NetworkID );
                            }
                        }
                    }
                }
            }
        } );

        if ( _pnodeTable != nullptr )
        {
            Collections::ForEach( *_pnodeTable, tickNode );
        }
    }

    void NodeTracker::HandleSystemKeyUpdated( HJTypes::Key32 newKey )
    {
        if ( newKey != _currentSystemKey )
        {
            // Our System Key has changed! We no longer trust anyone (at least until they tell us what their key is again...)
            for ( uint32_t i = 0; i < _pnodeTable->Count(); i++ )
            {
                _pnodeTable->Item( i ).SetSystemKeyState( NodeSystemKeyState::IsUntrusted );
            }
        }
        _currentSystemKey = newKey;
    }


    void NodeTracker::Clear()
    {
        // Clear our flags...
        _failedToTrack = false;
        // Empty the Node Table...
        _pnodeTable->Clear();
        // Tell the Unit Heap we've emptied it...
        _punitHeap->Clear();

        if ( _paddressBook != nullptr )
        {
            _paddressBook->Clear();
        }

        // Reset the quirky VCU Leader Latching
        VesselControlUnit::ResetLeaderLatching();

        // Doesn't have to do ANYTHING else - everything is constructed from NEW every time.

        // Tell everybody that's interested...
        NodeTrackerCleared();
    }


    Node* NodeTracker::Find( Address sourceAddress, NetworkPortReference sourceNetwork )
    {
        // Fast lookup is enabled when supplied an Address Book:
        if ( ( _paddressBook != nullptr ) &&
             ( _paddressBook->Contains( sourceNetwork ) ) )
        {
            return _paddressBook->Lookup( sourceAddress, sourceNetwork );
        }

        // Otherwise search through the Node Table:
        auto findNode( [sourceAddress, sourceNetwork]( const Node& node )
        {
            for ( uint32_t net = 0; net < node.NetworkCount(); net++ )
            {
                const NodeNetworkInfo* pnetInfo = node.NetworkInfo( net );
                _DEBUG_ASSERT_( pnetInfo != nullptr );
                if ( pnetInfo != nullptr )
                {
                    // Note that this does not check 'Present', as if another Node hasn't claimed the Address this is still the last-known Node
                    // with that Address.
                    // This does mean however that we have to be careful not to allow two Nodes in the table to have claimed the same Address, as
                    // one that expires will not naturally make way for a newer Node.
                    if ( pnetInfo->Assigned() &&
                         pnetInfo->Address == sourceAddress &&
                         pnetInfo->NetworkID == sourceNetwork )
                    {
                        return true;
                    }
                }
            }
            return false;
        } );
        FunctorLambda<decltype( findNode ), bool, const Node&> findNodeFunctor( &findNode );

        return ( _pnodeTable != nullptr ) ? Collections::Find( *_pnodeTable, findNodeFunctor ) : nullptr;
    }

    const HamJet::Models::SystemModels::AVX3::Node* NodeTracker::Find( NodeTracker::FindNodeCriteria* ppredicate )
    {
        return ( _pnodeTable != nullptr ) ? Collections::Find( *_pnodeTable, ppredicate ) : nullptr;
    }

    // PENDING:(WLF:) TARGET FOR OPTIMISATION!!!!
    // This is really inefficient, and could be vastly improved by doing something like keeping
    // a BitArray of Addresses for each Network that match the current System Key...
    bool NodeTracker::IsTrusted( Address address, NetworkPortReference sourceNetwork )
    {
        // Simple, brute force method - look to improve later...
        return ( FindTrusted( address, sourceNetwork ) != nullptr );
    }

    Node* NodeTracker::FindTrusted( Address address, NetworkPortReference sourceNetwork )
    {
        Node* pnode = Find( address, sourceNetwork );
        // Filter the node we found based on trust
        if ( pnode == nullptr )
        {
            // We didn't find a node
        }
        else
        {
            if ( !pnode->HasTrust() )
            {
                // We don't trust the node we found
                pnode = nullptr;
            }
            else
            {
                // We trust this node
            }
        }

        return pnode;
    }

    Unit* NodeTracker::FindUnit( HJTypes::GUID28 unitGUID )
    {
        auto findNode( [unitGUID]( const Node& node )
        {
            return ( node.BaseUnit().UnitGUID() == unitGUID );
        } );
        FunctorLambda<decltype( findNode ), bool, const Node&> findNodeFunctor( &findNode );

        Node* pnode = ( _pnodeTable != nullptr ) ? Collections::Find( *_pnodeTable, findNodeFunctor ) : nullptr;
        return ( pnode != nullptr ) ? &( pnode->BaseUnit() ) : nullptr;
    }

    const Node* NodeTracker::FindNode( HamJet::Types::HJTypes::GUID32 nodeGUID )
    {
        auto findNode( [nodeGUID] ( const Node& node )
        {
            return ( node.NodeGUID() == nodeGUID );
        } );
        FunctorLambda<decltype( findNode ), bool, const Node&> findNodeFunctor( &findNode );

        return ( _pnodeTable != nullptr ) ? Collections::Find( *_pnodeTable, findNodeFunctor ) : nullptr;
    }

    Unit* NodeTracker::FindTrustedUnit( AVX3Types::DesignReference target )
    {
        auto findNode( [target]( const Node& node )
        {
            return ( node.BaseUnit().DesignReference() == target );
        } );
        FunctorLambda<decltype(findNode), bool, const Node&> findNodeFunctor( &findNode );

        Node* pnode = (_pnodeTable != nullptr) ? Collections::Find( *_pnodeTable, findNodeFunctor ) : nullptr;
        return (pnode != nullptr) ? &(pnode->BaseUnit()) : nullptr;
    }

    Node* NodeTracker::FindVesselLeaderNode()
    {
        Node* pbestChoice = nullptr;

        for ( uint32_t i = 0; i < _pnodeTable->Count(); i++ )
        {
            auto& node = _pnodeTable->Item( i );

            if ( ( ( node.Type() == AVX3Types::AppType::VCUControlNode ) ||
                   ( node.Type() == AVX3Types::AppType::CCUControlNode ) ) &&
                 node.HasTrust() )
            {
                if ( node.LeadershipState() == AVX3Types::LeadershipState::StandDown ||
                     node.LeadershipState() == AVX3Types::LeadershipState::Active )
                {
                    if ( pbestChoice == nullptr )
                    {
                        // Any node is better than no-node!
                        pbestChoice = &node;
                    }
                    else if ( node.LeadershipState() == AVX3Types::LeadershipState::Active &&
                              pbestChoice->LeadershipState() == AVX3Types::LeadershipState::StandDown )
                    {
                        // The Active node is better than the StandDown node ...
                        pbestChoice = &node;
                    }
                    else
                    {
                        // The best choice is pbestChoice!
                    }
                }
            }
        }

        return pbestChoice;
    }


    bool NodeTracker::IsPropulsionLineLeader( Node* pnode )
    {
        bool isLeader = false;

        if ( auto* ppotentialLeaderPCU = Caster::Cast<PropulsionControlUnit::PCUPropulsionLineNode>( pnode );
             ppotentialLeaderPCU != nullptr )
        {
            isLeader = ppotentialLeaderPCU->Unit().NodeIsLatchedLeader( ppotentialLeaderPCU );
        }
        else if ( auto* ppotentialLeaderCCU = Caster::Cast<CombinedControlUnit::CCUControlNode>( pnode );
                  ppotentialLeaderCCU != nullptr )
        {
            isLeader = ppotentialLeaderCCU->Unit().NodeIsLatchedPropulsionLineLeader( ppotentialLeaderCCU );
        }
        else
        {
            // Do nothing...
        }

        return isLeader;
    }


    uint32_t NodeTracker::Count( IFunctor<bool, const Node&>& condition )
    {
        uint32_t count = 0;
        if ( _pnodeTable != nullptr )
        {
            for ( uint32_t i = 0; i < _pnodeTable->Count(); i++ )
            {
                if ( condition( _pnodeTable->Item( i ) ) )
                {
                    count++;
                }
            }
        }
        return count;
    }


    // Private Functions

    void NodeTracker::UpdateNodeTable( const AVX3Protocol::Heartbeat& message, NetworkPortReference network, Address address )
    {
        // Check if the Unit already has a Node in our table.
        // We can't use Find() as we may not have seen a Heartbeat from this Node yet (it
        // may have been added when we saw a Heartbeat from one of the other Nodes in the
        // Unit)
        Unit* punit = FindUnit( message.UnitGUID );

        if ( punit == nullptr )
        {
            // First time we've seen anything from this Unit GUID!
            // Create the Unit and add ALL of it's Nodes to the Node Table
            punit = AddNewUnit( message.UnitGUID, AVX3Types::Convert::ToUnitType( message.NodeType ) );
        }

        if ( punit != nullptr )
        {
            // Update Design Reference but only if it is in-range. This will prevent nodes that aren't bound from
            // overwriting a valid unit design reference recorded from a node in the same unit that is bound.
            // Some units may have a mix of bound and unbound nodes, either because they include nodes that can't
            // be bound like an SDUSupport node, or due to a comms failure during binding a node in a unit fails
            // to get bound.
            if ( HamJet::Types::IsInRange( message.DesignReference ) )
            {
                punit->SetDesignReference( message.DesignReference );
            }

            Node* pnode = punit->NodeByNumber( message.NodeNumber );
            if ( pnode != nullptr )
            {
                // It may be the case that this Address was already claimed by an older Node that has since been removed, and therefore
                // hasn't had the chance to update its Network Info (especially in the case where the host Node-App can only see a single Network).
                // This could happen during Unit Replacement or a hot re-wiring where cables are switched over.
                // This previous Node will still have this NetworkInfo Assigned, so without intervention there will be two Nodes with the same
                // assigned Address in the Node table! We can handle that by ensuring we forget the previously assigned Node first.
                Node* ppreviouslyAssignedNode = Find( address, network );
                if ( ppreviouslyAssignedNode != nullptr &&
                     ppreviouslyAssignedNode != pnode )
                {
                    ForgetNode( *ppreviouslyAssignedNode, network, address );
                }
                UpdateNode( *pnode, message, network, address );
            }
        }
        else
        {
            // We may not care about this Node, but it could have just taken an Address off one of the Nodes we do care about.
            // When a Node is Updated, we don't re-assign the Address until AddressExpiryAgeInTicks.
            // So we needlessly have a period of 1.5s where we leave this address, which we *know* has been taken by something
            // we want to ignore, pointing to the completely wrong Node and potentially updating its data!
            // This can cause issues like http://hamctl/trac/ticket/9142
            Node* ppreviouslyAssignedNode = Find( address, network );
            if ( ppreviouslyAssignedNode != nullptr )
            {
                ForgetNode( *ppreviouslyAssignedNode, network, address );
            }
        }
    }


    Unit* NodeTracker::AddNewUnit( HJTypes::GUID28 unitGUID, AVX3Types::UnitType unitType )
    {
        if ( !IsInRange( unitGUID ) )
        {
            // Ignore any calls to get a unit with no unit GUID or an invalid unit GUID
            return nullptr;
        }

        Unit* punit = nullptr;
        switch ( unitType )
        {
            case AVX3Types::UnitType::ACU:
                punit = AddNewACU( unitGUID );
                break;
            case AVX3Types::UnitType::BIU:
                punit = AddNewBIU( unitGUID );
                break;
            case AVX3Types::UnitType::CCU:
                punit = AddNewCCU( unitGUID );
                break;
            case AVX3Types::UnitType::DLU:
                punit = AddNewDLU( unitGUID );
                break;
            case AVX3Types::UnitType::DPIU:
                punit = AddNewDPIU( unitGUID );
                break;
            case AVX3Types::UnitType::ESIU:
                punit = AddNewESIU( unitGUID );
                break;
            case AVX3Types::UnitType::FFCU:
                punit = AddNewFFCU( unitGUID );
                break;
            case AVX3Types::UnitType::HJU:
                punit = AddNewHJU( unitGUID );
                break;
            case AVX3Types::UnitType::HRIU:
                punit = AddNewHRIU( unitGUID );
                break;
            case AVX3Types::UnitType::HRJU:
                punit = AddNewHRJU( unitGUID );
                break;
            case AVX3Types::UnitType::HTU:
                punit = AddNewHTU( unitGUID );
                break;
            case AVX3Types::UnitType::HWU:
                punit = AddNewHWU( unitGUID );
                break;
            case AVX3Types::UnitType::JCU:
                punit = AddNewJCU( unitGUID );
                break;
            case AVX3Types::UnitType::MBU:
                punit = AddNewMBU( unitGUID );
                break;
            case AVX3Types::UnitType::MJU:
                punit = AddNewMJU( unitGUID );
                break;
            case AVX3Types::UnitType::SMJU:
                punit = AddNewSMJU( unitGUID );
                break;
            case AVX3Types::UnitType::NTU:
                punit = AddNewNTU( unitGUID );
                break;
            case AVX3Types::UnitType::PCU:
                punit = AddNewPCU( unitGUID );
                break;
            case AVX3Types::UnitType::LCU:
                punit = AddNewLCU( unitGUID );
                break;
            case AVX3Types::UnitType::PCXU:
                punit = AddNewPCXU( unitGUID );
                break;
            case AVX3Types::UnitType::SDU:
                punit = AddNewSDU( unitGUID );
                break;
            case AVX3Types::UnitType::SJU:
                punit = AddNewSJU( unitGUID );
                break;
            case AVX3Types::UnitType::STU:
                punit = AddNewSTU( unitGUID );
                break;
            case AVX3Types::UnitType::VCU:
                punit = AddNewVCU( unitGUID );
                break;
            case AVX3Types::UnitType::VDRIU:
                punit = AddNewVDRIU( unitGUID );
                break;
            case AVX3Types::UnitType::XCIU:
                punit = AddNewXCIU( unitGUID );
                break;
            case AVX3Types::UnitType::XIU:
                punit = AddNewXIU( unitGUID );
                break;
            default:
                // Unrecognised Unit Type
                // Do nothing
                break;
        }

        // Bind any Local Functions immediately
        if ( ( _psystemModel != nullptr ) &&
             ( punit != nullptr ) )
        {
            _psystemModel->BindLocalFunctions( *punit );
        }

        return punit;
    }


    void NodeTracker::UpdateNode( Node& node, const AVX3Protocol::Heartbeat& message, NetworkPortReference network, Address address )
    {
        bool updated = false;
        bool addressChanged = false;
        const NodeNetworkInfo* pnetInfo = nullptr;
        int32_t unassignedNetwork = -1;
        node.SetIsOverridden( message.IsOverridden );
        node.SetIsStopped( message.IsStopped );
        node.SetIsOverrideable( message.IsOverrideable );
        // NOTE that LeadershipState MAY also updated by LeadershipStatus messages (if the Node sends them)!!!
        // We expect them to always be the same...
        node.SetLeadershipState( message.LeadershipState );
        node.SetOperatingCondition( message.OperatingCondition );
        // Mux Ownership is an attribute of the *UNIT* - not the Node.
        // Someone ALWAYS has it - we may not be able to see them, but someone MUST have it...
        node.BaseUnit().UpdateMuxOwnership( node.NodeNumber(), message.MuxState );

        // Check if the node already has this network assigned
        for ( uint32_t netIndex = 0; netIndex < node.NetworkCount() && !updated; netIndex++ )
        {
            pnetInfo = node.NetworkInfo( netIndex );
            _DEBUG_ASSERT_( pnetInfo != nullptr );
            if ( pnetInfo != nullptr )
            {
                if ( pnetInfo->Assigned() && pnetInfo->Present )
                {
                    // This Network is used AND the Node is present on this Network
                    if ( pnetInfo->NetworkID == network )
                    {
                        if ( pnetInfo->Address == address )
                        {
                            // Same Network, same Address... Ho hum...
                            if ( _paddressBook != nullptr )
                            {
                                _paddressBook->RecordNodeAddress( node, address, network );
                            }
                            node.UpdateNetwork( netIndex, network, address, true );
                            // Count as GOOD :-)
                            _networkFault.Decrement();
                        }
                        else if ( pnetInfo->AgeInTicks > AddressExpiryAgeInTicks )
                        {
                            // Same Network, NEW Address - and we haven't seen the old one for a while...
                            addressChanged = true;
                            Trace::WriteLineIf( _Trace, "%s: %s %u-%u Address Changed %u:%u => %u:%u", __FUNCTION__, ToString( node.Type() ),
                                                                                            node.BaseUnit().UnitGUID(), (uint32_t)node.NodeNumber(),
                                                                                            (uint32_t)network, (uint32_t)pnetInfo->Address,
                                                                                            (uint32_t)network, (uint32_t)address );
                            if ( _paddressBook != nullptr )
                            {
                                _paddressBook->RecordNodeAddressChanged( node, pnetInfo->Address, network, address, network );
                            }
                            node.UpdateNetwork( netIndex, network, address, true );
                        }
                        else
                        {
                            // Same Network, NEW Address - but we're still seeing the old one!
                            // Don't change the Node - just record this in the Address Book.
                            // Either the old Address will expire, or the Node is using TWO - this can happen under certain fault conditions (such
                            // as if Networks are connected together somehow).
                            if ( _paddressBook != nullptr )
                            {
                                _paddressBook->RecordNodeAddress( node, address, network );
                            }
                            // Count as BAD!
                            _networkFault.Increment();
                        }
                        // Break out here as we can assume we don't have multiple NetworkInfos describing the same Network
                        updated = true;
                    }
                    // else - IGNORE! If we have more Networks than we expect, we wait until one of the Networks expires...
                }
                else
                {
                    // Store this as an unassigned network info slot
                    if ( unassignedNetwork == -1 )
                    {
                        unassignedNetwork = netIndex;
                    }
                }
            }
        }
        if ( !updated )
        {
            if ( unassignedNetwork != -1 )
            {
                if ( _paddressBook != nullptr )
                {
                    _paddressBook->RecordNodeAddress( node, address, network );
                }
                node.UpdateNetwork( unassignedNetwork, network, address, true );
                // Count as GOOD :-)
                _networkFault.Decrement();
            }
            // No unassigned networks for this node: The node has changed networks,
            // OR is showing up on more networks than it should be,
            // OR the GUID is not unique...
            // Assume that it is showing up on more networks than it should be due to a network fault (such as a short between buses) and do NOTHING!
            // This is the safest course of action - if it has actually changed networks (due to hot-swapping or whatever) then eventually a
            // network will expire, and then the next Heartbeat will get assigned a slot and everything will be fine again...
            else
            {
                // Count as BAD!
                _networkFault.Increment();
            }
        }
        if ( addressChanged )
        {
            NodeAddressChanged( node, address, network );
        }
    }

    void NodeTracker::ForgetNode( Node& node, NetworkPortReference network, Address address )
    {
        const NodeNetworkInfo* pnetInfo = nullptr;
        // Find the Network Info to Un-assign from this Node.
        for ( uint32_t net = 0; net < node.NetworkCount(); net++ )
        {
            pnetInfo = node.NetworkInfo( net );
            _DEBUG_ASSERT_( pnetInfo != nullptr );
            if ( pnetInfo != nullptr )
            {
                if ( pnetInfo->Assigned() )
                {
                    if ( pnetInfo->NetworkID == network )
                    {
                        if ( pnetInfo->Address != address )
                        {
                            // Something has gone wrong...
                            // We've been told to Forget about a Node but it's already claimed a new Address.
                            _DEBUG_ASSERT_( false );
                        }
                        else
                        {
                            Trace::WriteLineIf( _Trace, "%s: %s %u-%u @ %u:%u", __FUNCTION__, ToString( node.Type() ),
                                                                                         node.BaseUnit().UnitGUID(), (uint32_t)node.NodeNumber(),
                                                                                         (uint32_t)network, (uint32_t)address );
                            if ( _paddressBook != nullptr )
                            {
                                _paddressBook->RemoveNodeAddress( address, network );
                            }
                            node.UnassignNetwork( net );

                            // No point checking the other Network if we got it on the first try
                            break;
                        }
                    }
                    else
                    {
                        // Not assigned to this network
                    }
                }
            }
        }
    }

    // Functions to create new Units

    Unit* NodeTracker::AddNewACU( HJTypes::GUID28 unitGUID )
    {
        _TRACE_ASSERT_( _punitHeap != nullptr );
        return AddNew<AdvancedControlUnit>( unitGUID, []()
        {
            return _punitHeap->AcquireACU();
        } );
    }

    Unit* NodeTracker::AddNewBIU( HJTypes::GUID28 unitGUID )
    {
        _TRACE_ASSERT_( _punitHeap != nullptr );
        return AddNew<BackupInputUnit>( unitGUID, []()
        {
            return _punitHeap->AcquireBIU();
        } );
    }

    Unit* NodeTracker::AddNewCCU( HJTypes::GUID28 unitGUID )
    {
        _TRACE_ASSERT_( _punitHeap != nullptr );
        return AddNew<CombinedControlUnit>( unitGUID, []()
        {
            return _punitHeap->AcquireCCU();
        } );
    }

    Unit* NodeTracker::AddNewDLU( HJTypes::GUID28 unitGUID )
    {
        _TRACE_ASSERT_( _punitHeap != nullptr );
        return AddNew<DualLeverUnit>( unitGUID, []()
        {
            return _punitHeap->AcquireDLU();
        } );
    }

    Unit* NodeTracker::AddNewDPIU( HJTypes::GUID28 unitGUID )
    {
        _TRACE_ASSERT_( _punitHeap != nullptr );
        return AddNew<DirectPropulsionInterfaceUnit>( unitGUID, []()
        {
            return _punitHeap->AcquireDPIU();
        } );
    }

    Unit* NodeTracker::AddNewESIU( HJTypes::GUID28 unitGUID )
    {
        _TRACE_ASSERT_( _punitHeap != nullptr );
        return AddNew<ElectricalSystemInterfaceUnit>( unitGUID, []()
        {
            return _punitHeap->AcquireESIU();
        } );
    }

    Unit* NodeTracker::AddNewFFCU( HJTypes::GUID28 unitGUID )
    {
        _TRACE_ASSERT_( _punitHeap != nullptr );
        return AddNew<FireFightingControlUnit>( unitGUID, []()
        {
            return _punitHeap->AcquireFFCU();
        } );
    }

    Unit* NodeTracker::AddNewHJU( HJTypes::GUID28 unitGUID )
    {
        _TRACE_ASSERT_( _punitHeap != nullptr );
        return AddNew<HelmJoystickUnit>( unitGUID, []()
        {
            return _punitHeap->AcquireHJU();
        } );
    }

    Unit* NodeTracker::AddNewHRIU( HJTypes::GUID28 unitGUID )
    {
        _TRACE_ASSERT_( _punitHeap != nullptr );
        return AddNew<HandheldRemoteInterfaceUnit>( unitGUID, []()
        {
            return _punitHeap->AcquireHRIU();
        } );
    }

    Unit* NodeTracker::AddNewHRJU( HJTypes::GUID28 unitGUID )
    {
        _TRACE_ASSERT_( _punitHeap != nullptr );
        return AddNew<HandheldRemoteJoystickUnit>( unitGUID, []()
        {
            return _punitHeap->AcquireHRJU();
        } );
    }

    Unit* NodeTracker::AddNewHTU( HJTypes::GUID28 unitGUID )
    {
        _TRACE_ASSERT_( _punitHeap != nullptr );
        return AddNew<HelmTillerUnit>( unitGUID, []()
        {
            return _punitHeap->AcquireHTU();
        } );
    }

    Unit* NodeTracker::AddNewHWU( HJTypes::GUID28 unitGUID )
    {
        _TRACE_ASSERT_( _punitHeap != nullptr );
        return AddNew<HelmWheelUnit>( unitGUID, []()
        {
            return _punitHeap->AcquireHWU();
        } );
    }

    Unit* NodeTracker::AddNewJCU( HJTypes::GUID28 unitGUID )
    {
        _TRACE_ASSERT_( _punitHeap != nullptr );
        return AddNew<JetControlUnit>( unitGUID, []()
        {
            return _punitHeap->AcquireJCU();
        } );
    }

    Unit* NodeTracker::AddNewMBU( HJTypes::GUID28 unitGUID )
    {
        _TRACE_ASSERT_( _punitHeap != nullptr );
        return AddNew<MouseBoatUnit>( unitGUID, []()
        {
            return _punitHeap->AcquireMBU();
        } );
    }

    Unit* NodeTracker::AddNewMJU( HJTypes::GUID28 unitGUID )
    {
        _TRACE_ASSERT_( _punitHeap != nullptr );
        return AddNew<ManoeuvringJoystickUnit>( unitGUID, [] ()
        {
            return _punitHeap->AcquireMJU();
        } );
    }

    Unit* NodeTracker::AddNewSMJU( HJTypes::GUID28 unitGUID )
    {
        _TRACE_ASSERT_( _punitHeap != nullptr );
        return AddNew<ManoeuvringJoystickUnit>( unitGUID, [] ()
        {
            // SMJU is a variant of MJU - System Model does not differentiate
            auto* punit = _punitHeap->AcquireMJU();
            if ( punit != nullptr )
            {
                // But we need to set the exact UnitType so we can tell when replacing the unit.
                punit->SetType( AVX3Types::UnitType::SMJU );
            }
            return punit;
        } );
    }

    Unit* NodeTracker::AddNewNTU( HJTypes::GUID28 unitGUID )
    {
        _TRACE_ASSERT_( _punitHeap != nullptr );
        return AddNew<NetworkTeeUnit>( unitGUID, []()
        {
            return _punitHeap->AcquireNTU();
        } );
    }

    Unit* NodeTracker::AddNewPCU( HJTypes::GUID28 unitGUID )
    {
        _TRACE_ASSERT_( _punitHeap != nullptr );
        return AddNew<PropulsionControlUnit>( unitGUID, []()
        {
            return _punitHeap->AcquirePCU();
        } );
    }

    Unit* NodeTracker::AddNewLCU( HJTypes::GUID28 unitGUID )
    {
        _TRACE_ASSERT_( _punitHeap != nullptr );
        return AddNew<LocalControlUnit>( unitGUID, []()
        {
            return _punitHeap->AcquireLCU();
        } );
    }

    Unit* NodeTracker::AddNewPCXU( HJTypes::GUID28 unitGUID )
    {
        _TRACE_ASSERT_( _punitHeap != nullptr );
        return AddNew<PropulsionControlExpansionUnit>( unitGUID, []()
        {
            return _punitHeap->AcquirePCXU();
        } );
    }

    Unit* NodeTracker::AddNewSDU( HJTypes::GUID28 unitGUID )
    {
        _TRACE_ASSERT_( _punitHeap != nullptr );
        return AddNew<StationDisplayUnit>( unitGUID, []()
        {
            return _punitHeap->AcquireSDU();
        } );
    }

    Unit* NodeTracker::AddNewSJU( HJTypes::GUID28 unitGUID )
    {
        _TRACE_ASSERT_( _punitHeap != nullptr );
        return AddNew<SteeringJoystickUnit>( unitGUID, []()
        {
            return _punitHeap->AcquireSJU();
        } );
    }

    Unit* NodeTracker::AddNewSTU( HJTypes::GUID28 unitGUID )
    {
        _TRACE_ASSERT_( _punitHeap != nullptr );
        return AddNew<SupportToolUnit>( unitGUID, []()
        {
            return _punitHeap->AcquireSTU();
        } );
    }

    Unit* NodeTracker::AddNewVCU( HJTypes::GUID28 unitGUID )
    {
        _TRACE_ASSERT_( _punitHeap != nullptr );
        return AddNew<VesselControlUnit>( unitGUID, []()
        {
            return _punitHeap->AcquireVCU();
        } );
    }

    Unit* NodeTracker::AddNewVDRIU( HJTypes::GUID28 unitGUID )
    {
        _TRACE_ASSERT_( _punitHeap != nullptr );
        return AddNew<VoyageDataRecorderInterfaceUnit>( unitGUID, []()
        {
            return _punitHeap->AcquireVDRIU();
        } );
    }

    Unit* NodeTracker::AddNewXCIU( HJTypes::GUID28 unitGUID )
    {
        _TRACE_ASSERT_( _punitHeap != nullptr );
        return AddNew<ExternalControlInterfaceUnit>( unitGUID, []()
        {
            return _punitHeap->AcquireXCIU();
        } );
    }

    Unit* NodeTracker::AddNewXIU( HJTypes::GUID28 unitGUID )
    {
        _TRACE_ASSERT_( _punitHeap != nullptr );
        return AddNew<ExternalInterfaceUnit>( unitGUID, []()
        {
            return _punitHeap->AcquireXIU();
        } );
    }

    template<typename UnitT>
    Unit* NodeTracker::AddNew( HJTypes::GUID28 unitGUID, UnitT* ( *acquireFunction )( void ) )
    {
        // First, just claim the Unit - if we get one we will add the Node(s), and then try to bind it to the System Model once it tells
        // us what its Design Reference is...
        Unit* punit = ( *acquireFunction )( );
        if ( punit != nullptr )
        {
            if ( _pnodeTable->FreeSpace() >= UnitT::NodeCount )
            {
                for ( uint_fast8_t i = 0; i < UnitT::NodeCount; i++ )
                {
                    HamJet::Models::SystemModels::AVX3::Node& node = *( punit->NodeByNumber( i ) );
                    _pnodeTable->Add( node );
                }

                punit->SetUnitGUID( unitGUID );
            }
            else
            {
                // Only set the flag when we can't fit it in the Node Table.
                // Failure to Acquire memory for a Unit is reported by the Unit Heap owner.
                _failedToTrack = true;
                // Don't let the pointer to this incomplete Unit escape this function.
                // This does mean we've "wasted" some Unit Heap in the case where we had more Unit Heap
                // available than we had Node Table space. This is already a fault condition and the alternatives are
                // raising this flag erroneously from a Unit that this Node doesn't even track, or adding extra code
                // to check the Unit Heap compatibility in advance.
                punit = nullptr;
            }
        }
        return punit;
    }

}
// namespace HamJet::SystemAccess::AVX3
