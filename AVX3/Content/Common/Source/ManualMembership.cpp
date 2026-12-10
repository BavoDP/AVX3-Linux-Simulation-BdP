/// Definition of Membership for members of no Group.
/// Not a SystemMembership, but implements the Membership base class in a manually controllable way.
///
/// Leaders:
///     None (controlled manually)
/// Members:
///     SDUSupport
///

// Includes
#include "ManualMembership.h"
#include "AVX3SystemTracking/NodeTracker.h"
#include "HJTypes/Types.h"
#include "HJTypes/Convert.h"

using namespace AVX3;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Protocols;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::HJTypes::Convert;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;


// Class Implementation
void ManualMembership::MimicActiveSystemKey()
{
    SetSystemKey( _currentSystemKey );
}

void ManualMembership::Override()
{
    SetIsOverridden( true );
}

void ManualMembership::Stop()
{
    SetIsStopped( true );
}

void ManualMembership::Relinquish()
{
    SetIsStopped( false );
    SetIsOverridden( false );

    SetSystemKey( HamJet::Types::HJTypes::Key32::None );
}

void ManualMembership::SetLeaderGroup( Group leaderGroupToTrack )
{
    _electionMonitor.SetLeaderGroup( leaderGroupToTrack );
}

const Node* ManualMembership::LeaderNode() const
{
    GUID32 leaderNodeGUID = _electionMonitor.RightfulLeaderNode();

    return IsInRange( leaderNodeGUID ) ? NodeTracker::FindNode( leaderNodeGUID ) : nullptr;
}

/// Return the detected "Leader" Nodes that we are NOT following (if any)
/// Optional - nodes from a particular unit
///
ElectionMonitor::CandidateLeaderNodesList ManualMembership::NonLeaderNodes( HJTypes::GUID28 unitGUID ) const
{
    return _electionMonitor.CandidateLeaderNodes( unitGUID );
}

bool ManualMembership::IsMembershipEstablished() const
{
    bool result = false;
    auto* pleaderNode = LeaderNode();
    if ( pleaderNode != nullptr )
    {
        result = pleaderNode->HasTrust();
    }
    return result;
}

bool ManualMembership::IsLeader( const Unit& unit ) const
{
    bool result = false;
    if ( const auto* pleaderNode = LeaderNode();
         pleaderNode != nullptr )
    {
        result = ( pleaderNode->BaseUnit().UnitGUID() == unit.UnitGUID() );
    }
    return result;
}

bool ManualMembership::IsLeader( GUID32 nodeGUID ) const
{
    return ( nodeGUID != GUID32::None ) && ( _electionMonitor.RightfulLeaderNode() == nodeGUID );
}

// This is not really true for Manual Membership as ElectionMonitor clears the tracked Node GUID on expiry.
// But it's good enough for our purposes...
bool ManualMembership::IsLastSeenLeader( const Unit& unit ) const
{
    return IsLeader( unit );
}

// This is not really true for Manual Membership as ElectionMonitor clears the tracked Node GUID on expiry.
// But it's good enough for our purposes...
bool ManualMembership::IsLastLatchedLeader( GUID32 nodeGUID ) const
{
    return IsLeader( nodeGUID );
}


void ManualMembership::CheckTimers()
{
    _electionMonitor.CheckTimers();
}

void ManualMembership::HandleLeadershipStatusMessage( const AVX3Protocol::LeadershipStatus& message,
                                                      ISO11783Protocol::Address sourceAddress,
                                                      HamJet::Comms::Network::NetworkPortReference sourceNetwork )
{
    _electionMonitor.UpdateLeaderStatus( ToNodeGUID(message.UnitGUID, message.NodeNumber), message.LeaderGroup, message.LeadershipState, message.TrustingMemberCount );
}

void ManualMembership::HandleSystemCredentialsMessage( const AVX3Protocol::SystemCredentials& message,
                                                       ISO11783Protocol::Address sourceAddress,
                                                       HamJet::Comms::Network::NetworkPortReference sourceNetwork )
{
    auto* pnode = NodeTracker::Find( sourceAddress, sourceNetwork );
    if ( (pnode != nullptr) && ( pnode == LeaderNode() ) )
    {
        // This is the Node we regard as our ACTIVE Leader - store the System Key for later use...
        _currentSystemKey = message.SystemKey;
    }
}
