/// Tests the Falling Edge Delay Filter.
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Utilities/DelayFilter.h"
#include "HamRTime/Dummies/Timing/MockSystemTick.h"

using HamJet::RTE::Utilities::DelayFilter;
using HamJet::RTE::Timing::MockSystemTick;

class TestDelayFilter : public testing::Test
{};

TEST_F( TestDelayFilter, TestInitial )
{
    {
        DelayFilter test;
        ASSERT_EQ( false, test.Value() );
    }
    {
        DelayFilter test{ false };
        ASSERT_EQ( false, test.Value() );
    }
    {
        DelayFilter test{ true };
        ASSERT_EQ( true, test.Value() );
    }
}

TEST_F( TestDelayFilter, TestTrueRemainsIndefinitely )
{
    DelayFilter test{ true };
    test.Update( true, {} );
    ASSERT_EQ( true, test.Value() );
    test.Update( false, {} );
    ASSERT_EQ( true, test.Value() );
    MockSystemTick::Wait( 1000 );
    test.Update( false, {} );
    ASSERT_EQ( true, test.Value() );
}

TEST_F( TestDelayFilter, TestFalseRemainsIndefinitely )
{
    DelayFilter test;
    test.Update( false, {} );
    ASSERT_EQ( false, test.Value() );
    MockSystemTick::Wait( 1000 );
    test.Update( true, {} );
    ASSERT_EQ( false, test.Value() );
}

TEST_F( TestDelayFilter, TestValueWithoutUpdate )
{
    // Without Update, Value is just a simple Getter.
    // The Delay will in effect be infinite:
    DelayFilter test{ true };
    test.Update( false, 1000 );
    ASSERT_EQ( true, test.Value() );
    MockSystemTick::Wait( 999 );
    ASSERT_EQ( true, test.Value() );
    MockSystemTick::Wait( 1 );
    ASSERT_EQ( true, test.Value() );
}
TEST_F( TestDelayFilter, TestNoDelay )
{
    DelayFilter test{ true };
    test.Update( false, 0 );
    ASSERT_EQ( false, test.Value() );
    test.Update( true, 0 );
    ASSERT_EQ( true, test.Value() );
    test.Update( false, 0 );
    ASSERT_EQ( false, test.Value() );
}

TEST_F( TestDelayFilter, TestRisingEdgeDelayed )
{
    DelayFilter test{ false };
    test.Update( true, 1000 );
    ASSERT_EQ( false, test.Value() );
    MockSystemTick::Wait( 999 );
    test.Update( true, 1000 );
    ASSERT_EQ( false, test.Value() );
    MockSystemTick::Wait( 1 );
    test.Update( true, 1000 );
    ASSERT_EQ( true, test.Value() );
}

TEST_F( TestDelayFilter, TestFallingEdgeDelayed )
{
    DelayFilter test{ true };
    test.Update( false, 1000 );
    ASSERT_EQ( true, test.Value() );
    MockSystemTick::Wait( 999 );
    test.Update( false, 1000 );
    ASSERT_EQ( true, test.Value() );
    MockSystemTick::Wait( 1 );
    test.Update( false, 1000 );
    ASSERT_EQ( false, test.Value() );
}
TEST_F( TestDelayFilter, TestRisingEdgeOccurLessThanDelay )
{
    DelayFilter test{ false };
    test.Update( true, 1000 );
    ASSERT_EQ( false, test.Value() );
    MockSystemTick::Wait( 999 );
    test.Update( false, 0 );
    ASSERT_EQ( false, test.Value() );
    MockSystemTick::Wait( 1 );
    test.Update( false, 1000 );
    ASSERT_EQ( false, test.Value() );
}

TEST_F( TestDelayFilter, TestRisingEdgeOccurMoreThanDelay )
{
    DelayFilter test{ false };
    test.Update( true, 1000 );
    ASSERT_EQ( false, test.Value() );
    MockSystemTick::Wait( 1001 );
    test.Update( true, 1000 );
    ASSERT_EQ( true, test.Value() );
    test.Update( false, 0 );
    ASSERT_EQ( false, test.Value() );
}
TEST_F( TestDelayFilter, TestDelayIsSetOnBothRisingAndFallingEdge )
{
    // Expect no delay:
    {
        DelayFilter test;
        test.Update( true, 0 );
        ASSERT_EQ( true, test.Value() );
        test.Update( false, 0 );
        ASSERT_EQ( false, test.Value() );
    }

    // RisingEdge: Expect 1s delay, even though it's set to 1 immediately after:
    {
        DelayFilter test{ false };
        test.Update( true, 1000 );
        ASSERT_EQ( false, test.Value() );
        MockSystemTick::Wait( 999 );
        test.Update( true, 0 );
        ASSERT_EQ( false, test.Value() );
        MockSystemTick::Wait( 1 );
        test.Update( true, 0 );
        ASSERT_EQ( true, test.Value() );
    }
    // FallingEdge: Expect 1s delay, even though it's set to 0 immediately after:
    {
        DelayFilter test{ true };
        test.Update( false, 1000 );
        ASSERT_EQ( true, test.Value() );
        MockSystemTick::Wait( 999 );
        test.Update( false, 0 );
        ASSERT_EQ( true, test.Value() );
        MockSystemTick::Wait( 1 );
        test.Update( false, 0 );
        ASSERT_EQ( false, test.Value() );
    }
}

TEST_F( TestDelayFilter, TestIntermittentSignal )
{
    {
        DelayFilter test{ false };
        //400ms high
        test.Update( true, 1000 );
        MockSystemTick::Wait( 400 );
        test.Update( true, 1000 );
        ASSERT_FALSE( test.Value() );

        //400ms low
        test.Update( false, 1000 );
        MockSystemTick::Wait( 400 );
        test.Update( false, 1000 );
        ASSERT_FALSE( test.Value() );

        //Then high for 1 second, Expect result is true only at the end not before
        test.Update( true, 1000 );
        MockSystemTick::Wait( 999 );
        test.Update( true, 1000 );
        ASSERT_FALSE( test.Value() );
        MockSystemTick::Wait( 1 );
        test.Update( true, 1000 );
        ASSERT_TRUE( test.Value() );
    }

}