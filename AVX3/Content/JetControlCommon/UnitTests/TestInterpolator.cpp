/// Test the interpolator. Imported from bA2
///
/// @file   TestInterpolator.cpp
/// @date   26/05/2016
///

// Includes
#include <gtest/gtest.h>
#include "Interpolator.h"


// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

using namespace AVX3;

class TestInterpolator : public testing::Test
{
};

TEST_F( TestInterpolator, TestBasic )
{
    Interpolator interpolator;

    // Push in the first good value
    interpolator.Feed( 1000, true );

    // Output should be this first value
    ASSERT_NEAR( interpolator.Step(), 1000, 1 );

    // Same for the rest of the time until the next sample arrives
    ASSERT_NEAR( interpolator.Step(), 1000, 1 );
    ASSERT_NEAR( interpolator.Step(), 1000, 1 );
    ASSERT_NEAR( interpolator.Step(), 1000, 1 );
    ASSERT_NEAR( interpolator.Step(), 1000, 1 );
    ASSERT_NEAR( interpolator.Step(), 1000, 1 );
    ASSERT_NEAR( interpolator.Step(), 1000, 1 );
    ASSERT_NEAR( interpolator.Step(), 1000, 1 );
    ASSERT_NEAR( interpolator.Step(), 1000, 1 );
    ASSERT_NEAR( interpolator.Step(), 1000, 1 );

    interpolator.Feed( 500 );

    // Starts bringing in the new value
    ASSERT_NEAR( interpolator.Step(), 950, 1 );
    ASSERT_NEAR( interpolator.Step(), 900, 1 );
    ASSERT_NEAR( interpolator.Step(), 850, 1 );
    ASSERT_NEAR( interpolator.Step(), 800, 1 );
    ASSERT_NEAR( interpolator.Step(), 750, 1 );
    ASSERT_NEAR( interpolator.Step(), 700, 1 );
    ASSERT_NEAR( interpolator.Step(), 650, 1 );
    ASSERT_NEAR( interpolator.Step(), 600, 1 );
    ASSERT_NEAR( interpolator.Step(), 550, 1 );
    ASSERT_NEAR( interpolator.Step(), 500, 1 );

    interpolator.Feed( 1500 );

    // Starts bringing in the new value
    ASSERT_NEAR( interpolator.Step(), 600, 1 );
    ASSERT_NEAR( interpolator.Step(), 700, 1 );
    ASSERT_NEAR( interpolator.Step(), 800, 1 );
    ASSERT_NEAR( interpolator.Step(), 900, 1 );
    ASSERT_NEAR( interpolator.Step(), 1000, 1 );
    ASSERT_NEAR( interpolator.Step(), 1100, 1 );
    ASSERT_NEAR( interpolator.Step(), 1200, 1 );
    ASSERT_NEAR( interpolator.Step(), 1300, 1 );
    ASSERT_NEAR( interpolator.Step(), 1400, 1 );
    ASSERT_NEAR( interpolator.Step(), 1500, 1 );

    // Keeps supplying the old value
    ASSERT_NEAR( interpolator.Step(), 1500, 1 );
    ASSERT_NEAR( interpolator.Step(), 1500, 1 );
    ASSERT_NEAR( interpolator.Step(), 1500, 1 );
}

TEST_F( TestInterpolator, TestEarly )
{
    // Next sample is slightly early.  Gets queued until the next tick

    Interpolator interpolator;
    interpolator.Feed( 1000, true );

    ASSERT_NEAR( interpolator.Step(), 1000, 1 );
    ASSERT_NEAR( interpolator.Step(), 1000, 1 );
    ASSERT_NEAR( interpolator.Step(), 1000, 1 );
    ASSERT_NEAR( interpolator.Step(), 1000, 1 );
    ASSERT_NEAR( interpolator.Step(), 1000, 1 );
    ASSERT_NEAR( interpolator.Step(), 1000, 1 );
    ASSERT_NEAR( interpolator.Step(), 1000, 1 );
    ASSERT_NEAR( interpolator.Step(), 1000, 1 );
    ASSERT_NEAR( interpolator.Step(), 1000, 1 );
    ASSERT_NEAR( interpolator.Step(), 1000, 1 );

    // Push in the next.  Starts coming in immediately
    interpolator.Feed( 2000, true );

    ASSERT_NEAR( interpolator.Step(), 1100, 1 );
    ASSERT_NEAR( interpolator.Step(), 1200, 1 );
    ASSERT_NEAR( interpolator.Step(), 1300, 1 );
    ASSERT_NEAR( interpolator.Step(), 1400, 1 );
    ASSERT_NEAR( interpolator.Step(), 1500, 1 );
    ASSERT_NEAR( interpolator.Step(), 1600, 1 );
    ASSERT_NEAR( interpolator.Step(), 1700, 1 );
    ASSERT_NEAR( interpolator.Step(), 1800, 1 );
    ASSERT_NEAR( interpolator.Step(), 1900, 1 );

    ASSERT_EQ( interpolator.Early, 0 );

    // Next is slightly early.  Ignored until later.
    interpolator.Feed( 2500, true );
    ASSERT_EQ( interpolator.Early, 1 );

    ASSERT_NEAR( interpolator.Step(), 2000, 1 );

    ASSERT_NEAR( interpolator.Step(), 2050, 1 );
    ASSERT_NEAR( interpolator.Step(), 2100, 1 );
    ASSERT_NEAR( interpolator.Step(), 2150, 1 );
}

