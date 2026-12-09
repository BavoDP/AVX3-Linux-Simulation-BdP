/// Test the JetSources, JetSteering and JetReverse classes,
/// specifically the DNV requirements that:
/// 1) the control sources come from the micro in control (the mux holder), and
/// 2) the indication sources come from the micro not in control (the mux non-holder)
/// with the allowance that both requirements may be relaxed, to use the other source,
/// in the event the designated source is not available.
///

// Includes
#include "gtest/gtest.h"

#include "AVX3SystemModel/Physical/Units/JetControlUnit.h"

using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Protocols::AVX3Protocol;


// Local Functions
class TestJetSources : public testing::Test
{
public:
    TestJetSources()
    {
        _psourceHeap = new HamJet::RTE::Memory::Heap( _sourceMemory, _RequiredSizeOfSourceHeap );

        _jetSteering.AddLinearJetFeedbackSources( *_psourceHeap );
        _jetReverse.AddLinearJetFeedbackSources( *_psourceHeap );

        _jcu.BindSourceOwner( _jetSteering );
        _jcu.BindSourceOwner( _jetReverse );

    }

    void UpdateFromMessage( LinearJetFeedback& msg, uint8_t sourceNetwork )
    {
        // For the purposes of these test, Node A is assigned to network 0, and B to network 1
        switch ( sourceNetwork )
        {
            case 0:
                JetSteering::UpdateJetFeedbackSources( msg, &_jcu.ControlNodeA(), sourceNetwork );
                JetReverse::UpdateJetFeedbackSources( msg, &_jcu.ControlNodeA(), sourceNetwork );
                break;
            case 1:
                JetSteering::UpdateJetFeedbackSources( msg, &_jcu.ControlNodeB(), sourceNetwork );
                JetReverse::UpdateJetFeedbackSources( msg, &_jcu.ControlNodeB(), sourceNetwork );
                break;
        }
    }
protected:
    JetControlUnit _jcu;

    JetSteering _jetSteering;
    JetReverse _jetReverse;

    static const uint32_t _RequiredSizeOfSourceHeap = 10000;
    uint8_t _sourceMemory[_RequiredSizeOfSourceHeap];
    HamJet::RTE::Memory::Heap* _psourceHeap;
};


// Unit Tests

