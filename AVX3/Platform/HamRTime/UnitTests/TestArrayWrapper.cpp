/// Test the ArrayWrapper template.
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HamRTime/Collections/ArrayWrapper.h"

using namespace HamJet::RTE::Collections;

class TestArrayWrapper : public testing::Test
{
};

HJ_CONTAINS_DEATH( TestArrayWrapper );

TEST_F( TestArrayWrapper, StaticSizedArray )
{
    uint32_t  cArray[5] = { 10, 11, 12, 13, 14 };

    ArrayWrapper<uint32_t, 5> wrapper(cArray);

    // The following statements should fail to compile (unless you've stuffed up the const's)
    //*wrapper.begin() = 71;
    //*wrapper.end() = 72;
    //wrapper.Item( 0 ) = 73;

    // Test Capacity and Count()
    EXPECT_EQ( 5, wrapper.Capacity );
    EXPECT_EQ( 5, wrapper.Count() );

    // Test item reterival
    EXPECT_EQ( 10, wrapper[0] );
    EXPECT_EQ( 11, wrapper[1] );
    EXPECT_EQ( 12, wrapper[2] );
    EXPECT_EQ( 13, wrapper[3] );
    EXPECT_EQ( 14, wrapper[4] );

    // Test Iterators
    int index = 0;
    for ( auto iterator = wrapper.begin(); iterator < wrapper.end(); ++iterator )
    {
        EXPECT_EQ( cArray[index], *iterator );
        ++index;
    }
    ASSERT_EQ( 5, index );

    // Test ranged-for
    index = 0;
    for ( auto item : wrapper )
    {
        EXPECT_EQ( cArray[index], item );
        ++index;
    }
    ASSERT_EQ( 5, index );
}

HJ_DEATH_TEST_F( TestArrayWrapper, TraceAssertOnOutOfRange )
{
    uint32_t  cArray[5] = { 10, 11, 12, 13, 14 };

    ArrayWrapper<uint32_t, 5> wrapper( cArray );

    ASSERT_EQ( 5, wrapper.Capacity );
    ASSERT_EQ( 14, wrapper[4] );
    ASSERT_HJ_TRACE_ASSERTS( wrapper[5] );
}

TEST_F( TestArrayWrapper, TestDynamicallySizedArray )
{
    uint32_t  cArray[5] = { 10, 11, 12, 13, 14 };

    uint8_t count = 5;
    ArrayWrapper<uint32_t, 5> wrapper( cArray, count );

    // Test Capacity and Count()
    EXPECT_EQ( 5, wrapper.Capacity );
    EXPECT_EQ( 5, wrapper.Count() );

    // Test item reterival
    EXPECT_EQ( 10, wrapper[0] );
    EXPECT_EQ( 11, wrapper[1] );
    EXPECT_EQ( 12, wrapper[2] );
    EXPECT_EQ( 13, wrapper[3] );
    EXPECT_EQ( 14, wrapper[4] );

    // Test Iterators
    int index = 0;
    for ( auto iterator = wrapper.begin(); iterator < wrapper.end(); ++iterator )
    {
        EXPECT_EQ( cArray[index], *iterator );
        ++index;
    }
    ASSERT_EQ( 5, index );

    // Test ranged-for
    index = 0;
    for ( auto item : wrapper )
    {
        EXPECT_EQ( cArray[index], item );
        ++index;
    }
    ASSERT_EQ( 5, index );

    /////////////////////////////////////////////////////////////////
    // Now, we do the same again, but first we reduce the array count
    count = 3;

    // Test Capacity and Count()
    EXPECT_EQ( 5, wrapper.Capacity );
    EXPECT_EQ( 3, wrapper.Count() );

    // Test item reterival
    EXPECT_EQ( 10, wrapper[0] );
    EXPECT_EQ( 11, wrapper[1] );
    EXPECT_EQ( 12, wrapper[2] );

    // Test Iterators
    index = 0;
    for ( auto iterator = wrapper.begin(); iterator < wrapper.end(); ++iterator )
    {
        EXPECT_EQ( cArray[index], *iterator );
        ++index;
    }
    ASSERT_EQ( 3, index );

    // Test ranged-for
    index = 0;
    for ( auto item : wrapper )
    {
        EXPECT_EQ( cArray[index], item );
        ++index;
    }
    ASSERT_EQ( 3, index );
}

