/// Tests the Leaky Bucket implementation.
///
/// @file   TestLeakyBucket.cpp
/// @date   16/10/2019
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Utilities/LeakyBucket.h"

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

using namespace HamJet::RTE::Utilities;

class TestLeakyBucket : public testing::Test
{
protected:
    bool BucketFaultsAfter( LeakyBucket& bucket, uint32_t consecutiveFailures )
    {
        bool faultyEarly = false;
        for ( uint32_t i = 0; i < consecutiveFailures; i++ )
        {
            if ( bucket.IsFaulty() )
            {
                faultyEarly = true;
            }
            bucket.Increment();
        }
        return !faultyEarly && bucket.IsFaulty();
    }

    bool BucketStillFaultyAfter( LeakyBucket& bucket, uint32_t extraFailures )
    {
        bool healed = false;
        for ( uint32_t i = 0; i < extraFailures; i++ )
        {
            if (!bucket.IsFaulty() )
            {
                healed = true;
            }
            bucket.Increment();
        }
        return !healed && bucket.IsFaulty();
    }

    bool BucketHealsAfter( LeakyBucket& bucket, uint32_t consecutiveSuccesses )
    {
        bool healedEarly = false;
        for ( uint32_t i = 0; i < consecutiveSuccesses; i++ )
        {
            if ( !bucket.IsFaulty() )
            {
                healedEarly = true;
            }
            bucket.Decrement();
        }
        return !healedEarly && !bucket.IsFaulty();
    }

};

TEST_F( TestLeakyBucket, TestIncrement0 )
{
    LeakyBucket bucket( 0, 0, 1, 1 );
    EXPECT_TRUE( BucketFaultsAfter( bucket, 0 ) );
}

TEST_F( TestLeakyBucket, TestIncrement1 )
{
    LeakyBucket bucket( 1, 1, 1, 1 );
    EXPECT_TRUE( BucketFaultsAfter( bucket, 1 ) );
}

TEST_F( TestLeakyBucket, TestIncrement2 )
{
    LeakyBucket bucket( 2, 2, 1, 1 );
    EXPECT_TRUE( BucketFaultsAfter( bucket, 2 ) );
}

TEST_F( TestLeakyBucket, TestIncrement3 )
{
    LeakyBucket bucket( 3, 3, 1, 1 );
    EXPECT_TRUE( BucketFaultsAfter( bucket, 3 ) );
}

TEST_F( TestLeakyBucket, TestDecrement )
{
    LeakyBucket bucket( 3, 3, 1, 1 );
    EXPECT_TRUE( BucketFaultsAfter( bucket, 3 ) );

    // 2
    bucket.Decrement();
    EXPECT_EQ( false, bucket.IsFaulty() );

}

TEST_F( TestLeakyBucket, TestOverfull )
{
    LeakyBucket bucket( 5, 5, 1, 1 );
    EXPECT_TRUE( BucketFaultsAfter( bucket, 5 ) );
    // 5
    EXPECT_TRUE( BucketStillFaultyAfter( bucket, 5 ) );
    // 10
    EXPECT_TRUE( BucketHealsAfter( bucket, 6 ) );
}

TEST_F( TestLeakyBucket, TestHysteresis )
{
    LeakyBucket bucket( 5, 2, 1, 1 );
    EXPECT_TRUE( BucketFaultsAfter( bucket, 5 ) );
    // 5
    EXPECT_TRUE( BucketStillFaultyAfter( bucket, 5 ) );
    // 10
    EXPECT_TRUE( BucketHealsAfter( bucket, 9 ) );
}

TEST_F( TestLeakyBucket, TestLatching )
{
    LatchingLeakyBucket bucket( 5, 1, 1 );
    EXPECT_TRUE( BucketFaultsAfter( bucket, 5 ) );
    // 5
    EXPECT_TRUE( BucketStillFaultyAfter( bucket, 5 ) );
    // 10
    // Don't heal even if going "past zero"
    EXPECT_FALSE( BucketHealsAfter( bucket, 11 ) );
}

TEST_F( TestLeakyBucket, TestFreezeNotFaulty )
{
    LeakyBucket bucket( 3, 3, 1, 1 );
    // 0
    EXPECT_EQ( false, bucket.IsFaulty() );
    bucket.Increment();
    // 1
    EXPECT_EQ( false, bucket.IsFaulty() );
    bucket.Increment();
    // 2
    EXPECT_EQ( false, bucket.IsFaulty() );
    bucket.Freeze();
    bucket.Increment();
    // 2 (would be 3)
    EXPECT_EQ( false, bucket.IsFaulty() );
    bucket.Reset();
    // 0
    EXPECT_EQ( false, bucket.IsFaulty() );
    bucket.Increment();
    // 1
    EXPECT_EQ( false, bucket.IsFaulty() );
    bucket.Increment();
    // 2
    EXPECT_EQ( false, bucket.IsFaulty() );
    bucket.Increment();
    // 3
    EXPECT_EQ( true, bucket.IsFaulty() );
}

TEST_F( TestLeakyBucket, TestFreezeFaulty )
{
    LeakyBucket bucket( 3, 3, 1, 1 );
    // 0
    EXPECT_EQ( false, bucket.IsFaulty() );
    bucket.Increment();
    // 1
    EXPECT_EQ( false, bucket.IsFaulty() );
    bucket.Increment();
    // 2
    EXPECT_EQ( false, bucket.IsFaulty() );
    bucket.Increment();
    // 3
    EXPECT_EQ( true, bucket.IsFaulty() );
    bucket.Freeze();
    // 3
    EXPECT_EQ( true, bucket.IsFaulty() );
    bucket.Decrement();
    // 3 (would be 2)
    EXPECT_EQ( true, bucket.IsFaulty() );
    bucket.Decrement();
    // 3 (would be 1)
    EXPECT_EQ( true, bucket.IsFaulty() );
    bucket.Decrement();
    // 3 (would be 0)
    EXPECT_EQ( true, bucket.IsFaulty() );
    bucket.Reset();
    // 0
    EXPECT_EQ( false, bucket.IsFaulty() );
}

TEST_F( TestLeakyBucket, TestSimpleBucket )
{
    // Increment 20, decrement 2.
    // Will fault after 118 calls to increment if increment is is called once for every 9 calls to decrement
    //
    SimpleLeakyBucket bucket( 20, 2 );
    // 0
    EXPECT_FALSE( bucket.IsFaulty() );

    EXPECT_TRUE( BucketFaultsAfter( bucket, 13 ) );

    EXPECT_TRUE( BucketStillFaultyAfter( bucket, 10 ) );

    EXPECT_TRUE( BucketHealsAfter( bucket, 128 ) );

    bucket.Reset();
    for ( uint32_t i=0; i < 10000; i++ )
    {
        // Fault 1 in 11 times - shouldn't be enough to fault
        if ( ( i % 11 ) == 0 )
        {
            bucket.Increment();
        }
        else
        {
            bucket.Decrement();
        }
        EXPECT_FALSE( bucket.IsFaulty() );
    }

    bucket.Reset();
    // Fault 1 in 10 times - should fault after 118 cycles of 10
    // (because it accumulates 2 per cycle of 10), and 2*118 + 20 = 256
    for ( uint32_t i=0; i <= 1180; i++ )
    {
        EXPECT_FALSE( bucket.IsFaulty() );
        if ( ( i % 10 ) == 0 )
        {
            bucket.Increment();
        }
        else
        {
            bucket.Decrement();
        }
    }
    EXPECT_TRUE( bucket.IsFaulty() );

}
