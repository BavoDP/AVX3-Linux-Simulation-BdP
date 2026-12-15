/// Tests for UnorderedFlatMap

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HamRTime/Collections/UnorderedFlatMap.h"
#include "HamRTime/Utilities/StringHelper.h"

using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Utilities;

class TestUnorderedFlatMap : public testing::Test
{
public:
    enum class Suit : uint8_t
    {
        Spades,
        Diamonds,
        Clubs,
        Hearts
    };

    static constexpr Suit AllSuitsShuffled[]
    {
        Suit::Clubs,
        Suit::Diamonds,
        Suit::Hearts,
        Suit::Spades
    };

    static constexpr Suit AllSuitsInOrder[]
    {
        Suit::Spades,
        Suit::Diamonds,
        Suit::Clubs,
        Suit::Hearts
    };

    using SuitNames = UnorderedFlatMap<Suit, const char*, 4>;
};


TEST_F( TestUnorderedFlatMap, TestDefaultConstructor )
{
    SuitNames map;

    EXPECT_EQ( 0, map.Count() );
    ASSERT_EQ( 0, map.Count( Suit::Spades ) );
    EXPECT_EQ( 4, map.Capacity() );
    EXPECT_TRUE( map.IsEmpty() );
}

TEST_F( TestUnorderedFlatMap, TestSingleInsert )
{
    SuitNames map;
    map.Insert( { Suit::Spades, "Spades" } );

    ASSERT_EQ( 1, map.Count() );
    ASSERT_EQ( 1, map.Count( Suit::Spades ) );
    EXPECT_FALSE( map.IsEmpty() );

    uint32_t count = 0;
    for ( const auto& [key, value] : map )
    {
        EXPECT_EQ( Suit::Spades, key );
        EXPECT_STREQ( "Spades", value );
        count++;
    }
    ASSERT_EQ( map.Count(), count );

    EXPECT_STREQ( "Spades", *map.At( Suit::Spades ) );
}

TEST_F( TestUnorderedFlatMap, TestMultipleInsertOfSameKey )
{
    SuitNames map;

    EXPECT_TRUE( map.Insert( { Suit::Spades, "Spades" } ) );
    EXPECT_FALSE( map.Insert( { Suit::Spades, "Sp4des" } ) );
    EXPECT_FALSE( map.Insert( { Suit::Spades, "Sp4d3s" } ) );

    ASSERT_EQ( 1, map.Count() );
    ASSERT_EQ( 1, map.Count( Suit::Spades ) );
    EXPECT_FALSE( map.IsEmpty() );
    EXPECT_STREQ( "Spades", *map.At( Suit::Spades ) );
}

TEST_F( TestUnorderedFlatMap, TestMultipleInsertOrAssignOfSameKey )
{
    SuitNames map;
    {
        const auto [success, inserted] = map.InsertOrAssign( Suit::Spades, "Spades" );
        EXPECT_TRUE( success );
        EXPECT_TRUE( inserted );
    }
    {
        const auto [success, inserted] = map.InsertOrAssign( Suit::Spades, "Sp4des" );
        EXPECT_TRUE( success );
        EXPECT_FALSE( inserted );
    }
    {
        const auto [success, inserted] = map.InsertOrAssign( Suit::Spades, "Sp4d3s" );
        EXPECT_TRUE( success );
        EXPECT_FALSE( inserted );
    }

    ASSERT_EQ( 1, map.Count() );
    EXPECT_FALSE( map.IsEmpty() );
    EXPECT_STREQ( "Sp4d3s", *map.At( Suit::Spades ) );
}

