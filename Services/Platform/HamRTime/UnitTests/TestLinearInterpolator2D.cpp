/// Test the LinearInterpolater2D template class.
///
/// @file   TestLinearInterpolater2D.cpp
/// @date   2/3/2018
///
/// When looking at code coverage, look at the LinearInterpolater2D<10> entry, as most tests target Capacity==10
/// There are 3 un-reachable blocks in XFromY and YFromX, where deltay or deltax == 0
/// which means coverage is not 100%

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HamRTime/Utilities/LinearInterpolater2D.h"
#include "HamRTime/ErrorNo.h"

// Defines
#define NUM_ENTRIES(x)  (sizeof(x)/sizeof(x[0]))

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

using namespace HamJet::RTE::Utilities;


TEST(LinearInterpolater2D, NoInitialisation)
{
    LinearInterpolater2D<10>  lookup;
    float x;
    float y;

    EXPECT_EQ(ErrorNotInitialised, lookup.XFromY(1, x));
    EXPECT_EQ(ErrorNotInitialised, lookup.YFromX(1, y));

    LinearInterpolater2D<10>  lookupB;
    EXPECT_EQ(ErrorIllegal, lookupB.Init(lookup));

    EXPECT_EQ(ErrorNotInitialised, lookupB.XFromY(1, x));
    EXPECT_EQ(ErrorNotInitialised, lookupB.YFromX(1, y));
}


TEST(LinearInterpolater2D, InitialisationBasic)
{
    Point2D  tableSlope1[] =
    {
        {0,0},
        {1,1},
        {5,5}
    };

    LinearInterpolater2D<10>  lookup;
    EXPECT_EQ(ErrorIllegal, lookup.Init(tableSlope1, 1));
    EXPECT_EQ(ErrorIllegal, lookup.Init(tableSlope1, 11));
    EXPECT_EQ(ErrorOK, lookup.Init(tableSlope1, NUM_ENTRIES(tableSlope1)));

    LinearInterpolater2D<10>  lookupB;
    EXPECT_EQ(ErrorOK, lookupB.Init(lookup));
}

TEST( LinearInterpolater2D, NonDefaultConstruction )
{
    LinearInterpolater2D<3> lookup(
    {
        Point2D{0,0},
        Point2D{1,1},
        Point2D{5,5}
    } );

    for ( uint32_t i = 0; i < 6; i++ )
    {
        float x = 100.0f;
        EXPECT_EQ( lookup.YFromX( static_cast<float>(i), x ), ErrorNo::ErrorOK );
        EXPECT_EQ( x, static_cast< float >( i ) );
    }
}

TEST( LinearInterpolater2D, ConstructionWithTransform )
{
    LinearInterpolater2D<3> lookup(
        {
            Point2D{0,0},
            Point2D{1,1},
            Point2D{5,5}
        },
        []( const Point2D& point ) -> Point2D
        {
            return { point.X, point.Y * 2 };
        }
    );

    for ( uint32_t i = 0; i < 6; i++ )
    {
        float x = 100.0f;
        EXPECT_EQ( lookup.YFromX( static_cast< float >( i ), x ), ErrorNo::ErrorOK );
        EXPECT_EQ( x, static_cast< float >( i * 2 ) );
    }
}


TEST(LinearInterpolater2D, InitialisationMonotonic)
{
    LinearInterpolater2D<10> lookup;
    // X and Y both increasing
    {
        Point2D table[] =
        {
            { 0,0 },
            { 1,1 },
            { 5,5 }
        };

        EXPECT_EQ( ErrorOK, lookup.Init( table, NUM_ENTRIES( table ) ) );
    }

    // X not monotonic
    {
        Point2D table[] =
        {
            { 0,0 },
            { 5,1 },
            { 4,5 }
        };
        EXPECT_EQ( ErrorIllegal, lookup.Init( table, NUM_ENTRIES( table ) ) );
    }

    // X Decreasing
    {
        Point2D table[] =
        {
            {  0,0 },
            { -1,1 },
            { -2,5 }
        };
        EXPECT_EQ( ErrorOK, lookup.Init( table, NUM_ENTRIES( table ) ) );
    }

    // X Decreasing but not monotonic
    {
        Point2D table[] =
        {
            {  0,0 },
            { -3,1 },
            { -2,5 }
        };
        EXPECT_EQ( ErrorIllegal, lookup.Init( table, NUM_ENTRIES( table ) ) );
    }

    // Y Decreasing
    {
        Point2D table[] =
        {
            { 0,3 },
            { 2,2 },
            { 3,1 }
        };
        EXPECT_EQ( ErrorOK, lookup.Init( table, NUM_ENTRIES( table ) ) );
    }

    // Y not monotonic
    {
        Point2D table[] =
        {
            { 0,0 },
            { 1,5 },
            { 2,1 }
        };
        EXPECT_EQ( ErrorIllegal, lookup.Init( table, NUM_ENTRIES( table ) ) );
    }

    // Y not monotonic
    {
        Point2D table[] =
        {
            { 0,1 },
            { 1,5 },
            { 2,0 }
        };
        EXPECT_EQ( ErrorIllegal, lookup.Init( table, NUM_ENTRIES( table ) ) );
    }
}


