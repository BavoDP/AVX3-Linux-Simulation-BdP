/// The PCXU Source Manager
///
/// Manages the routing of received CAN messages to the Source Owners to update the Sources
/// in the PCXUInputOutput System Model.
///
/// PENDING:(WLF:) This is now pretty thin - can it be incorporated into the XxxModelManager???
///

// Includes
#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemTracking/NodeTracker.h"

#include "MembershipManager.h"
#include "OperatingConditionManager.h"
#include "ControlSyncClient.h"

#include "PCXUInputOutput.h"
#include "PCXUSourceManager.h"

using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Models;
using namespace HamJet::Protocols::AVX3Protocol;

using HamJet::Comms::Network::NetworkPortReference;
using HamJet::Protocols::ISO11783Protocol::Address;


namespace AVX3
{

    /// Handle an incoming PropulsionLineStatus message
    /// Expected from PCUPropulsionLine Nodes
    ///
    void PCXUSourceManager::Handle( const PropulsionLineStatus& message,
                                    NetworkPortReference sourceNetwork, Address sourceAddress )
    {
        // Find the Node this came from
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        if ( pnode != nullptr )
        {
            // Only pull the Trigger if this Node is our most recently Latched Leader
            // Only the PropulsionOutputController for the Propulsion-Line we care about is bound
            bool isLeader = MembershipManager::IsLastLatchedLeader( pnode->NodeGUID() );
            SystemModels::AVX3::PropulsionLine::UpdatePropulsionLineMode( message, pnode, sourceNetwork, isLeader );
        }
    }

    void PCXUSourceManager::Handle( const PropulsionLineExtendedOutput& message,
                                    NetworkPortReference sourceNetwork, Address sourceAddress )
    {
        // Find the Node this came from
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        if ( pnode != nullptr )
        {
            // Only pull the Trigger if this Node is our most recently Latched Leader
            // Only the PropulsionOutputController for the Propulsion-Line we care about is bound
            bool isLeader = MembershipManager::IsLastLatchedLeader( pnode->NodeGUID() );
            SystemModels::AVX3::PropulsionOutputController::Update( message, pnode, sourceNetwork, isLeader );
        }
    }

    void PCXUSourceManager::Handle( const PropulsionControlSync& message,
                                    NetworkPortReference sourceNetwork, Address sourceAddress )
    {
        // Don't care what Operating Condition we're in - all this does is synchronise...

        // Find the Node this came from
        if ( const auto* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
             pnode != nullptr )
        {
            // Only pull the Trigger if this Node is our most recently Latched Leader
            // Only the PropulsionOutputController for the Propulsion-Line we care about is bound
            if ( MembershipManager::IsLastLatchedLeader( pnode->NodeGUID() ) )
            {
                ControlSyncClient::Synchronise( message.Count );
            }
            // PENDING:(WLF:) PCXU is currently not sync'ing any of its messages.
            // I'll figure out the best way to do that later...
        }
    }
}