// This is the basic mux switching test that confirms, under normal operation, the Control
// values follow the mux holder, and the indication values follow the mux non-holder
TEST_F( TestJetSources, TestMuxSwitching )
{
    auto nodeASteering = Signal::FromConstant( 10 );
    auto nodeAReverse = Signal::FromConstant( 20 );
    auto nodeARPM = RPM::FromConstant( 400 );
    auto nodeBSteering = Signal::FromConstant( 11 );
    auto nodeBReverse = Signal::FromConstant( 21 );
    auto nodeBRPM = RPM::FromConstant( 401 );

    EXPECT_NE( nodeASteering, nodeBSteering );
    EXPECT_NE( nodeAReverse, nodeBReverse );
    EXPECT_NE( nodeARPM, nodeBRPM );

    LinearJetFeedback msgAWithMux( PropulsionLineLocation::PortOuter,
                                   true,
                                   IncDec::None, IncDec::None,
                                   nodeASteering, nodeAReverse,
                                   nodeARPM,
                                   true, true, true, true);
    LinearJetFeedback msgBWithMux( PropulsionLineLocation::PortOuter,
                                   true,
                                   IncDec::None, IncDec::None,
                                   nodeBSteering, nodeBReverse,
                                   nodeBRPM,
                                   true, true, true, true );

    LinearJetFeedback msgAWithoutMux( msgAWithMux );
    LinearJetFeedback msgBWithoutMux( msgBWithMux );
    msgAWithoutMux.InControl = false;
    msgBWithoutMux.InControl = false;

    // Sources should be default state to start with (Invalid/Error)
    EXPECT_EQ( _jetSteering.ControlOpenLoopSteeringFeedback(), IncDec::Invalid );
    EXPECT_EQ( _jetSteering.LinearControlSteeringFeedback(), Signal::Error );
    EXPECT_EQ( _jetSteering.ControlShaftSpeed(), RPM::Error );
    EXPECT_EQ( _jetSteering.IndicationOpenLoopSteeringFeedback(), IncDec::Invalid );
    EXPECT_EQ( _jetSteering.LinearIndicationSteeringFeedback(), Signal::Error );
    EXPECT_EQ( _jetSteering.IndicationShaftSpeed(), RPM::Error );
    EXPECT_EQ( _jetReverse.ControlOpenLoopReverseFeedback(), IncDec::Invalid );
    EXPECT_EQ( _jetReverse.LinearControlReverseFeedback(), Signal::Error );
    EXPECT_EQ( _jetReverse.IndicationOpenLoopReverseFeedback(), IncDec::Invalid );
    EXPECT_EQ( _jetReverse.LinearIndicationReverseFeedback(), Signal::Error );

    // A 'with mux' update should update the Latched values, Deputy values won't get updated
    // So Control and Indication should both be using Latched values
    UpdateFromMessage( msgAWithMux, 0 );
    EXPECT_EQ( _jetSteering.ControlOpenLoopSteeringFeedback(), IncDec::None );
    EXPECT_EQ( _jetSteering.LinearControlSteeringFeedback(), nodeASteering );
    EXPECT_EQ( _jetSteering.ControlShaftSpeed(), nodeARPM );
    EXPECT_EQ( _jetSteering.IndicationOpenLoopSteeringFeedback(), IncDec::None );
    EXPECT_EQ( _jetSteering.LinearIndicationSteeringFeedback(), nodeASteering );
    EXPECT_EQ( _jetSteering.IndicationShaftSpeed(), nodeARPM );
    EXPECT_EQ( _jetReverse.ControlOpenLoopReverseFeedback(), IncDec::None );
    EXPECT_EQ( _jetReverse.LinearControlReverseFeedback(), nodeAReverse );
    EXPECT_EQ( _jetReverse.IndicationOpenLoopReverseFeedback(), IncDec::None );
    EXPECT_EQ( _jetReverse.LinearIndicationReverseFeedback(), nodeAReverse );

    // A 'without mux' update should update Deputy values
    // So Control should be using Latched values (from msgA/network0)
    // and Indication should be using Deputy values (from msgB/network1)
    UpdateFromMessage( msgBWithoutMux, 1 );
    EXPECT_EQ( _jetSteering.ControlOpenLoopSteeringFeedback(), IncDec::None );
    EXPECT_EQ( _jetSteering.LinearControlSteeringFeedback(), nodeASteering );
    EXPECT_EQ( _jetSteering.ControlShaftSpeed(), nodeARPM );
    EXPECT_EQ( _jetSteering.IndicationOpenLoopSteeringFeedback(), IncDec::None );
    EXPECT_EQ( _jetSteering.LinearIndicationSteeringFeedback(), nodeBSteering );
    EXPECT_EQ( _jetSteering.IndicationShaftSpeed(), nodeBRPM );
    EXPECT_EQ( _jetReverse.ControlOpenLoopReverseFeedback(), IncDec::None );
    EXPECT_EQ( _jetReverse.LinearControlReverseFeedback(), nodeAReverse );
    EXPECT_EQ( _jetReverse.IndicationOpenLoopReverseFeedback(), IncDec::None );
    EXPECT_EQ( _jetReverse.LinearIndicationReverseFeedback(), nodeBReverse );

    // Test a 'normal' mux switch where the 'with mux update arrives first
    // A 'with mux' update from node B should swap the mux
    // So Control should be using Latched values (from msgB/network1)
    // and Indication should be using Deputy values (from msgA/network0)
    UpdateFromMessage( msgBWithMux, 1 );
    EXPECT_EQ( _jetSteering.ControlOpenLoopSteeringFeedback(), IncDec::None );
    EXPECT_EQ( _jetSteering.LinearControlSteeringFeedback(), nodeBSteering );
    EXPECT_EQ( _jetSteering.ControlShaftSpeed(), nodeBRPM );
    EXPECT_EQ( _jetSteering.IndicationOpenLoopSteeringFeedback(), IncDec::None );
    EXPECT_EQ( _jetSteering.LinearIndicationSteeringFeedback(), nodeASteering );
    EXPECT_EQ( _jetSteering.IndicationShaftSpeed(), nodeARPM );
    EXPECT_EQ( _jetReverse.ControlOpenLoopReverseFeedback(), IncDec::None );
    EXPECT_EQ( _jetReverse.LinearControlReverseFeedback(), nodeBReverse );
    EXPECT_EQ( _jetReverse.IndicationOpenLoopReverseFeedback(), IncDec::None );
    EXPECT_EQ( _jetReverse.LinearIndicationReverseFeedback(), nodeAReverse );

    // and the corresponding 'without mux' update from node A shouldn't change anything
    // So Control should be using Latched values (from msgB/network1)
    // and Indication should be using Deputy values (from msgA/network0)
    UpdateFromMessage( msgAWithoutMux, 0 );
    EXPECT_EQ( _jetSteering.ControlOpenLoopSteeringFeedback(), IncDec::None );
    EXPECT_EQ( _jetSteering.LinearControlSteeringFeedback(), nodeBSteering );
    EXPECT_EQ( _jetSteering.ControlShaftSpeed(), nodeBRPM );
    EXPECT_EQ( _jetSteering.IndicationOpenLoopSteeringFeedback(), IncDec::None );
    EXPECT_EQ( _jetSteering.LinearIndicationSteeringFeedback(), nodeASteering );
    EXPECT_EQ( _jetSteering.IndicationShaftSpeed(), nodeARPM );
    EXPECT_EQ( _jetReverse.ControlOpenLoopReverseFeedback(), IncDec::None );
    EXPECT_EQ( _jetReverse.LinearControlReverseFeedback(), nodeBReverse );
    EXPECT_EQ( _jetReverse.IndicationOpenLoopReverseFeedback(), IncDec::None );
    EXPECT_EQ( _jetReverse.LinearIndicationReverseFeedback(), nodeAReverse );

    // Now test the unusual case where the mux switch is first received
    // as a 'without mux' message from the node that was previously owning
    // the mux (in this case node B)
    // So Control should be using Latched values (from msgA/network0)
    // and Indication should be using Deputy values (from msgB/network1)
    UpdateFromMessage( msgBWithoutMux, 1 );
    EXPECT_EQ( _jetSteering.ControlOpenLoopSteeringFeedback(), IncDec::None );
    EXPECT_EQ( _jetSteering.LinearControlSteeringFeedback(), nodeASteering );
    EXPECT_EQ( _jetSteering.ControlShaftSpeed(), nodeARPM );
    EXPECT_EQ( _jetSteering.IndicationOpenLoopSteeringFeedback(), IncDec::None );
    EXPECT_EQ( _jetSteering.LinearIndicationSteeringFeedback(), nodeBSteering );
    EXPECT_EQ( _jetSteering.IndicationShaftSpeed(), nodeBRPM );
    EXPECT_EQ( _jetReverse.ControlOpenLoopReverseFeedback(), IncDec::None );
    EXPECT_EQ( _jetReverse.LinearControlReverseFeedback(), nodeAReverse );
    EXPECT_EQ( _jetReverse.IndicationOpenLoopReverseFeedback(), IncDec::None );
    EXPECT_EQ( _jetReverse.LinearIndicationReverseFeedback(), nodeBReverse );

    // ... and the corresponding 'with mux' message from node A
    // So Control should be using Latched values (from msgA/network0)
    // and Indication should be using Deputy values (from msgB/network1)
    UpdateFromMessage( msgAWithMux, 0 );
    EXPECT_EQ( _jetSteering.ControlOpenLoopSteeringFeedback(), IncDec::None );
    EXPECT_EQ( _jetSteering.LinearControlSteeringFeedback(), nodeASteering );
    EXPECT_EQ( _jetSteering.ControlShaftSpeed(), nodeARPM );
    EXPECT_EQ( _jetSteering.IndicationOpenLoopSteeringFeedback(), IncDec::None );
    EXPECT_EQ( _jetSteering.LinearIndicationSteeringFeedback(), nodeBSteering );
    EXPECT_EQ( _jetSteering.IndicationShaftSpeed(), nodeBRPM );
    EXPECT_EQ( _jetReverse.ControlOpenLoopReverseFeedback(), IncDec::None );
    EXPECT_EQ( _jetReverse.LinearControlReverseFeedback(), nodeAReverse );
    EXPECT_EQ( _jetReverse.IndicationOpenLoopReverseFeedback(), IncDec::None );
    EXPECT_EQ( _jetReverse.LinearIndicationReverseFeedback(), nodeBReverse );
}

