/// Test the Control Sync Client.
///
/// NOTE that this does NOT attempt to test the time synchronisation aspect at all - that is expected to
/// be covered by the SynchronisingTimer Unit Tests.
/// This effectively only tests the 'Count' synchronisation and Trigger generation.
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HamRTime/Dummies/Timing/MockSystemTick.h"
#include "HamRTime/Timing/TimerManager.h"

#include "ControlSyncClient.h"

using namespace AVX3;
using namespace HamJet::RTE::Timing;


class TestControlSyncClient : public testing::Test
{
public:
    static void HandleDemandSync() { _demandSyncs++; }
    static void HandleInputSync() { _inputSyncs++; }

protected:

    void SetUp() override
    {
        _demandSyncs = _inputSyncs = 0;
        while ( _demandSyncs == 0 )
        {
            Spin( 1 );
        }
        // Just fired - now we know where we are so we know what we need to Sync to
        ControlSyncClient::Synchronise( 19 );
        _demandSyncs = _inputSyncs = 0;
    }
    void TearDown() override {}

    void Spin( uint32_t ms )
    {
        for ( uint32_t i = 0; i < ms; i++ )
        {
            MockSystemTick::Tick();
            HamJet::RTE::Timing::TimerManager::TickAll();
        }
    }

    static uint32_t _demandSyncs;
    static uint32_t _inputSyncs;
};

uint32_t TestControlSyncClient::_demandSyncs = 0;
uint32_t TestControlSyncClient::_inputSyncs = 0;

TEST_F( TestControlSyncClient, TestBasic )
{
    ASSERT_EQ( _demandSyncs, 0 );
    ASSERT_EQ( _inputSyncs, 0 );
    ASSERT_EQ( ControlSyncClient::Count(), 0 );

    Spin( 50 );
    EXPECT_EQ( _demandSyncs, 1 );
    EXPECT_EQ( _inputSyncs, 0 );
    EXPECT_EQ( ControlSyncClient::Count(), 1 );

    Spin( 50 );
    EXPECT_EQ( _demandSyncs, 1 );
    EXPECT_EQ( _inputSyncs, 1 );
    EXPECT_EQ( ControlSyncClient::Count(), 2 );
}

TEST_F( TestControlSyncClient, TestSimpleSync )
{
    ASSERT_EQ( _demandSyncs, 0 );
    ASSERT_EQ( _inputSyncs, 0 );
    ASSERT_EQ( ControlSyncClient::Count(), 0 );

    Spin( 40 );
    // Sync comes in 10 ms BEFORE a Trigger - 'Count' is adopted and then increments normally
    ControlSyncClient::Synchronise( 7 );
    ASSERT_EQ( ControlSyncClient::Count(), 7 );
    Spin( 20 );
    // Trigger '7' will have occurred - an Input Sync
    EXPECT_EQ( _demandSyncs, 0 );
    EXPECT_EQ( _inputSyncs, 1 );
    EXPECT_EQ( ControlSyncClient::Count(), 8 );

    Spin( 50 );
    // Trigger '8' will have occurred - a Demand Sync
    // Sync comes in 10 ms AFTER a Trigger - 'Count + 1' is adopted and then increments normally
    ControlSyncClient::Synchronise( 13 );
    ASSERT_EQ( ControlSyncClient::Count(), 14 );
    Spin( 60 );
    // Trigger '14' will have occurred - a Demand Sync
    EXPECT_EQ( _demandSyncs, 2 );
    EXPECT_EQ( _inputSyncs, 1 );
    EXPECT_EQ( ControlSyncClient::Count(), 15 );
}

TEST_F( TestControlSyncClient, TestEarlySyncLateEvent )
{
    ASSERT_EQ( _demandSyncs, 0 );
    ASSERT_EQ( _inputSyncs, 0 );
    ASSERT_EQ( ControlSyncClient::Count(), 0 );

    Spin( 50 );
    ASSERT_EQ( ControlSyncClient::Count(), 1 );

    Spin( 49 );
    // Sync comes in 1 ms BEFORE the Trigger
    ControlSyncClient::Synchronise( 1 );
    // Check that we are synced to the number we should use for the next Trigger
    ASSERT_EQ( ControlSyncClient::Count(), 1 );
    Spin( 1 );
    // ... and now we've Triggered and incremented
    EXPECT_EQ( _demandSyncs, 1 );
    EXPECT_EQ( _inputSyncs, 1 );
    EXPECT_EQ( ControlSyncClient::Count(), 2 );

    // Spin to JUST AFTER the half-way point
    Spin( 26 );
    ControlSyncClient::Synchronise( 2 );
    // Check it gets treated as an "Early Sync"
    ASSERT_EQ( ControlSyncClient::Count(), 2 );
    Spin( 25 );
    EXPECT_EQ( _demandSyncs, 2 );
    EXPECT_EQ( _inputSyncs, 1 );
    EXPECT_EQ( ControlSyncClient::Count(), 3 );
}

TEST_F( TestControlSyncClient, TestEarlyEventLateSync )
{
    ASSERT_EQ( _demandSyncs, 0 );
    ASSERT_EQ( _inputSyncs, 0 );
    ASSERT_EQ( ControlSyncClient::Count(), 0 );

    Spin( 50 );
    ASSERT_EQ( ControlSyncClient::Count(), 1 );

    Spin( 1 );
    // Sync comes in 1 ms AFTER the Trigger
    ControlSyncClient::Synchronise( 0 );
    // Check that we are synced to the number we should use for the next Trigger
    ASSERT_EQ( ControlSyncClient::Count(), 1 );
    Spin( 49 );
    // ... and now we've Triggered and incremented
    EXPECT_EQ( _demandSyncs, 1 );
    EXPECT_EQ( _inputSyncs, 1 );
    EXPECT_EQ( ControlSyncClient::Count(), 2 );

    // Spin to EXACTLY the half-way point
    Spin( 25 );
    ControlSyncClient::Synchronise( 1 );
    // Check it gets treated as an "Early Event"
    ASSERT_EQ( ControlSyncClient::Count(), 2 );
    Spin( 25 );
    EXPECT_EQ( _demandSyncs, 2 );
    EXPECT_EQ( _inputSyncs, 1 );
    EXPECT_EQ( ControlSyncClient::Count(), 3 );
}


//
// Mock the ControlSyncClient Trigger functions
//

void AVX3::ControlSyncClient::SyncDemandAndOutput()
{
    TestControlSyncClient::HandleDemandSync();
}

void AVX3::ControlSyncClient::SyncInputAndFeedback()
{
    TestControlSyncClient::HandleInputSync();
}
