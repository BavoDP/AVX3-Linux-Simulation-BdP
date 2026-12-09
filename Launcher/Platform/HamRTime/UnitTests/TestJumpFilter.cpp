/// Test the Jump Filter class.
///

// Includes

#include "gtest/gtest.h"
#include "HamRTime/Utilities/JumpFilter.h"

using namespace HamJet::RTE::Utilities;

class FloatJumpFilter : public JumpFilter<float>
{
public:
    // Use inheritance of protected members to avoid having to use friend classes
    static const uint8_t ResetCount = _ResetCount;
};
class TestJumpFilter : public testing::Test
{
};

TEST_F( TestJumpFilter, TestBasicFunctionality )
{
    FloatJumpFilter filter;

    ASSERT_EQ( filter.Value(), 0.0 );
    ASSERT_FALSE( filter.Limiting() );
    // Filter ALWAYS accepts the first change after Reset
    ASSERT_EQ( filter.Step( 1.0 ), 1.0 );
    ASSERT_FALSE( filter.Limiting() );
    // Filter wil deny any further change with our default Limit of 0.0...
    ASSERT_EQ( filter.Step( 2.0 ), 1.0 );
    ASSERT_TRUE( filter.Limiting() );
    for ( uint_fast8_t i = 0; i < ( filter.ResetCount - 1 ); i++ )
    {
        ASSERT_EQ( filter.Step( 2.0 ), 1.0 );
        ASSERT_TRUE( filter.Limiting() );
    }
    // ... until we overwhelm it and cause it to Reset
    ASSERT_EQ( filter.Step( 2.0 ), 2.0 );
    ASSERT_FALSE( filter.Limiting() );

    // Do it again! But go negative this time...
    ASSERT_EQ( filter.Step( -2.0 ), 2.0 );
    ASSERT_TRUE( filter.Limiting() );
    for ( uint_fast8_t i = 0; i < ( filter.ResetCount - 1 ); i++ )
    {
        ASSERT_EQ( filter.Step( -2.0 ), 2.0 );
        ASSERT_TRUE( filter.Limiting() );
    }
    ASSERT_EQ( filter.Step( -2.0 ), -2.0 );
    ASSERT_FALSE( filter.Limiting() );
}

TEST_F( TestJumpFilter, TestLimit )
{
    FloatJumpFilter filter;

    filter.Limit( 20.0 );
    ASSERT_EQ( filter.Step( 1.0 ), 1.0 );
    ASSERT_FALSE( filter.Limiting() );
    ASSERT_EQ( filter.Step( 21.0 ), 21.0 );
    ASSERT_FALSE( filter.Limiting() );

    ASSERT_EQ( filter.Step( 1001.0 ), 41.0 );
    ASSERT_TRUE( filter.Limiting() );
    double expectedValue = 61.0;
    for ( uint_fast8_t i = 0; i < ( filter.ResetCount - 1 ); i++ )
    {
        ASSERT_EQ( filter.Step( 1001.0 ), expectedValue );
        ASSERT_TRUE( filter.Limiting() );
        expectedValue += 20.0;
    }
    ASSERT_EQ( filter.Step( 1001.0 ), 1001.0 );
    ASSERT_FALSE( filter.Limiting() );

    // Do it again! But go negative this time...
    filter.Limit( -20.0 );
    ASSERT_EQ( filter.Step( 981.0 ), 981.0 );
    ASSERT_FALSE( filter.Limiting() );
    ASSERT_EQ( filter.Step( 971.0 ), 971.0 );
    ASSERT_FALSE( filter.Limiting() );

    ASSERT_EQ( filter.Step( -1001.0 ), 951.0 );
    ASSERT_TRUE( filter.Limiting() );
    expectedValue = 931.0;
    for ( uint_fast8_t i = 0; i < ( filter.ResetCount - 1 ); i++ )
    {
        ASSERT_EQ( filter.Step( -1001.0 ), expectedValue );
        ASSERT_TRUE( filter.Limiting() );
        expectedValue -= 20.0;
    }
    ASSERT_EQ( filter.Step( -1001.0 ), -1001.0 );
    ASSERT_FALSE( filter.Limiting() );
}

TEST_F( TestJumpFilter, TestInvalid )
{
    FloatJumpFilter filter;

    filter.Limit( 20.0 );
    ASSERT_EQ( filter.Step( 1.0 ), 1.0 );
    ASSERT_FALSE( filter.Limiting() );

    // Submit an invalid value - result should stay unchanged and unlimited
    ASSERT_EQ( filter.Step( 2.0, false ), 1.0 );
    ASSERT_FALSE( filter.Limiting() );
    ASSERT_EQ( filter.Value(), 1.0 );

    // And again...
    ASSERT_EQ( filter.Step( 200.0, false ), 1.0 );
    ASSERT_FALSE( filter.Limiting() );

    // And now it should accept whatever we give it
    ASSERT_EQ( filter.Step( 200.0, true ), 200.0 );
    ASSERT_FALSE( filter.Limiting() );
    ASSERT_EQ( filter.Value(), 200.0 );
}

TEST_F( TestJumpFilter, TestReset )
{
    FloatJumpFilter filter;

    filter.Limit( 20.0 );
    ASSERT_EQ( filter.Step( 1.0 ), 1.0 );
    ASSERT_FALSE( filter.Limiting() );
    ASSERT_EQ( filter.Step( 21.0 ), 21.0 );
    ASSERT_FALSE( filter.Limiting() );

    filter.Reset();
    ASSERT_EQ( filter.Step( 1001.0 ), 1001.0 );
    ASSERT_FALSE( filter.Limiting() );
    ASSERT_EQ( filter.Step( 1.0 ), 981.0 );
    ASSERT_TRUE( filter.Limiting() );
    filter.Reset();
    ASSERT_EQ( filter.Step( 1.0 ), 1.0 );
    ASSERT_FALSE( filter.Limiting() );
}
