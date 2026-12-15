/// Test the Hysteresis Filter
///

#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HamRTime/Utilities/HysteresisFilter.h"

using namespace HamJet::RTE::Utilities;

class TestHysteresisFilter : public testing::Test
{
};

TEST_F( TestHysteresisFilter, TestLow )
{
    HysteresisFilter<uint32_t> hf;
    EXPECT_FALSE( hf.Update(0, 1, 2) );
}

TEST_F( TestHysteresisFilter, TestHigh )
{
    HysteresisFilter<uint32_t> hf;
    EXPECT_TRUE( hf.Update( 3, 1, 2 ) );
}

TEST_F( TestHysteresisFilter, TestAscending )
{
    HysteresisFilter<uint32_t> hf;
    EXPECT_FALSE( hf.Update( 0, 1, 2 ) );
    EXPECT_FALSE( hf.Update( 1, 1, 2 ) );
    EXPECT_FALSE( hf.Update( 2, 1, 2 ) );
    EXPECT_TRUE( hf.Update( 3, 1, 2 ) );
}

TEST_F( TestHysteresisFilter, TestDescending )
{
    HysteresisFilter<uint32_t> hf;
    EXPECT_TRUE( hf.Update( 3, 1, 2 ) );
    EXPECT_TRUE( hf.Update( 2, 1, 2 ) );
    EXPECT_TRUE( hf.Update( 1, 1, 2 ) );
    EXPECT_FALSE( hf.Update( 0, 1, 2 ) );
}

TEST_F( TestHysteresisFilter, TestWithRangeCheck )
{
    HysteresisFilter<uint32_t> hf;
    auto lessThan4 = []( uint32_t v ) { return ( v < 4 ); };

    EXPECT_FALSE( hf.Update( 4, 1, 2, lessThan4 ) );

    auto greaterThan2 = []( uint32_t v ) { return ( v < 2 ); };
    EXPECT_FALSE( hf.Update( 3, 2, 2, greaterThan2 ) );
}

TEST_F( TestHysteresisFilter, TestReversedHighLow)
{
    // A naive implementation will work correctly when the value is higher or lower than both,
    // but will oscillate on repeated calls with the same value between the thresholds.
    // Our implementation ignores the low threshold in this case instead.
    HysteresisFilter<uint32_t> hf;
    // Good at 0:
    {
        EXPECT_FALSE( hf.Update( 0, 3, 1 ) );
        EXPECT_FALSE( hf.Update( 0, 3, 1 ) );
        EXPECT_FALSE( hf.Update( 0, 3, 1 ) );
        EXPECT_FALSE( hf.Update( 0, 3, 1 ) );
        EXPECT_FALSE( hf.Update( 0, 3, 1 ) );
    }

    // Good at 1:
    {
        EXPECT_FALSE( hf.Update( 1, 3, 1 ) );
        EXPECT_FALSE( hf.Update( 1, 3, 1 ) );
        EXPECT_FALSE( hf.Update( 1, 3, 1 ) );
        EXPECT_FALSE( hf.Update( 1, 3, 1 ) );
        EXPECT_FALSE( hf.Update( 1, 3, 1 ) );
    }

    // Take the "high road" at 2:
    // This is where a naive implementation will oscillate
    {
        EXPECT_TRUE( hf.Update( 2, 3, 1 ) );
        EXPECT_TRUE( hf.Update( 2, 3, 1 ) );
        EXPECT_TRUE( hf.Update( 2, 3, 1 ) );
        EXPECT_TRUE( hf.Update( 2, 3, 1 ) );
        EXPECT_TRUE( hf.Update( 2, 3, 1 ) );
    }

    // Good at 3:
    {
        EXPECT_TRUE( hf.Update( 3, 3, 1 ) );
        EXPECT_TRUE( hf.Update( 3, 3, 1 ) );
        EXPECT_TRUE( hf.Update( 3, 3, 1 ) );
        EXPECT_TRUE( hf.Update( 3, 3, 1 ) );
        EXPECT_TRUE( hf.Update( 3, 3, 1 ) );
    }

    // Good at 4:
    {
        EXPECT_TRUE( hf.Update( 4, 3, 1 ) );
        EXPECT_TRUE( hf.Update( 4, 3, 1 ) );
        EXPECT_TRUE( hf.Update( 4, 3, 1 ) );
        EXPECT_TRUE( hf.Update( 4, 3, 1 ) );
        EXPECT_TRUE( hf.Update( 4, 3, 1 ) );
    }
}
