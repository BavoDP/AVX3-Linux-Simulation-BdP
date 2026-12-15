/// Tests the Average implementation.
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Math/Average.h"

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

using namespace HamJet::RTE::Math;

using BasicAverage = IntegerAverage<uint32_t, uint32_t, 10>;

class TestAverage : public testing::Test
{};

TEST_F( TestAverage, TestBasic )
{
    BasicAverage average;
    average.Add( 10 );

    EXPECT_EQ( 10, average.Value() );
}

TEST_F( TestAverage, TestMultipleAdds)
{
    BasicAverage average;
    average.Add( 10 );
    // 10 / 1
    EXPECT_EQ( 10, average.Value() );

    average.Add( 20 );
    // 30 / 2
    EXPECT_EQ( 15, average.Value() );

    average.Add( 3 );
    //33/3
    EXPECT_EQ( 11, average.Value() );
}

TEST_F( TestAverage, TestRounding )
{
    BasicAverage average;
    average.Add( 10 );
    // 10 / 1 = 10
    EXPECT_EQ( 10, average.Value() );

    average.Add( 21 );
    // 31 / 2 = 15.5
    EXPECT_EQ( 16, average.Value() );

    average.Add( 3 );
    // 34/3 = 11.333333...
    EXPECT_EQ( 11, average.Value() );

    average.Add( 43 );
    // 77/4 = 19.25
    EXPECT_EQ( 19, average.Value() );

    average.Add( 0 );
    // 77/5 = 15.4
    EXPECT_EQ( 15, average.Value() );

    average.Add( 0 );
    // 77/6 = 12.8333333...
    EXPECT_EQ( 13, average.Value() );
}

TEST_F( TestAverage, TestOverflow )
{
    BasicAverage average;

    average.Add( UINT32_MAX );
    EXPECT_EQ( UINT32_MAX, average.Value() );

    average.Add( UINT32_MAX - 2 );
    EXPECT_EQ( UINT32_MAX - 1, average.Value() );

    average.Add( UINT32_MAX );
    EXPECT_EQ( UINT32_MAX - 1, average.Value() );

    average.Add( UINT32_MAX );
    EXPECT_EQ( UINT32_MAX, average.Value() );

    average.Add( UINT32_MAX );
    EXPECT_EQ( UINT32_MAX, average.Value() );

    average.Add( UINT32_MAX );
    EXPECT_EQ( UINT32_MAX, average.Value() );
}

TEST_F( TestAverage, TestAddMoreThanN )
{
    BasicAverage average;

    average.Add( 10 );
    // 10 / 1
    EXPECT_EQ( 10, average.Value() );

    average.Add( 20 );
    // 30 / 2
    EXPECT_EQ( 15, average.Value() );

    average.Add( 30 );
    // 60 / 3
    EXPECT_EQ( 20, average.Value() );

    average.Add( 40 );
    // 100 / 4
    EXPECT_EQ( 25, average.Value() );

    average.Add( 50 );
    // 150 / 5
    EXPECT_EQ( 30, average.Value() );

    average.Add( 60 );
    // 210 / 6
    EXPECT_EQ( 35, average.Value() );

    average.Add( 70 );
    // 280 / 7
    EXPECT_EQ( 40, average.Value() );

    average.Add( 80 );
    // 360 / 8
    EXPECT_EQ( 45, average.Value() );

    average.Add( 90 );
    // 450 / 9
    EXPECT_EQ( 50, average.Value() );

    average.Add( 100 );
    // 550 / 10
    EXPECT_EQ( 55, average.Value() );

    average.Add( 110 );
    // N is 10!!! Expect the same average
    EXPECT_EQ( 55, average.Value() );

    average.Add( 2000 );
    // N is 10!!! Expect the same average
    EXPECT_EQ( 55, average.Value() );
}

TEST_F( TestAverage, TestFloatAverage )
{
    FloatAverage<10> average;

    average.Add( 10.0f );
    // 10 / 1 = 10
    EXPECT_EQ( 10.0f, average.Value() );

    average.Add( 21.0f );
    // 31 / 2 = 15.5
    EXPECT_EQ( 15.5f, average.Value() );

    average.Add( 3 );
    // 34/3 = 11.333333...
    EXPECT_NEAR( 11.3333f, average.Value(), 0.0001 );

    average.Add( 43 );
    // 77/4 = 19.25
    EXPECT_EQ( 19.25f, average.Value() );

    average.Add( 0 );
    // 77/5 = 15.4
    EXPECT_EQ( 15.4f, average.Value() );

    average.Add( 0 );
    // 77/6 = 12.8333333...
    EXPECT_NEAR( 12.8333f, average.Value(), 0.0001 );
}

TEST_F( TestAverage, TestInRangeAverage )
{
    // Default at 255.
    BasicAverage average( 255 );
    // Add if less than 10
    auto functionInRangeCheck = [] ( uint32_t i ) { return i < 10; };

    average.Add( 10, functionInRangeCheck );
    EXPECT_EQ( 255, average.Value() );

    average.Add( 9, functionInRangeCheck );
    EXPECT_EQ( 9, average.Value() );
}