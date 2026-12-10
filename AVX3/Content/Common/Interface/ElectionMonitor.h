/// Monitors the Leadership of a Group and reports the rightful Leader.
/// This differs from most Membership classes as the Election Monitor does not
/// need to have established Membership or even be a potential Member of that Group.
///
/// This is intended to be used in cases where THE Leader is more important than MY Leader.
/// For example when a VCU and an SDU are replaced simultaneously, the SDU may validly latch to the
/// replacement VCU rather than the original, but this Monitor will always track the original.
///

#pragma once

#include "AVX3SystemModel/Physical/Nodes/Node.h"
#include "AVX3Protocol/Protocol.h"
#include "HJNetworkComms/NetworkPort.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HamRTime/Collections/List.h"

namespace AVX3
{
class ElectionMonitor
{
public:
    struct CandidateTracker
    {
        CandidateTracker() :
            NodeGUID( HamJet::Types::HJTypes::GUID32::None )
        {}

        HamJet::Types::HJTypes::GUID32 NodeGUID;
        HamJet::RTE::Timing::ExpiryTimer Timer;

        ///  Drop tracking
        ///
        void Drop();

        /// Start tracking
        ///
        void Track( const HamJet::Types::HJTypes::GUID32 newNodeGUID, uint32_t expiryTime );
    };

    // Constructors
    ElectionMonitor();
    explicit ElectionMonitor( HamJet::Types::AVX3Types::Group leaderGroupToTrack );

    /// Set the Group Type we wish to track the Leader of
    ///
    void SetLeaderGroup( HamJet::Types::AVX3Types::Group leaderGroupToTrack );

    /// Check the Leader expiry timers
    ///
    void CheckTimers();

    /// Return the currently followed "Leader" Node (if any)
    ///
    const HamJet::Types::HJTypes::GUID32 RightfulLeaderNode() const { return _leaderNodeTracker.NodeGUID; }

    // NOTE: Supports up to 3 non leader nodes
    static constexpr uint32_t MaxNonLeaderCount = 3;
    using CandidateLeaderNodesList = HamJet::RTE::Collections::FixedSizeList<HamJet::Types::HJTypes::GUID32, MaxNonLeaderCount>;
    /// Return a list of detected "Leader" Nodes that we are NOT following (if any) from a particular unit
    /// Passing with no parameters (or GUID28::None) will return the entire Candidate (read as 'not-leading') list. This is used for unit-tests,
    /// but probably not useful otherwise.
    ///
    CandidateLeaderNodesList CandidateLeaderNodes( HamJet::Types::HJTypes::GUID28 unitGUID = HamJet::Types::HJTypes::GUID28::None ) const;

    /// Return the leader's trusting member count
    ///
    uint32_t LeadersTrustingMemberCount() const { return _leadersTrustingMemberCount; }

    /// Update the Leadership Status of a Leader this class has been told to track
    /// Called on reception of LeadershipStatus
    void UpdateLeaderStatus( const HamJet::Types::HJTypes::GUID32 nodeGUID,
                             HamJet::Types::AVX3Types::Group senderGroup,
                             HamJet::Types::AVX3Types::LeadershipState senderState,
                             uint_fast8_t senderTrustCount );

private:
    /// True to turn debug/trace messages on.
    static const bool _Trace = true;

    CandidateTracker _leaderNodeTracker;
    CandidateTracker _nonLeaderNodesTracker[MaxNonLeaderCount];

    // Timeout after three missed messages.
    // LeadershipStatus is sent every 50 ms for Active Leaders, and every second for Non-Active Leaders
    static constexpr uint32_t _LeaderExpiryTimeout = 200;
    static constexpr uint32_t _NonLeaderExpiryTimeout = 3000;

    HamJet::Types::HJTypes::Key32 _currentSystemKey;
    uint8_t _leadersTrustingMemberCount;
    HamJet::Types::AVX3Types::Group _leaderGroupToTrack;

    ElectionMonitor::CandidateTracker* FindTrackedNonLeader( const HamJet::Types::HJTypes::GUID32 nodeGUID );
    CandidateTracker* FindEmptyTrackingSlot();
};
}
