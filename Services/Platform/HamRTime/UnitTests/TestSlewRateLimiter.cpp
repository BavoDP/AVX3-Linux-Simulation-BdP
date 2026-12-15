/// Tests the Slew-Rate Limiter implementation.
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Utilities/SlewRateLimiter.h"

using HamJet::RTE::Utilities::SlewRateLimiter;


// Local Functions

class TestSlewRateLimiter : public testing::Test
{};

TEST_F( TestSlewRateLimiter, TestBasic )
{
    SlewRateLimiter<uint32_t> value;

    // Step up 0 -> 9 = LESS THAN Limit => what we asked for
    EXPECT_EQ( 9, value.Update( 9, 10 ) );
    // Step up 9 -> 10 = EQUAL TO Limit => what we asked for
    EXPECT_EQ( 10, value.Update( 10, 1 ) );
    // Step up 10 -> 100 = GREATER THAN Limit => limited step
    EXPECT_EQ( 20, value.Update( 100, 10 ) );
    // Step up 20 -> 25 = LESS THAN Limit => what we asked for
    EXPECT_EQ( 25, value.Update( 25, 10 ) );
    // Step down 25 -> 15 = EQUAL TO Limit => what we asked for
    EXPECT_EQ( 15, value.Update( 15, 10 ) );
    // Step down 15 -> 0 = GREATER THAN Limit => limited step
    EXPECT_EQ( 5, value.Update( 0, 10 ) );
    // Step down 5 -> 0 = GREATER THAN Limit => limited step
    EXPECT_EQ( 4, value.Update( 0, 1 ) );
    // Step down 4 -> 0 = LESS THAN Limit => what we asked for
    EXPECT_EQ( 0, value.Update( 0, 10 ) );
}

TEST_F( TestSlewRateLimiter, TestBasicSigned )
{
    SlewRateLimiter<int16_t> value( -10 );

    // Step up -10 -> 10 = GREATER THAN Limit => limited step
    EXPECT_EQ( 0, value.Update( 10, 10 ) );
    // Step down 0 -> -100 = GREATER THAN Limit => limited step
    EXPECT_EQ( -20, value.Update( -100, 20 ) );
    // Step down -20 -> -100 = GREATER THAN Abs( Limit ) => limited step
    EXPECT_EQ( -40, value.Update( -100, -20 ) );
    // Step up -40 -> 100 = GREATER THAN Abs( Limit ) => limited step
    EXPECT_EQ( 60, value.Update( 100, -100 ) );
}

TEST_F( TestSlewRateLimiter, TestWithSingleEndedDeadband )
{
    // Stepping an unsigned value with a single-ended dead-band
    SlewRateLimiter<uint16_t> value;
    constexpr uint16_t SlewLimit = 20;
    constexpr uint16_t Deadband = 30;

    // Stepping from inside the dead-band to inside the dead-band is free
    EXPECT_EQ( 25,  value.Update( 25, SlewLimit, Deadband ) );
    EXPECT_EQ( 0,   value.Update( 0, SlewLimit, Deadband ) );
    // Stepping from inside the dead-band TO the dead-band is free, but stepping back incurs the limit
    EXPECT_EQ( 30,  value.Update( 30, SlewLimit, Deadband ) );
    EXPECT_EQ( 10,  value.Update( 0, SlewLimit, Deadband ) );
    EXPECT_EQ( 0,   value.Update( 0, SlewLimit, Deadband ) );
    // Stepping from inside the dead-band to outside the dead-band jumps to the dead-band and then incurs the limit
    EXPECT_EQ( 30,  value.Update( 100, SlewLimit, Deadband ) );
    EXPECT_EQ( 50,  value.Update( 100, SlewLimit, Deadband ) );
    EXPECT_EQ( 70,  value.Update( 100, SlewLimit, Deadband ) );
    EXPECT_EQ( 90,  value.Update( 100, SlewLimit, Deadband ) );
    EXPECT_EQ( 100, value.Update( 100, SlewLimit, Deadband ) );
    EXPECT_EQ( 100, value.Update( 100, SlewLimit, Deadband ) );
    // Stepping from outside the dead-band to inside the dead-band incurs the limit until we're INSIDE the dead-band
    EXPECT_EQ( 80,  value.Update( 0, SlewLimit, Deadband ) );
    EXPECT_EQ( 60,  value.Update( 0, SlewLimit, Deadband ) );
    EXPECT_EQ( 40,  value.Update( 0, SlewLimit, Deadband ) );
    EXPECT_EQ( 20,  value.Update( 0, SlewLimit, Deadband ) );
    EXPECT_EQ( 0,   value.Update( 0, SlewLimit, Deadband ) );
}