TEST_F( TestArrayWrapper, FixedSizeStringEquals )
{
    ArrayWrapper wrapper( "Hello World");
    EXPECT_TRUE( IsEqual( wrapper, "Hello World" ) );
    EXPECT_FALSE( IsEqual( wrapper, "hello World" ) );
    EXPECT_FALSE( IsEqual( wrapper, "H3llo World" ) );
    EXPECT_FALSE( IsEqual( wrapper, "HeIlo World" ) );
    EXPECT_FALSE( IsEqual( wrapper, "HelLo World" ) );
    EXPECT_FALSE( IsEqual( wrapper, "Hell World" ) );
    EXPECT_FALSE( IsEqual( wrapper, "Hello" ) );
    EXPECT_FALSE( IsEqual( wrapper, "Hello     " ) );
}

TEST_F( TestArrayWrapper, DynamicStringEquals )
{
    uint8_t count = 0;
    ArrayWrapper wrapper( "Hello World", count );
    // Note that if there is no null terminator before the count, it will act as though there is one "just past" the count
    // This means that when the count is less than the size (12 here) it will match to similarly truncated strings.
    {
        count = 0;
        EXPECT_TRUE( IsEqual( wrapper, "" ) );
        EXPECT_FALSE( IsEqual( wrapper, "Hello World" ) );
    }
    {
        count = 1;
        EXPECT_TRUE( IsEqual( wrapper, "H" ) );
        EXPECT_FALSE( IsEqual( wrapper, "Hello World" ) );
    }
    {
        count = 2;
        EXPECT_TRUE( IsEqual( wrapper, "He" ) );
        EXPECT_FALSE( IsEqual( wrapper, "Hello World" ) );
    }
    {
        count = 3;
        EXPECT_TRUE( IsEqual( wrapper, "Hel" ) );
        EXPECT_FALSE( IsEqual( wrapper, "Hello World" ) );
    }
    {
        count = 4;
        EXPECT_TRUE( IsEqual( wrapper, "Hell" ) );
        EXPECT_FALSE( IsEqual( wrapper, "Hello World" ) );
    }
    {
        count = 5;
        EXPECT_TRUE( IsEqual( wrapper, "Hello" ) );
        EXPECT_FALSE( IsEqual( wrapper, "Hello World" ) );
    }
    {
        count = 6;
        EXPECT_TRUE( IsEqual( wrapper, "Hello " ) );
        EXPECT_FALSE( IsEqual( wrapper, "Hello World" ) );
    }
    {
        count = 7;
        EXPECT_TRUE( IsEqual( wrapper, "Hello W" ) );
        EXPECT_FALSE( IsEqual( wrapper, "Hello World" ) );
    }
    {
        count = 8;
        EXPECT_TRUE( IsEqual( wrapper, "Hello Wo" ) );
        EXPECT_FALSE( IsEqual( wrapper, "Hello World" ) );
    }
    {
        count = 9;
        EXPECT_TRUE( IsEqual( wrapper, "Hello Wor" ) );
        EXPECT_FALSE( IsEqual( wrapper, "Hello World" ) );
    }
    {
        count = 10;
        EXPECT_TRUE( IsEqual( wrapper, "Hello Worl" ) );
        EXPECT_FALSE( IsEqual( wrapper, "Hello World" ) );
    }
    {
        // Even though it hasn't compared the null terminator, the count still
        // matches the full string excluding the null terminator
        count = 11;
        EXPECT_TRUE( IsEqual( wrapper, "Hello World" ) );
        EXPECT_FALSE( IsEqual( wrapper, "Hello World!" ) );
    }
    {
        // And of course, when the null terminator is present, it is compared too
        count = 12;
        EXPECT_TRUE( IsEqual( wrapper, "Hello World" ) );
        EXPECT_FALSE( IsEqual( wrapper, "Hello World!" ) );
    }
    {
        // Finally, it is always truncated to the size, even if the count is larger
        count = 13;
        EXPECT_TRUE( IsEqual( wrapper, "Hello World" ) );
        EXPECT_FALSE( IsEqual( wrapper, "Hello World!" ) );
    }
}

