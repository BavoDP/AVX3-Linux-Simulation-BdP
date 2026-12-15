/// Test the Array class.
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HamRTime/Collections/Array.h"

using namespace HamJet::RTE::Collections;

class TestArray : public testing::Test
{

protected:
    static constexpr uint32_t TimesTwo( const uint32_t& x ) { return x * 2; }
};

HJ_CONTAINS_DEATH( TestArray );

TEST_F( TestArray, TestDefaultConstructor )
{
    FixedSizeArray<uint32_t, 5> arr;
    EXPECT_EQ( 5, arr.Capacity() );
    EXPECT_EQ( 0, arr[0] );
    EXPECT_EQ( 0, arr[1] );
    EXPECT_EQ( 0, arr[2] );
    EXPECT_EQ( 0, arr[3] );
    EXPECT_EQ( 0, arr[4] );
}

TEST_F( TestArray, TestExplicitInitialValueConstructor )
{
    FixedSizeArray<uint32_t, 5> arr;
    arr.Fill( 7 );
    EXPECT_EQ( 5, arr.Capacity() );
    EXPECT_EQ( 7, arr[0] );
    EXPECT_EQ( 7, arr[1] );
    EXPECT_EQ( 7, arr[2] );
    EXPECT_EQ( 7, arr[3] );
    EXPECT_EQ( 7, arr[4] );
}

TEST_F( TestArray, TestCopyConstructor )
{
    FixedSizeArray<uint32_t, 5> src;
    src[0] = 1;
    src[1] = 2;
    src[2] = 3;
    src[3] = 4;
    src[4] = 5;

    FixedSizeArray<uint32_t, 5> arr( src );
    EXPECT_EQ( 5, arr.Capacity() );
    EXPECT_EQ( 1, arr[0] );
    EXPECT_EQ( 2, arr[1] );
    EXPECT_EQ( 3, arr[2] );
    EXPECT_EQ( 4, arr[3] );
    EXPECT_EQ( 5, arr[4] );
}

TEST_F( TestArray, TestCopyFromCArrayConstructor )
{
    uint32_t carr[5] = { 1, 2, 3, 4, 5 };
    FixedSizeArray<uint32_t, 5> arr( carr );
    EXPECT_EQ( 5, arr.Capacity() );
    EXPECT_EQ( 1, arr[0] );
    EXPECT_EQ( 2, arr[1] );
    EXPECT_EQ( 3, arr[2] );
    EXPECT_EQ( 4, arr[3] );
    EXPECT_EQ( 5, arr[4] );
}

TEST_F( TestArray, TestCopyFromTempConstructor )
{
    FixedSizeArray<uint32_t, 5> arr( { 1, 2, 3, 4, 5 } );
    EXPECT_EQ( 5, arr.Capacity() );
    EXPECT_EQ( 1, arr[0] );
    EXPECT_EQ( 2, arr[1] );
    EXPECT_EQ( 3, arr[2] );
    EXPECT_EQ( 4, arr[3] );
    EXPECT_EQ( 5, arr[4] );
}

TEST_F( TestArray, TestCopyFromTempConstructorWithTransformLambda )
{
    FixedSizeArray<uint32_t, 5> arr( { 1, 2, 3, 4, 5 },
                                     []( const uint32_t& x ) -> uint32_t
                                     {
                                         return x * 2;
                                     } );
    EXPECT_EQ( 5, arr.Capacity() );
    EXPECT_EQ( 2, arr[0] );
    EXPECT_EQ( 4, arr[1] );
    EXPECT_EQ( 6, arr[2] );
    EXPECT_EQ( 8, arr[3] );
    EXPECT_EQ( 10, arr[4] );
}

TEST_F( TestArray, TestCopyFromTempConstructorWithTransformFunction )
{
    FixedSizeArray<uint32_t, 5> arr( { 1, 2, 3, 4, 5 },
                                      &TimesTwo);
    EXPECT_EQ( 5, arr.Capacity() );
    EXPECT_EQ( 2, arr[0] );
    EXPECT_EQ( 4, arr[1] );
    EXPECT_EQ( 6, arr[2] );
    EXPECT_EQ( 8, arr[3] );
    EXPECT_EQ( 10, arr[4] );
}

