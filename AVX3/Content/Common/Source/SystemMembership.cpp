/// A base class for the Remote, PropulsionLine and Backup Membership Manager implementations.
///

// Includes
#include "SystemMembership.h"
#include "LeadershipManager.h"
#include "MembershipManager.h"
#include "Node.h"
#include "HJIdentity/NodeIdentity.h"
#include "AVX3SystemTracking/NodeTracker.h"
#include "AVX3NodeDataStore/NodeDataManager.h"

#include "HJTypes/Convert.h"
#include <HJConsoleApp/Configuration.h>

using namespace AVX3;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Comms::Network;
using namespace HamJet::Protocols;
using namespace HamJet::Protocols::ISO11783Protocol;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Models;
using namespace HamJet::RTE::Diagnostics;
using HamJet::Characteristics::Identity::NodeIdentity;
using HamJet::Repositories::System::AVX3Node::NodeDataManager;


// Class Implementation

SystemMembership::SystemMembership( IsOverrideableFunctor* pisOverrideable ) :
    Membership( pisOverrideable ),
    _onAllNodeDataRetrieved( this, &SystemMembership::OnAllNodeDataRetrieved ),
    _leaderNodeGUID( GUID32::None ),
    _lastSeenLeaderNodeGUID( GUID32::None ),
    _systemMembershipIsEstablished( false )
{}

void SystemMembership::UpdateOverrideStatus( GUID32 senderNodeGUID,
                                             bool senderIsOverridden )
{
    // Is sender my leader?
    if ( IsLeader( senderNodeGUID ) )
    {
        // Sender is our leader, check if leader is in overridden
        if ( senderIsOverridden )
        {
            // Leader is overridden
            _leaderOverriddenTimer.Start( _OverrideTimeout );

            if ( IsOverridden() )
            {
                // Already in override - do nothing
            }
            else
            {
                // Not yet overridden - check if we are override-able
                if ( IsOverrideable() )
                {
                    // Follow the leader
                    SetIsOverridden( true );
                }
            }
        }
        else
        {
            // Leader not overridden - follow the leader
            if ( IsOverridden() )
            {
                _leaderOverriddenTimer.Stop();
                SetIsOverridden( false );
            }
        }
    }
    else
    {
        // This message isn't from our leader - ignore
    }

}

void SystemMembership::UpdateStoppedStatus( GUID32 senderNodeGUID,
                                            bool senderIsStopped )
{
    // Is sender my leader?
    if ( IsLeader( senderNodeGUID ) )
    {
        // Am I in override and is my leader stopped?
        if ( IsOverridden() && senderIsStopped )
        {
            _leaderStoppedTimer.Start( _StoppedTimeout );

            if ( IsStopped() )
            {
                // We are already stopped - nothing to do here.
            }
            else
            {
                if ( IsOverrideable() )
                {
                    // We are override-able so follow our leader and set _isStopped to true
                    SetIsStopped( true );
                }
            }
        }
        else
        {
            // Either we are not in override or the leader isn't stopped. Set _isStopped to false.
            if ( IsStopped() )
            {
                _leaderStoppedTimer.Stop();
                SetIsStopped( false );
            }
        }
    }
    else
    {
        // This message isn't from our leader - ignore
    }
}

void SystemMembership::CheckTimers()
{
    if ( _leaderStoppedTimer.IsExpired() )
    {
        Trace::WriteLineIf( _Trace, "%s: LeaderStoppedTimer - Timeout", __FUNCTION__ );
        _leaderStoppedTimer.Stop();

        // Handle LeaderStoppedTimerTimeout
        if ( IsStopped() )
        {
            SetIsStopped( false );
        }
    }

    if ( _leaderOverriddenTimer.IsExpired() )
    {
        Trace::WriteLineIf( _Trace, "%s: LeaderOverriddenTimer - Timeout", __FUNCTION__ );
        _leaderOverriddenTimer.Stop();

        // Handle LeaderOverriddenTimerTimeout
        if ( IsOverridden() )
        {
            SetIsOverridden( false );
        }
    }
}

bool SystemMembership::IsMembershipEstablished() const
{
    // If we don't have a leader and we're a leader ourselves, membership is established automatically,
    // otherwise check if the leader is trusted
    return ( LeadershipManager::IsALeader() && ( _leaderNodeGUID == GUID32::None ) ) ||
           ( _systemMembershipIsEstablished );
}

bool SystemMembership::IsLeader( const SystemModels::AVX3::Unit& unit ) const
{
    return ( ( _leaderNodeGUID != GUID32::None ) && ( unit.UnitGUID() == Convert::ToUnitGUID( _leaderNodeGUID ) ) );
}

bool SystemMembership::IsLeader( GUID32 nodeGUID ) const
{
    return ( _leaderNodeGUID != GUID32::None ) && ( nodeGUID == _leaderNodeGUID );
}

bool SystemMembership::IsLastSeenLeader( const SystemModels::AVX3::Unit& unit ) const
{
    return ( ( _lastSeenLeaderNodeGUID != GUID32::None ) && ( unit.UnitGUID() == Convert::ToUnitGUID( _lastSeenLeaderNodeGUID ) ) );
}

bool SystemMembership::IsLastLatchedLeader( GUID32 nodeGUID ) const
{
    return ( _lastSeenLeaderNodeGUID != GUID32::None ) && ( nodeGUID == _lastSeenLeaderNodeGUID );
}