TEST_F( TestArrayWrapper, TruncatedStringEquals )
{
    // There's a comment in the documentation of IsEqual that asserts:
    // "if Count = 3, ['a', 'b', 'c', 'd', '\0'] vs "abc" will compare true, but vs "abcd" will not"
    // It would be quite embarrassing if this assertion was wrong, so let's be sure to check it:
    const char buffer[] = { 'a', 'b', 'c', 'd', '\0'};
    // If we want this to work under Release build - we can't just pass in a literal - we have to pass in a reference to a real thing that
    // the instance can hold a pointer to...
    const uint8_t count = 3;
    ArrayWrapper wrapper( buffer, count );

    EXPECT_EQ( wrapper.Count(), 3 );
    EXPECT_TRUE( IsEqual( wrapper, "abc" ) );
    EXPECT_FALSE( IsEqual( wrapper, "abcd" ) );
}

TEST_F( TestArrayWrapper, ZipFullSize )
{
    uint32_t indices[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
    char message[] = { 'H', 'e', 'l', 'l', 'o', ' ', 'W', 'o', 'r', 'l', 'd', '\0' };

    auto result = Zip( ArrayWrapper{ indices }, ArrayWrapper{ message } );
    EXPECT_EQ( 12, result.Count() );
    {
        const Pair<uint32_t, char> expected[12]
        {
            { 1, 'H' },
            { 2, 'e' },
            { 3, 'l' },
            { 4, 'l' },
            { 5, 'o' },
            { 6, ' ' },
            { 7, 'W' },
            { 8, 'o' },
            { 9, 'r' },
            { 10, 'l' },
            { 11, 'd' },
            { 12, '\0' }
        };
        for ( uint32_t i = 0; i < 12; i++ )
        {
            bool r = expected[i] == result.Item( i );
            EXPECT_EQ( expected[i], result.Item( i ) );
        }
    }
}

TEST_F( TestArrayWrapper, ZipSubset )
{
    uint32_t indices[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
    char message[] = { 'H', 'e', 'l', 'l', 'o', ' ', 'W', 'o', 'r', 'l', 'd', '\0' };

    auto result = Zip( ArrayWrapper{ indices, 5 }, ArrayWrapper{ message, 5 } );
    EXPECT_EQ( 5, result.Count() );
    {
        const Pair<uint32_t, char> expected[5]
        {
            { 1, 'H' },
            { 2, 'e' },
            { 3, 'l' },
            { 4, 'l' },
            { 5, 'o' },
        };
        for ( uint32_t i = 0; i < 5; i++ )
        {
            bool r = expected[i] == result.Item( i );
            EXPECT_EQ( expected[i], result.Item( i ) );
        }
    }
}

TEST_F( TestArrayWrapper, ZipTruncate )
{
    uint32_t indices[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
    char message[] = { 'H', 'e', 'l', 'l', 'o', ' ', 'W', 'o', 'r', 'l', 'd', '\0' };

    auto result = Zip( ArrayWrapper{ indices, 12 }, ArrayWrapper{ message, 5 } );
    EXPECT_EQ( 5, result.Count() );
    {
        const Pair<uint32_t, char> expected[5]
        {
            { 1, 'H' },
            { 2, 'e' },
            { 3, 'l' },
            { 4, 'l' },
            { 5, 'o' },
        };
        for ( uint32_t i = 0; i < 5; i++ )
        {
            bool r = expected[i] == result.Item( i );
            EXPECT_EQ( expected[i], result.Item( i ) );
        }
    }
}