TEST(LinearInterpolater2D, LookupY)
{
    // X and Y both increasing
    Point2D  tableSlope1[] =
    {
        { 0,0 },
        { 1,1 },
        { 5,5 }
    };

    LinearInterpolater2D<10>  lookup;
    EXPECT_EQ(ErrorOK, lookup.Init(tableSlope1, NUM_ENTRIES(tableSlope1)));

    Point2D testPoints[] =
    {
        { -1.0f, 0.0f },
        {  0.0f, 0.0f },
        {  0.9f, 0.9f },
        {  1.0f, 1.0f },
        {  1.000001f, 1.000001f },
        {  1.1f, 1.1f },
        {  1.0f, 1.0f },
        {  2.0f, 2.0f },
        {  3.0f, 3.0f },
        {  4.0f, 4.0f },
        {  4.9f, 4.9f },
        {  5.0f, 5.0f },
        {  6.0f, 5.0f },
    };

    for (int i = 0; i < NUM_ENTRIES(testPoints); ++i)
    {
        float x = testPoints[i].X;
        float y;
        EXPECT_EQ(ErrorOK, lookup.YFromX(x, y));

        EXPECT_FLOAT_EQ(y, testPoints[i].Y);
    }
}


TEST(LinearInterpolater2D, LookupX)
{
    // X and Y both increasing
    Point2D  tableSlope1[] =
    {
        { 0,0 },
        { 1,1 },
        { 5,5 }
    };

    LinearInterpolater2D<10>  lookup;
    EXPECT_EQ(ErrorOK, lookup.Init(tableSlope1, NUM_ENTRIES(tableSlope1)));

    Point2D testPoints[] =
    {
        { 0.0f,-1.0f },
        { 0.0f, 0.0f },
        { 0.9f, 0.9f },
        { 1.0f, 1.0f },
        { 1.1f, 1.1f },
        { 1.0f, 1.0f },
        { 2.0f, 2.0f },
        { 3.0f, 3.0f },
        { 4.0f, 4.0f },
        { 4.9f, 4.9f },
        { 5.0f, 5.0f },
        { 5.0f, 6.0f },
    };

    for (int i = 0; i < NUM_ENTRIES(testPoints); ++i)
    {
        float x;
        float y = testPoints[i].Y;
        EXPECT_EQ(ErrorOK, lookup.XFromY(y, x));

        EXPECT_FLOAT_EQ(x, testPoints[i].X);
    }
}


TEST(LinearInterpolater2D, LookupXWithYDecreasing)
{
    Point2D table[] =
    {
        { 0, 1 },
        { 1, 0 },
        { 5,-2 }
    };

    LinearInterpolater2D<10>  lookup;
    EXPECT_EQ(ErrorOK, lookup.Init(table, NUM_ENTRIES(table)));

    Point2D testPoints[] =
    {
        { 0.0f, 2.0f },
        { 0.0f, 1.0f },
        { 0.1f, 0.9f },
        { 1.0f, 0.0f },
        { 3.0f,-1.0f },
        { 5.0f,-2.0f },
        { 5.0f,-3.0f },
    };

    for (int i = 0; i < NUM_ENTRIES(testPoints); ++i)
    {
        float x;
        float y = testPoints[i].Y;
        EXPECT_EQ(ErrorOK, lookup.XFromY(y, x));

        EXPECT_FLOAT_EQ(x, testPoints[i].X);
    }
}

TEST(LinearInterpolater2D, SetPointY)
{
    Point2D table[] =
    {
        { 0, 0 },
        { 1, 1 },
        { 5, 5 }
    };

    LinearInterpolater2D<10>  lookup;
    EXPECT_EQ(ErrorOK, lookup.Init(table, NUM_ENTRIES(table)));

    EXPECT_EQ(ErrorOK, lookup.SetPointY(1, 2.0f));
    EXPECT_FLOAT_EQ(2.0f, lookup[1].Y);
    EXPECT_EQ(ErrorInvalid, lookup.SetPointY(3, 2.0f));
    EXPECT_TRUE(lookup.IsInitialised());

    // Breaking Y monotonicity resets the interpolater
    EXPECT_EQ(ErrorIllegal, lookup.SetPointY(1, 10.0f));
    EXPECT_FALSE(lookup.IsInitialised());
}