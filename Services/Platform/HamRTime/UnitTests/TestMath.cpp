/// Tests the Math implementation.
///

// Includes
#include "gtest/gtest.h"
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

using namespace HamJet::RTE;

class TestMath : public testing::Test
{
};

TEST_F( TestMath, TestMax1 )
{
    uint16_t a = 17;
    uint16_t b = 123;
    uint16_t c = 456;

    ASSERT_EQ( b, Math::Max( a, b ) );
    ASSERT_EQ( b, Math::Max( b, a ) );

    ASSERT_EQ( c, Math::Max( b, c ) );
    ASSERT_EQ( c, Math::Max( c, b ) );

    ASSERT_EQ( c, Math::Max( a, c ) );
    ASSERT_EQ( c, Math::Max( c, a ) );

}

TEST_F( TestMath, TestMax2 )
{
    float a = 17;
    float b = 123;
    float c = 456;

    ASSERT_EQ( b, Math::Max( a, b ) );
    ASSERT_EQ( b, Math::Max( b, a ) );

    ASSERT_EQ( c, Math::Max( b, c ) );
    ASSERT_EQ( c, Math::Max( c, b ) );

    ASSERT_EQ( c, Math::Max( a, c ) );
    ASSERT_EQ( c, Math::Max( c, a ) );
}

TEST_F( TestMath, TestMax3 )
{
    uint32_t a = 17;
    uint32_t b = 123;
    uint32_t c = 456;

    ASSERT_EQ( b, Math::Max( a, b ) );
    ASSERT_EQ( b, Math::Max( b, a ) );

    ASSERT_EQ( c, Math::Max( b, c ) );
    ASSERT_EQ( c, Math::Max( c, b ) );

    ASSERT_EQ( c, Math::Max( a, c ) );
    ASSERT_EQ( c, Math::Max( c, a ) );

}

TEST_F( TestMath, TestMax3Way )
{
    ASSERT_EQ( 5, Math::Max( 3, 4, 5 ) );
    ASSERT_EQ( 5, Math::Max( 5, 3, 4 ) );
    ASSERT_EQ( 5, Math::Max( 4, 5, 3 ) );

}

TEST_F( TestMath, TestMax4Way )
{
    ASSERT_EQ( 40, Math::Max( 10, 20, 30, 40 ) );
    ASSERT_EQ( 40, Math::Max( 40, 10, 20, 30 ) );
    ASSERT_EQ( 40, Math::Max( 30, 40, 10, 20 ) );
    ASSERT_EQ( 40, Math::Max( 20, 30, 40, 10 ) );

}

TEST_F( TestMath, TestMaxIndex )
{
    {
        uint32_t values[] = { 99, 1, 2, 3 };
        EXPECT_EQ( 0, Math::MaxIndex( values ) );
    }

    {
        uint32_t values[] = { 1, 99, 2, 3 };
        EXPECT_EQ( 1, Math::MaxIndex( values ) );
    }

    {
        uint32_t values[] = { 1, 2, 3, 99 };
        EXPECT_EQ( 3, Math::MaxIndex( values ) );
    }

}

TEST_F( TestMath, TestMaxIndex2 )
{
    {
        int8_t values[] = { -50, 0 };
        EXPECT_EQ( 1, Math::MaxIndex( values ) );
    }

    {
        int8_t values[] = { -50, -1, 0, 1 };
        EXPECT_EQ( 3, Math::MaxIndex( values ) );
    }

    {
        int8_t values[] = { -49, -48, -126, -18, -1, -98 };
        EXPECT_EQ( 4, Math::MaxIndex( values ) );
    }

}

TEST_F( TestMath, TestMaxIndexDuplicates )
{
    {
        uint32_t values[] = { 99, 1, 2, 99 };
        EXPECT_EQ( 0, Math::MaxIndex( values ) );
    }

    {
        uint32_t values[] = { 1, 99, 99, 3 };
        EXPECT_EQ( 1, Math::MaxIndex( values ) );
    }
}

TEST_F( TestMath, TestMin1 )
{
    uint16_t a = 17;
    uint16_t b = 123;
    uint16_t c = 456;

    ASSERT_EQ( a, Math::Min( a, b ) );
    ASSERT_EQ( a, Math::Min( b, a ) );

    ASSERT_EQ( b, Math::Min( b, c ) );
    ASSERT_EQ( b, Math::Min( c, b ) );

    ASSERT_EQ( a, Math::Min( a, c ) );
    ASSERT_EQ( a, Math::Min( c, a ) );
}

