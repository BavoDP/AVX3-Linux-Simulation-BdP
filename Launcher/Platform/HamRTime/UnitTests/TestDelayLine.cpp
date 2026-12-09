/// Test the Delay Line class.
///

// Includes

#include "gtest/gtest.h"
#include "HamRTime/Utilities/DelayLine.h"
#include "HamRTime/Math/Math.h"

using namespace HamJet::RTE::Utilities;
using namespace HamJet::RTE;
static DelayLine delay;

class TestDelayLine : public testing::Test
{

};

TEST_F( TestDelayLine, TestNoDelay )
{
    DelayLine delay;
    ASSERT_TRUE( delay.SetDelay( 0 ) );
    for ( uint8_t i = 0; i < 10; i++ )
    {
        ASSERT_EQ( delay.Step(i), i );
        ASSERT_EQ( delay.Get(), i );
    }
}

TEST_F( TestDelayLine, TestShortDelay )
{
    const uint8_t initialDelay = 1;
    DelayLine delay;
    ASSERT_TRUE( delay.SetDelay( initialDelay ) );
    ASSERT_EQ( delay.Step( 0 ), 0 );
    ASSERT_EQ( delay.Get(), 0 );
    for ( uint8_t i = initialDelay; i < 20; i++ )
    {
        ASSERT_EQ( delay.Step( i ), i - initialDelay );
        ASSERT_EQ( delay.Get(), i - initialDelay );
    }
}

TEST_F( TestDelayLine, TestMidDelay )
{
    const uint8_t initialDelay = 8;
    DelayLine delay;
    ASSERT_TRUE( delay.SetDelay( initialDelay ) );
    //until the filter is filled it should report the default value
    for ( uint8_t i = 0; i < initialDelay; i++ )
    {
        ASSERT_EQ( delay.Step( i ), 0 );
        ASSERT_EQ( delay.Get(), 0 );
    }
    for ( uint8_t i = initialDelay; i < 20; i++ )
    {
        ASSERT_EQ( delay.Step( i ), i - initialDelay );
        ASSERT_EQ( delay.Get(), i - initialDelay );
    }
}

TEST_F( TestDelayLine, TestMaxDelay )
{
    const uint8_t initialDelay = 15;
    DelayLine delay;
    ASSERT_TRUE( delay.SetDelay( initialDelay ) );
    //until the filter is filled it should report the default value
    for ( uint8_t i = 0; i < initialDelay; i++ )
    {
        ASSERT_EQ( delay.Step( i ), 0 );
        ASSERT_EQ( delay.Get(), 0 );
    }
    for ( uint8_t i = initialDelay; i < 100; i++ )
    {
        ASSERT_EQ( delay.Step( i ), i - initialDelay );
        ASSERT_EQ( delay.Get(), i - initialDelay );
    }
}

TEST_F( TestDelayLine, TestInvalid )
{
    DelayLine delay;
    ASSERT_FALSE( delay.SetDelay( 16 ) );
}

TEST_F( TestDelayLine, TestReset )
{
    const uint8_t initialDelay = 8;
    DelayLine delay;
    ASSERT_TRUE( delay.SetDelay( initialDelay ) );
    //until the filter is filled it should report the default value
    for ( uint8_t i = 0; i < initialDelay; i++ )
    {
        ASSERT_EQ( delay.Step( i ), 0 );
        ASSERT_EQ( delay.Get(), 0 );
    }
    for ( uint8_t i = initialDelay; i < 20; i++ )
    {
        ASSERT_EQ( delay.Step( i ), i - initialDelay );
        ASSERT_EQ( delay.Get(), i - initialDelay );
    }
    delay.Reset();
    //filter should have been emptied and reset
    for ( uint8_t i = 0; i < initialDelay; i++ )
    {
        ASSERT_EQ( delay.Step( i ), 0 );
        ASSERT_EQ( delay.Get(), 0 );
    }
    for ( uint8_t i = initialDelay; i < 20; i++ )
    {
        ASSERT_EQ( delay.Step( i ), i - initialDelay );
        ASSERT_EQ( delay.Get(), i - initialDelay );
    }
}

TEST_F( TestDelayLine, TestExtendDelay )
{
    const uint8_t initialDelay = 8;
    const uint8_t newDelay = 14;
    DelayLine delay;
    ASSERT_TRUE( delay.SetDelay( initialDelay ) );
    //until the filter is filled it should report the default value
    for ( uint8_t i = 0; i < initialDelay; i++ )
    {
        ASSERT_EQ( delay.Step( i ), 0 );
        ASSERT_EQ( delay.Get(), 0 );
    }
    for ( uint8_t i = initialDelay; i < 20; i++ )
    {
        ASSERT_EQ( delay.Step( i ), i - initialDelay );
        ASSERT_EQ( delay.Get(), i - initialDelay );
    }
    ASSERT_TRUE( delay.SetDelay( newDelay ) );
    //filter should have been emptied and reset
    for ( uint8_t i = 0; i < newDelay; i++ )
    {
        ASSERT_EQ( delay.Step( i ), 0 );
        ASSERT_EQ( delay.Get(), 0 );
    }
    for ( uint8_t i = newDelay; i < 40; i++ )
    {
        ASSERT_EQ( delay.Step( i ), i - newDelay );
        ASSERT_EQ( delay.Get(), i - newDelay );
    }
}


TEST_F( TestDelayLine, TestShrinkDelay )
{
    const uint8_t initialDelay = 14;
    const uint8_t newDelay = 8;
    DelayLine delay;
    ASSERT_TRUE( delay.SetDelay( initialDelay ) );
    //until the filter is filled it should report the default value
    for ( uint8_t i = 0; i < initialDelay; i++ )
    {
        ASSERT_EQ( delay.Step( i ), 0 );
        ASSERT_EQ( delay.Get(), 0 );
    }
    for ( uint8_t i = initialDelay; i < 25; i++ )
    {
        ASSERT_EQ( delay.Step( i ), i - initialDelay );
        ASSERT_EQ( delay.Get(), i - initialDelay );
    }
    ASSERT_TRUE( delay.SetDelay( newDelay ) );
    //filter should have been emptied and reset
    for ( uint8_t i = 0; i < newDelay; i++ )
    {
        ASSERT_EQ( delay.Step( i ), 0 );
        ASSERT_EQ( delay.Get(), 0 );
    }
    for ( uint8_t i = newDelay; i < 20; i++ )
    {
        ASSERT_EQ( delay.Step( i ), i - newDelay );
        ASSERT_EQ( delay.Get(), i - newDelay );
    }
}