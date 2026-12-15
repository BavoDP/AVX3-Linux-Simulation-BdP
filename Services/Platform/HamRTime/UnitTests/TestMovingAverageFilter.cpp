/// Tests the Moving Average Filter implementation.
///
/// @file   TestMovingAverageFilter.cpp
/// @date   28/03/2017
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Utilities/MovingAverageFilter.h"
#include "HamRTime/Macros.h"

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions
using HamJet::RTE::Utilities::MovingAverageFilter;

class TestMovingAverageFilter : public testing::Test
{
protected:
    struct sample 
    {
        uint16_t Value;
        uint16_t Average;
        bool IsPrimed;
    };

};

/// Test basic averaging functionality of the filter.
///
TEST_F(TestMovingAverageFilter, TestBasic )
{
    uint16_t n;
    uint16_t NumSamples = 5;

    static const sample data[] = {
        /* sample value, average */
        { 0, 0, false },
        { 1, 0, false },
        { 2, 1, false },
        { 3, 1, false },
        { 4, 2, true },
        { 5, 2, true },
        { 6, 3, true },
    };

    MovingAverageFilter avg( NumSamples );
    for (n = 0; n < NUM_ELEMS( data); n++ )
    {
        EXPECT_EQ( avg.Add( data[n].Value ), data[n].Average );
        EXPECT_EQ( avg.Value(), data[n].Average );
        EXPECT_EQ( avg.IsPrimed(), data[n].IsPrimed );
    }
}

/// Test reset functionality.
///
TEST_F(TestMovingAverageFilter, TestReset )
{
    uint16_t n;
    uint16_t NumSamples = 5;

    static const sample data[] = {
        /* sample value, average */
        { 0, 0, false },
        { 1, 0, false },
        { 2, 1, false },
        { 3, 1, false },
        { 4, 2, true },
        { 5, 2, true },
        { 6, 3, true },
    };

    MovingAverageFilter avg( NumSamples );
    for (n = 0; n < NUM_ELEMS( data ); n++)
    {
        EXPECT_EQ( avg.Add( data[n].Value ), data[n].Average );
        EXPECT_EQ( avg.Value(), data[n].Average );
        EXPECT_EQ( avg.IsPrimed(), data[n].IsPrimed );
    }

    // Reset the average and the results should be identical to the previous run
    avg.Reset();
    for (n = 0; n < NUM_ELEMS( data ); n++)
    {
        EXPECT_EQ( avg.Add( data[n].Value ), data[n].Average );
        EXPECT_EQ( avg.Value(), data[n].Average );
        EXPECT_EQ( avg.IsPrimed(), data[n].IsPrimed );
    }
}

/// Test that the average will setting at a constant value above the current
/// average.
///
TEST_F(TestMovingAverageFilter, TestHighFinal )
{
    uint16_t n;
    uint16_t NumSamples = 5;

    // Test approaching a final value within NumSamples*NumSamples
    MovingAverageFilter avg( NumSamples );
    for (n = 0; n < NumSamples * NumSamples; n++)
    {
        avg.Add( 100 );
    }

    EXPECT_EQ( avg.Value(), 100 );
    EXPECT_EQ( avg.IsPrimed(), true );
}

/// Test that the average will go to zero when feed with a constant value of zero.
///
TEST_F(TestMovingAverageFilter, TestLowFinal )
{
    uint16_t n;
    uint16_t NumSamples = 5;

    // Test approaching a final value within NumSamples*NumSamples
    MovingAverageFilter avg( NumSamples );
    for (n = 0; n < NumSamples * NumSamples; n++)
    {
        avg.Add( 0 );
    }

    EXPECT_EQ( avg.Value(), 0 );
    EXPECT_EQ( avg.IsPrimed(), true );
}

/// Test the maximum value for the moving average to ensure there are no
/// wrapping/truncation errors.
///
TEST_F(TestMovingAverageFilter, TestMax )
{
    uint16_t n;
    uint16_t NumSamples = UINT16_MAX;

    // Set filter to the max
    static const sample data[] = {
        /* value, average */
        { 0xFFFF, UINT16_MAX, false },
        { 0xFFFF, UINT16_MAX, false },
        { 0, 43690, false },
        { 0, 32767, false },
    };

    MovingAverageFilter avg( NumSamples );
    for (n = 0; n < NUM_ELEMS( data ); n++)
    {
        EXPECT_EQ( avg.Add( data[n].Value ), data[n].Average );
        EXPECT_EQ( avg.Value(), data[n].Average );
        EXPECT_EQ( avg.IsPrimed(), data[n].IsPrimed );
    }
}