/// Tests the Moving Median Filter implementation.
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Utilities/MovingMedianFilter.h"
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
using HamJet::RTE::Utilities::MovingMedianFilter;

class TestMovingMedianFilter : public testing::Test
{
protected:
    struct Sample 
    {
        uint16_t Value;
        uint16_t Median;
        bool IsPrimed;
    };

};

/// Test basic functionality of the filter.
///
TEST_F( TestMovingMedianFilter, TestBasic )
{
    static const Sample data[] = {
        { 0, 0, false },
        { 1, 0, false },
        { 2, 1, false },
        { 3, 1, false },
        { 4, 2, true },
        { 5, 3, true },
        { 6, 4, true },
    };

    MovingMedianFilter movingMedian;

    for ( uint16_t i = 0; i < NUM_ELEMS( data); i++ )
    {
        EXPECT_EQ( movingMedian.Add( data[i].Value ), data[i].Median );
        EXPECT_EQ( movingMedian.Value(), data[i].Median );
        EXPECT_EQ( movingMedian.IsPrimed(), data[i].IsPrimed );
    }
}

/// Test reset functionality.
///
TEST_F( TestMovingMedianFilter, TestReset )
{
    static const Sample data[] = {
        { 0, 0, false },
        { 1, 0, false },
        { 2, 1, false },
        { 3, 1, false },
        { 4, 2, true },
        { 5, 3, true },
        { 6, 4, true },
    };

    MovingMedianFilter movingMedian;

    for ( uint16_t i = 0; i < NUM_ELEMS( data ); i++ )
    {
        EXPECT_EQ( movingMedian.Add( data[i].Value ), data[i].Median );
        EXPECT_EQ( movingMedian.Value(), data[i].Median );
        EXPECT_EQ( movingMedian.IsPrimed(), data[i].IsPrimed );
    }

    // Reset the filter and the results should be identical to the previous run
    movingMedian.Reset();

    for ( uint16_t i = 0; i < NUM_ELEMS( data ); i++ )
    {
        EXPECT_EQ( movingMedian.Add( data[i].Value ), data[i].Median );
        EXPECT_EQ( movingMedian.Value(), data[i].Median );
        EXPECT_EQ( movingMedian.IsPrimed(), data[i].IsPrimed );
    }
}

/// Test functionality of the filter with reverse ordered samples.
///
TEST_F( TestMovingMedianFilter, TestReverseOrder )
{
    static const Sample data[] = {
        { 6, 6, false },
        { 5, 5, false },
        { 4, 5, false },
        { 3, 4, false },
        { 2, 4, true },
        { 1, 3, true },
        { 0, 2, true },
    };

    MovingMedianFilter movingMedian;

    for ( uint16_t i = 0; i < NUM_ELEMS( data ); i++ )
    {
        EXPECT_EQ( movingMedian.Add( data[i].Value ), data[i].Median );
        EXPECT_EQ( movingMedian.Value(), data[i].Median );
        EXPECT_EQ( movingMedian.IsPrimed(), data[i].IsPrimed );
    }
}

/// Test functionality of the filter with mixed ordered samples.
///
TEST_F( TestMovingMedianFilter, TestMixedOrder )
{
    static const Sample data[] = {
        { 5, 5, false },
        { 8, 6, false },
        { 7, 7, false },
        { 8, 7, false },
        { 5, 7, true },
        { 1, 7, true },
        { 4, 5, true },
        { 19, 5, true },
        { 12, 5, true },
        { 16, 12, true },
        { 10, 12, true },
        { 13, 13, true },
        { 20, 13, true },
        { 14, 14, true },
        { 8, 13, true },
        { 4, 13, true },
        { 0, 8, true },
        { 6, 6, true },
        { 5, 5, true },
        { 0, 4, true },
        { 8, 5, true },
    };

    MovingMedianFilter movingMedian;

    for ( uint16_t i = 0; i < NUM_ELEMS( data ); i++ )
    {
        EXPECT_EQ( movingMedian.Add( data[i].Value ), data[i].Median );
        EXPECT_EQ( movingMedian.Value(), data[i].Median );
        EXPECT_EQ( movingMedian.IsPrimed(), data[i].IsPrimed );
    }
}
