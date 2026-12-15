/// Tests the Synchronising Timer.
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Timing/SynchronisingTimer.h"
#include "HamRTime/Timing/TimerManager.h"
#include "HamRTime/Dummies/Timing/MockSystemTick.h"


// Local Functions

using namespace HamJet::RTE::Timing;

class TestSynchronisingTimer : public testing::Test
{
    void SetUp() override
    {
        _calls = 0;
        _last = 0;
    }

    void TearDown() override
    {
    }

protected:
    static uint32_t _calls;
    static uint32_t _last;

    static const int _Accuracy = 1;

    static void Callback()
    {
        _calls++;
        _last = MockSystemTick::GetTickCount();
    }
    static const HamJet::RTE::Patterns::Function<void> _Callback;

    void Spin( uint32_t ms )
    {
        for ( uint32_t i = 0; i < ms; i++ )
        {
            MockSystemTick::Tick();
            TimerManager::TickAll();
        }
    }

    void TryOne( uint32_t period, int32_t offset, uint32_t syncPeriod, uint32_t wait )
    {
        SynchronisingTimer test( _Callback, period, offset );
        Spin( wait );

        for ( int i = 0; i < 28; i++ )
        {
            Spin( syncPeriod );
            test.Sync();
        }
    }

    int GetError( int period )
    {
        int error = _last - MockSystemTick::GetTickCount();

        if ( error < period / 2 )
        {
            error += period;
        }
        return error;
    }
};

uint32_t TestSynchronisingTimer::_calls;
uint32_t TestSynchronisingTimer::_last;
const HamJet::RTE::Patterns::Function<void> TestSynchronisingTimer::_Callback( &TestSynchronisingTimer::Callback );


TEST_F( TestSynchronisingTimer, TestBasic )
{
    SynchronisingTimer test( _Callback, 50 );

    // Not called until it times out
    Spin( 10 );
    // t = 10
    ASSERT_EQ( _calls, 0 );
    Spin( 50 );
    // t = 60, fired
    ASSERT_EQ( _calls, 1 );

    Spin( 30 );
    // t = 90
    ASSERT_EQ( _calls, 1 );

    Spin( 15 );
    // t = 105
    ASSERT_EQ( _calls, 2 );
}

TEST_F( TestSynchronisingTimer, TestNoSync )
{
    SynchronisingTimer sync( _Callback, 50 );

    // Runs even with no incoming sync
    Spin( 205 );
    ASSERT_EQ( _calls, 4 );
}

TEST_F( TestSynchronisingTimer, TestSyncsAhead )
{
    // Pulls back into sync if the timer is ahead of the sync
    TryOne( 50, 0, 50, 10 );
    ASSERT_EQ( _last, MockSystemTick::GetTickCount() );
}

TEST_F( TestSynchronisingTimer, TestSyncsBehind )
{
    // Pulls back into sync if the timer is after of the sync
    TryOne( 50, 0, 50, 50 - 10 );
    ASSERT_EQ( _last, MockSystemTick::GetTickCount() );
}

TEST_F( TestSynchronisingTimer, TestSyncDoubleAhead )
{
    // Synchronises when the timer is twice the sync rate
    TryOne( 25, 0, 50, 5 );
    EXPECT_NEAR( _last, MockSystemTick::GetTickCount(), _Accuracy );
    TryOne( 25, 0, 50, 10 );
    EXPECT_NEAR( _last, MockSystemTick::GetTickCount(), _Accuracy );
    TryOne( 25, 0, 50, 12 );
    EXPECT_NEAR( _last, MockSystemTick::GetTickCount(), _Accuracy );
    TryOne( 25, 0, 50, 13 );
    EXPECT_NEAR( _last, MockSystemTick::GetTickCount(), _Accuracy );
    TryOne( 25, 0, 50, 14 );
    EXPECT_NEAR( GetError( 25 ), 0, _Accuracy );
}

TEST_F( TestSynchronisingTimer, TestSyncDoubleBehind )
{
    // Synchronises when the timer is twice the sync rate
    TryOne( 25, 0, 50, 25 - 5 );
    EXPECT_NEAR( GetError( 25 ), 0, _Accuracy );
    TryOne( 25, 0, 50, 25 - 12 );
    EXPECT_NEAR( _last, MockSystemTick::GetTickCount(), _Accuracy );
}

TEST_F( TestSynchronisingTimer, TestOffset )
{
    // Fires at a configurable time after the event
    SynchronisingTimer sync( _Callback, 50, 10 );

    Spin( 17 );
    for ( int i = 0; i < 50; i++ )
    {
        Spin( 50 );
        sync.Sync();
    }

    const auto calls = _calls;

    Spin( 9 );
    ASSERT_EQ( _calls, calls );
    Spin( 2 );
    ASSERT_EQ( _calls, calls + 1 );
}

TEST_F( TestSynchronisingTimer, TestSlowAhead )
{
    SynchronisingTimer sync( _Callback, 1000, 0, 50 );

    // Put ourselves 469 ms AHEAD
    Spin( 469 );
    // Sync at this point
    sync.Sync();
    // Now see how many runs thru it takes to correct fully
    // Should be 4 (QuantumLeaps) + 1 (maxJump) + 19 (1msec) = 24
    for ( int i = 0; i < 5; i++ )
    {
        Spin( 1000 );
        sync.Sync();
    }
    // After 5 runs thru, we should be 69 ms out
    EXPECT_NEAR( _last, MockSystemTick::GetTickCount(), 70 );

    for ( int i = 0; i < 19; i++ )
    {
        Spin( 1000 );
        sync.Sync();
    }
    // Now we should be in time
    EXPECT_NEAR( _last, MockSystemTick::GetTickCount(), _Accuracy );
}

TEST_F( TestSynchronisingTimer, TestSlowBehind )
{
    SynchronisingTimer sync( _Callback, 1000, 0, 50 );

    // Put ourselves 469 ms BEHIND
    Spin( 1000 - 469 );
    // Sync at this point
    sync.Sync();
    // Now see how many runs thru it takes to correct fully
    // Should be 4 (QuantumLeaps) + 1 (maxJump) + 19 (1msec) = 24
    for ( int i = 0; i < 5; i++ )
    {
        Spin( 1000 );
        sync.Sync();
    }
    // After 5 runs thru, we should be 69 ms out
    EXPECT_NEAR( _last, MockSystemTick::GetTickCount() - 1000, 70 );

    for ( int i = 0; i < 19; i++ )
    {
        Spin( 1000 );
        sync.Sync();
    }
    // Now we should be in time
    EXPECT_NEAR( _last, MockSystemTick::GetTickCount(), _Accuracy );
}
