/// Test the Election Monitor
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HamRTime/Dummies/Timing/MockSystemTick.h"

#include "ElectionMonitor.h"
#include "AVX3SystemModel/SystemModel.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::RTE::Timing;


class TestElectionMonitor : public testing::Test
{

    void SetUp() override
    {
        _ccus[0].SetUnitGUID( _guids[0] );
        _ccus[1].SetUnitGUID( _guids[1] );

        _vcus[0].SetUnitGUID( _guids[0] );
        _vcus[1].SetUnitGUID( _guids[1] );
    }

protected:
    CombinedControlUnit _ccus[2];
    VesselControlUnit _vcus[2];
    const HJTypes::GUID28 _guids[2]{ HJTypes::GUID28( 1 ), HJTypes::GUID28( 2 ) };
};


TEST_F( TestElectionMonitor, TestInitialState )
{
    // WHEN 1: create an ElectionMonitor
    ElectionMonitor monitor( AVX3Types::Group::Vessel );

    // THEN 1: no right full leader node
    //        leader's trusting member count is zero
    //        no candidate leader nodes

    EXPECT_EQ( monitor.RightfulLeaderNode(), HJTypes::GUID32::None );
    EXPECT_EQ( monitor.LeadersTrustingMemberCount(), 0 );
    EXPECT_EQ( monitor.CandidateLeaderNodes( _guids[0] ).Count(), 0 );
    EXPECT_EQ( monitor.CandidateLeaderNodes( _guids[1] ).Count(), 0 );
    EXPECT_EQ( monitor.CandidateLeaderNodes().Count(), 0 );
}

