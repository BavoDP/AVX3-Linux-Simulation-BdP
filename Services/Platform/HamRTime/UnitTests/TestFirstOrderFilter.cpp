/// Tests the FirstOrderFilter
///
/// @file   TestFirstOrderFilter.cpp
/// @date   12/04/2019
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Utilities/FirstOrderFilter.h"
#include "HamRTime/Math/Math.h"

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

using HamJet::RTE::Utilities::FirstOrderFilter;
using HamJet::RTE::Math::DegreesToRadians;

class TestFirstOrderFilter : public testing::Test
{
};

TEST_F( TestFirstOrderFilter, TestDefault )
{
    FirstOrderFilter filter;
    EXPECT_EQ( 0.0f, filter.Get() );
}

TEST_F( TestFirstOrderFilter, TestUninitialised )
{
    FirstOrderFilter filter;
    filter.Step( 1.0f );
    EXPECT_EQ( 1.0f, filter.Get() );

    filter.Step( 2.0f );
    EXPECT_EQ( 2.0f, filter.Get() );

    filter.Step( 100.0f );
    EXPECT_EQ( 100.0f, filter.Get() );
}

TEST_F( TestFirstOrderFilter, TestStep )
{
    FirstOrderFilter filter;
    // 1 second time constant with 100ms step:
    filter.Init( 1.0f, 0.1f );

    filter.Step( 1.0f );
    EXPECT_EQ( 0.1f, filter.Get() );

    filter.Step( 1.0f );
    EXPECT_FLOAT_EQ( 0.19f, filter.Get() );

    filter.Step( 1.0f );
    EXPECT_FLOAT_EQ( 0.271f, filter.Get() );

    filter.Step( 1.0f );
    EXPECT_FLOAT_EQ( 0.3439f, filter.Get() );

    filter.Step( 1.0f );
    EXPECT_FLOAT_EQ( 0.40951f, filter.Get() );

    filter.Step( 1.0f );
    EXPECT_FLOAT_EQ( 0.468559f, filter.Get() );

    filter.Step( 1.0f );
    EXPECT_FLOAT_EQ( 0.521703f, filter.Get() );

    filter.Step( 1.0f );
    EXPECT_FLOAT_EQ( 0.569533f, filter.Get() );

    filter.Step( 1.0f );
    EXPECT_FLOAT_EQ( 0.61257946f, filter.Get() );

    filter.Step( 1.0f );
    EXPECT_FLOAT_EQ( 0.65132153f, filter.Get() );

    filter.Step( 1.0f );
    EXPECT_FLOAT_EQ( 0.68618941f, filter.Get() );
}

TEST_F( TestFirstOrderFilter, TestStepAngleEastToWest )
{
    // Start close to the discontinuity:
    FirstOrderFilter filter( DegreesToRadians( 175.0f ) );
    // 1 second time constant with 100ms step:
    filter.Init( 1.0f, 0.1f );

    filter.StepAngle( DegreesToRadians( 179.0f ) );
    EXPECT_FLOAT_EQ( DegreesToRadians( 175.39999f ), filter.Get() );

    filter.StepAngle( DegreesToRadians( 179.99f ) );
    EXPECT_FLOAT_EQ( DegreesToRadians( 175.85898f ), filter.Get() );

    // Value crosses East to West, filter stays behind but going in the right direction
    filter.StepAngle( DegreesToRadians( -179.0f ) );
    EXPECT_FLOAT_EQ( DegreesToRadians( 176.37306f ), filter.Get() );

    filter.StepAngle( DegreesToRadians( -165.0f ) );
    EXPECT_FLOAT_EQ( DegreesToRadians( 178.23576f ), filter.Get() );

    // Filter finally crosses discontinuity correctly
    filter.StepAngle( DegreesToRadians( -150.0f ) );
    EXPECT_FLOAT_EQ( DegreesToRadians( -178.5878f ), filter.Get() );
}

TEST_F( TestFirstOrderFilter, TestStepAngleWestToEast )
{
    // Start close to the discontinuity:
    FirstOrderFilter filter( DegreesToRadians( -175.0f ) );
    // 1 second time constant with 100ms step:
    filter.Init( 1.0f, 0.1f );

    filter.StepAngle( DegreesToRadians( -179.0f ) );
    EXPECT_FLOAT_EQ( DegreesToRadians( -175.39999f ), filter.Get() );

    filter.StepAngle( DegreesToRadians( -179.99f ) );
    EXPECT_FLOAT_EQ( DegreesToRadians( -175.85898f ), filter.Get() );

    // Value crosses West to East, filter stays behind but going in the right direction
    filter.StepAngle( DegreesToRadians( 179.0f ) );
    EXPECT_FLOAT_EQ( DegreesToRadians( -176.37306f ), filter.Get() );

    filter.StepAngle( DegreesToRadians( 165.0f ) );
    EXPECT_FLOAT_EQ( DegreesToRadians( -178.23576f ), filter.Get() );

    // Filter finally crosses discontinuity correctly
    filter.StepAngle( DegreesToRadians( 150.0f ) );
    EXPECT_FLOAT_EQ( DegreesToRadians( 178.5878f ), filter.Get() );
}

TEST_F( TestFirstOrderFilter, TestStepAngleFromDueNorthClockwise )
{
    // No discontinuity correction from due North
    FirstOrderFilter filter( DegreesToRadians( 0.0f ) );
    // 1 second time constant with 100ms step:
    filter.Init( 1.0f, 0.1f );

    filter.StepAngle( DegreesToRadians( 179.0f ) );
    EXPECT_FLOAT_EQ( DegreesToRadians( 17.9f ), filter.Get() );

    // Going back West, but the shortest distance is to keep going Clockwise:
    filter.StepAngle( DegreesToRadians( -179.0f ) );
    EXPECT_FLOAT_EQ( DegreesToRadians( 34.20999959287f ), filter.Get() );

    // And again:
    filter.StepAngle( DegreesToRadians( -179.0f ) );
    EXPECT_FLOAT_EQ( DegreesToRadians( 48.889f ), filter.Get() );
}

TEST_F( TestFirstOrderFilter, TestStepAngleFromDueNorthCounterClockwise )
{
    // No discontinuity correction from due North
    FirstOrderFilter filter( DegreesToRadians( 0.0f ) );
    // 1 second time constant with 100ms step:
    filter.Init( 1.0f, 0.1f );

    filter.StepAngle( DegreesToRadians( -179.0f ) );
    EXPECT_FLOAT_EQ( DegreesToRadians( -17.9f ), filter.Get() );

    // Going back East, but the shortest distance is to keep going counter clockwise:
    filter.StepAngle( DegreesToRadians( 179.0f ) );
    EXPECT_FLOAT_EQ( DegreesToRadians( -34.20999959287f ), filter.Get() );

    // And again:
    filter.StepAngle( DegreesToRadians( 179.0f ) );
    EXPECT_FLOAT_EQ( DegreesToRadians( -48.889f ), filter.Get() );
}