TEST_F( TestMath, TestMin2 )
{
    float a = 17;
    float b = 123;
    float c = 456;

    ASSERT_EQ( a, Math::Min( a, b ) );
    ASSERT_EQ( a, Math::Min( b, a ) );

    ASSERT_EQ( b, Math::Min( b, c ) );
    ASSERT_EQ( b, Math::Min( c, b ) );

    ASSERT_EQ( a, Math::Min( a, c ) );
    ASSERT_EQ( a, Math::Min( c, a ) );
}

TEST_F( TestMath, TestMin3 )
{
    uint32_t a = 17;
    uint32_t b = 123;
    uint32_t c = 456;

    ASSERT_EQ( a, Math::Min( a, b ) );
    ASSERT_EQ( a, Math::Min( b, a ) );

    ASSERT_EQ( b, Math::Min( b, c ) );
    ASSERT_EQ( b, Math::Min( c, b ) );

    ASSERT_EQ( a, Math::Min( a, c ) );
    ASSERT_EQ( a, Math::Min( c, a ) );
}

TEST_F( TestMath, TestAbs1 )
{
    int32_t a = 123;
    int16_t b = 120;
    float c = 43.75;

    ASSERT_EQ( 0, Math::Abs( 0 ) );

    ASSERT_EQ( a, Math::Abs( a ) );
    ASSERT_EQ( a, Math::Abs( -a ) );

    ASSERT_EQ( b, Math::Abs( b ) );
    ASSERT_EQ( b, Math::Abs( -b ) );

    ASSERT_EQ( c, Math::Abs( c ) );
    ASSERT_EQ( c, Math::Abs( -c ) );
}

TEST_F( TestMath, TestSubtractOnlyToZeroFloatingPoint )
{
    // With 3 possible values of Sign => -1|0|1, there are 9 possible combinations, 2 which need to be limited conditionally:
    // {1, 1}:
    ASSERT_EQ( 0.5f, Math::SubtractOnlyToZero( 1.0f, 0.5f ) );
    ASSERT_EQ( 0.0f, Math::SubtractOnlyToZero( 1.0f, 1.5f ) );

    // {-1, -1}:
    ASSERT_EQ( -0.5f, Math::SubtractOnlyToZero( -1.0f, -0.5f ) );
    ASSERT_EQ( 0.0f, Math::SubtractOnlyToZero( -1.0f, -1.5f ) );

    // One that is always limited:
    // {0, 1}
    ASSERT_EQ( 0.0f, Math::SubtractOnlyToZero( 0.0f, 0.5f ) );
    ASSERT_EQ( 0.0f, Math::SubtractOnlyToZero( 0.0f, 1.5f ) );

    // And 6 that do not:
    // {1, -1}
    ASSERT_EQ( 2.5f, Math::SubtractOnlyToZero( 1.0f, -1.5f ) );

    // {-1, 1}
    ASSERT_EQ( -2.5f, Math::SubtractOnlyToZero( -1.0f, 1.5f ) );

    // {0, -1}
    ASSERT_EQ( 1.5f, Math::SubtractOnlyToZero( 0.0f, -1.5f ) );

    // {0, 0}
    ASSERT_EQ( 0.0f, Math::SubtractOnlyToZero( 0.0f, 0.0f ) );

    // {1, 0}
    ASSERT_EQ( 0.5f, Math::SubtractOnlyToZero( 0.5f, 0.0f ) );

    // {-1, 0}
    ASSERT_EQ( -0.5f, Math::SubtractOnlyToZero( -0.5f, 0.0f ) );
}

