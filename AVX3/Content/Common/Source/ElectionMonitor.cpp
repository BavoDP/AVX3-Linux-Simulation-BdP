/// Monitors the Leadership of a Group and reports the rightful Leader.
/// This differs from most Membership classes as the Election Monitor does not
/// need to have established Membership or even be a potential Member of that Group.
///
/// This is intended to be used in cases where THE Leader is more important than MY Leader.
/// For example when a VCU and an SDU are replaced simultaneously, the SDU may validly latch to the
/// replacement VCU rather than the original, but this Monitor will always track the original.
///

#include "ElectionMonitor.h"
#include "AVX3SystemModel/Physical/Units/Unit.h"
#include "HJTypes/Convert.h"

using AVX3::ElectionMonitor;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Models::SystemModels::AVX3;

void ElectionMonitor::CandidateTracker::Drop()
{
    NodeGUID = HamJet::Types::HJTypes::GUID32::None;
    Timer.Stop();
}

void ElectionMonitor::CandidateTracker::Track( const HamJet::Types::HJTypes::GUID32 newNodeGUID, uint32_t expiryTime )
{
    if ( IsInRange( newNodeGUID ) )
    {
        NodeGUID = newNodeGUID;
        Timer.Start( expiryTime );
    }
    else
    {
        HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace, "%s: Invalid node GUID!", __FUNCTION__ );
    }
}

ElectionMonitor::ElectionMonitor() :
    ElectionMonitor::ElectionMonitor( AVX3Types::Group::None )
{
}

ElectionMonitor::ElectionMonitor( AVX3Types::Group leaderGroupToTrack ) :
    _leaderNodeTracker(),
    _currentSystemKey( HamJet::Types::HJTypes::Key32::None ),
    _leadersTrustingMemberCount( 0 ),
    _leaderGroupToTrack( leaderGroupToTrack )
{
}

void ElectionMonitor::SetLeaderGroup( AVX3Types::Group leaderGroupToTrack )
{
    _leaderNodeTracker.Drop();
    for ( auto& tracking : _nonLeaderNodesTracker )
    {
        tracking.Drop();
    }
    _currentSystemKey = HJTypes::Key32::None;
    _leadersTrustingMemberCount = 0;

    _leaderGroupToTrack = leaderGroupToTrack;
}

void ElectionMonitor::CheckTimers()
{
    for ( auto& tracking : _nonLeaderNodesTracker )
    {
        if ( tracking.Timer.IsExpired() )
        {
            // Non leader has timed out and is therefore missing.
            // We can't find the Unit GUID and node number here because the node could have been cleared from the NodeTracker.
            HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace, "%s: Dropping none leader -> NONE!", __FUNCTION__ );
            tracking.Drop();
        }
    }

    if ( _leaderNodeTracker.Timer.IsExpired() )
    {
        // Leader has timed out and is therefore missing
        // Don't try and replace it with the "Non-Leader" here - we'll do that next time we see the "Non-Leader"...
        _leadersTrustingMemberCount = 0;
        _leaderNodeTracker.Drop();
        HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace, "%s: Leader -> NONE!", __FUNCTION__ );
    }
}

ElectionMonitor::CandidateLeaderNodesList ElectionMonitor::CandidateLeaderNodes( GUID28 unitGUID ) const
{
    CandidateLeaderNodesList list;
    for ( auto& tracking : _nonLeaderNodesTracker )
    {
        if ( tracking.NodeGUID != GUID32::None )
        {
            if ( unitGUID == GUID28::None ||
                 unitGUID == Convert::ToUnitGUID( tracking.NodeGUID ) )
            {
                list.Add( tracking.NodeGUID );
            }
        }
    }

    return list;
}