TEST_F( TestSlewRateLimiter, TestWithDeadband )
{
    // Stepping a signed value with a full dead-band
    SlewRateLimiter<int16_t> value;
    constexpr int16_t SlewLimit = 20;
    constexpr int16_t DeadbandHigh = 30;
    constexpr int16_t DeadbandLow = -45;

    // Stepping from inside the dead-band to inside the dead-band is free
    EXPECT_EQ( 25,  value.Update( 25, SlewLimit, DeadbandLow, DeadbandHigh ) );
    EXPECT_EQ( 0,   value.Update( 0, SlewLimit, DeadbandLow, DeadbandHigh ) );
    // Stepping from inside the dead-band TO the dead-band is free, but stepping back incurs the limit
    EXPECT_EQ( 30,  value.Update( 30, SlewLimit, DeadbandLow, DeadbandHigh ) );
    EXPECT_EQ( 10,  value.Update( 0, SlewLimit, DeadbandLow, DeadbandHigh ) );
    EXPECT_EQ( 0,   value.Update( 0, SlewLimit, DeadbandLow, DeadbandHigh ) );
    // Stepping from inside the dead-band to outside the dead-band jumps to the dead-band and then incurs the limit
    EXPECT_EQ( 30,  value.Update( 100, SlewLimit, DeadbandLow, DeadbandHigh ) );
    EXPECT_EQ( 50,  value.Update( 100, SlewLimit, DeadbandLow, DeadbandHigh ) );
    EXPECT_EQ( 70,  value.Update( 100, SlewLimit, DeadbandLow, DeadbandHigh ) );
    EXPECT_EQ( 90,  value.Update( 100, SlewLimit, DeadbandLow, DeadbandHigh ) );
    EXPECT_EQ( 100, value.Update( 100, SlewLimit, DeadbandLow, DeadbandHigh ) );
    EXPECT_EQ( 100, value.Update( 100, SlewLimit, DeadbandLow, DeadbandHigh ) );
    // Stepping from outside the dead-band to outside the opposite end of the dead-band incurs the limit until we're INSIDE the dead-band
    EXPECT_EQ( 80,  value.Update( -100, SlewLimit, DeadbandLow, DeadbandHigh ) );
    EXPECT_EQ( 60,  value.Update( -100, SlewLimit, DeadbandLow, DeadbandHigh ) );
    EXPECT_EQ( 40,  value.Update( -100, SlewLimit, DeadbandLow, DeadbandHigh ) );
    EXPECT_EQ( 20,  value.Update( -100, SlewLimit, DeadbandLow, DeadbandHigh ) );
    EXPECT_EQ( -45, value.Update( -100, SlewLimit, DeadbandLow, DeadbandHigh ) );
    EXPECT_EQ( -65, value.Update( -100, SlewLimit, DeadbandLow, DeadbandHigh ) );
    EXPECT_EQ( -85, value.Update( -100, SlewLimit, DeadbandLow, DeadbandHigh ) );
    EXPECT_EQ( -100, value.Update( -100, SlewLimit, DeadbandLow, DeadbandHigh ) );
    EXPECT_EQ( -100, value.Update( -100, SlewLimit, DeadbandLow, DeadbandHigh ) );
    // Stepping from outside the dead-band to inside the dead-band incurs the limit until we're INSIDE the dead-band
    EXPECT_EQ( -80, value.Update( 0, SlewLimit, DeadbandLow, DeadbandHigh ) );
    EXPECT_EQ( -60, value.Update( 0, SlewLimit, DeadbandLow, DeadbandHigh ) );
    EXPECT_EQ( -40, value.Update( 0, SlewLimit, DeadbandLow, DeadbandHigh ) );
    EXPECT_EQ( 0,   value.Update( 0, SlewLimit, DeadbandLow, DeadbandHigh ) );
}