TEST_F( TestMath, TestSubtractOnlyToZeroSigned )
{
    // With 3 possible values of Sign => -1|0|1, there are 9 possible combinations, 2 which need to be limited conditionally:
    // {1, 1}:
    ASSERT_EQ( 5, Math::SubtractOnlyToZero<int32_t>( 10, 5 ) );
    ASSERT_EQ( 0, Math::SubtractOnlyToZero<int32_t>( 10, 15 ) );
    ASSERT_EQ( 0, Math::SubtractOnlyToZero<int32_t>( 10, INT32_MAX ) );

    // {-1, -1}:
    ASSERT_EQ( -5, Math::SubtractOnlyToZero<int32_t>( -10, -5 ) );
    ASSERT_EQ( 0, Math::SubtractOnlyToZero<int32_t>( -10, -15 ) );
    ASSERT_EQ( 0, Math::SubtractOnlyToZero<int32_t>( -10, INT32_MIN ) );

    // One that is always limited:
    // {0, 1}
    ASSERT_EQ( 0, Math::SubtractOnlyToZero<int32_t>( 0, 5 ) );
    ASSERT_EQ( 0, Math::SubtractOnlyToZero<int32_t>( 0, INT32_MAX ) );

    // And 6 that are never limited:
    // {1, -1}
    ASSERT_EQ( 25, Math::SubtractOnlyToZero<int32_t>( 10, -15 ) );
    // 1 - INT32_MIN would overflow, which is technically UB, so don't test it

    // {-1, 1}
    ASSERT_EQ( -25, Math::SubtractOnlyToZero<int32_t>( -10, 15 ) );
    // Not overflow!
    ASSERT_EQ( INT32_MIN, Math::SubtractOnlyToZero<int32_t>( -1, INT32_MAX ) );


    // {0, -1}
    ASSERT_EQ( 15, Math::SubtractOnlyToZero<int32_t>( 0, -15 ) );
    ASSERT_EQ( INT32_MIN, Math::SubtractOnlyToZero<int32_t>( 0, INT32_MIN ) );

    // {0, 0}
    ASSERT_EQ( 0, Math::SubtractOnlyToZero<int32_t>( 0, 0 ) );

    // {1, 0}
    ASSERT_EQ( 5, Math::SubtractOnlyToZero<int32_t>( 5, 0 ) );
    ASSERT_EQ( INT32_MAX, Math::SubtractOnlyToZero<int32_t>( INT32_MAX, 0 ) );

    // {-1, 0}
    ASSERT_EQ( -5, Math::SubtractOnlyToZero<int32_t>( -5, 0) );
    ASSERT_EQ( INT32_MIN, Math::SubtractOnlyToZero<int32_t>( INT32_MIN, 0 ) );
}

TEST_F( TestMath, TestSubtractOnlyToZeroUnsigned )
{
    // With 2 possible values of Sign => 0|1, there are 4 possible combinations, 2 of which need to be limited:
    // {1, 1}
    ASSERT_EQ( 5u, Math::SubtractOnlyToZero<uint32_t>( 10u, 5u ) );
    ASSERT_EQ( 0u, Math::SubtractOnlyToZero<uint32_t>( 10u, 15u ) );

    // Numeric limits:
    ASSERT_EQ( 0u, Math::SubtractOnlyToZero<uint32_t>( UINT32_MAX, UINT32_MAX ) );
    ASSERT_EQ( 0u, Math::SubtractOnlyToZero<uint32_t>( UINT32_MAX - 1, UINT32_MAX ) );

    // {0, 1}
    ASSERT_EQ( 0u, Math::SubtractOnlyToZero<uint32_t>( 0u, 15u ) );
    ASSERT_EQ( 0u, Math::SubtractOnlyToZero<uint32_t>( 0, UINT32_MAX ) );

    // And 3 which do not need to be limited:
    // {0, 0}
    ASSERT_EQ( 0u, Math::SubtractOnlyToZero<uint32_t>( 0u, 0u ) );
    // {1, 0}
    ASSERT_EQ( 10u, Math::SubtractOnlyToZero<uint32_t>( 10u, 0u ) );

}

TEST_F( TestMath, TestEquals1 )
{
    uint32_t a = 123;
    uint32_t b = 120;

    uint32_t delta1 = 2;
    uint32_t delta2 = 3;
    uint32_t delta3 = 4;

    ASSERT_EQ( false, Math::Equals( a, b, delta1 ) );
    ASSERT_EQ( false, Math::Equals( b, a, delta1 ) );

    ASSERT_EQ( true, Math::Equals( a, b, delta2 ) );
    ASSERT_EQ( true, Math::Equals( b, a, delta2 ) );

    ASSERT_EQ( true, Math::Equals( a, b, delta3 ) );
    ASSERT_EQ( true, Math::Equals( b, a, delta3 ) );
}

TEST_F( TestMath, TestEquals2 )
{
    uint16_t a = 13;
    uint16_t b = 65534;

    uint16_t delta1 = 2;
    uint16_t delta2 = 3;
    uint16_t delta3 = 65521;

    ASSERT_EQ( false, Math::Equals( a, b, delta1 ) );
    ASSERT_EQ( false, Math::Equals( b, a, delta1 ) );

    ASSERT_EQ( false, Math::Equals( a, b, delta2 ) );
    ASSERT_EQ( false, Math::Equals( b, a, delta2 ) );

    ASSERT_EQ( true, Math::Equals( a, b, delta3 ) );
    ASSERT_EQ( true, Math::Equals( b, a, delta3 ) );
}