void ElectionMonitor::UpdateLeaderStatus( const HamJet::Types::HJTypes::GUID32 nodeGUID, AVX3Types::Group senderGroup,
                                          AVX3Types::LeadershipState senderState, uint_fast8_t senderTrustCount )
{
    if ( (_leaderGroupToTrack == AVX3Types::Group::None) || (senderGroup != _leaderGroupToTrack) )
    {
        // Not a Leader of the Group Type we're tracking
        return;
    }

    if ( nodeGUID == _leaderNodeTracker.NodeGUID )
    {
        // An update from our glorious Leader!
        if ( (senderState == AVX3Types::LeadershipState::Active) ||
             (senderState == AVX3Types::LeadershipState::StandDown) )
        {
            // Update our tracking of the Trusted Member Count
            // NOTE that we remain latched to the Leader when it goes to Stand-Down too (as that is the behaviour for everything else)
            _leadersTrustingMemberCount = senderTrustCount;
            _leaderNodeTracker.Track( nodeGUID, _LeaderExpiryTimeout );
        }
        else
        {
            // It's not Active any more - remove it from office and demote it to non leader if we have enough space
            _leaderNodeTracker.Drop();
            _leadersTrustingMemberCount = 0;
            if ( auto* pemptySlot = FindEmptyTrackingSlot();
                 pemptySlot != nullptr )
            {
                pemptySlot->Track( nodeGUID, _NonLeaderExpiryTimeout );
                HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace, "%s: Tracking non leader -> %u.%u", __FUNCTION__,
                                                              Convert::ToUnitGUID( nodeGUID ), Convert::ToNodeNumber( nodeGUID ) );
            }
        }
    }
    else if ( ( senderState == AVX3Types::LeadershipState::Active ) &&
              ( ( senderTrustCount > _leadersTrustingMemberCount ) || ( _leaderNodeTracker.NodeGUID == HJTypes::GUID32::None ) ) )
    {
        // This is now our best ACTIVE Leader - store it for later use...
        _leaderNodeTracker.Track( nodeGUID, _LeaderExpiryTimeout );
        HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace, "%s: Leader -> %u.%u", __FUNCTION__,
                                                      Convert::ToUnitGUID( nodeGUID ), Convert::ToNodeNumber( nodeGUID ) );
        _leadersTrustingMemberCount = senderTrustCount;

        // ...remember to remove it from the non leaders
        if ( auto* ptrackedNonLeader = FindTrackedNonLeader( nodeGUID );
             ptrackedNonLeader != nullptr )
        {
            ptrackedNonLeader->Drop();
            HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace, "%s: Dropping none leader %u.%u -> NONE!", __FUNCTION__,
                                                          Convert::ToUnitGUID( nodeGUID ), Convert::ToNodeNumber( nodeGUID ) );
        }
    }
    else if ( auto* ptrackedNonLeader = FindTrackedNonLeader( nodeGUID );
              ptrackedNonLeader != nullptr )
    {
        // This is tracked - refresh
        ptrackedNonLeader->Track( nodeGUID, _NonLeaderExpiryTimeout );
    }
    else if ( auto* pemptySlot = FindEmptyTrackingSlot();
              pemptySlot != nullptr )
    {
        // This is not tracked and we have space.
        // Store as the non leader for later use...
        pemptySlot->Track( nodeGUID, _NonLeaderExpiryTimeout );
        HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace, "%s: Tracking none leader-> %u.%u", __FUNCTION__,
                                                      Convert::ToUnitGUID( nodeGUID ), Convert::ToNodeNumber( nodeGUID ) );
    }
    else
    {
        // Too many too track! Ignore.
    }
}

ElectionMonitor::CandidateTracker* ElectionMonitor::FindTrackedNonLeader( const GUID32 nodeGUID )
{
    for ( auto& tracking : _nonLeaderNodesTracker )
    {
        if ( tracking.NodeGUID == nodeGUID )
        {
            return &tracking;
        }
    }
    return nullptr;
}

ElectionMonitor::CandidateTracker* ElectionMonitor::FindEmptyTrackingSlot()
{
    // Find a null node = empty space!
    return FindTrackedNonLeader( HJTypes::GUID32::None );
}
