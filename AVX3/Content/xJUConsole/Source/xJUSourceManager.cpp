/// Manages the routing of received CAN messages to the Source Owners to update the Sources
/// in the xJUConsole System Model.
///
/// PENDING:(WLF:) This is now pretty thin - can it be incorporated into the XxxModelManager???
///

// Includes
#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemTracking/NodeTracker.h"

#include "MembershipManager.h"
#include "OperatingConditionManager.h"
#include "NotificationLamp.h"
#include "Context.h"

#include "xJUSourceManager.h"
#include "xJUConsole.h"

using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Models;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Types;
using namespace HamJet::Types::AVX3Types;


namespace AVX3
{
    /// Handle an incoming ControlSync message
    ///
    void xJUSourceManager::HandleControlSyncMessage( const ControlSync& message,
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
            // ONLY pull Trigger if this VCU is our leader
            bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
            SystemModels::AVX3::RemoteController::UpdateControlSyncSources( message,
                                                                            pnode, sourceNetwork, isLeader );
        }
    }

    /// Handle an incoming AreaIllumination message
    ///
    void xJUSourceManager::HandleAreaIlluminationMessage( const AreaIllumination& message,
                                                          HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                          HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // Ignore Operating Condition - Area Illumination may be updated at any time.
        // We will only care that we get updated by a Trusted Active Leader of the Remote System - and that's plenty good enough!

        // Find the Node this came from - and check that we TRUST it...
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        if ( pnode != nullptr )
        {
            // ONLY pull Trigger if this is our Leader
            bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
            SystemModels::AVX3::RemoteController::UpdateAreaIllumination( message,
                                                                          pnode, sourceNetwork, isLeader );
            // We have only added ONE AreaIlluminationLevel Source - the one for THIS Area...
            // That's the only one that will get updated, and that will cause an 'Updated' Trigger...
        }
    }

    void xJUSourceManager::HandleRemoteAvailabilityIndicationMessage( const RemoteAvailabilityIndication& message,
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
            // ONLY pull Trigger if this VCU is our leader
            bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
            SystemModels::AVX3::RemoteController::UpdateRemoteAvailabilitySources( message,
                                                                                   pnode, sourceNetwork, isLeader );
        }
    }

    /// Handle an incoming LeadershipStatus message
    /// Used to enable/disable sources
    ///
    void xJUSourceManager::HandleLeadershipStatusMessage( const LeadershipStatus& message,
                                                          HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                          HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        // Don't update anything if not Operational
        if ( !OperatingConditionManager::IsOperational() )
        {
            return;
        }
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        SystemModels::AVX3::RemoteController::EnableDisableLeadershipDependentSources( message, pnode );
    }

    void xJUSourceManager::HandleNotificationMessage( const Notification& message,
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
            // ONLY pull Trigger if this VCU is our leader
            bool isLeader = MembershipManager::IsLeader( pnode->BaseUnit() );
            SystemModels::AVX3::RemoteNotificationController::NotificationIsRelevantFunction isRelevant( NotificationIsRelevant );
            SystemModels::AVX3::RemoteNotificationController::UpdateRemoteNotificationList( message,
                                                                                            pnode, sourceNetwork, isLeader, isRelevant );
        }
    }

    bool xJUSourceManager::NotificationIsRelevant( NotificationID id, SystemModels::AVX3::NotificationSubCode subCode )
    {
        if ( id == NotificationID::None )
        {
            return true;
        }
        else if ( id == NotificationID::TooManyNotifications )
        {
            // Don't need to ever show anything for this one
            return false;
        }
        else
        {
            // All notifications xJU currently indicates are not ControlBased. We don't need to look at the subCode here.
            return StaticMap<NotificationID, NotificationData::NotificationLevel>::ContainsKey( NotificationLamp::NotificationMap,
                                                                                                NotificationLamp::NotificationMapCount,
                                                                                                id );
        }
                }

    }