TEST_F( TestMath, TestEquals3 )
{
    // Test with a very large diff (one that could never return true given the size of the datatype) to ensure that possible overflow is handled.
    int16_t a = 13910;
    int16_t b = -19916;

    int16_t delta1 = 2;
    int16_t delta2 = 3;
    int16_t delta3 = INT16_MAX;

    ASSERT_EQ( false, Math::Equals( a, b, delta1 ) );
    ASSERT_EQ( false, Math::Equals( b, a, delta1 ) );

    ASSERT_EQ( false, Math::Equals( a, b, delta2 ) );
    ASSERT_EQ( false, Math::Equals( b, a, delta2 ) );

    ASSERT_EQ( false, Math::Equals( a, b, delta3 ) );
    ASSERT_EQ( false, Math::Equals( b, a, delta3 ) );
}

TEST_F( TestMath, TestEquals4 )
{
    // Test with numbers where the value + diff goes past the size of the number
    int16_t a = INT16_MAX - 5;
    int16_t b = INT16_MAX - 2;

    int16_t delta1 = 2;
    int16_t delta2 = 3;
    int16_t delta3 = 10;

    ASSERT_EQ( false, Math::Equals( a, b, delta1 ) );
    ASSERT_EQ( false, Math::Equals( b, a, delta1 ) );

    ASSERT_EQ( true, Math::Equals( a, b, delta2 ) );
    ASSERT_EQ( true, Math::Equals( b, a, delta2 ) );

    ASSERT_EQ( true, Math::Equals( a, b, delta3 ) );
    ASSERT_EQ( true, Math::Equals( b, a, delta3 ) );
}

TEST_F( TestMath, TestEquals5 )
{
    // Test with numbers where the value - diff goes below 0
    int16_t a = 5;
    int16_t b = 2;

    int16_t delta1 = 2;
    int16_t delta2 = 3;
    int16_t delta3 = 10;

    ASSERT_EQ( false, Math::Equals( a, b, delta1 ) );
    ASSERT_EQ( false, Math::Equals( b, a, delta1 ) );

    ASSERT_EQ( true, Math::Equals( a, b, delta2 ) );
    ASSERT_EQ( true, Math::Equals( b, a, delta2 ) );

    ASSERT_EQ( true, Math::Equals( a, b, delta3 ) );
    ASSERT_EQ( true, Math::Equals( b, a, delta3 ) );
}

TEST_F( TestMath, TestRound1 )
{
    // Test with positive numbers
    ASSERT_EQ( 5, Math::Round( 10, 2 ) );
    ASSERT_EQ( 3, Math::Round( 10, 3 ) );

    ASSERT_EQ( 10, Math::Round( 100, 10 ) );
    ASSERT_EQ( 13, Math::Round( 100, 8 ) );

    ASSERT_EQ( 1, Math::Round( 9, 10 ) );
    ASSERT_EQ( 1, Math::Round( 5, 10 ) );
    ASSERT_EQ( 0, Math::Round( 4, 10 ) );

    // Test bad arg: divide by 0
    ASSERT_EQ( 0, Math::Round( 4, 0 ) );
}

TEST_F( TestMath, TestRound2 )
{
    // Test with one negative number
    ASSERT_EQ( -5, Math::Round( -10, 2 ) );
    ASSERT_EQ( -3, Math::Round( 10, -3 ) );

    ASSERT_EQ( -10, Math::Round( -100, 10 ) );
    ASSERT_EQ( -13, Math::Round( 100, -8 ) );

    ASSERT_EQ( -1, Math::Round( 9, -10 ) );
    ASSERT_EQ( -1, Math::Round( -5, 10 ) );
    ASSERT_EQ( 0, Math::Round( -4, 10 ) );

    // Test bad arg: divide by 0
    ASSERT_EQ( 0, Math::Round( -4, 0 ) );
}

TEST_F( TestMath, TestRound3 )
{
    // Test with two negative numbers
    ASSERT_EQ( 5, Math::Round( -10, -2 ) );
    ASSERT_EQ( 3, Math::Round( -10, -3 ) );

    ASSERT_EQ( 10, Math::Round( -100, -10 ) );
    ASSERT_EQ( 13, Math::Round( -100, -8 ) );

    ASSERT_EQ( 1, Math::Round( -9, -10 ) );
    ASSERT_EQ( 1, Math::Round( -5, -10 ) );
    ASSERT_EQ( 0, Math::Round( -4, -10 ) );

    // Test bad arg: divide by -0
    ASSERT_EQ( 0, Math::Round( -4, -0 ) );
}