TEST_F( TestUnorderedFlatMap, TestInsertOrAssignFailsOnceAtCapacity )
{
    SuitNames map;
    {
        const auto [success, inserted] = map.InsertOrAssign( Suit::Spades, "Spades" );
        EXPECT_TRUE( success );
        EXPECT_TRUE( inserted );
    }
    {
        const auto [success, inserted] = map.InsertOrAssign( Suit::Clubs, "Clubs" );
        EXPECT_TRUE( success );
        EXPECT_TRUE( inserted );
    }
    {
        const auto [success, inserted] = map.InsertOrAssign( Suit::Hearts, "Hearts" );
        EXPECT_TRUE( success );
        EXPECT_TRUE( inserted );
    }
    {
        const auto [success, inserted] = map.InsertOrAssign( Suit::Diamonds, "Diamonds" );
        EXPECT_TRUE( success );
        EXPECT_TRUE( inserted );
    }

    {
        const auto [success, inserted] = map.InsertOrAssign( static_cast<Suit>( 5 ), "Unknown" );
        EXPECT_FALSE( success );
        EXPECT_FALSE( inserted );
    }

    ASSERT_EQ( 4, map.Count() );
    EXPECT_FALSE( map.IsEmpty() );
    EXPECT_STREQ( "Spades", *map.At( Suit::Spades ) );
    EXPECT_EQ( nullptr, map.At( static_cast<Suit>( 5 ) ) );
}

TEST_F( TestUnorderedFlatMap, TestOneInsertPerAlreadySortedKey )
{
    SuitNames map;
    // Four of a kind, in sorted order:
    map.Insert( { Suit::Spades, "Spades" } );
    map.Insert( { Suit::Diamonds, "Diamonds" } );
    map.Insert( { Suit::Clubs, "Clubs" } );
    map.Insert( { Suit::Hearts, "Hearts" });

    ASSERT_EQ( 4, map.Count() );
    EXPECT_FALSE( map.IsEmpty() );

    uint32_t count = 0;
    // The keys should appear in the same order as insert (which is sorted here)
    for ( const auto& [key, value] : map )
    {
        EXPECT_EQ( AllSuitsInOrder[count++], key );
    }
    ASSERT_EQ( map.Count(), count );

    EXPECT_STREQ( "Spades", *map.At( Suit::Spades ) );
    EXPECT_STREQ( "Diamonds", *map.At( Suit::Diamonds ) );
    EXPECT_STREQ( "Clubs", *map.At( Suit::Clubs ) );
    EXPECT_STREQ( "Hearts", *map.At( Suit::Hearts ) );
}

TEST_F( TestUnorderedFlatMap, TestOneInsertPerNotSortedKey )
{
    SuitNames map;
    // Four of a kind, in unsorted order:
    map.Insert( { Suit::Diamonds, "Diamonds" } );
    map.Insert( { Suit::Spades, "Spades" } );
    map.Insert( { Suit::Hearts, "Hearts" } );
    map.Insert( { Suit::Clubs, "Clubs" } );

    ASSERT_EQ( 4, map.Count() );
    EXPECT_FALSE( map.IsEmpty() );

    uint32_t count = 0;
    // The keys should appear in the same order as insert
    const Suit expected[]
    {
        Suit::Diamonds, Suit::Spades, Suit::Hearts, Suit::Clubs,
    };
    for ( const auto& [key, value] : map )
    {
        EXPECT_EQ( expected[count++], key );
    }
    ASSERT_EQ( map.Count(), count );

    EXPECT_STREQ( "Spades", *map.At( Suit::Spades ) );
    EXPECT_STREQ( "Diamonds", *map.At( Suit::Diamonds ) );
    EXPECT_STREQ( "Clubs", *map.At( Suit::Clubs ) );
    EXPECT_STREQ( "Hearts", *map.At( Suit::Hearts ) );
}

TEST_F( TestUnorderedFlatMap, TestInitializerListConstructor )
{
    // Four of a kind, in unsorted order:
    SuitNames map
    {
        { Suit::Diamonds, "Diamonds" },
        { Suit::Spades, "Spades"},
        { Suit::Hearts, "Hearts" },
        { Suit::Clubs, "Clubs"}
    };

    ASSERT_EQ( 4, map.Count() );
    EXPECT_FALSE( map.IsEmpty() );

    uint32_t count = 0;
    // The keys should appear in the same order as insert
    const Suit expected[]
    {
        Suit::Diamonds, Suit::Spades, Suit::Hearts, Suit::Clubs,
    };
    for ( const auto& [key, value] : map )
    {
        EXPECT_EQ( expected[count++], key );
    }
    ASSERT_EQ( map.Count(), count );

    EXPECT_STREQ( "Spades", *map.At( Suit::Spades ) );
    EXPECT_STREQ( "Diamonds", *map.At( Suit::Diamonds ) );
    EXPECT_STREQ( "Clubs", *map.At( Suit::Clubs ) );
    EXPECT_STREQ( "Hearts", *map.At( Suit::Hearts ) );
}

