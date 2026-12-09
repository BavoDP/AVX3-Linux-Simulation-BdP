/// Tests the expiry timer.
///
/// @file   TestExpiryTimer.cpp
/// @date   08/01/2008
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HamRTime/Dummies/Timing/MockSystemTick.h"
// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions
using namespace HamJet::RTE::Timing;

class TestExpiryTimer : public testing::Test
{
protected:
    uint32_t TimerOff( const ExpiryTimer& timer )
    {
        return timer.TimerOff;
    }
};

TEST_F( TestExpiryTimer, TestInitial )
{
    // WHEN1: Create a timer without giving a timeout
    // THEN1: Timer is not running and not expired

    ExpiryTimer ex;

    ASSERT_FALSE( ex.IsRunning() );
    ASSERT_FALSE( ex.IsExpired() );
}

TEST_F( TestExpiryTimer, TestTimeout )
{
    // WHEN1: Create a timer and start with a 200 ms timeout
    // THEN1: Timer is running and not expired. The remaining time is 200 ms
    // WHEN2: 50 ms has passed
    // THEN2: Timer is not expired and has remaining time 150 ms
    // WHEN3: 200 ms has passed
    // THEN3: Timer is still running but expired. The Remaining time is 0 ms
    // WHEN4: Stop the timer
    // THEN4: Timer is not running and not expired
    // WHEN5: Start the timer with 200 ms timeout and 200ms has passed
    // THEN5: Timer is expired

    // 1
    ExpiryTimer ex;

    ex.Start( 200 );
    ASSERT_TRUE( ex.IsRunning() );
    ASSERT_FALSE( ex.IsExpired() );
    ASSERT_EQ( ex.Remaining(), 200 );

    // 2
    MockSystemTick::Wait( 50 );
    ASSERT_FALSE( ex.IsExpired() );
    ASSERT_EQ( ex.Remaining(), 150 );

    // 3
    MockSystemTick::Wait( 200 );
    ASSERT_TRUE( ex.IsExpired() );
    ASSERT_TRUE( ex.IsRunning() );
    ASSERT_EQ( ex.Remaining(), 0 );

    // 4
    ex.Stop();
    ASSERT_FALSE( ex.IsRunning() );
    ASSERT_FALSE( ex.IsExpired() );

    // 5
    ex.Start( 200 );
    ASSERT_TRUE( ex.IsRunning() );
    ASSERT_FALSE( ex.IsExpired() );
    MockSystemTick::Wait( 200 );
    ASSERT_TRUE( ex.IsExpired() );
}

TEST_F( TestExpiryTimer, TestTickWrap )
{
    // WHEN1: SystemTick is 2 ms less than the SystemTick wrapping point
    //        Start the timer with 5 ms timeout
    // THEN1: Timer is not expired for the next 4 ticks/ms.
    //        Timer is expired after the 5th tick

    ExpiryTimer ex;
    uint32_t tick = SystemTick::GetTickCount();

    // Spin it till it's 2 ms less than wrapping.
    MockSystemTick::Spin( 0 - tick - 2 );

    // Should handle wrapping fine.
    ex.Start( 5 );
    ASSERT_FALSE( ex.IsExpired() );
    MockSystemTick::Tick();
    ASSERT_FALSE( ex.IsExpired() );
    MockSystemTick::Tick();
    ASSERT_FALSE( ex.IsExpired() );
    MockSystemTick::Tick();
    ASSERT_FALSE( ex.IsExpired() );
    MockSystemTick::Tick();
    ASSERT_FALSE( ex.IsExpired() );
    MockSystemTick::Tick();
    ASSERT_TRUE( ex.IsExpired() );
}

TEST_F( TestExpiryTimer, TestDiscontinuity )
{
    // WHEN1: SystemTick is 200 ms less than 'Timer Off'
    //        Start a timer with 200 ms timeout
    // THEN1: Timer is running and not expired
    // WHEN2: 200 ms has passed
    // THEN2: Timer is not expired
    // WHEN3: 1 ms has passed
    // THEN3: Timer is expired

    ExpiryTimer ex;
    uint32_t tick = SystemTick::GetTickCount();

    // Spin it till it's 200 ms less than 'Timer Off'.
    MockSystemTick::Spin( TimerOff( ex ) - tick - 200 );

    // 1
    ex.Start( 200 );
    ASSERT_TRUE( ex.IsRunning() );
    ASSERT_FALSE( ex.IsExpired() );

    // 2
    MockSystemTick::Wait( 200 );
    ASSERT_FALSE( ex.IsExpired() );

    // 3
    MockSystemTick::Tick();
    ASSERT_TRUE( ex.IsExpired() );
}

TEST_F( TestExpiryTimer, TestMaxTimeout )
{
    // WHEN1: Start a timer with INT32_MAX ms timeout
    // THEN1: Timer is running and not expired
    // WHEN2: Start the timer again with UINT32_MAX ms timeout
    // THEN2: DEBUG_ASSERT!

    // 1
    ExpiryTimer ex( INT32_MAX );
    ASSERT_TRUE( ex.IsRunning() );
    ASSERT_FALSE( ex.IsExpired() );

    // 2
    ASSERT_DEBUG_DEATH( ex.Start(UINT32_MAX), ".*" );
}

TEST_F( TestExpiryTimer, TestZeroTimeout )
{
    // WHEN1: Start a timer with 0 ms timeout
    // THEN1: Timer is running and already expired
    // WHEN2: Start a timer with 0 ms timeout when SystemTick is not zero
    // THEN2: Timer is running and already expired

    // 1
    ExpiryTimer ex( 0 );
    ASSERT_TRUE( ex.IsRunning() );
    ASSERT_TRUE( ex.IsExpired() );

    // 2
    MockSystemTick::Spin(10);
    ex.Start(0);
    ASSERT_TRUE( ex.IsRunning() );
    ASSERT_TRUE( ex.IsExpired() );
}

TEST_F( TestExpiryTimer, TestShortenRemaining )
{
    // WHEN1: Start a timer with 100 ms timeout, 50 ms has passed and update the timeout to 20ms
    // THEN1: 20ms has passed, timer is expired

    // WHEN2: Start a timer with 100 ms timeout, 50 ms has passed then try shortening the remaining to 100ms.
    // THEN2: 50ms has passed, timer is expired. 100ms is greater than the remaining 50ms - shorten remaining had no effect.

    // 1
    ExpiryTimer ex( 100 );
    MockSystemTick::Spin( 50 );
    ASSERT_TRUE( ex.IsRunning() );
    ASSERT_FALSE( ex.IsExpired() );

    ex.StartIfNotAlreadyRunningOrShortenRemaining( 20 );
    ASSERT_FALSE( ex.IsExpired() );

    MockSystemTick::Spin( 20 );
    ASSERT_TRUE( ex.IsRunning() );
    ASSERT_TRUE( ex.IsExpired() );

    // 2
    ex.Start( 100 );
    MockSystemTick::Spin( 50 );
    ASSERT_TRUE( ex.IsRunning() );
    ASSERT_FALSE( ex.IsExpired() );

    ex.StartIfNotAlreadyRunningOrShortenRemaining( 100 );
    ASSERT_FALSE( ex.IsExpired() );

    MockSystemTick::Spin( 50 );
    ASSERT_TRUE( ex.IsRunning() );
    ASSERT_TRUE( ex.IsExpired() );
}