TEST_F( TestArray, TestInitialiserListConstructor )
{
    FixedSizeArray<uint32_t, 5> arr{ 1u, 2u, 3u, 4u, 5u };
    EXPECT_EQ( 5, arr.Capacity() );
    EXPECT_EQ( 1, arr[0] );
    EXPECT_EQ( 2, arr[1] );
    EXPECT_EQ( 3, arr[2] );
    EXPECT_EQ( 4, arr[3] );
    EXPECT_EQ( 5, arr[4] );
}

TEST_F( TestArray, TestParameterPackConstructor )
{
    FixedSizeArray<uint32_t, 5> arr( 1u, 2u, 3u, 4u, 5u );
    EXPECT_EQ( 5, arr.Capacity() );
    EXPECT_EQ( 1, arr[0] );
    EXPECT_EQ( 2, arr[1] );
    EXPECT_EQ( 3, arr[2] );
    EXPECT_EQ( 4, arr[3] );
    EXPECT_EQ( 5, arr[4] );
}

TEST_F( TestArray, TestPolymorphicAccess )
{
    FixedSizeArray<uint32_t, 5> arr( { 1, 2, 3, 4, 5 } );

    Array<uint32_t>& ref = arr;
    EXPECT_EQ( 5, ref.Capacity() );
    EXPECT_EQ( 1, ref.Item( 0 ) );
    EXPECT_EQ( 2, ref.Item( 1 ) );
    EXPECT_EQ( 3, ref.Item( 2 ) );
    EXPECT_EQ( 4, ref.Item( 3 ) );
    EXPECT_EQ( 5, ref.Item( 4 ) );
}

TEST_F( TestArray, TestPolymorphicModify )
{
    FixedSizeArray<uint32_t, 5> arr( { 1, 2, 3, 4, 5 } );

    Array<uint32_t>& ref = arr;

    ref.Item( 2 ) = 100;

    EXPECT_EQ( 5, ref.Capacity() );
    EXPECT_EQ( 1, ref.Item( 0 ) );
    EXPECT_EQ( 2, ref.Item( 1 ) );
    EXPECT_EQ( 100, ref.Item( 2 ) );
    EXPECT_EQ( 4, ref.Item( 3 ) );
    EXPECT_EQ( 5, ref.Item( 4 ) );
}

HJ_DEATH_TEST_F( TestArray, TestAssertOnOutOfRange )
{
    FixedSizeArray<uint32_t, 5> arr( { 1, 2, 3, 4, 5 } );

    ASSERT_EQ( 5, arr.Capacity() );
    ASSERT_HJ_TRACE_ASSERTS( arr[5] = 10 );
}

HJ_DEATH_TEST_F( TestArray, TestAssertOnOutOfRangePolymorphic )
{
    FixedSizeArray<uint32_t, 5> arr( { 1, 2, 3, 4, 5 } );

    Array<uint32_t>& ref = arr;
    ASSERT_EQ( 5, ref.Capacity() );
    ASSERT_HJ_TRACE_ASSERTS( ref.Item( 5 ) = 10 );
}

TEST_F( TestArray, TestRangeFor )
{
    FixedSizeArray<uint32_t, 5> arr( { 1, 2, 3, 4, 5 } );

    uint32_t i = 0;
    for ( const auto& n : arr )
    {
        ASSERT_EQ( i + 1, n );
        i++;
    }

    // Tricky! Make sure we actually iterated through the whole thing!
    ASSERT_EQ( 5, i );
}

TEST_F( TestArray, TestRangeForPolymorphic )
{
    FixedSizeArray<uint32_t, 5> arr( { 1, 2, 3, 4, 5 } );
    Array<uint32_t>& ref = arr;

    uint32_t i = 0;
    for ( const auto& n : ref )
    {
        ASSERT_EQ( i + 1, n );
        i++;
    }

    // Tricky! Make sure we actually iterated through the whole thing!
    ASSERT_EQ( 5, i );
}
