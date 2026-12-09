/// Tests for FlatMultiMap

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HamRTime/Collections/FlatMultiMap.h"
#include "HamRTime/Utilities/StringHelper.h"

using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Utilities;

class TestFlatMultiMap : public testing::Test
{
public:
    enum class Suit : uint8_t
    {
        Spades,
        Diamonds,
        Clubs,
        Hearts
    };

    enum class Value : uint8_t
    {
        Ace = 1,
        Two,
        Three,
        Four,
        Five,
        Six,
        Seven,
        Eight,
        Nine,
        Ten,
        King,
        Queen,
        Jack,
    };

    static constexpr Value AllValuesShuffled[]
    {
        Value::Eight, Value::Ten, Value::Four, Value::Jack,
        Value::Ace, Value::Five, Value::King, Value::Nine,
        Value::Queen, Value::Seven, Value::Six, Value::Three,
        Value::Two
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
};


TEST_F( TestFlatMultiMap, TestDefaultConstructor )
{
    FlatMultiMap<Suit, Value, 52> map;

    EXPECT_EQ( 0, map.Count() );
    EXPECT_EQ( 52, map.Capacity() );
    EXPECT_TRUE( map.IsEmpty() );
}

TEST_F( TestFlatMultiMap, TestSingleInsert )
{
    FlatMultiMap<Suit, Value, 5> map;
    map.Insert( {Suit::Spades, Value::Ace} );

    ASSERT_EQ( 1, map.Count() );
    EXPECT_FALSE( map.IsEmpty() );

    uint32_t count = 0;
    for ( const auto& [key, value] : map )
    {
        EXPECT_EQ( Suit::Spades, key );
        EXPECT_EQ( Value::Ace, value );
        count++;
    }
    ASSERT_EQ( map.Count(), count );
}

TEST_F( TestFlatMultiMap, TestMultipleInsertOfSameKey )
{
    FlatMultiMap<Suit, Value, 5> map;
    // Royal flush:
    map.Insert( { Suit::Spades, Value::Ace } );
    map.Insert( { Suit::Spades, Value::King } );
    map.Insert( { Suit::Spades, Value::Queen } );
    map.Insert( { Suit::Spades, Value::Jack } );
    map.Insert( { Suit::Spades, Value::Ten } );

    ASSERT_EQ( 5, map.Count() );
    EXPECT_FALSE( map.IsEmpty() );

    uint32_t count = 0;
    // Values within a key should remain in the order of insertion:
    const Value expected[]
    {
        Value::Ace, Value::King, Value::Queen, Value::Jack, Value::Ten
    };
    for ( const auto& [key, value] : map )
    {
        EXPECT_EQ( Suit::Spades, key );
        EXPECT_EQ( expected[count++], value );
    }
    ASSERT_EQ( map.Count(), count );
}

TEST_F( TestFlatMultiMap, TestMultipleInsertFailsOnceAtCapacity )
{
    FlatMultiMap<Suit, Value, 5> map;
    // Royal flush:
    EXPECT_TRUE( map.Insert( { Suit::Spades, Value::Ace } ) );
    EXPECT_TRUE( map.Insert( { Suit::Spades, Value::King } ) );
    EXPECT_TRUE( map.Insert( { Suit::Spades, Value::Queen } ) );
    EXPECT_TRUE( map.Insert( { Suit::Spades, Value::Jack } ) );
    EXPECT_TRUE( map.Insert( { Suit::Spades, Value::Ten } ) );
    // Try to sneak an extra card in:
    EXPECT_FALSE( map.Insert( { Suit::Spades, Value::Nine } ) );

    ASSERT_EQ( 5, map.Count() );
    EXPECT_FALSE( map.IsEmpty() );

    uint32_t count = 0;
    // Values within a key should remain in the order of insertion:
    const Value expected[]
    {
        Value::Ace, Value::King, Value::Queen, Value::Jack, Value::Ten
    };
    for ( const auto& [key, value] : map )
    {
        EXPECT_EQ( Suit::Spades, key );
        EXPECT_EQ( expected[count++], value );
    }
    ASSERT_EQ( map.Count(), count );
}

TEST_F( TestFlatMultiMap, TestOneInsertPerAlreadySortedKey )
{
    FlatMultiMap<Suit, Value, 5> map;
    // Four of a kind, in sorted order:
    map.Insert( { Suit::Spades, Value::Six } );
    map.Insert( { Suit::Diamonds, Value::Six } );
    map.Insert( { Suit::Clubs, Value::Six } );
    map.Insert( { Suit::Hearts, Value::Six } );

    ASSERT_EQ( 4, map.Count() );
    EXPECT_FALSE( map.IsEmpty() );

    uint32_t count = 0;
    // The keys should always appear in sorted order (default smallest to largest)
    for ( const auto& [key, value] : map )
    {
        EXPECT_EQ( AllSuitsInOrder[count++], key );
        EXPECT_EQ( Value::Six, value );
    }
    ASSERT_EQ( map.Count(), count );
}

TEST_F( TestFlatMultiMap, TestOneInsertPerNotSortedKey )
{
    FlatMultiMap<Suit, Value, 5> map;
    // Four of a kind, in unsorted order:
    map.Insert( { Suit::Diamonds, Value::Six } );
    map.Insert( { Suit::Spades, Value::Six } );
    map.Insert( { Suit::Hearts, Value::Six } );
    map.Insert( { Suit::Clubs, Value::Six } );

    ASSERT_EQ( 4, map.Count() );
    EXPECT_FALSE( map.IsEmpty() );

    uint32_t count = 0;
    // The keys should always appear in sorted order (default smallest to largest)
    for ( const auto& [key, value] : map )
    {
        EXPECT_EQ( AllSuitsInOrder[count++], key );
        EXPECT_EQ( Value::Six, value );
    }
    ASSERT_EQ( map.Count(), count );
}

TEST_F( TestFlatMultiMap, TestManyInsertsOfManyKeys )
{
    // The whole deck:
    FlatMultiMap<Suit, Value, 52> deck;
    for ( const auto value : AllValuesShuffled )
    {
        for ( const auto suit : AllSuitsShuffled )
        {
            deck.Insert( { suit, value } );
        }
    }

    ASSERT_EQ( 52, deck.Count() );

    uint32_t count = 0;
    for ( const auto [key, value] : deck )
    {
        EXPECT_EQ( AllSuitsInOrder[count / 13], key );
        EXPECT_EQ( AllValuesShuffled[count % 13], value );
        ++count;
    }

    EXPECT_EQ( deck.Count(), count );
}

TEST_F( TestFlatMultiMap, TestManyInsertsOfManyKeysWithReversedSort )
{
    static constexpr Suit AllSuitsInReverseOrder[]
    {
        Suit::Hearts, Suit::Clubs, Suit::Diamonds,Suit::Spades
    };
    // The whole deck, reversed:
    FlatMultiMap<Suit, Value, 52, std::greater<Suit>> deck;
    for ( const auto value : AllValuesShuffled )
    {
        for ( const auto suit : AllSuitsShuffled )
        {
            deck.Insert( { suit, value } );
        }
    }

    ASSERT_EQ( 52, deck.Count() );

    uint32_t count = 0;
    for ( const auto [key, value] : deck )
    {
        EXPECT_EQ( AllSuitsInReverseOrder[count / 13], key );
        EXPECT_EQ( AllValuesShuffled[count % 13], value );
        ++count;
    }

    EXPECT_EQ( deck.Count(), count );
}

TEST_F( TestFlatMultiMap, TestEqualRange )
{
    FlatMultiMap<Suit, Value, 52> deck;
    for ( const auto value : AllValuesShuffled )
    {
        for ( const auto suit : AllSuitsShuffled )
        {
            deck.Insert( { suit, value } );
        }
    }

    for ( const auto suit : AllSuitsShuffled )
    {
        ASSERT_EQ( 13, deck.Count( suit ) );
        uint32_t count = 0;
        for ( const auto [key, value] : deck.EqualRange( suit ) )
        {
            EXPECT_EQ( suit, key );
            EXPECT_EQ( AllValuesShuffled[count++], value );
        }
        EXPECT_EQ( deck.Count( suit ), count );
    }
}

TEST_F( TestFlatMultiMap, TestUpperBound )
{
    FlatMultiMap<Suit, Value, 52> deck;
    for ( const auto value : AllValuesShuffled )
    {
        for ( const auto suit : AllSuitsShuffled )
        {
            deck.Insert( { suit, value } );
        }
    }

    // Split the deck
    Span firstHalf{ deck.begin(), deck.UpperBound( Suit::Diamonds ) };

    uint32_t count = 0;
    for ( const auto [key, value] : firstHalf )
    {
        EXPECT_EQ( AllSuitsInOrder[count / 13], key );
        EXPECT_EQ( AllValuesShuffled[count % 13], value );
        ++count;
    }
    EXPECT_EQ( 26, count );
}

TEST_F( TestFlatMultiMap, TestLowerBound )
{
    FlatMultiMap<Suit, Value, 52> deck;
    for ( const auto value : AllValuesShuffled )
    {
        for ( const auto suit : AllSuitsShuffled )
        {
            deck.Insert( { suit, value } );
        }
    }

    // Split the deck
    Span secondHalf{ deck.LowerBound( Suit::Clubs ), deck.end() };

    uint32_t count = 0;
    for ( const auto [key, value] : secondHalf )
    {
        EXPECT_EQ( AllSuitsInOrder[2 + (count / 13)], key );
        EXPECT_EQ( AllValuesShuffled[count % 13], value );
        ++count;
    }
    EXPECT_EQ( 26, count );
}

TEST_F( TestFlatMultiMap, TestInitializerListConstructor )
{
    // Four of a kind, in unsorted order:
    FlatMultiMap<Suit, Value, 4> map
    {
        { Suit::Diamonds, Value::Six },
        { Suit::Spades, Value::Six },
        { Suit::Hearts, Value::Six },
        { Suit::Clubs, Value::Six }
    };

    ASSERT_EQ( 4, map.Count() );
    EXPECT_FALSE( map.IsEmpty() );

    uint32_t count = 0;
    // The keys should always appear in sorted order (default smallest to largest)
    for ( const auto& [key, value] : map )
    {
        EXPECT_EQ( AllSuitsInOrder[count++], key );
        EXPECT_EQ( Value::Six, value );
    }
    ASSERT_EQ( map.Count(), count );
}

TEST_F( TestFlatMultiMap, TestContains )
{
    // No Hearts
    FlatMultiMap<Suit, Value, 4> map
    {
        { Suit::Spades, Value::Ace },
        { Suit::Diamonds, Value::Six },
        { Suit::Spades, Value::Six },
        { Suit::Clubs, Value::Six }
    };

    EXPECT_TRUE( map.Contains( Suit::Spades ) );
    EXPECT_TRUE( map.Contains( Suit::Diamonds ) );
    EXPECT_TRUE( map.Contains( Suit::Clubs ) );
    EXPECT_FALSE( map.Contains( Suit::Hearts ) );
}

TEST_F( TestFlatMultiMap, TestStringAsKey )
{
    static constexpr const char* allSuitNamesShuffled[]
    {
        "Hearts",
        "Diamonds",
        "Clubs",
        "Spades"
    };

    static constexpr const char* allSuitNamesInAlphabeticalOrder[]
    {
        "Clubs",
        "Diamonds",
        "Hearts",
        "Spades"
    };

    // The whole deck:
    FlatMultiMap<const char*, Value, 52, StringHelper::CStringLess> deck;
    for ( const auto value : AllValuesShuffled )
    {
        for ( const auto suit : allSuitNamesShuffled )
        {
            deck.Insert( { suit, value } );
        }
    }

    ASSERT_EQ( 52, deck.Count() );

    uint32_t count = 0;
    for ( const auto [key, value] : deck )
    {
        EXPECT_STREQ( allSuitNamesInAlphabeticalOrder[count / 13], key );
        EXPECT_EQ( AllValuesShuffled[count % 13], value );
        ++count;
    }

    EXPECT_EQ( deck.Count(), count );
}