// This test confirms that:
// - in the event an invalid value is produced by the mux holder, the control signals use
//   the deputy values, and
// - in the event an invalid value is produced by the mux non-holder, the indication signals
//   use the latched value
TEST_F( TestJetSources, TestErrorValues )
{
    auto nodeASteering = Signal::FromConstant( 10 );
    auto nodeAReverse = Signal::FromConstant( 20 );
    auto nodeARPM = RPM::FromConstant( 400 );
    auto nodeBSteering = Signal::FromConstant( 11 );
    auto nodeBReverse = Signal::FromConstant( 21 );
    auto nodeBRPM = RPM::FromConstant( 401 );

    EXPECT_NE( nodeASteering, nodeBSteering );
    EXPECT_NE( nodeAReverse, nodeBReverse );
    EXPECT_NE( nodeARPM, nodeBRPM );

    // For this entire test, A will hold the mux
    LinearJetFeedback msgA( PropulsionLineLocation::PortOuter,
        true,
        IncDec::None, IncDec::None,
        nodeASteering, nodeAReverse,
        nodeARPM,
        true, true, true, true );
    LinearJetFeedback msgB( PropulsionLineLocation::PortOuter,
        false,
        IncDec::None, IncDec::None,
        nodeBSteering, nodeBReverse,
        nodeBRPM,
        true, true, true, true );

    LinearJetFeedback msgAWithError( msgA );
    LinearJetFeedback msgBWithError( msgB );
    msgAWithError.OpenLoopSteering = IncDec::Invalid;
    msgAWithError.OpenLoopReverse = IncDec::Invalid;
    msgAWithError.Steering = Signal::Error;
    msgAWithError.Reverse = Signal::Error;
    msgAWithError.ShaftSpeed = RPM::Error;
    msgBWithError.OpenLoopSteering = IncDec::Invalid;
    msgBWithError.OpenLoopReverse = IncDec::Invalid;
    msgBWithError.Steering = Signal::Error;
    msgBWithError.Reverse = Signal::Error;
    msgBWithError.ShaftSpeed = RPM::Error;

    // Sources should be default state to start with (Invalid/Error)
    EXPECT_EQ( _jetSteering.ControlOpenLoopSteeringFeedback(), IncDec::Invalid );
    EXPECT_EQ( _jetSteering.LinearControlSteeringFeedback(), Signal::Error );
    EXPECT_EQ( _jetSteering.ControlShaftSpeed(), RPM::Error );
    EXPECT_EQ( _jetSteering.IndicationOpenLoopSteeringFeedback(), IncDec::Invalid );
    EXPECT_EQ( _jetSteering.LinearIndicationSteeringFeedback(), Signal::Error );
    EXPECT_EQ( _jetSteering.IndicationShaftSpeed(), RPM::Error );
    EXPECT_EQ( _jetReverse.ControlOpenLoopReverseFeedback(), IncDec::Invalid );
    EXPECT_EQ( _jetReverse.LinearControlReverseFeedback(), Signal::Error );
    EXPECT_EQ( _jetReverse.IndicationOpenLoopReverseFeedback(), IncDec::Invalid );
    EXPECT_EQ( _jetReverse.LinearIndicationReverseFeedback(), Signal::Error );

    // Setup to a normal state, with A holding the mux
    // So Control should be using Latched values (from msgA/network0)
    // and Indication should be using Deputy values (from msgB/network1)
    UpdateFromMessage( msgA, 0 );
    UpdateFromMessage( msgB, 1 );
    EXPECT_EQ( _jetSteering.ControlOpenLoopSteeringFeedback(), IncDec::None );
    EXPECT_EQ( _jetSteering.LinearControlSteeringFeedback(), nodeASteering );
    EXPECT_EQ( _jetSteering.ControlShaftSpeed(), nodeARPM );
    EXPECT_EQ( _jetSteering.IndicationOpenLoopSteeringFeedback(), IncDec::None );
    EXPECT_EQ( _jetSteering.LinearIndicationSteeringFeedback(), nodeBSteering );
    EXPECT_EQ( _jetSteering.IndicationShaftSpeed(), nodeBRPM );
    EXPECT_EQ( _jetReverse.ControlOpenLoopReverseFeedback(), IncDec::None );
    EXPECT_EQ( _jetReverse.LinearControlReverseFeedback(), nodeAReverse );
    EXPECT_EQ( _jetReverse.IndicationOpenLoopReverseFeedback(), IncDec::None );
    EXPECT_EQ( _jetReverse.LinearIndicationReverseFeedback(), nodeBReverse );

    // Test Error/Invalid values from the mux holder
    // So Control should be using Deputy values (from msgB/network1)
    // and Indication should also be using Deputy values (from msgB/network1)
    UpdateFromMessage( msgAWithError, 0 );
    EXPECT_EQ( _jetSteering.ControlOpenLoopSteeringFeedback(), IncDec::None );
    EXPECT_EQ( _jetSteering.LinearControlSteeringFeedback(), nodeBSteering );
    EXPECT_EQ( _jetSteering.ControlShaftSpeed(), nodeBRPM );
    EXPECT_EQ( _jetSteering.IndicationOpenLoopSteeringFeedback(), IncDec::None );
    EXPECT_EQ( _jetSteering.LinearIndicationSteeringFeedback(), nodeBSteering );
    EXPECT_EQ( _jetSteering.IndicationShaftSpeed(), nodeBRPM );
    EXPECT_EQ( _jetReverse.ControlOpenLoopReverseFeedback(), IncDec::None );
    EXPECT_EQ( _jetReverse.LinearControlReverseFeedback(), nodeBReverse );
    EXPECT_EQ( _jetReverse.IndicationOpenLoopReverseFeedback(), IncDec::None );
    EXPECT_EQ( _jetReverse.LinearIndicationReverseFeedback(), nodeBReverse );

    // Return to normal
    UpdateFromMessage( msgA, 0 );
    EXPECT_EQ( _jetSteering.ControlOpenLoopSteeringFeedback(), IncDec::None );
    EXPECT_EQ( _jetSteering.LinearControlSteeringFeedback(), nodeASteering );
    EXPECT_EQ( _jetSteering.ControlShaftSpeed(), nodeARPM );
    EXPECT_EQ( _jetSteering.IndicationOpenLoopSteeringFeedback(), IncDec::None );
    EXPECT_EQ( _jetSteering.LinearIndicationSteeringFeedback(), nodeBSteering );
    EXPECT_EQ( _jetSteering.IndicationShaftSpeed(), nodeBRPM );
    EXPECT_EQ( _jetReverse.ControlOpenLoopReverseFeedback(), IncDec::None );
    EXPECT_EQ( _jetReverse.LinearControlReverseFeedback(), nodeAReverse );
    EXPECT_EQ( _jetReverse.IndicationOpenLoopReverseFeedback(), IncDec::None );
    EXPECT_EQ( _jetReverse.LinearIndicationReverseFeedback(), nodeBReverse );

    // Test Error/Invalid values from the mux non-holder
    // So Control should be using Latched values (from msgA/network0)
    // and Indication should also be using Latched values (from msgA/network0)
    UpdateFromMessage( msgBWithError, 1 );
    EXPECT_EQ( _jetSteering.ControlOpenLoopSteeringFeedback(), IncDec::None );
    EXPECT_EQ( _jetSteering.LinearControlSteeringFeedback(), nodeASteering );
    EXPECT_EQ( _jetSteering.ControlShaftSpeed(), nodeARPM );
    EXPECT_EQ( _jetSteering.IndicationOpenLoopSteeringFeedback(), IncDec::None );
    EXPECT_EQ( _jetSteering.LinearIndicationSteeringFeedback(), nodeASteering );
    EXPECT_EQ( _jetSteering.IndicationShaftSpeed(), nodeARPM );
    EXPECT_EQ( _jetReverse.ControlOpenLoopReverseFeedback(), IncDec::None );
    EXPECT_EQ( _jetReverse.LinearControlReverseFeedback(), nodeAReverse );
    EXPECT_EQ( _jetReverse.IndicationOpenLoopReverseFeedback(), IncDec::None );
    EXPECT_EQ( _jetReverse.LinearIndicationReverseFeedback(), nodeAReverse );
}