void SystemMembership::HandleHeartbeatMessage( const AVX3Protocol::Heartbeat& message,
                                               ISO11783Protocol::Address sourceAddress,
                                               NetworkPortReference sourceNetwork )
{
    if ( IsFollowingLeader() )
    {
        UpdateOverrideStatus( Convert::ToNodeGUID( message.UnitGUID, message.NodeNumber ), message.IsOverridden );
        UpdateStoppedStatus( Convert::ToNodeGUID( message.UnitGUID, message.NodeNumber ), message.IsStopped );
    }
    // else, IsOverridden and IsStopped are set elsewhere
}

void SystemMembership::HandleLeadershipStatusMessage( const AVX3Protocol::LeadershipStatus& message,
                                                      ISO11783Protocol::Address sourceAddress,
                                                      NetworkPortReference sourceNetwork )
{
    if ( message.LeaderGroup == Group() )
    {
        UpdateLeaderStatus( Convert::ToNodeGUID( message.UnitGUID, message.NodeNumber ), message.LeadershipState );
    }
}


bool SystemMembership::HasLeader() const
{
    return ( _leaderNodeGUID != GUID32::None );
}

void SystemMembership::ClearLeader()
{
    Trace::WriteLineIf( _Trace, __FUNCTION__ );
    SetLeader( GUID32::None );
}


bool SystemMembership::UpdateLeaderSystemKey( Key32 systemKey,
                                              Address senderSourceAddress,
                                              NetworkPortReference senderSourceNetwork )
{
    bool isTrustEstablished = IsTrustEstablished( systemKey );
    if ( isTrustEstablished )
    {
        if ( !_systemMembershipIsEstablished )
        {
            Trace::WriteLineIf( _Trace, "%s, Leader Trust Gained systemKey=%u: Membership Established", __FUNCTION__, systemKey.BaseValue() );
            _systemMembershipIsEstablished = true;
            MembershipEstablished();
        }
    }
    else
    {
        if ( _systemMembershipIsEstablished )
        {
            Trace::WriteLineIf( _Trace, "%s: Leader Trust Lost systemKey=%u", __FUNCTION__, systemKey.BaseValue() );
            _systemMembershipIsEstablished = false;
        }
        // Time to trigger a Re-Fetch of the Node Data!
        if ( NodeDataManager::FetchProgress() == PercentageShort::OK )
        {
            SystemModels::AVX3::Node* pleaderNode = NodeTracker::Find( senderSourceAddress, senderSourceNetwork );
            if ( pleaderNode != nullptr )
            {
                Trace::WriteLineIf( _Trace, "%s: Starting Node Data Retrieval (from %u:%u [%p])", __FUNCTION__,
                                        (uint32_t)senderSourceNetwork, (uint32_t)senderSourceAddress, pleaderNode );
                NodeDataManager::FetchAll( NodeIdentity::UnitGUID(), Node::NodeDataNodeNumber(),
                                           pleaderNode, systemKey,
                                           &_onAllNodeDataRetrieved, nullptr );
            }
            else
            {
                Trace::WriteLineIf(_Trace, "%s: [%s %u-%u] Need to fetch node data but leader is NULL!", __FUNCTION__,
                    Configuration::GetExecutableName(),
                    (uint32_t)NodeIdentity::UnitGUID(),
                    (uint32_t)Node::NodeDataNodeNumber());
            }
        }
    }

    return isTrustEstablished;
}

void SystemMembership::UpdateLeaderTrustWithoutSystemKey( bool trust )
{
    if ( trust && !_systemMembershipIsEstablished )
    {
        Trace::WriteLineIf( _Trace, "%s, Leader Trust Gained: Membership Established", __FUNCTION__ );
        _systemMembershipIsEstablished = true;
        MembershipEstablished();
    }
    else if ( !trust && _systemMembershipIsEstablished )
    {
        Trace::WriteLineIf( _Trace, "%s: Leader Trust Lost", __FUNCTION__ );
        _systemMembershipIsEstablished = false;
    }
    else
    {
        // No change
    }
}

void SystemMembership::SetLeader( GUID32 nodeGUID )
{
    bool alreadyHadLeader = IsInRange( _lastSeenLeaderNodeGUID );

    _lastSeenLeaderNodeGUID = IsInRange( nodeGUID ) ? nodeGUID : _leaderNodeGUID;
    _leaderNodeGUID = nodeGUID;

    if ( IsInRange( _leaderNodeGUID ) )
    {
        if ( alreadyHadLeader )
        {
            Trace::WriteLineIf( _Trace, "%s: Leader 0x%08X Found (Changed)", __FUNCTION__, _leaderNodeGUID );
        }
        else
        {
            Trace::WriteLineIf( _Trace, "%s: Leader 0x%08X Found (New)", __FUNCTION__, _leaderNodeGUID );
        }

        LeaderFound();
    }
    else
    {
        _systemMembershipIsEstablished = false;
        Trace::WriteLineIf( _Trace, "%s: Leader Missing", __FUNCTION__ );
        LeaderMissing();
    }
}


void SystemMembership::OnAllNodeDataRetrieved()
{
    Trace::WriteLineIf( _Trace, "%s: Loading Node Record...", __FUNCTION__ );
    Node::LoadNodeRecord();

    // Notify other classes...
    AllRetrievedNodeDataLoaded();
}