TEST_F( TestElectionMonitor, TestSingleJetCCU )
{
    // WHEN 1: single CCU system, one Active and one Reserve
    ElectionMonitor monitor( Group::Vessel );
    monitor.UpdateLeaderStatus( _ccus[0].ControlNodeA().NodeGUID(), Group::Vessel, AVX3Types::LeadershipState::Active, 10 );
    monitor.UpdateLeaderStatus( _ccus[0].ControlNodeB().NodeGUID(), Group::Vessel, AVX3Types::LeadershipState::Reserve, 10 );

    // THEN 1: Active node is the RightfulLeader, Reserve node is the CandidateLeader.
    EXPECT_EQ( monitor.RightfulLeaderNode(), _ccus[0].ControlNodeA().NodeGUID() );
    EXPECT_EQ( monitor.LeadersTrustingMemberCount(), 10 );
    EXPECT_EQ( monitor.CandidateLeaderNodes().Count(), 1 );
    EXPECT_EQ( *( monitor.CandidateLeaderNodes().Item( 0 ) ), _ccus[0].ControlNodeB().NodeGUID() );

    // WHEN 2: no further leader status update for just over the active leader expiry time
    MockSystemTick::Spin( 201 );
    monitor.CheckTimers();

    // THEN 2: we don't have a RightfulLeader
    EXPECT_EQ( monitor.RightfulLeaderNode(), HJTypes::GUID32::None );
    EXPECT_EQ( monitor.LeadersTrustingMemberCount(), 0 );

    // WHEN 3: leader status update, then LeadershipState swapped
    monitor.UpdateLeaderStatus( _ccus[0].ControlNodeA().NodeGUID(), Group::Vessel, AVX3Types::LeadershipState::Active, 10 );
    monitor.UpdateLeaderStatus( _ccus[0].ControlNodeB().NodeGUID(), Group::Vessel, AVX3Types::LeadershipState::Reserve, 10 );
    MockSystemTick::Spin( 50 );
    monitor.CheckTimers();
    monitor.UpdateLeaderStatus( _ccus[0].ControlNodeA().NodeGUID(), Group::Vessel, AVX3Types::LeadershipState::Reserve, 10 );
    monitor.UpdateLeaderStatus( _ccus[0].ControlNodeB().NodeGUID(), Group::Vessel, AVX3Types::LeadershipState::Active, 10 );

    // THEN 3: RightfulLeader now goes to node B
    EXPECT_EQ( monitor.RightfulLeaderNode(), _ccus[0].ControlNodeB().NodeGUID() );
    EXPECT_EQ( monitor.LeadersTrustingMemberCount(), 10 );
    EXPECT_EQ( monitor.CandidateLeaderNodes().Count(), 1 );
    EXPECT_EQ( *( monitor.CandidateLeaderNodes().Item( 0 ) ), _ccus[0].ControlNodeA().NodeGUID() );

    // WHEN 4: no further leader status update for just over the non leader expiry time
    MockSystemTick::Spin( 3'001 );
    monitor.CheckTimers();

    // THEN 4: we don't have a RightfulLeader nor any CandidateLeaders
    EXPECT_EQ( monitor.RightfulLeaderNode(), HJTypes::GUID32::None );
    EXPECT_EQ( monitor.LeadersTrustingMemberCount(), 0 );
    EXPECT_EQ( monitor.CandidateLeaderNodes().Count(), 0 );
}

TEST_F( TestElectionMonitor, TestVCU )
{
    // WHEN 1: single CCU system, one Active and one Standby
    ElectionMonitor monitor( Group::Vessel );
    monitor.UpdateLeaderStatus( _vcus[0].ControlNode().NodeGUID(), Group::Vessel, AVX3Types::LeadershipState::Active, 10 );
    monitor.UpdateLeaderStatus( _vcus[1].ControlNode().NodeGUID(), Group::Vessel, AVX3Types::LeadershipState::Standby, 10 );

    // THEN 1: Active node is the RightfulLeader, Standby node is the CandidateLeader.
    EXPECT_EQ( monitor.RightfulLeaderNode(), _vcus[0].ControlNode().NodeGUID() );
    EXPECT_EQ( monitor.LeadersTrustingMemberCount(), 10 );
    EXPECT_EQ( monitor.CandidateLeaderNodes().Count(), 1 );
    EXPECT_EQ( *( monitor.CandidateLeaderNodes().Item( 0 ) ), _vcus[1].ControlNode().NodeGUID() );

    // WHEN 2: no further leader status update for just over the active leader expiry time
    MockSystemTick::Spin( 201 );
    monitor.CheckTimers();

    // THEN 2: we don't have a RightfulLeader
    EXPECT_EQ( monitor.RightfulLeaderNode(), HJTypes::GUID32::None );
    EXPECT_EQ( monitor.LeadersTrustingMemberCount(), 0 );

    // WHEN 3: leader status update, then LeadershipState swapped
    monitor.UpdateLeaderStatus( _vcus[0].ControlNode().NodeGUID(), Group::Vessel, AVX3Types::LeadershipState::Active, 10 );
    monitor.UpdateLeaderStatus( _vcus[1].ControlNode().NodeGUID(), Group::Vessel, AVX3Types::LeadershipState::Standby, 10 );
    MockSystemTick::Spin( 50 );
    monitor.CheckTimers();
    monitor.UpdateLeaderStatus( _vcus[0].ControlNode().NodeGUID(), Group::Vessel, AVX3Types::LeadershipState::Standby, 10 );
    monitor.UpdateLeaderStatus( _vcus[1].ControlNode().NodeGUID(), Group::Vessel, AVX3Types::LeadershipState::Active, 10 );

    // THEN 3: RightfulLeader now goes to node B
    EXPECT_EQ( monitor.RightfulLeaderNode(), _vcus[1].ControlNode().NodeGUID() );
    EXPECT_EQ( monitor.LeadersTrustingMemberCount(), 10 );
    EXPECT_EQ( monitor.CandidateLeaderNodes().Count(), 1 );
    EXPECT_EQ( *( monitor.CandidateLeaderNodes().Item( 0 ) ), _vcus[0].ControlNode().NodeGUID() );

    // WHEN 4: no further leader status update for just over the non leader expiry time
    MockSystemTick::Spin( 3'001 );
    monitor.CheckTimers();

    // THEN 4: we don't have a RightfulLeader nor any CandidateLeaders
    EXPECT_EQ( monitor.RightfulLeaderNode(), HJTypes::GUID32::None );
    EXPECT_EQ( monitor.LeadersTrustingMemberCount(), 0 );
    EXPECT_EQ( monitor.CandidateLeaderNodes().Count(), 0 );
}

TEST_F( TestElectionMonitor, TestTwinJetCCU )
{
    // WHEN 1: twin CCU system, one Active, one Standby and two Reserve
    ElectionMonitor monitor( Group::Vessel );
    monitor.UpdateLeaderStatus( _ccus[0].ControlNodeA().NodeGUID(), Group::Vessel, AVX3Types::LeadershipState::Active, 10 );
    monitor.UpdateLeaderStatus( _ccus[0].ControlNodeB().NodeGUID(), Group::Vessel, AVX3Types::LeadershipState::Reserve, 10 );
    monitor.UpdateLeaderStatus( _ccus[1].ControlNodeA().NodeGUID(), Group::Vessel, AVX3Types::LeadershipState::Standby, 10 );
    monitor.UpdateLeaderStatus( _ccus[1].ControlNodeB().NodeGUID(), Group::Vessel, AVX3Types::LeadershipState::Reserve, 10 );

    // THEN 1: Active node is the RightfulLeader, all other nodes are the CandidateLeaders.
    EXPECT_EQ( monitor.RightfulLeaderNode(), _ccus[0].ControlNodeA().NodeGUID() );
    EXPECT_EQ( monitor.LeadersTrustingMemberCount(), 10 );
    EXPECT_EQ( monitor.CandidateLeaderNodes().Count(), 3 );
    EXPECT_EQ( *( monitor.CandidateLeaderNodes().Item( 0 ) ), _ccus[0].ControlNodeB().NodeGUID() );
    EXPECT_EQ( *( monitor.CandidateLeaderNodes().Item( 1 ) ), _ccus[1].ControlNodeA().NodeGUID() );
    EXPECT_EQ( *( monitor.CandidateLeaderNodes().Item( 2 ) ), _ccus[1].ControlNodeB().NodeGUID() );

    // WHEN 2: no further leader status update for just over the active leader expiry time
    MockSystemTick::Spin( 201 );
    monitor.CheckTimers();

    // THEN 2: we don't have a RightfulLeader
    EXPECT_EQ( monitor.RightfulLeaderNode(), HJTypes::GUID32::None );
    EXPECT_EQ( monitor.LeadersTrustingMemberCount(), 0 );

    // WHEN 3: leader status update, then LeadershipState swapped
    monitor.UpdateLeaderStatus( _ccus[0].ControlNodeA().NodeGUID(), Group::Vessel, AVX3Types::LeadershipState::Active, 10 );
    monitor.UpdateLeaderStatus( _ccus[0].ControlNodeB().NodeGUID(), Group::Vessel, AVX3Types::LeadershipState::Reserve, 10 );
    monitor.UpdateLeaderStatus( _ccus[1].ControlNodeA().NodeGUID(), Group::Vessel, AVX3Types::LeadershipState::Standby, 10 );
    monitor.UpdateLeaderStatus( _ccus[1].ControlNodeB().NodeGUID(), Group::Vessel, AVX3Types::LeadershipState::Reserve, 10 );
    MockSystemTick::Spin( 50 );
    monitor.CheckTimers();
    monitor.UpdateLeaderStatus( _ccus[0].ControlNodeA().NodeGUID(), Group::Vessel, AVX3Types::LeadershipState::Reserve, 10 );
    monitor.UpdateLeaderStatus( _ccus[0].ControlNodeB().NodeGUID(), Group::Vessel, AVX3Types::LeadershipState::Active, 10 );
    monitor.UpdateLeaderStatus( _ccus[1].ControlNodeA().NodeGUID(), Group::Vessel, AVX3Types::LeadershipState::Standby, 10 );
    monitor.UpdateLeaderStatus( _ccus[1].ControlNodeB().NodeGUID(), Group::Vessel, AVX3Types::LeadershipState::Reserve, 10 );

    // THEN 3: RightfulLeader now goes to node B of unit 0
    EXPECT_EQ( monitor.RightfulLeaderNode(), _ccus[0].ControlNodeB().NodeGUID() );
    EXPECT_EQ( monitor.LeadersTrustingMemberCount(), 10 );
    // NOTE: here we expect count is 2. When we dropped the leader, there is no space in monitor
    //       to track this node before we have the update from the Active leader.
    //       This will be tracked on the next round of update.
    EXPECT_EQ( monitor.CandidateLeaderNodes().Count(), 2 );
    EXPECT_EQ( *( monitor.CandidateLeaderNodes().Item( 0 ) ), _ccus[1].ControlNodeA().NodeGUID() );
    EXPECT_EQ( *( monitor.CandidateLeaderNodes().Item( 1 ) ), _ccus[1].ControlNodeB().NodeGUID() );

    // WHEN 4: receive another round of updates
    monitor.UpdateLeaderStatus( _ccus[0].ControlNodeA().NodeGUID(), Group::Vessel, AVX3Types::LeadershipState::Reserve, 10 );
    monitor.UpdateLeaderStatus( _ccus[0].ControlNodeB().NodeGUID(), Group::Vessel, AVX3Types::LeadershipState::Active, 10 );
    monitor.UpdateLeaderStatus( _ccus[1].ControlNodeA().NodeGUID(), Group::Vessel, AVX3Types::LeadershipState::Standby, 10 );
    monitor.UpdateLeaderStatus( _ccus[1].ControlNodeB().NodeGUID(), Group::Vessel, AVX3Types::LeadershipState::Reserve, 10 );

    // THEN 4: all other nodes are CandidateLeaderNodes
    EXPECT_EQ( *( monitor.CandidateLeaderNodes().Item( 0 ) ), _ccus[0].ControlNodeA().NodeGUID() );
    EXPECT_EQ( *( monitor.CandidateLeaderNodes().Item( 1 ) ), _ccus[1].ControlNodeA().NodeGUID() );
    EXPECT_EQ( *( monitor.CandidateLeaderNodes().Item( 2 ) ), _ccus[1].ControlNodeB().NodeGUID() );

    // WHEN 5: no further leader status update for just over the non leader expiry time
    MockSystemTick::Spin( 3'001 );
    monitor.CheckTimers();

    // THEN 5: we don't have a RightfulLeader nor any CandidateLeaders
    EXPECT_EQ( monitor.RightfulLeaderNode(), HJTypes::GUID32::None );
    EXPECT_EQ( monitor.LeadersTrustingMemberCount(), 0 );
    EXPECT_EQ( monitor.CandidateLeaderNodes().Count(), 0 );
}
