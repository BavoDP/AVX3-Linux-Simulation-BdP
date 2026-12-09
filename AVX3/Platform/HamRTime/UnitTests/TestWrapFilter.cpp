/// Test the Wrap Filter class.
///
/// @file   TestWrapFilter.cpp
/// @date   01/02/2018
///

// Includes

#include "gtest/gtest.h"
#include "HamRTime/Utilities/WrapFilter.h"
#include "HamRTime/Math/Math.h"

using namespace HamJet::RTE::Utilities;
using namespace HamJet::RTE;


class TestWrapFilter : public testing::Test
{

};

TEST_F( TestWrapFilter, TestBasicFunctionality )
{
    WrapFilter filter( 180 );

    ASSERT_EQ( filter.Value(), HUGE_VAL );
    ASSERT_EQ( filter.Step( 90.0f ), 90.0f );
    ASSERT_EQ( filter.Step( 180.0f ), 180.0f );
    ASSERT_EQ( filter.Step( -179.9f ), 180.1f );
    ASSERT_EQ( filter.Step( 180.0f ), 180.0f );
    ASSERT_EQ( filter.Step( -170.0f ), 190.0f );
    ASSERT_EQ( filter.Step( 170.0f ), 170.0f );
    ASSERT_EQ( filter.Step( -170.0f ), 190.0f );
    ASSERT_EQ( filter.Step( -90.0f ), 270.0f );
    ASSERT_EQ( filter.Step( 10.0f ), 370.0f );
    ASSERT_EQ( filter.Value(), 370.0 );
}

TEST_F( TestWrapFilter, TestWrap360 )
{
    WrapFilter filter( 180 );

    // Wind it up...
    for ( int32_t value = 0; value <= 740; value += 10 )
    {
        ASSERT_FLOAT_EQ( filter.StepF( Math::Mod( (float)value, 360.0 ) ), (float)value );
    }
    // Now unwind it again...
    for ( int32_t value = 740; value >= 0; value -= 10 )
    {
        ASSERT_FLOAT_EQ( filter.StepF( Math::Mod( (float)value, 360.0 ) ), (float)value );
    }
}

TEST_F( TestWrapFilter, TestInvalid )
{
    WrapFilter filter( 180 );

    ASSERT_EQ( filter.Step( 90.0f ), 90.0f );
    ASSERT_EQ( filter.Step( -170.0f ), 190.0f );

    ASSERT_EQ( filter.Step( 360.0f, false ), 190.0f );
    ASSERT_EQ( filter.Step( 0.0f, false ), 190.0f );
    ASSERT_EQ( filter.Step( -170.0f, true ), -170.0f );
    ASSERT_EQ( filter.Step( 170.0f, true ), -190.0f );
}

TEST_F( TestWrapFilter, TestReset )
{
    WrapFilter filter( 180 );

    ASSERT_EQ( filter.Step( -90.0f ), -90.0f );
    ASSERT_EQ( filter.Step( 170.0f ), -190.0f );

    filter.Reset();
    ASSERT_EQ( filter.Step( 360.0f, false ), HUGE_VAL );
    ASSERT_EQ( filter.Step( -170.0f ), -170.0f );
    ASSERT_EQ( filter.Step( 170.0f ), -190.0f );
}