TEST_F( TestUnorderedFlatMap, TestConstMap )
{
    // Four of a kind, in unsorted order:
    const SuitNames map
    {
        { Suit::Diamonds, "Diamonds" },
        { Suit::Spades, "Spades"},
        { Suit::Hearts, "Hearts" },
        { Suit::Clubs, "Clubs"}
    };

    ASSERT_EQ( 4, map.Count() );
    EXPECT_FALSE( map.IsEmpty() );

    uint32_t count = 0;
    // The keys should appear in the same order as insert
    const Suit expected[]
    {
        Suit::Diamonds, Suit::Spades, Suit::Hearts, Suit::Clubs,
    };
    for ( const auto& [key, value] : map )
    {
        EXPECT_EQ( expected[count++], key );
    }
    ASSERT_EQ( map.Count(), count );

    EXPECT_STREQ( "Spades", *map.At( Suit::Spades ) );
    EXPECT_STREQ( "Diamonds", *map.At( Suit::Diamonds ) );
    EXPECT_STREQ( "Clubs", *map.At( Suit::Clubs ) );
    EXPECT_STREQ( "Hearts", *map.At( Suit::Hearts ) );
}

TEST_F( TestUnorderedFlatMap, TestConstexprMap )
{
    // Four of a kind, in unsorted order:
    constexpr SuitNames map
    {
        { Suit::Diamonds, "Diamonds" },
        { Suit::Spades, "Spades"},
        { Suit::Hearts, "Hearts" },
        { Suit::Clubs, "Clubs"}
    };

    ASSERT_EQ( 4, map.Count() );
    EXPECT_FALSE( map.IsEmpty() );

    uint32_t count = 0;
    // The keys should appear in the same order as insert
    const Suit expected[]
    {
        Suit::Diamonds, Suit::Spades, Suit::Hearts, Suit::Clubs,
    };
    for ( const auto& [key, value] : map )
    {
        EXPECT_EQ( expected[count++], key );
    }
    ASSERT_EQ( map.Count(), count );

    EXPECT_STREQ( "Spades", *map.At( Suit::Spades ) );
    EXPECT_STREQ( "Diamonds", *map.At( Suit::Diamonds ) );
    EXPECT_STREQ( "Clubs", *map.At( Suit::Clubs ) );
    EXPECT_STREQ( "Hearts", *map.At( Suit::Hearts ) );
}

TEST_F( TestUnorderedFlatMap, TestContains )
{
    // No Hearts
    SuitNames map
    {
        { Suit::Diamonds, "Diamonds" },
        { Suit::Spades, "Spades"},
        { Suit::Clubs, "Clubs"}
    };

    EXPECT_TRUE( map.Contains( Suit::Spades ) );
    EXPECT_TRUE( map.Contains( Suit::Diamonds ) );
    EXPECT_TRUE( map.Contains( Suit::Clubs ) );
    EXPECT_FALSE( map.Contains( Suit::Hearts ) );

    EXPECT_STREQ( "Spades", *map.At( Suit::Spades ) );
    EXPECT_STREQ( "Diamonds", *map.At( Suit::Diamonds ) );
    EXPECT_STREQ( "Clubs", *map.At( Suit::Clubs ) );
    EXPECT_EQ( nullptr, map.At( Suit::Hearts ) );
}

TEST_F( TestUnorderedFlatMap, TestConstexprCStringToEnumMap )
{
    constexpr UnorderedFlatMap<const char*, Suit, 4, StringHelper::CStringEqual> map
    {
        { "Diamonds" , Suit::Diamonds },
        { "Spades", Suit::Spades },
        { "Clubs", Suit::Clubs }
    };

    EXPECT_TRUE( map.Contains( "Spades" ) );
    EXPECT_TRUE( map.Contains( "Diamonds" ) );
    EXPECT_TRUE( map.Contains( "Clubs" ) );
    EXPECT_FALSE( map.Contains( "Hearts" ) );

    EXPECT_EQ( Suit::Spades, *map.At( "Spades" ) );
    EXPECT_EQ( Suit::Diamonds, *map.At("Diamonds" ) );
    EXPECT_EQ( Suit::Clubs, *map.At( "Clubs" ) );
    EXPECT_EQ( nullptr, map.At( "Hearts" ) );
}

