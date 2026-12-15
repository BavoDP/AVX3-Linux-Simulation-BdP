/// Test the random number generator.
///
/// @file   TestRandom.cpp
/// @date   30/08/07
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Math/Random.h"
#include <cmath>

#include <stdio.h>
using namespace HamJet::RTE::Math;

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

class TestRandom : public testing::Test
{
protected:
    /// Park-Miller implementation from crng.c
    uint32_t ParkMiller( uint32_t seed )
    {
#define PARK_MILLER_A 16807L
#define PARK_MILLER_M 2147483647L /* 2^31-1 */

        double const a = PARK_MILLER_A;
        double const m = PARK_MILLER_M;

        seed = (uint32_t)( fmod( ( seed * a ), m ) );

        return seed;
    }
};

TEST_F( TestRandom, TestBasic )
{
    Random r( 123 );

    uint32_t v1 = r.Next();
    uint32_t v2 = r.Next();
    uint32_t v3 = r.Next();
    uint32_t v4 = r.Next();

    ASSERT_NE( v1, v2 );
    ASSERT_NE( v1, v3 );
    ASSERT_NE( v1, v4 );

    ASSERT_NE( v2, v3 );
    ASSERT_NE( v2, v4 );

    ASSERT_NE( v3, v4 );
}

TEST_F( TestRandom, TestWidth )
{
    Random r( 12345678 );
    uint32_t acc = 0;

    for ( int i = 0; i < 50; i++ )
    {
        acc |= r.Next();
    }

    // A reasonable number of samples should cover all of the bits of MaxValue.
    constexpr uint32_t maxValue = INT32_MAX - 1;
    ASSERT_LE( maxValue, acc );
}

/// Same seed should give the same sequence
TEST_F( TestRandom, TestSeed )
{
    Random r1( 45678 );

    uint32_t v1 = r1.Next();
    uint32_t v2 = r1.Next();
    uint32_t v3 = r1.Next();

    Random r2( 45678 );

    ASSERT_EQ( v1, r2.Next() );
    ASSERT_EQ( v2, r2.Next() );
    ASSERT_EQ( v3, r2.Next() );
}

/// A seed of zero should still give random numbers.  Note that
/// zero is an invalid seed.
TEST_F( TestRandom, TestZero )
{
    Random r1( 0 );

    uint32_t v1 = r1.Next();
    uint32_t v2 = r1.Next();
    uint32_t v3 = r1.Next();

    ASSERT_NE( v1, v2 );
    ASSERT_NE( v1, v3 );
    ASSERT_NE( v2, v3 );
}

/// Implementation agrees with the original Park-Miller version.
TEST_F( TestRandom, TestIsParkMiller )
{
    Random r( 67890 );
    uint32_t seed = 67890;

    for ( int i = 0; i < 100; i++ )
    {
        seed = ParkMiller( seed );
        ASSERT_EQ( seed, r.Next() );
    }
}

TEST_F( TestRandom, TestKnown )
{
    // The code at http://www.firstpr.com.au/dsp/rand31/rand31-park-miller-carta.cc.txt
    // gives the expected value after 10,000 iterations
    Random r( 1 );
    uint32_t v;

    for ( int i = 0; i < 10000; i++ )
    {
        v = r.Next();
    }

    ASSERT_EQ( v, 1043618065 );
}
