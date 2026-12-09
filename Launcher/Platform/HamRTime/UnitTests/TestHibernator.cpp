/// Tests the Hibernator implementation.
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Timing/Hibernator.h"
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

class TestHibernator : public testing::Test
{
};

TEST_F( TestHibernator, TestLazy )
{
    // A Hibernator with an active time of 0 will never go active
    Hibernator hibernator( 0, 500 );
    ASSERT_EQ( false, hibernator.Tick( true ) );
}

TEST_F( TestHibernator, TestStart )
{
    Hibernator hibernator( 1000, 500 );
    ASSERT_EQ( true, hibernator.Tick( true ) );
}

TEST_F( TestHibernator, TestHibernate )
{
    Hibernator hibernator( 1000, 500 );
    for ( uint32_t i = 0; i < 1000; i++ )
    {
        ASSERT_EQ( true, hibernator.Tick( true ) ) << "on tick " << i;
        MockSystemTick::Tick();
    }
    ASSERT_EQ( false, hibernator.Tick( true ) );
}

TEST_F( TestHibernator, TestWakeUp )
{
    Hibernator hibernator( 1000, 500 );
    for ( uint32_t i = 0; i < 1000; i++ )
    {
        ASSERT_EQ( true, hibernator.Tick( true ) ) << "on tick " << i;
        MockSystemTick::Tick();
    }
    for ( uint32_t i = 0; i < 500; i++ )
    {
        ASSERT_EQ( false, hibernator.Tick( true ) ) << "on tick " << i;
        MockSystemTick::Tick();
    }
    ASSERT_EQ( true, hibernator.Tick( true ) );
}

TEST_F( TestHibernator, TestRepeat)
{
    Hibernator hibernator( 1000, 500 );
    for ( uint32_t tries = 0; tries < 5; tries++ )
    {
        for ( uint32_t i = 0; i < 1000; i++ )
        {
            ASSERT_EQ( true, hibernator.Tick( true ) ) << "on try " << tries << "on tick " << i;
            MockSystemTick::Tick();
        }
        for ( uint32_t i = 0; i < 500; i++ )
        {
            ASSERT_EQ( false, hibernator.Tick( true ) ) << "on try " << tries << "on tick " << i;
            MockSystemTick::Tick();
        }
    }
}

TEST_F( TestHibernator, TestEarlySleep )
{
    Hibernator hibernator( 1000, 500 );
    for ( uint32_t i = 0; i < 500; i++ )
    {
        ASSERT_EQ( true, hibernator.Tick( true ) ) << "on tick " << i;
        MockSystemTick::Tick();
    }
    // Go to false before we're done being active
    ASSERT_EQ( false, hibernator.Tick( false ) );

    // And immediately re-assert for the full time
    for ( uint32_t i = 0; i < 1000; i++ )
    {
        ASSERT_EQ( true, hibernator.Tick( true ) ) << "on tick " << i;
        MockSystemTick::Tick();
    }
    // Hibernate now
    ASSERT_EQ( false, hibernator.Tick( true ) );
}

TEST_F( TestHibernator, TestEarlyWake )
{
    Hibernator hibernator( 1000, 500 );
    for ( uint32_t i = 0; i < 1000; i++ )
    {
        ASSERT_EQ( true, hibernator.Tick( true ) ) << "on tick " << i;
        MockSystemTick::Tick();
    }
    for ( uint32_t i = 0; i < 250; i++ )
    {
        ASSERT_EQ( false, hibernator.Tick( true ) ) << "on tick " << i;
        MockSystemTick::Tick();
    }
    // Go to false before we're done hibernating
    ASSERT_EQ( false, hibernator.Tick( false ) );

    for ( uint32_t i = 0; i < 1000; i++ )
    {
        ASSERT_EQ( true, hibernator.Tick( true ) ) << "on tick " << i;
        MockSystemTick::Tick();
    }

    // Hibernate again now
    ASSERT_EQ( false, hibernator.Tick( true ) );
}
