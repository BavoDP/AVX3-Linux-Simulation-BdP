/// The Jet Control Source Manager
///
/// Manages the routing of received CAN messages to the Source Owners to update the Sources
/// in the JCUControl System Model.
///
/// PENDING:(WLF:) This is now pretty thin - can it be incorporated into the XxxModelManager???
///

// Includes
#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemTracking/NodeTracker.h"

#include "MembershipManager.h"
#include "OperatingConditionManager.h"
#include "ControlSyncClient.h"

#include "JCUControl.h"
#include "JetControlSourceManager.h"

using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Models;
using namespace HamJet::Protocols::AVX3Protocol;


namespace AVX3
{
    /// Handle an incoming PropulsionLineStatus message
    /// Expected from PCUPropulsionLine Nodes
    ///
    void JetControlSourceManager::HandlePropulsionLineStatusMessage( const PropulsionLineStatus& message,
        HamJet::Comms::Network::NetworkPortReference sourceNetwork,
        HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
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

    void JetControlSourceManager::HandlePropulsionLineOutputMessage( const LinearPropulsionLineOutput& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        if ( pnode != nullptr )
        {
            // Only pull the Trigger if this Node is our most recently Latched Leader
            // Only the PropulsionOutputController for the Propulsion-Line we care about is bound
            bool isLeader = MembershipManager::IsLastLatchedLeader( pnode->NodeGUID() );
            SystemModels::AVX3::PropulsionOutputController::UpdatePropulsionOutput( message, pnode, sourceNetwork, isLeader );
        }
    }

    void JetControlSourceManager::Handle( const PropulsionControlSync& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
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
        }
    }

}
