/// Tests the Falling Edge Delay Filter.
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Utilities/FallingEdgeDelayFilter.h"
#include "HamRTime/Dummies/Timing/MockSystemTick.h"

using HamJet::RTE::Utilities::FallingEdgeDelayFilter;
using HamJet::RTE::Timing::MockSystemTick;

class TestFallingEdgeDelayFilter : public testing::Test
{};

TEST_F( TestFallingEdgeDelayFilter, TestInitial )
{
    {
        FallingEdgeDelayFilter test;
        ASSERT_EQ( false, test.Value() );
    }
    {
        FallingEdgeDelayFilter test{ false };
        ASSERT_EQ( false, test.Value() );
    }
    {
        FallingEdgeDelayFilter test{ true };
        ASSERT_EQ( true, test.Value() );
    }
}

TEST_F( TestFallingEdgeDelayFilter, TestTrueRemainsIndefinitely )
{
    FallingEdgeDelayFilter test;
    ASSERT_EQ( true, test.Update( true, {} ) );
    ASSERT_EQ( true, test.Update( false, {} ) );
    MockSystemTick::Wait( 1000 );
    ASSERT_EQ( true, test.Update( false, {} ) );
}

TEST_F( TestFallingEdgeDelayFilter, TestOnlyFalseRemainsFalse )
{
    FallingEdgeDelayFilter test;
    ASSERT_EQ( false, test.Update( false, {} ) );
    MockSystemTick::Wait( 1000 );
    ASSERT_EQ( false, test.Update( false, {} ) );
}

TEST_F( TestFallingEdgeDelayFilter, TestFallingEdgeDelayed )
{
    FallingEdgeDelayFilter test{ true };
    ASSERT_EQ( true, test.Update( false, 1000 ) );
    MockSystemTick::Wait( 999 );
    ASSERT_EQ( true, test.Update( false, 1000 ) );
    MockSystemTick::Wait( 1 );
    ASSERT_EQ( false, test.Update( false, 1000 ) );
}

TEST_F( TestFallingEdgeDelayFilter, TestValueWithoutUpdate )
{
    // Without Update, Value is just a simple Getter.
    // The Delay will in effect be infinite:
    FallingEdgeDelayFilter test{ true };
    ASSERT_EQ( true, test.Update( false, 1000 ) );
    MockSystemTick::Wait( 999 );
    ASSERT_EQ( true, test.Value() );
    MockSystemTick::Wait( 1 );
    ASSERT_EQ( true, test.Value() );
}

TEST_F( TestFallingEdgeDelayFilter, TestNoDelay )
{
    FallingEdgeDelayFilter test{ true };
    ASSERT_EQ( false, test.Update( false, 0 ) );
    ASSERT_EQ( true, test.Update( true, 0 ) );
    ASSERT_EQ( false, test.Update( false, 0 ) );
}

TEST_F( TestFallingEdgeDelayFilter, TestDelayIsSetOnlyOnFallingEdge )
{
    // Expect no delay:
    {
        FallingEdgeDelayFilter test;
        ASSERT_EQ( true, test.Update( true, 1000 ) );
        ASSERT_EQ( false, test.Update( false, 0 ) );
    }

    // Expect 1s delay, even though it's set to 0 immediately after:
    {
        FallingEdgeDelayFilter test;
        ASSERT_EQ( true, test.Update( true, 0 ) );
        ASSERT_EQ( true, test.Update( false, 1000 ) );
        MockSystemTick::Wait( 999 );
        ASSERT_EQ( true, test.Update( false, 0 ) );
        MockSystemTick::Wait( 1 );
        ASSERT_EQ( false, test.Update( false, 0 ) );
    }

    // Expect 1s delay, even though it's set to indefinite immediately after:
    {
        FallingEdgeDelayFilter test;
        ASSERT_EQ( true, test.Update( true, {} ) );
        ASSERT_EQ( true, test.Update( false, 1000 ) );
        MockSystemTick::Wait( 999 );
        ASSERT_EQ( true, test.Update( false, {} ) );
        MockSystemTick::Wait( 1 );
        ASSERT_EQ( false, test.Update( false, {} ) );
    }
}
