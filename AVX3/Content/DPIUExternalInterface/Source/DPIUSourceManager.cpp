/// The DPIU Source Manager
///
/// Manages the routing of received CAN messages to the Source Owners to update the Sources
/// in the DPIUExternalInterface System Model.
///
/// PENDING:(WLF:) This is now pretty thin - can it be incorporated into the XxxModelManager???
///

// Includes
#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemTracking/NodeTracker.h"

#include "MembershipManager.h"
#include "OperatingConditionManager.h"
#include "ControlSyncClient.h"

#include "DPIUExternalInterface.h"
#include "DPIUSourceManager.h"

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
    void DPIUSourceManager::Handle( const PropulsionLineStatus& message,
                                    NetworkPortReference sourceNetwork, Address sourceAddress )
    {
        // Find the Node this came from
        if ( auto* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
             pnode != nullptr )
        {
            // Only pull the Trigger if this Node is our most recently Latched Leader
            // Only the PropulsionOutputController for the Propulsion-Line we care about is bound
            bool isLeader = MembershipManager::IsLastLatchedLeader( pnode->NodeGUID() );
            SystemModels::AVX3::PropulsionLine::UpdatePropulsionLineMode( message, pnode, sourceNetwork, isLeader );
        }
    }

    /// Handle an incoming DirectPropulsionControlFeedback message
    /// Expected from PCUPropulsionLine Nodes
    ///
    void DPIUSourceManager::Handle( const DirectPropulsionControlFeedback& message,
                                    NetworkPortReference sourceNetwork, Address sourceAddress )
    {
        // Find the Node this came from
        if ( auto* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
             pnode != nullptr )
        {
            // Only pull the Trigger if this Node is our most recently Latched Leader
            // Only the PropulsionOutputController for the Propulsion-Line we care about is bound
            bool isLeader = MembershipManager::IsLastLatchedLeader( pnode->NodeGUID() );
            SystemModels::AVX3::PropulsionLine::Update( message, pnode, sourceNetwork, isLeader );
        }
    }

    void DPIUSourceManager::Handle( const PropulsionControlSync& message,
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
            // PENDING:(WLF:) DPIU is currently not sync'ing the send of its DPI Demand messages.
            // I'll figure out the best way to do that later...
        }
    }

}
