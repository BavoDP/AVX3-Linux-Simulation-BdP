/// Test the EnumMap class.
///
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HamRTime/Collections/EnumMap.h"

using namespace HamJet::RTE::Collections;

class TestEnumMap : public testing::Test
{
public:
    enum class Index
    {
        First = 0,
        Second,
        Third,
        Count
    };

protected:
    static constexpr uint32_t TimesTwo( const uint32_t& x ) { return x * 2; }
};

HJ_CONTAINS_DEATH( TestEnumMap );

TEST_F( TestEnumMap, TestDefaultConstructor )
{
    constexpr EnumMap<Index, uint32_t, Index::Count> map;

    EXPECT_EQ( (uint32_t)Index::Count, map.Capacity() );
    EXPECT_EQ( 0, map[Index::First] );
    EXPECT_EQ( 0, map[Index::Second] );
    EXPECT_EQ( 0, map[Index::Third] );
}

TEST_F( TestEnumMap, TestExplicitInitialValueConstructor )
{
    EnumMap<Index, uint32_t, Index::Count> map;
    map.Fill( 7 );
    EXPECT_EQ( (uint32_t)Index::Count, map.Capacity() );
    EXPECT_EQ( 7, map[Index::First] );
    EXPECT_EQ( 7, map[Index::Second] );
    EXPECT_EQ( 7, map[Index::Third] );
}

TEST_F( TestEnumMap, TestCopyConstructor )
{
    EnumMap<Index, uint32_t, Index::Count> source;
    source[Index::First] = 1;
    source[Index::Second] = 2;
    source[Index::Third] = 3;

    auto map( source );
    EXPECT_EQ( (uint32_t)Index::Count, map.Capacity() );
    EXPECT_EQ( 1, map[Index::First] );
    EXPECT_EQ( 2, map[Index::Second] );
    EXPECT_EQ( 3, map[Index::Third] );
}

TEST_F( TestEnumMap, TestCopyFromCArrayConstructor )
{
    constexpr uint32_t cmap[] = { 1, 2, 3 };
    constexpr EnumMap<Index, uint32_t, Index::Count> map( cmap );
    EXPECT_EQ( (uint32_t)Index::Count, map.Capacity() );
    EXPECT_EQ( 1, map[Index::First] );
    EXPECT_EQ( 2, map[Index::Second] );
    EXPECT_EQ( 3, map[Index::Third] );
}

TEST_F( TestEnumMap, TestCopyFromTempConstructor )
{
    constexpr EnumMap<Index, uint32_t, Index::Count> map( { 1, 2, 3 } );
    EXPECT_EQ( (uint32_t)Index::Count, map.Capacity() );
    EXPECT_EQ( 1, map[Index::First] );
    EXPECT_EQ( 2, map[Index::Second] );
    EXPECT_EQ( 3, map[Index::Third] );
}

TEST_F( TestEnumMap, TestCopyFromTempConstructorWithTransformLambda )
{
    EnumMap<Index, uint32_t, Index::Count> map( { 1, 2, 3 },
                                     []( const uint32_t& x ) -> uint32_t
                                     {
                                         return x * 2;
                                     } );
    EXPECT_EQ( (uint32_t)Index::Count, map.Capacity() );
    EXPECT_EQ( 2, map[Index::First] );
    EXPECT_EQ( 4, map[Index::Second] );
    EXPECT_EQ( 6, map[Index::Third] );
}

TEST_F( TestEnumMap, TestCopyFromTempConstructorWithTransformFunction )
{
    EnumMap<Index, uint32_t, Index::Count> map( { 1, 2, 3 },
                                      &TimesTwo);
    EXPECT_EQ( (uint32_t)Index::Count, map.Capacity() );
    EXPECT_EQ( 2, map[Index::First] );
    EXPECT_EQ( 4, map[Index::Second] );
    EXPECT_EQ( 6, map[Index::Third] );
}

TEST_F( TestEnumMap, TestInitialiserListConstructor )
{
    constexpr EnumMap<Index, uint32_t, Index::Count> map{ 1u, 2u, 3u };
    EXPECT_EQ( (uint32_t)Index::Count, map.Capacity() );
    EXPECT_EQ( 1, map[Index::First] );
    EXPECT_EQ( 2, map[Index::Second] );
    EXPECT_EQ( 3, map[Index::Third] );
}

TEST_F( TestEnumMap, TestParameterPackConstructor )
{
    constexpr EnumMap<Index, uint32_t, Index::Count> map( 1u, 2u, 3u );
    EXPECT_EQ( (uint32_t)Index::Count, map.Capacity() );
    EXPECT_EQ( 1, map[Index::First] );
    EXPECT_EQ( 2, map[Index::Second] );
    EXPECT_EQ( 3, map[Index::Third] );
}

HJ_DEATH_TEST_F( TestEnumMap, TestAssertOnOutOfRange )
{
    EnumMap<Index, uint32_t, Index::Count> map( { 1, 2, 3 } );

    ASSERT_EQ( (uint32_t)Index::Count, map.Capacity() );
    ASSERT_HJ_TRACE_ASSERTS( map[static_cast<Index>(5)] = 10 );
}

TEST_F( TestEnumMap, TestRangeFor )
{
    constexpr EnumMap<Index, uint32_t, Index::Count> map( { 1, 2, 3 } );

    uint32_t i = 0;
    for ( const auto& n : map )
    {
        ASSERT_EQ( i + 1, n );
        i++;
    }

    // Tricky! Make sure we actually iterated through the whole thing!
    ASSERT_EQ( (uint32_t)Index::Count, i );
}

TEST_F( TestEnumMap, TestExplicitItemConstructor )
{
    // The order of this constructor must be able to be arbitrary
    constexpr EnumMap<Index, uint32_t, Index::Count> map(
    {
        Pair{ Index::Second, 2u },
        Pair{ Index::First, 1u },
        Pair{ Index::Third, 3u }
    });
    EXPECT_EQ( (uint32_t)Index::Count, map.Capacity() );
    EXPECT_EQ( 1, map[Index::First] );
    EXPECT_EQ( 2, map[Index::Second] );
    EXPECT_EQ( 3, map[Index::Third] );
}

TEST_F( TestEnumMap, TestPartialExplicitItemConstructor )
{
    // Incomplete initialisation leaves other entries default-initialised
    constexpr EnumMap<Index, uint32_t, Index::Count> map(
        {
            Pair{ Index::Second, 2u },
            Pair{ Index::Third, 3u }
        } );
    EXPECT_EQ( (uint32_t)Index::Count, map.Capacity() );
    EXPECT_EQ( 0, map[Index::First] );
    EXPECT_EQ( 2, map[Index::Second] );
    EXPECT_EQ( 3, map[Index::Third] );
}

TEST_F( TestEnumMap, TestSafeAccessor )
{
    // The order of this constructor can be arbitrary, but it must be complete
    constexpr EnumMap<Index, uint32_t, Index::Count> map{ 1u, 2u, 3u };
    EXPECT_EQ( (uint32_t)Index::Count, map.Capacity() );
    EXPECT_EQ( 1, *map.At(Index::First) );
    EXPECT_EQ( 2, *map.At(Index::Second) );
    EXPECT_EQ( 3, *map.At(Index::Third) );
    EXPECT_EQ( nullptr, map.At( Index::Count ) );
}