TEST_F( TestUnorderedFlatMap, TestRemove )
{
    SuitNames map
    {
        { Suit::Diamonds, "Diamonds" },
        { Suit::Spades, "Spades"},
        { Suit::Hearts, "Hearts" },
        { Suit::Clubs, "Clubs"}
    };

    // A full map, with one of each suit:
    ASSERT_EQ( 4, map.Count() );
    ASSERT_TRUE( map.Contains( Suit::Spades ) );
    ASSERT_TRUE( map.Contains( Suit::Diamonds ) );
    ASSERT_TRUE( map.Contains( Suit::Hearts ) );
    ASSERT_TRUE( map.Contains( Suit::Clubs ) );
    ASSERT_FALSE( map.IsEmpty() );

    // Remove Diamonds:
    {
        EXPECT_TRUE( map.Remove( Suit::Diamonds ) );

        // No longer present, map is one smaller:
        EXPECT_FALSE( map.Contains( Suit::Diamonds ) );
        EXPECT_EQ( 3, map.Count() );
        // Can't remove already removed items:
        EXPECT_FALSE( map.Remove( Suit::Diamonds ) );

        // Remaining items should be unaffected:
        ASSERT_TRUE( map.Contains( Suit::Spades ) );
        ASSERT_TRUE( map.Contains( Suit::Hearts ) );
        ASSERT_TRUE( map.Contains( Suit::Clubs ) );
        EXPECT_STREQ( "Spades", *map.At( Suit::Spades ) );
        EXPECT_STREQ( "Hearts", *map.At( Suit::Hearts ) );
        EXPECT_STREQ( "Clubs", *map.At( Suit::Clubs ) );
    }

    // Remove Hearts:
    {
        EXPECT_TRUE( map.Remove( Suit::Hearts ) );

        // No longer present, map is one smaller again:
        EXPECT_FALSE( map.Contains( Suit::Hearts ) );
        EXPECT_EQ( 2, map.Count() );

        // Can't remove already removed items:
        EXPECT_FALSE( map.Remove( Suit::Diamonds ) );
        EXPECT_FALSE( map.Remove( Suit::Hearts ) );

        // Remaining items should be unaffected:
        ASSERT_TRUE( map.Contains( Suit::Spades ) );
        ASSERT_TRUE( map.Contains( Suit::Clubs ) );
        EXPECT_STREQ( "Spades", *map.At( Suit::Spades ) );
        EXPECT_STREQ( "Clubs", *map.At( Suit::Clubs ) );
    }

    // Remove Clubs:
    {
        EXPECT_TRUE( map.Remove( Suit::Clubs ) );

        // No longer present, map is one smaller again:
        EXPECT_FALSE( map.Contains( Suit::Clubs ) );
        EXPECT_EQ( 1, map.Count() );

        // Can't remove already removed items:
        EXPECT_FALSE( map.Remove( Suit::Diamonds ) );
        EXPECT_FALSE( map.Remove( Suit::Hearts ) );
        EXPECT_FALSE( map.Remove( Suit::Clubs ) );

        // Remaining items should be unaffected:
        ASSERT_TRUE( map.Contains( Suit::Spades ) );
        EXPECT_STREQ( "Spades", *map.At( Suit::Spades ) );
    }

    // Remove Spades:
    {
        EXPECT_TRUE( map.Remove( Suit::Spades ) );

        // No longer present, map is one smaller again:
        EXPECT_FALSE( map.Contains( Suit::Spades ) );
        EXPECT_EQ( 0, map.Count() );

        // Map is now empty, can't remove anything:
        EXPECT_TRUE( map.IsEmpty() );
        EXPECT_FALSE( map.Remove( Suit::Diamonds ) );
        EXPECT_FALSE( map.Remove( Suit::Hearts ) );
        EXPECT_FALSE( map.Remove( Suit::Clubs ) );
        EXPECT_FALSE( map.Remove( Suit::Spades ) );
    }
}
