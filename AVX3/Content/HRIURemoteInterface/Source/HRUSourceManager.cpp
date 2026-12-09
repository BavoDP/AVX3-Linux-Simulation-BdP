/// The HRU Source Manager
///
/// Manages the routing of received CAN messages to the Source Owners to update the Sources
/// in the HRIURemoteInterface System Model.
///
/// PENDING:(WLF:) This is now pretty thin - can it be incorporated into the XxxModelManager???
///

// Includes
#include "HamRTime/Macros.h"

#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemTracking/NodeTracker.h"

#include "MembershipManager.h"
#include "OperatingConditionManager.h"
#include "NotificationDatabase.h"

#include "HRIURemoteInterface.h"
#include "HRUSourceManager.h"

using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Models;
using namespace HamJet::Protocols;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Comms::Network;
using namespace HamJet::RTE::Collections;


namespace AVX3
{

void HRUSourceManager::HandleControlSyncMessage( const ControlSync& message,
                                                 NetworkPortReference sourceNetwork,
                                                 ISO11783Protocol::Address sourceAddress )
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
        // ONLY pull Trigger if this VCU is our leader
        bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
        SystemModels::AVX3::RemoteController::UpdateControlSyncSources( message, pnode, sourceNetwork, isLeader );
    }
}

void HRUSourceManager::HandleAreaIlluminationMessage( const AVX3Protocol::AreaIllumination& message,
                                                      NetworkPortReference sourceNetwork,
                                                      ISO11783Protocol::Address sourceAddress )
{
    // Ignore Operating Condition - Area Illumination may be updated at any time.
    // We will only care that we get updated by a Trusted Active Leader of the Remote System - and that's plenty good enough!

    // Find the Node this came from - and check that we TRUST it...
    SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
    if ( pnode != nullptr )
    {
        // ONLY pull Trigger if this is our Leader
        bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
        SystemModels::AVX3::RemoteController::UpdateAreaIllumination( message, pnode, sourceNetwork, isLeader );
        // We have only added ONE AreaIlluminationLevel Source - the one for THIS Area...
        // That's the only one that will get updated, and that will cause an 'Updated' Trigger...
    }
}

void HRUSourceManager::HandleRemoteAvailabilityIndicationMessage( const RemoteAvailabilityIndication& message,
                                                                  NetworkPortReference sourceNetwork,
                                                                  ISO11783Protocol::Address sourceAddress )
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
        // ONLY pull Trigger if this VCU is our leader
        bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
        SystemModels::AVX3::RemoteController::UpdateRemoteAvailabilitySources( message, pnode, sourceNetwork, isLeader );
    }
}

void HRUSourceManager::HandleIndicatedNotificationMessage( const IndicatedNotification& message,
                                                           NetworkPortReference sourceNetwork,
                                                           ISO11783Protocol::Address sourceAddress )
{
    // Don't update anything if not Operational
    if ( !OperatingConditionManager::IsOperational() )
    {
        return;
    }
    // Find the Node this came from
    SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
    SystemModels::AVX3::NotificationIndicator::Update( message, pnode, sourceNetwork );
}


void HRUSourceManager::HandleLeadershipStatusMessage( const AVX3Protocol::LeadershipStatus& message,
                                                      NetworkPortReference sourceNetwork,
                                                      ISO11783Protocol::Address sourceAddress )
{
    // Don't update anything if not Operational
    if ( !OperatingConditionManager::IsOperational() )
    {
        return;
    }
    SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
    SystemModels::AVX3::RemoteController::EnableDisableLeadershipDependentSources( message, pnode );
}

}
// namespace AVX3
