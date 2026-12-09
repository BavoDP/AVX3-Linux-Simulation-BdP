/// Manages the routing of received CAN messages to the Source Owners to update the Sources
/// in the FFCUConsole System Model.
///
/// PENDING:(WLF:) This is now pretty thin - can it be incorporated into the XxxModelManager???
///

// Includes
#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemTracking/NodeTracker.h"

#include "MembershipManager.h"
#include "OperatingConditionManager.h"
#include "NotificationLamp.h"

#include "FFCUSourceManager.h"
#include "Context.h"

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
    void FFCUSourceManager::HandleControlSyncMessage( const ControlSync& message,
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
    void FFCUSourceManager::HandleAreaIlluminationMessage( const AreaIllumination& message,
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

    void FFCUSourceManager::HandleRemoteAvailabilityIndicationMessage( const RemoteAvailabilityIndication& message,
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
    void FFCUSourceManager::HandleLeadershipStatusMessage( const LeadershipStatus& message,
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

    void FFCUSourceManager::HandleNotificationMessage( const Notification& message,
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

    void FFCUSourceManager::Handle( const FFSStatus& message,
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
            bool isLeader = NodeTracker::IsPropulsionLineLeader( pnode );
            SystemModels::AVX3::FFSController::Update( message, pnode, sourceNetwork, isLeader );
        }
    }

    bool FFCUSourceManager::NotificationIsRelevant( NotificationID id, SystemModels::AVX3::NotificationSubCode subCode )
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
        else if ( StaticMap<NotificationID, NotificationData::NotificationLevel>::ContainsKey( NotificationLamp::NotificationMap,
                                                                                               NotificationLamp::NotificationMapCount,
                                                                                               id ) )
        {
            if ( IsInRange( subCode.ControlStationIndex ) )
            {
                // SubCode is Control based. We want the ones for this control set and matched propulsion line.
                return ( ( subCode.AreaIndex == Context::AreaIndex() ) &&
                         ( subCode.ControlStationIndex == Context::ControlStationIndex() ) &&
                         ( subCode.Location == Context::PropulsionLineLocation() ) );
            }
            else
            {
                // SubCode is not Control based. We want the ones with matched propulsion line.
                return ( subCode.Location == Context::PropulsionLineLocation() );
            }
        }
        else
        {
            return false;
        }
    }

}
// namespace AVX3
