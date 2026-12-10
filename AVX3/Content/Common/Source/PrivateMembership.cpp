/// Definition of Membership for members of no Group that can latch to anything they want by HEARTBEAT (NOT Leadership Status).
/// Not a SystemMembership, but implements the Membership base class in a limited way.
///
/// Leaders:
///     None (controlled manually)
/// Members:
///     HRJUConsole
///

// Includes
#include "PrivateMembership.h"
#include "AVX3SystemTracking/NodeTracker.h"
#include "AVX3Types/Convert.h"

using namespace AVX3;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Protocols;
using namespace HamJet::Types;
using namespace HamJet::Types::AVX3Types;


// Class Implementation

void PrivateMembership::SetLeaderType( AppType leaderTypeToFollow )
{
    _pleaderNode = nullptr;
    _leaderType = leaderTypeToFollow;
}


bool PrivateMembership::IsMembershipEstablished() const
{
    bool result = false;

    if ( (_pleaderNode != nullptr) &&
         (_pleaderNode->FirstPresentNetworkInfo() != nullptr) )
    {
        result = _pleaderNode->HasTrust();
    }
    return result;
}

bool PrivateMembership::IsLeader( const Unit& unit ) const
{
    bool result = false;

    if ( (_pleaderNode != nullptr) &&
         (_pleaderNode->FirstPresentNetworkInfo() != nullptr) )
    {
        result = (_pleaderNode->BaseUnit().UnitGUID() == unit.UnitGUID());
    }
    return result;
}

bool PrivateMembership::IsLeader( HJTypes::GUID32 nodeGUID ) const
{
    return ( _pleaderNode != nullptr ) && ( _pleaderNode->NodeGUID() == nodeGUID );
}

// This is not really true for Private Membership as we clear `_pleaderNode` on expiry.
// But it's good enough for our purposes...
bool PrivateMembership::IsLastSeenLeader( const Unit& unit ) const
{
    return IsLeader( unit );
}

// This is not really true for Private Membership as we clear `_pleaderNode` on expiry.
// But it's good enough for our purposes...
bool PrivateMembership::IsLastLatchedLeader( HJTypes::GUID32 nodeGUID ) const
{
    return IsLeader( nodeGUID );
}


void PrivateMembership::CheckTimers()
{
    if ( (_pleaderNode != nullptr) && (_pleaderNode->FirstPresentNetworkInfo() == nullptr) )
    {
        LeaderMissing();
        _pleaderNode = nullptr;
    }
}

void PrivateMembership::HandleHeartbeatMessage( const AVX3Protocol::Heartbeat& message,
                                                ISO11783Protocol::Address sourceAddress,
                                                HamJet::Comms::Network::NetworkPortReference sourceNetwork )
{
    auto* pnode = NodeTracker::Find( sourceAddress, sourceNetwork );
    if ( (pnode != nullptr) && (pnode == _pleaderNode) )
    {
        // This is the Node we regard as our Glorious Leader!
        if ( _pleaderNode->HasTrust() || (SystemKey() == HJTypes::Key32::None) )
        {
            // Follow the leader
            if ( IsOverridden() != message.IsOverridden )
            {
                SetIsOverridden( message.IsOverridden );
            }
            if ( IsStopped() != message.IsStopped )
            {
                SetIsStopped( message.IsStopped );
            }
        }
    }
}

void PrivateMembership::HandleSystemCredentialsMessage( const AVX3Protocol::SystemCredentials& message,
                                                        ISO11783Protocol::Address sourceAddress,
                                                        HamJet::Comms::Network::NetworkPortReference sourceNetwork )
{
    auto* pnode = NodeTracker::Find( sourceAddress, sourceNetwork );
    if ( (pnode != nullptr) && IsValid( _leaderType ) && (pnode->Type() == _leaderType) )
    {
        if ( _pleaderNode == nullptr )
        {
            _pleaderNode = NodeTracker::Find( sourceAddress, sourceNetwork );
            LeaderFound();
        }
        if ( pnode == _pleaderNode )
        {
            // This is the Node we regard as our Glorious Leader!
            if ( message.SystemKey != SystemKey() )
            {
                SetSystemKey( message.SystemKey );
                MembershipEstablished();
            }
        }
    }
}
