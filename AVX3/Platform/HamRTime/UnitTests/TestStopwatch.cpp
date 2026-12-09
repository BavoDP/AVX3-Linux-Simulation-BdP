/// Tests the stopwatch.
///
/// @file   TestStopwatch.cpp
/// @date   03/07/2018
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Timing/Stopwatch.h"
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

class TestStopwatch : public testing::Test
{
};

TEST_F( TestStopwatch, TestInitial )
{
    // WHEN 1: Create a new stopwatch
    // THEN 1: Stopwatch is not running

    Stopwatch stopwatch;
    ASSERT_FALSE( stopwatch.IsRunning() );
}

TEST_F( TestStopwatch, TestElapsedTime )
{
    // WHEN 1: Create a new stopwatch and start the stopwatch
    // THEN 1: Stopwatch is running
    // WHEN 2: 20ms has passed
    // THEN 2: Stopwatch measures 20ms has elapsed
    // WHEN 3: Restart stopwatch
    // THEN 3: Stopwatch is running and shows 0ms has elapsed
    // WHEN 4: Reset/Stop stopwatch
    // THEN 4: Stopwatch is not running

    // 1
    Stopwatch stopwatch;
    stopwatch.Start();
    ASSERT_TRUE( stopwatch.IsRunning() );

    // 2
    MockSystemTick::Wait( 20 );
    ASSERT_TRUE( stopwatch.IsRunning() );
    ASSERT_EQ( stopwatch.ElapsedMilliseconds(), 20 );

    //3
    stopwatch.Restart();
    ASSERT_TRUE( stopwatch.IsRunning() );
    ASSERT_EQ( stopwatch.ElapsedMilliseconds(), 0 );

    // 4
    stopwatch.Reset();
    ASSERT_FALSE( stopwatch.IsRunning() );
}

TEST_F( TestStopwatch, TestTickWrapElapsedTime )
{
    // WHEN 1: Create a new stopwatch and spin SystemTick to 100ms less than the SystemTick wrapping point (UINT32_MAX)
    //         Start the stopwatch
    // THEN 1: Stopwatch is running and shows 0 ms has elapsed
    // WHEN 2: 100ms has passed
    // THEN 2: Stopwatch measures 100ms has elapsed (tickCount is at SystemTick::TickCountWrapsAt)
    // WHEN 3: Another 100ms has elapsed
    // THEN 3: Stopwatch measures 200ms has elapsed (tickCount wraps around)

    // 1
    Stopwatch stopwatch;
    MockSystemTick::Spin( SystemTick::TickCountWrapsAt - 100 - SystemTick::GetTickCount() );

    stopwatch.Start();

    ASSERT_TRUE( stopwatch.IsRunning() );
    ASSERT_EQ( stopwatch.ElapsedMilliseconds(), 0 );

    //2

    MockSystemTick::Wait( 100 );
    ASSERT_EQ( stopwatch.ElapsedMilliseconds(), 100 );

    //3
    MockSystemTick::Wait( 100 );
    ASSERT_EQ( stopwatch.ElapsedMilliseconds(), 200 );
}

TEST_F( TestStopwatch, TestConditionalRestart )
{
    // WHEN 1: Create a new stopwatch, set restart on true condition
    // THEN 1: Stopwatch is running
    // WHEN 2: 20ms has passed and do stopwatch restart on false condition
    // THEN 2: Stopwatch is running and shows 20ms has elapsed
    // WHEN 3: Do stopwatch restart on true condition
    // THEN 3: Stopwatch is running and shows 0ms has elapsed

    // 1
    Stopwatch stopwatch;
    stopwatch.RestartIf( true );
    ASSERT_TRUE( stopwatch.IsRunning() );

    //2
    MockSystemTick::Wait( 20 );
    stopwatch.RestartIf( false );
    ASSERT_TRUE( stopwatch.IsRunning() );
    ASSERT_EQ( stopwatch.ElapsedMilliseconds(), 20 );

    //3
    stopwatch.RestartIf( true );
    ASSERT_TRUE( stopwatch.IsRunning() );
    ASSERT_EQ( stopwatch.ElapsedMilliseconds(), 0 );
}