TEST_F( TestMath, TestWrap )
{
    float tolerance = 0.000001f;

    ASSERT_FLOAT_EQ( Math::Wrap( Math::DegreesToRadians( 90.0f ) ), Math::DegreesToRadians( 90.0f ) );
    ASSERT_FLOAT_EQ( Math::Wrap( Math::DegreesToRadians( 180.0f ) ), Math::DegreesToRadians( -180.0f ) );
    ASSERT_FLOAT_EQ( Math::Wrap( Math::DegreesToRadians( 270.0f ) ), Math::DegreesToRadians( -90.0f ) );
    ASSERT_NEAR( Math::Wrap( Math::DegreesToRadians( 360.0f ) ), Math::DegreesToRadians( 0.0f ), tolerance );

    ASSERT_NEAR( Math::Wrap( Math::DegreesToRadians( 450.0f ) ), Math::DegreesToRadians( 90.0f ), tolerance );
    ASSERT_FLOAT_EQ( Math::Wrap( Math::DegreesToRadians( 540.0f ) ), Math::DegreesToRadians( -180.0f ) );
    ASSERT_FLOAT_EQ( Math::Wrap( Math::DegreesToRadians( 630.0f ) ), Math::DegreesToRadians( -90.0f ) );
    ASSERT_NEAR( Math::Wrap( Math::DegreesToRadians( 720.0f ) ), Math::DegreesToRadians( 0.0f ), tolerance );

    ASSERT_FLOAT_EQ( Math::Wrap( Math::DegreesToRadians( -90.0f ) ), Math::DegreesToRadians( -90.0f ) );
    ASSERT_FLOAT_EQ( Math::Wrap( Math::DegreesToRadians( -180.0f ) ), Math::DegreesToRadians( -180.0f ) );
    ASSERT_FLOAT_EQ( Math::Wrap( Math::DegreesToRadians( -270.0f ) ), Math::DegreesToRadians( 90.0f ) );
    ASSERT_NEAR( Math::Wrap( Math::DegreesToRadians( -360.0f ) ), Math::DegreesToRadians( 0.0f ), tolerance );

    ASSERT_NEAR( Math::Wrap( Math::DegreesToRadians( -450.0f ) ), Math::DegreesToRadians( -90.0f ), tolerance );
    ASSERT_FLOAT_EQ( Math::Wrap( Math::DegreesToRadians( -540.0f ) ), Math::DegreesToRadians( -180.0f ) );
    ASSERT_NEAR( Math::Wrap( Math::DegreesToRadians( -630.0f ) ), Math::DegreesToRadians( 90.0f ), tolerance );
    ASSERT_NEAR( Math::Wrap( Math::DegreesToRadians( -720.0f ) ), Math::DegreesToRadians( 0.0f ), tolerance );

    ASSERT_NEAR( Math::Wrap( Math::DegreesToRadians( 179.9999f ) ), Math::DegreesToRadians( 179.9999f ), tolerance );
    ASSERT_NEAR( Math::Wrap( Math::DegreesToRadians( 180.0001f ) ), Math::DegreesToRadians( -179.9999f ), tolerance );

    ASSERT_NEAR( Math::Wrap( Math::DegreesToRadians( -179.9999f ) ), Math::DegreesToRadians( -179.9999f ), tolerance );
    ASSERT_NEAR( Math::Wrap( Math::DegreesToRadians( -180.0001f ) ), Math::DegreesToRadians( 179.9999f ), tolerance );
}

TEST_F( TestMath, TestLeastSetBit )
{
    for ( uint8_t i = 0; i < 32; i++ )
    {
        ASSERT_EQ( i, Math::LeastSetBit<uint32_t>( 1 << i ) );
    }
    ASSERT_EQ( 32, Math::LeastSetBit<uint32_t>( 0 ) );
}

TEST_F( TestMath, TestModf )
{
    float tolerance = 0.00001f;
    float value = 81.1f;

    float integer, fraction;

    fraction = Math::Modf(value, integer );
    ASSERT_NEAR( 81.0f, integer, tolerance );
    ASSERT_NEAR( 0.1f, fraction, tolerance );

    value = 102.9f;
    fraction = Math::Modf( value, integer );
    ASSERT_NEAR( 102.0f, integer, tolerance );
    ASSERT_NEAR( 0.9f, fraction, tolerance );

    value = -102.9f;
    fraction = Math::Modf( value, integer );
    ASSERT_NEAR( -102.0f, integer, tolerance );
    ASSERT_NEAR( -0.9f, fraction, tolerance );

}