TEST_F( TestInterpolator, TestLate )
{
    // Next sample is slightly late.  Starts taking affect immediately
    Interpolator interpolator;
    interpolator.Feed( 1000, true );

    ASSERT_NEAR( interpolator.Step(), 1000, 1 );
    ASSERT_NEAR( interpolator.Step(), 1000, 1 );
    ASSERT_NEAR( interpolator.Step(), 1000, 1 );
    ASSERT_NEAR( interpolator.Step(), 1000, 1 );
    ASSERT_NEAR( interpolator.Step(), 1000, 1 );
    ASSERT_NEAR( interpolator.Step(), 1000, 1 );
    ASSERT_NEAR( interpolator.Step(), 1000, 1 );
    ASSERT_NEAR( interpolator.Step(), 1000, 1 );
    ASSERT_NEAR( interpolator.Step(), 1000, 1 );
    ASSERT_NEAR( interpolator.Step(), 1000, 1 );

    // Push in the next.  Starts coming in immediately
    interpolator.Feed( 2000, true );

    ASSERT_NEAR( interpolator.Step(), 1100, 1 );
    ASSERT_NEAR( interpolator.Step(), 1200, 1 );
    ASSERT_NEAR( interpolator.Step(), 1300, 1 );
    ASSERT_NEAR( interpolator.Step(), 1400, 1 );
    ASSERT_NEAR( interpolator.Step(), 1500, 1 );
    ASSERT_NEAR( interpolator.Step(), 1600, 1 );
    ASSERT_NEAR( interpolator.Step(), 1700, 1 );
    ASSERT_NEAR( interpolator.Step(), 1800, 1 );
    ASSERT_NEAR( interpolator.Step(), 1900, 1 );
    ASSERT_NEAR( interpolator.Step(), 2000, 1 );

    // Next is slightly late.  Jumps to catch up
    ASSERT_NEAR( interpolator.Step(), 2000, 1 );

    ASSERT_EQ( interpolator.Late, 0 );

    interpolator.Feed( 2500, true );
    ASSERT_NEAR( interpolator.Step(), 2100, 1 );
    ASSERT_NEAR( interpolator.Step(), 2150, 1 );

    ASSERT_EQ( interpolator.Late, 1 );
}

TEST_F( TestInterpolator, TestKeepUp )
{
    // Keeps up with the incoming data even if it's significantly faster
    Interpolator interpolator;
    interpolator.Feed( 10000, true );

    ASSERT_NEAR( interpolator.Step(), 10000, 1 );
    ASSERT_NEAR( interpolator.Step(), 10000, 1 );
    ASSERT_NEAR( interpolator.Step(), 10000, 1 );
    ASSERT_NEAR( interpolator.Step(), 10000, 1 );
    ASSERT_NEAR( interpolator.Step(), 10000, 1 );
    ASSERT_NEAR( interpolator.Step(), 10000, 1 );
    ASSERT_NEAR( interpolator.Step(), 10000, 1 );
    ASSERT_NEAR( interpolator.Step(), 10000, 1 );
    ASSERT_NEAR( interpolator.Step(), 10000, 1 );
    ASSERT_NEAR( interpolator.Step(), 10000, 1 );

    uint32_t j = 10000;

    for ( uint32_t step = 100; step < 500; step += 50 )
    {
        j += step;
        interpolator.Feed( j, true );

        ASSERT_NEAR( j, interpolator.Step(), j * 10 / 100 );
        ASSERT_NEAR( j, interpolator.Step(), j * 10 / 100 );
        ASSERT_NEAR( j, interpolator.Step(), j * 10 / 100 );
        ASSERT_NEAR( j, interpolator.Step(), j * 10 / 100 );
        ASSERT_NEAR( j, interpolator.Step(), j * 10 / 100 );
        ASSERT_NEAR( j, interpolator.Step(), j * 10 / 100 );
        ASSERT_NEAR( j, interpolator.Step(), j * 10 / 100 );
        ASSERT_NEAR( j, interpolator.Step(), j * 10 / 100 );
        ASSERT_NEAR( j, interpolator.Step(), j * 10 / 100 );
    }
}
