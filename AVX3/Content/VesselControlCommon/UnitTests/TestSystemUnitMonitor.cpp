/// Test the SystemUnitMonitor
///

// Includes
#include "gtest/gtest.h"

#include "SystemUnitMonitor.h"
#include "AVX3SystemModel/Layout/RemoteUnitMonitor.h"

using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Protocols;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace AVX3;

class TestSystemUnitMonitor : public testing::Test
{

};

TEST_F( TestSystemUnitMonitor, TestInitialState )
{
    SystemUnitMonitor monitor;

    EXPECT_EQ( 0, monitor.MissingUnitCount() );
    EXPECT_EQ( 0, monitor.UnexpectedUnitCount() );
}

TEST_F( TestSystemUnitMonitor, TestPeerVCUHasNTUMissing )
{

    VesselControlUnit localVCU;
    RemoteController localRemoteController;
    RemoteUnitMonitor localUnitMonitor;
    localRemoteController.LinkSourceOwner( localUnitMonitor );
    localVCU.BindSourceOwner( localRemoteController );

    VesselControlUnit peerVCU;
    RemoteController peerRemoteController;
    RemoteUnitMonitor peerUnitMonitor;
    peerRemoteController.LinkSourceOwner( peerUnitMonitor );
    peerVCU.BindSourceOwner( peerRemoteController );

    AVX3Protocol::UnitStatus message( AVX3Types::UnitType::NTU, GUID28( 100 ),
                        SystemContext::None, NetworkContext::Extension,
                        UnitStatus::Missing );
    peerUnitMonitor.UpdateUnitStatusList( message, &peerVCU.ControlNode(), 1 );

    SystemUnitMonitor monitor;
    monitor.CheckRemoteControllers( &localRemoteController, &peerRemoteController );

    ASSERT_EQ( 1, monitor.MissingUnitCount() );
    {
        auto& missing = monitor.MissingUnit( 0 );
        EXPECT_EQ( AVX3Types::UnitType::NTU, missing.UnitType );
    }
}