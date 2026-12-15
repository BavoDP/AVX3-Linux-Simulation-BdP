
// Includes
#include "gtest/gtest.h"
#include "HamRTime/Utilities/ExponentialMovingAverageFilter.h"
#include "HamRTime/Macros.h"

using HamJet::RTE::Utilities::U16ExponentialMovingAverageFilter;
using HamJet::RTE::Utilities::I16ExponentialMovingAverageFilter;

class TestExponentialMovingAverageFilter : public testing::Test
{
protected:
    struct sample
    {
        int32_t Value;
        int32_t Average;
    };

};

/// Test basic averaging functionality of the filter.
///
TEST_F(TestExponentialMovingAverageFilter, TestBasic )
{
    uint16_t n;
    uint16_t NumSamples = 5;

    static const sample data[] = {
        /* sample value, average */
        { 0, 0 },
        { 1, 0 },
        { 2, 1 },
        { 3, 1 },
        { 4, 2 },
        { 5, 2 },
        { 6, 3 },
    };

    U16ExponentialMovingAverageFilter avg( NumSamples );
    for (n = 0; n < NUM_ELEMS( data); n++ )
    {
        EXPECT_EQ( avg.Add( data[n].Value ), data[n].Average );
        EXPECT_EQ( avg.Value(), data[n].Average );
    }
}

/// Test reset functionality.
///
TEST_F(TestExponentialMovingAverageFilter, TestReset )
{
    uint16_t n;
    uint16_t NumSamples = 5;

    static const sample data[] = {
        /* sample value, average */
        { 0, 0 },
        { 1, 0 },
        { 2, 1 },
        { 3, 1 },
        { 4, 2 },
        { 5, 2 },
        { 6, 3 },
    };

    U16ExponentialMovingAverageFilter avg( NumSamples );
    for (n = 0; n < NUM_ELEMS( data ); n++)
    {
        EXPECT_EQ( avg.Add( data[n].Value ), data[n].Average );
        EXPECT_EQ( avg.Value(), data[n].Average );
    }

    // Reset the average and the results should be identical to the previous run
    avg.Reset();
    for (n = 0; n < NUM_ELEMS( data ); n++)
    {
        EXPECT_EQ( avg.Add( data[n].Value ), data[n].Average );
        EXPECT_EQ( avg.Value(), data[n].Average );
    }
}

/// Test that the average will setting at a constant value above the current
/// average.
///
TEST_F(TestExponentialMovingAverageFilter, TestHighFinal )
{
    uint16_t n;
    uint16_t NumSamples = 5;

    // Test approaching a final value within NumSamples*NumSamples
    U16ExponentialMovingAverageFilter avg( NumSamples );
    for (n = 0; n < NumSamples * NumSamples; n++)
    {
        avg.Add( 100 );
    }

    EXPECT_EQ( avg.Value(), 100 );
}

/// Test that the average will go to zero when feed with a constant value of zero.
///
TEST_F(TestExponentialMovingAverageFilter, TestLowFinal )
{
    uint16_t n;
    uint16_t NumSamples = 5;

    // Test approaching a final value within NumSamples*NumSamples
    U16ExponentialMovingAverageFilter avg( NumSamples );
    for (n = 0; n < NumSamples * NumSamples; n++)
    {
        avg.Add( 0 );
    }

    EXPECT_EQ( avg.Value(), 0 );
}

TEST_F( TestExponentialMovingAverageFilter, TestNegativeFinal )
{
    uint16_t n;
    uint16_t NumSamples = 5;

    // Test approaching a final value within NumSamples*NumSamples
    I16ExponentialMovingAverageFilter avg( NumSamples );
    for (n = 0; n < NumSamples * NumSamples; n++)
    {
        avg.Add( -100 );
    }

    EXPECT_EQ( avg.Value(), -100 );
}

/// Test the maximum value for the moving average to ensure there are no
/// wrapping/truncation errors.
///
TEST_F(TestExponentialMovingAverageFilter, TestMax )
{
    uint16_t n;
    uint16_t NumSamples = UINT16_MAX;

    // Set filter to the max
    static const sample data[] = {
        /* value, average */
        { 0xFFFF, UINT16_MAX },
        { 0xFFFF, UINT16_MAX },
        { 0, 43690 },
        { 0, 32767 },
    };

    U16ExponentialMovingAverageFilter avg( NumSamples );
    for (n = 0; n < NUM_ELEMS( data ); n++)
    {
        EXPECT_EQ( avg.Add( data[n].Value ), data[n].Average );
        EXPECT_EQ( avg.Value(), data[n].Average );
    }
}

TEST_F(TestExponentialMovingAverageFilter, TestOscillating )
{
    uint16_t n;
    uint16_t NumSamples = 5;

    // Set filter to the max
    static const sample data[] = {
        /* value, average */
        { 1000,  1000 },
        { -1000, 0 },
        { 1000,  333 },
        { -1000, 0 },
    };

    I16ExponentialMovingAverageFilter avg( NumSamples );
    for (n = 0; n < NUM_ELEMS( data ); n++)
    {
        EXPECT_EQ( avg.Add( data[n].Value ), data[n].Average );
    }
}

TEST_F( TestExponentialMovingAverageFilter, TestNoOverflow )
{
    uint32_t n;
    uint16_t NumSamples = 0xffff;

    I16ExponentialMovingAverageFilter avg( NumSamples );
    for (n = 0; n < 100u * NumSamples; n++)
    {
        avg.Add( 32767 );
        EXPECT_GT( avg.Value(), 0 );
    }

    avg.Reset();

    for (n = 0; n < 100u * NumSamples; n++)
    {
        avg.Add( -32768 );
        EXPECT_LT( avg.Value(), 0 );
    }
}