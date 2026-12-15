/// Test the Numeric Type Iterator.
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HamRTime/Collections/IncrementIterator.h"

using namespace HamJet::RTE::Collections;

namespace
{
    // Mock a "Numeric Type"
    class Instance
    {
    public:
        using BaseT = uint8_t;

        enum Values : BaseT
        {
            First,
            Second,
            Third,

            NotFitted = 0xFF
        };

        explicit Instance( BaseT value ) : _value( value ) { };
        Instance( Values value ) : _value( value ) { };
        operator BaseT() const { return _value; }

        const char* ToString() const
        {
            switch ( _value )
            {
                case First: return "First";
                case Second: return "Second";
                case Third: return "Third";
                default: return "Unknown";
            }
        }

        static bool IsInRange( Instance instance )
        {
            return true;
        }

    private:
        BaseT _value;
    };

    enum class Suits : uint8_t
    {
        Spades,
        Hearts,
        Clubs,
        Diamonds
    };

    const char* ToString( Suits suit )
    {
        switch ( suit )
        {
            case Suits::Spades:return "Spades";
            case Suits::Hearts:return "Hearts";
            case Suits::Clubs:return "Clubs";
            case Suits::Diamonds: return "Diamonds";
            default: return "Unknown";
        }
    }
}
class TestIncrementIterator : public testing::Test
{ };

TEST_F( TestIncrementIterator, TestRangeFor )
{
    auto allInstances = MakeRangeCounted<Instance>( Instance::First, 3 );
    uint32_t iterations = 0;
    for ( const auto instance : allInstances )
    {
        ASSERT_EQ( static_cast<Instance>( iterations ), instance );
        iterations++;
    }
    ASSERT_EQ( iterations, 3 );
}

TEST_F( TestIncrementIterator, TestForEach )
{
    auto allInstances = MakeRangeCounted<Instance>( Instance::First, 3 );
    uint32_t iterations = 0;
    std::for_each( allInstances.begin(), allInstances.end(), [&]( const auto instance )
    {
        ASSERT_EQ( static_cast<Instance>( iterations ), instance );
        iterations++;
    } );
    ASSERT_EQ( iterations, 3 );
}


TEST_F( TestIncrementIterator, TestRangeForInteger )
{
    auto fingers = MakeRangeCounted<uint32_t>( 1, 10 );
    uint32_t iterations = 0;
    for ( const auto finger : fingers )
    {
        ASSERT_EQ( iterations + 1, finger );
        iterations++;
    }
    ASSERT_EQ( iterations, 10 );
}

TEST_F( TestIncrementIterator, TestForEachInteger )
{
    auto fingers = MakeRangeCounted<uint32_t>( 1, 10 );
    uint32_t iterations = 0;
    std::for_each( fingers.begin(), fingers.end(), [&]( const auto finger )
    {
        ASSERT_EQ( iterations + 1, finger );
        iterations++;
    } );
    ASSERT_EQ( iterations, 10 );
}


TEST_F( TestIncrementIterator, TestRangeForEnum )
{
    auto suits = MakeRangeCounted<Suits>( Suits::Spades, 4 );
    uint32_t iterations = 0;
    for ( const auto suit : suits )
    {
        ASSERT_EQ( static_cast<Suits>( iterations ), suit );
        iterations++;
    }
    ASSERT_EQ( iterations, 4 );
}

TEST_F( TestIncrementIterator, TestForEachEnum )
{
    auto suits = MakeRangeCounted<Suits>( Suits::Spades, 4 );
    uint32_t iterations = 0;
    std::for_each( suits.begin(), suits.end(), [&]( const auto suit )
    {
        ASSERT_EQ( static_cast<Suits>( iterations ), suit );
        iterations++;
    } );
    ASSERT_EQ( iterations, 4 );
}

TEST_F( TestIncrementIterator, TestEmptyIteration )
{
    auto suits = MakeRangeCounted<Suits>( Suits::Spades, 0 );
    uint32_t iterations = 0;
    for ( const auto suit : suits )
    {
        ASSERT_EQ( static_cast<Suits>( iterations ), suit );
        iterations++;
    }
    ASSERT_EQ( iterations, 0 );
}

TEST_F( TestIncrementIterator, TestManualIterateEnum )
{
    auto suits = MakeRangeCounted<Suits>( Suits::Spades, 4 );
    auto iter = suits.begin();

    ASSERT_EQ( *iter, Suits::Spades );
    ++iter;
    ASSERT_EQ( *iter, Suits::Hearts );
    ++iter;
    ASSERT_EQ( *iter, Suits::Clubs );
    ++iter;
    ASSERT_EQ( *iter, Suits::Diamonds );
    // end() is one past the last valid value
    ++iter;

    ASSERT_EQ( iter, suits.end() );
}

TEST_F( TestIncrementIterator, TestManualIterateInteger )
{
    auto span = MakeRangeCounted<uint32_t>( 1, 4 );
    auto iter = span.begin();

    ASSERT_EQ( *iter, 1 );
    ++iter;
    ASSERT_EQ( *iter, 2 );
    ++iter;
    ASSERT_EQ( *iter, 3 );
    ++iter;
    ASSERT_EQ( *iter, 4 );
    // end() is one past the last valid value
    ++iter;

    ASSERT_EQ( iter, span.end() );
}

TEST_F( TestIncrementIterator, TestRangeInclusive )
{
    auto suits = MakeRangeInclusive<Suits>( Suits::Spades, Suits::Diamonds );
    uint32_t iterations = 0;
    for ( const auto suit : suits )
    {
        ASSERT_EQ( static_cast<Suits>( iterations ), suit );
        iterations++;
    }
    ASSERT_EQ( iterations, 4 );
}

TEST_F( TestIncrementIterator, TestRangeExclusive )
{
    auto suits = MakeRangeExclusive<Suits>( Suits::Spades, Suits::Diamonds );
    uint32_t iterations = 0;
    for ( const auto suit : suits )
    {
        ASSERT_EQ( static_cast<Suits>( iterations ), suit );
        iterations++;
    }
    ASSERT_EQ( iterations, 3 );
}
