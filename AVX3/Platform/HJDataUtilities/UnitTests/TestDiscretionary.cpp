/// Tests the Discretionary implementation.
///

// Includes
#include "HJDataUtilities/Discretionary.h"
#include "Dummies/MockTypes.h"
#include <gtest/gtest.h>
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"


// Defines

// Types

// Local Functions

using namespace HamJet::Data::Utilities;

class TestDiscretionary : public testing::Test
{};

TEST_F( TestDiscretionary, TestError )
{
    Discretionary<uint32_t> x{ Error };
    ASSERT_TRUE( x.IsError() );
    ASSERT_FALSE( x.IsNotFitted() );
    ASSERT_FALSE( x.HasValue() );
    ASSERT_EQ( 0, x.Value() );
    ASSERT_EQ( 10, x.ValueOr( 10 ) );
    ASSERT_FALSE( x.Equals( 0 ) );
    ASSERT_FALSE( x.NotEquals( 0 ) );
}

TEST_F( TestDiscretionary, TestNotFitted )
{
    Discretionary<uint32_t> x{ NotFitted };
    ASSERT_FALSE( x.IsError() );
    ASSERT_TRUE( x.IsNotFitted() );
    ASSERT_FALSE( x.HasValue() );
    ASSERT_EQ( 0, x.Value() );
    ASSERT_EQ( 10, x.ValueOr( 10 ) );
    ASSERT_FALSE( x.Equals( 0 ) );
    ASSERT_FALSE( x.NotEquals( 0 ) );
}

TEST_F( TestDiscretionary, TestValue )
{
    Discretionary<uint32_t> x{ 42 };
    ASSERT_FALSE( x.IsError() );
    ASSERT_FALSE( x.IsNotFitted() );
    ASSERT_TRUE( x.HasValue() );
    ASSERT_EQ( 42, x.Value() );
    ASSERT_EQ( 42, x.ValueOr( 10 ) );
    ASSERT_FALSE( x.Equals( 0 ) );
    ASSERT_TRUE( x.NotEquals( 0 ) );
    ASSERT_TRUE( x.Equals( 42 ) );
    ASSERT_FALSE( x.NotEquals( 42 ) );
}

TEST_F( TestDiscretionary, TestAssignmentOfError )
{
    Discretionary<uint32_t> x{ 42 };
    x = Error;
    ASSERT_TRUE( x.IsError() );
    ASSERT_FALSE( x.IsNotFitted() );
    ASSERT_FALSE( x.HasValue() );
    ASSERT_EQ( 0, x.Value() );
    ASSERT_EQ( 10, x.ValueOr( 10 ) );
    ASSERT_FALSE( x.Equals( 0 ) );
    ASSERT_FALSE( x.NotEquals( 0 ) );
}

TEST_F( TestDiscretionary, TestAssignmentOfNotFitted )
{
    Discretionary<uint32_t> x{ 42 };
    x = NotFitted;
    ASSERT_FALSE( x.IsError() );
    ASSERT_TRUE( x.IsNotFitted() );
    ASSERT_FALSE( x.HasValue() );
    ASSERT_EQ( 0, x.Value() );
    ASSERT_EQ( 10, x.ValueOr( 10 ) );
    ASSERT_FALSE( x.Equals( 0 ) );
    ASSERT_FALSE( x.NotEquals( 0 ) );
}

TEST_F( TestDiscretionary, TestAssignmentOfValue )
{
    Discretionary<uint32_t> x{ 24 };
    x = 42;
    ASSERT_FALSE( x.IsError() );
    ASSERT_FALSE( x.IsNotFitted() );
    ASSERT_TRUE( x.HasValue() );
    ASSERT_EQ( 42, x.Value() );
    ASSERT_EQ( 42, x.ValueOr( 10 ) );
    ASSERT_FALSE( x.Equals( 0 ) );
    ASSERT_TRUE( x.NotEquals( 0 ) );
    ASSERT_TRUE( x.Equals( 42 ) );
    ASSERT_FALSE( x.NotEquals( 42 ) );
}

TEST_F( TestDiscretionary, TestErrorValueAs )
{
    Discretionary<uint32_t> x{ Error };
    const auto asPercent = x.ValueAs<PercentageUnipolar>();
    ASSERT_EQ( PercentageUnipolar::Error, asPercent );
}

TEST_F( TestDiscretionary, TestNotFittedValueAs )
{
    Discretionary<uint32_t> x{ NotFitted };
    const auto asPercent = x.ValueAs<PercentageUnipolar>();
    ASSERT_EQ( PercentageUnipolar::NotFitted, asPercent );
}

TEST_F( TestDiscretionary, TestValueAs )
{
    Discretionary<uint32_t> x{ 100 };
    const auto asPercent = x.ValueAs<PercentageUnipolar>();
    ASSERT_EQ( PercentageUnipolar::NominalMaximum, asPercent );
}