/// The ACU Source Manager
///
/// Manages the routing of received CAN messages to the Source Owners to update the Sources
/// in the ACUControl System Model.
///
/// PENDING:(WLF:) This is now pretty thin - can it be incorporated into the XxxModelManager???
///
///

// Includes
#include "AVX3SystemTracking//NodeTracker.h"

#include "MembershipManager.h"
#include "OperatingConditionManager.h"

#include "ACUSourceManager.h"

using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Models;
using namespace HamJet::Protocols::AVX3Protocol;


namespace AVX3
{

    void ACUSourceManager::HandleControlSyncMessage( const ControlSync& message,
                                                     HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                     HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from and attempt to update the possible System Function
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        if ( pnode != nullptr )
        {
            // ONLY pull Trigger if this VCU is our leader
            bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
            SystemModels::AVX3::RemoteController::UpdateControlSyncSources( message,
                pnode, sourceNetwork, isLeader );
        }
    }

    void ACUSourceManager::HandleControlInputMessage( const ControlInput& message,
                                                      HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                      HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from and attempt to update the possible System Function.
        // Note: This message can be used to update ANY type of Control Set.
        // We only care about the Standard + Three Axis + Navigation Control Sets here...
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        SystemModels::AVX3::StandardControlSet::UpdateControlInputSources( message, pnode, sourceNetwork );
        SystemModels::AVX3::ThreeAxisControlSet::UpdateControlInputSources( message, pnode, sourceNetwork );
        SystemModels::AVX3::NavigationControlSet::UpdateControlInputSources( message, pnode, sourceNetwork );
    }

    void ACUSourceManager::HandleVesselVectorControlCapabilityMessage( VesselVectorControlCapability& message,
                                                                       HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                                       HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from and attempt to update the possible System Function
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        if ( pnode != nullptr )
        {
            // ONLY pull Trigger if this VCU is our leader
            bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
            SystemModels::AVX3::RemoteController::UpdateThrustScalingFactor( message,
                pnode, sourceNetwork, isLeader );
        }
    }

    void ACUSourceManager::HandleStationOverridesMessage( const StationOverrides& message,
                                                          HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                          HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from and attempt to update the possible System Function
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        SystemModels::AVX3::ThreeAxisControlSet::UpdateStationOverrides( message, pnode, sourceNetwork );
    }


    /// Handle an incoming LeadershipStatus message
    /// Used to enable/disable sources
    ///
    void ACUSourceManager::HandleLeadershipStatusMessage( const LeadershipStatus& message,
                                                          HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                          HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        // Find the Node this came from and attempt to update the possible System Function
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        SystemModels::AVX3::RemoteController::EnableDisableLeadershipDependentSources( message, pnode );
    }

}
// namespace AVX3
