#include "gtest/gtest.h"

#include "Dummies/MockTypes.h"
#include "HJDataUtilities/Lookup.h"

using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Collections;

class TestLookup: public testing::Test
{};

TEST_F( TestLookup, TestOneWayLookup )
{
    using TemperatureFromFeedbackLookup = OneWayLookup<SignalBipolar, TemperatureBipolar, 3>;
    TemperatureFromFeedbackLookup::Point table[]
    {
        { SignalBipolar::FromConstant( -100 ), TemperatureBipolar::FromConstant( -30 ) },
        { SignalBipolar::FromConstant( 0 ), TemperatureBipolar::FromConstant( 0 ) },
        { SignalBipolar::FromConstant( 100 ), TemperatureBipolar::FromConstant( 80 ) },
    };

    TemperatureFromFeedbackLookup lookup( table );
    // As written values:
    EXPECT_EQ( TemperatureBipolar::FromConstant( -30 ), lookup.Get( SignalBipolar::FromConstant( -100 ) ) );
    EXPECT_EQ( TemperatureBipolar::FromConstant( 0 ), lookup.Get( SignalBipolar::FromConstant( 0 ) ) );
    EXPECT_EQ( TemperatureBipolar::FromConstant( 80 ), lookup.Get( SignalBipolar::FromConstant( 100 ) ) );

    // Interpolated values:
    EXPECT_EQ( TemperatureBipolar::FromConstant( -15 ), lookup.Get( SignalBipolar::FromConstant( -50 ) ) );
    EXPECT_EQ( TemperatureBipolar::FromConstant( 40 ), lookup.Get( SignalBipolar::FromConstant( 50 ) ) );

    // Out of provided range values clamp to range:
    EXPECT_EQ( TemperatureBipolar::FromConstant( -30 ), lookup.Get( SignalBipolar::FromConstant( -120 ) ) );
    EXPECT_EQ( TemperatureBipolar::FromConstant( 80 ), lookup.Get( SignalBipolar::FromConstant( 120 ) ) );

    // OOR values:
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::Error ) );
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::NotFitted ) );
}

TEST_F( TestLookup, TestOneWayLookupDecreasingX )
{
    using TemperatureFromFeedbackLookup = OneWayLookup<SignalBipolar, TemperatureBipolar, 3>;
    TemperatureFromFeedbackLookup::Point table[]
    {
        { SignalBipolar::FromConstant( 100 ), TemperatureBipolar::FromConstant( 80 ) },
        { SignalBipolar::FromConstant( 0 ), TemperatureBipolar::FromConstant( 0 ) },
        { SignalBipolar::FromConstant( -100 ), TemperatureBipolar::FromConstant( -30 ) },
    };

    TemperatureFromFeedbackLookup lookup( table );
    // As written values:
    EXPECT_EQ( TemperatureBipolar::FromConstant( -30 ), lookup.Get( SignalBipolar::FromConstant( -100 ) ) );
    EXPECT_EQ( TemperatureBipolar::FromConstant( 0 ), lookup.Get( SignalBipolar::FromConstant( 0 ) ) );
    EXPECT_EQ( TemperatureBipolar::FromConstant( 80 ), lookup.Get( SignalBipolar::FromConstant( 100 ) ) );

    // Interpolated values:
    EXPECT_EQ( TemperatureBipolar::FromConstant( -15 ), lookup.Get( SignalBipolar::FromConstant( -50 ) ) );
    EXPECT_EQ( TemperatureBipolar::FromConstant( 40 ), lookup.Get( SignalBipolar::FromConstant( 50 ) ) );

    // Out of provided range values clamp to range:
    EXPECT_EQ( TemperatureBipolar::FromConstant( -30 ), lookup.Get( SignalBipolar::FromConstant( -120 ) ) );
    EXPECT_EQ( TemperatureBipolar::FromConstant( 80 ), lookup.Get( SignalBipolar::FromConstant( 120 ) ) );

    // OOR values:
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::Error ) );
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::NotFitted ) );
}

TEST_F( TestLookup, TestInvalidOneWayLookup )
{
    // Poison with just one OOR value
    using TemperatureFromFeedbackLookup = OneWayLookup<SignalBipolar, TemperatureBipolar, 3>;
    TemperatureFromFeedbackLookup::Point table[]
    {
        { SignalBipolar::FromConstant( -100 ), TemperatureBipolar::FromConstant( -30 ) },
        { SignalBipolar::FromConstant( 0 ), TemperatureBipolar::FromConstant( 0 ) },
        { SignalBipolar::FromConstant( 100 ), TemperatureBipolar::Error },
    };

    TemperatureFromFeedbackLookup lookup( table );

    // All Errors:
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::FromConstant( -100 ) ) );
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::FromConstant( 0 ) ) );
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::FromConstant( 100 ) ) );
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::FromConstant( -50 ) ) );
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::FromConstant( 50 ) ) );
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::FromConstant( -120 ) ) );
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::FromConstant( 120 ) ) );
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::Error ) );
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::NotFitted ) );
}

TEST_F( TestLookup, TestOneWayLookupBelowCapacity )
{
    using TemperatureFromFeedbackLookup = OneWayLookup<SignalBipolar, TemperatureBipolar, 5>;
    TemperatureFromFeedbackLookup::Point table[]
    {
        { SignalBipolar::FromConstant( -100 ), TemperatureBipolar::FromConstant( -30 ) },
        { SignalBipolar::FromConstant( 0 ), TemperatureBipolar::FromConstant( 0 ) },
        { SignalBipolar::FromConstant( 100 ), TemperatureBipolar::FromConstant( 80 ) },
    };

    TemperatureFromFeedbackLookup lookup( table );
    // As written values:
    EXPECT_EQ( TemperatureBipolar::FromConstant( -30 ), lookup.Get( SignalBipolar::FromConstant( -100 ) ) );
    EXPECT_EQ( TemperatureBipolar::FromConstant( 0 ), lookup.Get( SignalBipolar::FromConstant( 0 ) ) );
    EXPECT_EQ( TemperatureBipolar::FromConstant( 80 ), lookup.Get( SignalBipolar::FromConstant( 100 ) ) );

    // Interpolated values:
    EXPECT_EQ( TemperatureBipolar::FromConstant( -15 ), lookup.Get( SignalBipolar::FromConstant( -50 ) ) );
    EXPECT_EQ( TemperatureBipolar::FromConstant( 40 ), lookup.Get( SignalBipolar::FromConstant( 50 ) ) );

    // Out of provided range values clamp to range:
    EXPECT_EQ( TemperatureBipolar::FromConstant( -30 ), lookup.Get( SignalBipolar::FromConstant( -120 ) ) );
    EXPECT_EQ( TemperatureBipolar::FromConstant( 80 ), lookup.Get( SignalBipolar::FromConstant( 120 ) ) );

    // OOR values:
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::Error ) );
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::NotFitted ) );
}

TEST_F( TestLookup, TestOneWayLookupAboveCapacity )
{
    using TemperatureFromFeedbackLookup = OneWayLookup<SignalBipolar, TemperatureBipolar, 2>;
    TemperatureFromFeedbackLookup::Point table[]
    {
        { SignalBipolar::FromConstant( -100 ), TemperatureBipolar::FromConstant( -30 ) },
        { SignalBipolar::FromConstant( 0 ), TemperatureBipolar::FromConstant( 0 ) },
        { SignalBipolar::FromConstant( 100 ), TemperatureBipolar::FromConstant( 80 ) },
    };

    // Only size 2, so the last point will be ignored.
    // Note that the arbitrary size constructor will static_assert if used here.
    TemperatureFromFeedbackLookup lookup( Span{ std::cbegin( table ), std::cend( table ) } );
    // As written values:
    EXPECT_EQ( TemperatureBipolar::FromConstant( -30 ), lookup.Get( SignalBipolar::FromConstant( -100 ) ) );
    EXPECT_EQ( TemperatureBipolar::FromConstant( 0 ), lookup.Get( SignalBipolar::FromConstant( 0 ) ) );
    // Out of provided range values clamp to range:
    EXPECT_EQ( TemperatureBipolar::FromConstant( 0 ), lookup.Get( SignalBipolar::FromConstant( 100 ) ) );

    // Interpolated values:
    EXPECT_EQ( TemperatureBipolar::FromConstant( -15 ), lookup.Get( SignalBipolar::FromConstant( -50 ) ) );
    // Out of provided range values clamp to range:
    EXPECT_EQ( TemperatureBipolar::FromConstant( 0 ), lookup.Get( SignalBipolar::FromConstant( 50 ) ) );
    EXPECT_EQ( TemperatureBipolar::FromConstant( -30 ), lookup.Get( SignalBipolar::FromConstant( -120 ) ) );
    EXPECT_EQ( TemperatureBipolar::FromConstant( 0 ), lookup.Get( SignalBipolar::FromConstant( 120 ) ) );

    // OOR values:
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::Error ) );
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::NotFitted ) );
}

TEST_F( TestLookup, TestOneWayLookupEmpty )
{
    using TemperatureFromFeedbackLookup = OneWayLookup<SignalBipolar, TemperatureBipolar, 3>;

    TemperatureFromFeedbackLookup::Point table[]
    {
        { SignalBipolar::FromConstant( -100 ), TemperatureBipolar::FromConstant( -30 ) }
    };
    // Note: Empty span from begin, begin.
    TemperatureFromFeedbackLookup lookup( Span{ std::cbegin( table ), std::cbegin( table ) } );
    // All Errors:
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::FromConstant( -100 ) ) );
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::FromConstant( 0 ) ) );
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::FromConstant( 100 ) ) );
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::FromConstant( -50 ) ) );
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::FromConstant( 50 ) ) );
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::FromConstant( -120 ) ) );
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::FromConstant( 120 ) ) );
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::Error ) );
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::NotFitted ) );
}

TEST_F( TestLookup, TestOneWayLookupSinglePoint )
{
    using TemperatureFromFeedbackLookup = OneWayLookup<SignalBipolar, TemperatureBipolar, 3>;

    // A Single Point lookup was previously defined as uninitialised.
    // Now, this functionality has been defined as "everything before X, 0. Everything after that point, Y".
    // If X is at the Minimum for the type, then it's simply a constant Y across the whole curve.
    // This allows very simple lookups to be defined simply, which also saves bytes in the Node Record.
    TemperatureFromFeedbackLookup::Point table[]
    {
        { SignalBipolar::FromConstant( -10 ), TemperatureBipolar::FromConstant( -30 ) }
    };
    // Note: Empty span from begin, begin.
    TemperatureFromFeedbackLookup lookup( Span{ std::cbegin( table ), std::cend( table ) } );
    // Before -10, Zero:
    EXPECT_EQ( Zero<TemperatureBipolar>, lookup.Get( SignalBipolar::FromConstant( -100 ) ) );
    EXPECT_EQ( Zero<TemperatureBipolar>, lookup.Get( SignalBipolar::FromConstant( -50 ) ) );
    EXPECT_EQ( Zero<TemperatureBipolar>, lookup.Get( SignalBipolar::FromConstant( -120 ) ) );
    // After -10, -30
    EXPECT_EQ( TemperatureBipolar::FromConstant( -30 ), lookup.Get(SignalBipolar::FromConstant(-10)));
    EXPECT_EQ( TemperatureBipolar::FromConstant( -30 ), lookup.Get( SignalBipolar::FromConstant( 0 ) ) );
    EXPECT_EQ( TemperatureBipolar::FromConstant( -30 ), lookup.Get( SignalBipolar::FromConstant( 100 ) ) );

    EXPECT_EQ( TemperatureBipolar::FromConstant( -30 ), lookup.Get( SignalBipolar::FromConstant( 50 ) ) );

    EXPECT_EQ( TemperatureBipolar::FromConstant( -30 ), lookup.Get( SignalBipolar::FromConstant( 120 ) ) );
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::Error ) );
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::NotFitted ) );
}

TEST_F( TestLookup, TestOneWayLookupDefault )
{
    using TemperatureFromFeedbackLookup = OneWayLookup<SignalBipolar, TemperatureBipolar, 3>;

    TemperatureFromFeedbackLookup lookup;
    // All Errors:
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::FromConstant( -100 ) ) );
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::FromConstant( 0 ) ) );
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::FromConstant( 100 ) ) );
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::FromConstant( -50 ) ) );
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::FromConstant( 50 ) ) );
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::FromConstant( -120 ) ) );
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::FromConstant( 120 ) ) );
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::Error ) );
    EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::NotFitted ) );
}

TEST_F( TestLookup, TestOneWayLookupCopy )
{
    using TemperatureFromFeedbackLookup = OneWayLookup<SignalBipolar, TemperatureBipolar, 3>;
    TemperatureFromFeedbackLookup::Point table[]
    {
        { SignalBipolar::FromConstant( -100 ), TemperatureBipolar::FromConstant( -30 ) },
        { SignalBipolar::FromConstant( 0 ), TemperatureBipolar::FromConstant( 0 ) },
        { SignalBipolar::FromConstant( 100 ), TemperatureBipolar::FromConstant( 80 ) },
    };

    TemperatureFromFeedbackLookup lookup( table );

    TemperatureFromFeedbackLookup copy( lookup );
    // As written values:
    EXPECT_EQ( TemperatureBipolar::FromConstant( -30 ), copy.Get( SignalBipolar::FromConstant( -100 ) ) );
    EXPECT_EQ( TemperatureBipolar::FromConstant( 0 ), copy.Get( SignalBipolar::FromConstant( 0 ) ) );
    EXPECT_EQ( TemperatureBipolar::FromConstant( 80 ), copy.Get( SignalBipolar::FromConstant( 100 ) ) );

    // Interpolated values:
    EXPECT_EQ( TemperatureBipolar::FromConstant( -15 ), copy.Get( SignalBipolar::FromConstant( -50 ) ) );
    EXPECT_EQ( TemperatureBipolar::FromConstant( 40 ), copy.Get( SignalBipolar::FromConstant( 50 ) ) );

    // Out of provided range values clamp to range:
    EXPECT_EQ( TemperatureBipolar::FromConstant( -30 ), copy.Get( SignalBipolar::FromConstant( -120 ) ) );
    EXPECT_EQ( TemperatureBipolar::FromConstant( 80 ), copy.Get( SignalBipolar::FromConstant( 120 ) ) );

    // OOR values:
    EXPECT_EQ( TemperatureBipolar::Error, copy.Get( SignalBipolar::Error ) );
    EXPECT_EQ( TemperatureBipolar::Error, copy.Get( SignalBipolar::NotFitted ) );
}

TEST_F( TestLookup, TestOneWayLookupCopyAssignment )
{
    using TemperatureFromFeedbackLookup = OneWayLookup<SignalBipolar, TemperatureBipolar, 3>;
    TemperatureFromFeedbackLookup::Point table[]
    {
        { SignalBipolar::FromConstant( -100 ), TemperatureBipolar::FromConstant( -30 ) },
        { SignalBipolar::FromConstant( 0 ), TemperatureBipolar::FromConstant( 0 ) },
        { SignalBipolar::FromConstant( 100 ), TemperatureBipolar::FromConstant( 80 ) },
    };

    TemperatureFromFeedbackLookup lookup( table );

    TemperatureFromFeedbackLookup copy;
    copy = lookup;

    // As written values:
    EXPECT_EQ( TemperatureBipolar::FromConstant( -30 ), copy.Get( SignalBipolar::FromConstant( -100 ) ) );
    EXPECT_EQ( TemperatureBipolar::FromConstant( 0 ), copy.Get( SignalBipolar::FromConstant( 0 ) ) );
    EXPECT_EQ( TemperatureBipolar::FromConstant( 80 ), copy.Get( SignalBipolar::FromConstant( 100 ) ) );

    // Interpolated values:
    EXPECT_EQ( TemperatureBipolar::FromConstant( -15 ), copy.Get( SignalBipolar::FromConstant( -50 ) ) );
    EXPECT_EQ( TemperatureBipolar::FromConstant( 40 ), copy.Get( SignalBipolar::FromConstant( 50 ) ) );

    // Out of provided range values clamp to range:
    EXPECT_EQ( TemperatureBipolar::FromConstant( -30 ), copy.Get( SignalBipolar::FromConstant( -120 ) ) );
    EXPECT_EQ( TemperatureBipolar::FromConstant( 80 ), copy.Get( SignalBipolar::FromConstant( 120 ) ) );

    // OOR values:
    EXPECT_EQ( TemperatureBipolar::Error, copy.Get( SignalBipolar::Error ) );
    EXPECT_EQ( TemperatureBipolar::Error, copy.Get( SignalBipolar::NotFitted ) );
}

TEST_F( TestLookup, TestBidirectionalLookup )
{
    using TemperatureFromFeedbackLookup = BidirectionalLookup<SignalBipolar, TemperatureBipolar, 3>;
    TemperatureFromFeedbackLookup::Point table[]
    {
        { SignalBipolar::FromConstant( -100 ), TemperatureBipolar::FromConstant( -30 ) },
        { SignalBipolar::FromConstant( 0 ), TemperatureBipolar::FromConstant( 0 ) },
        { SignalBipolar::FromConstant( 100 ), TemperatureBipolar::FromConstant( 80 ) },
    };

    TemperatureFromFeedbackLookup lookup( table );
    // Same as one-way:
    {
        // As written values:
        EXPECT_EQ( TemperatureBipolar::FromConstant( -30 ), lookup.Get( SignalBipolar::FromConstant( -100 ) ) );
        EXPECT_EQ( TemperatureBipolar::FromConstant( 0 ), lookup.Get( SignalBipolar::FromConstant( 0 ) ) );
        EXPECT_EQ( TemperatureBipolar::FromConstant( 80 ), lookup.Get( SignalBipolar::FromConstant( 100 ) ) );

        // Interpolated values:
        EXPECT_EQ( TemperatureBipolar::FromConstant( -15 ), lookup.Get( SignalBipolar::FromConstant( -50 ) ) );
        EXPECT_EQ( TemperatureBipolar::FromConstant( 40 ), lookup.Get( SignalBipolar::FromConstant( 50 ) ) );

        // Out of provided range values clamp to range:
        EXPECT_EQ( TemperatureBipolar::FromConstant( -30 ), lookup.Get( SignalBipolar::FromConstant( -120 ) ) );
        EXPECT_EQ( TemperatureBipolar::FromConstant( 80 ), lookup.Get( SignalBipolar::FromConstant( 120 ) ) );

        // OOR values:
        EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::Error ) );
        EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::NotFitted ) );
    }
    // Now for the reverse lookups:
    {
        // As written values:
        EXPECT_EQ( SignalBipolar::FromConstant( -100 ), lookup.InvertedGet( TemperatureBipolar::FromConstant( -30 ) ) );
        EXPECT_EQ( SignalBipolar::FromConstant( 0 ), lookup.InvertedGet( TemperatureBipolar::FromConstant( 0 ) ) );
        EXPECT_EQ( SignalBipolar::FromConstant( 100 ), lookup.InvertedGet( TemperatureBipolar::FromConstant( 80 ) ) );

        // Interpolated values:
        EXPECT_EQ( SignalBipolar::FromConstant( -50 ), lookup.InvertedGet( TemperatureBipolar::FromConstant( -15 ) ) );
        EXPECT_EQ( SignalBipolar::FromConstant( 50 ), lookup.InvertedGet( TemperatureBipolar::FromConstant( 40 ) ) );

        // Out of provided range values clamp to range:
        EXPECT_EQ( SignalBipolar::FromConstant( -100 ), lookup.InvertedGet( TemperatureBipolar::FromConstant( -50 ) ) );
        EXPECT_EQ( SignalBipolar::FromConstant( 100 ), lookup.InvertedGet( TemperatureBipolar::FromConstant( 100 ) ) );
    }
}

TEST_F( TestLookup, TestBidirectionalLookupDecreasingX )
{
    using TemperatureFromFeedbackLookup = BidirectionalLookup<SignalBipolar, TemperatureBipolar, 3>;
    TemperatureFromFeedbackLookup::Point table[]
    {
        { SignalBipolar::FromConstant( 100 ), TemperatureBipolar::FromConstant( 80 ) },
        { SignalBipolar::FromConstant( 0 ), TemperatureBipolar::FromConstant( 0 ) },
        { SignalBipolar::FromConstant( -100 ), TemperatureBipolar::FromConstant( -30 ) },
    };

    TemperatureFromFeedbackLookup lookup( table );
    // Same as one-way:
    {
        // As written values:
        EXPECT_EQ( TemperatureBipolar::FromConstant( -30 ), lookup.Get( SignalBipolar::FromConstant( -100 ) ) );
        EXPECT_EQ( TemperatureBipolar::FromConstant( 0 ), lookup.Get( SignalBipolar::FromConstant( 0 ) ) );
        EXPECT_EQ( TemperatureBipolar::FromConstant( 80 ), lookup.Get( SignalBipolar::FromConstant( 100 ) ) );

        // Interpolated values:
        EXPECT_EQ( TemperatureBipolar::FromConstant( -15 ), lookup.Get( SignalBipolar::FromConstant( -50 ) ) );
        EXPECT_EQ( TemperatureBipolar::FromConstant( 40 ), lookup.Get( SignalBipolar::FromConstant( 50 ) ) );

        // Out of provided range values clamp to range:
        EXPECT_EQ( TemperatureBipolar::FromConstant( -30 ), lookup.Get( SignalBipolar::FromConstant( -120 ) ) );
        EXPECT_EQ( TemperatureBipolar::FromConstant( 80 ), lookup.Get( SignalBipolar::FromConstant( 120 ) ) );

        // OOR values:
        EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::Error ) );
        EXPECT_EQ( TemperatureBipolar::Error, lookup.Get( SignalBipolar::NotFitted ) );
    }
    // Now for the reverse lookups:
    {
        // As written values:
        EXPECT_EQ( SignalBipolar::FromConstant( -100 ), lookup.InvertedGet( TemperatureBipolar::FromConstant( -30 ) ) );
        EXPECT_EQ( SignalBipolar::FromConstant( 0 ), lookup.InvertedGet( TemperatureBipolar::FromConstant( 0 ) ) );
        EXPECT_EQ( SignalBipolar::FromConstant( 100 ), lookup.InvertedGet( TemperatureBipolar::FromConstant( 80 ) ) );

        // Interpolated values:
        EXPECT_EQ( SignalBipolar::FromConstant( -50 ), lookup.InvertedGet( TemperatureBipolar::FromConstant( -15 ) ) );
        EXPECT_EQ( SignalBipolar::FromConstant( 50 ), lookup.InvertedGet( TemperatureBipolar::FromConstant( 40 ) ) );

        // Out of provided range values clamp to range:
        EXPECT_EQ( SignalBipolar::FromConstant( -100 ), lookup.InvertedGet( TemperatureBipolar::FromConstant( -50 ) ) );
        EXPECT_EQ( SignalBipolar::FromConstant( 100 ), lookup.InvertedGet( TemperatureBipolar::FromConstant( 100 ) ) );
    }
}

TEST_F( TestLookup, TestBidirectionalLookupSinglePoint )
{
    using TemperatureFromFeedbackLookup = BidirectionalLookup<SignalBipolar, TemperatureBipolar, 3>;

    // A Single Point lookup for a Bidirectional Lookup is still invalid.
    // A Single Point lookup cannot be monotonic in Y, ever.
    TemperatureFromFeedbackLookup::Point table[]
    {
        { SignalBipolar::FromConstant( -10 ), TemperatureBipolar::FromConstant( -30 ) }
    };
    TemperatureFromFeedbackLookup lookup( Span{ std::cbegin( table ), std::cend( table ) } );
    ASSERT_FALSE( lookup.IsValid() );
}

TEST_F( TestLookup, TestOnePointFlatLookup )
{
    // The minimum number of points in a Lookup is 1. Check that a 'Fixed' Lookup using only 1 point, at 0, works as expected.
    // This is exactly equivalent to the TwoPointFlatLookup test, just with one point.
    static constexpr uint32_t GensetPowerCurvePointCapacity = 1;
    using GensetPowerCurve = HamJet::Data::Utilities::OneWayLookup<
        Power,
        Power,
        GensetPowerCurvePointCapacity>;

    static constexpr auto MaximumGensetPower = Power::FromConstant( 800'000 );
    static constexpr GensetPowerCurve::Table Maximum
    {
        { Zero<Power>, MaximumGensetPower },
    };
    GensetPowerCurve lookup{ Maximum };

    for ( auto power = Zero<Power>; power <= Power::Maximum; power = power + 1 )
    {
        ASSERT_EQ( MaximumGensetPower, lookup.Get( power ) );
    }
}

TEST_F( TestLookup, TestOnePointStepLookup )
{
    // The minimum number of points in a Lookup is 1. Check that a 'Step' Lookup using only 1 point works as expected.
    // This is exactly equivalent to the TwoPointStepLookup test, just with one point.
    static constexpr uint32_t GensetPowerCurvePointCapacity = 1;
    using GensetPowerCurve = HamJet::Data::Utilities::OneWayLookup<
        Power,
        Power,
        GensetPowerCurvePointCapacity>;

    static constexpr auto MaximumGensetPower = Power::FromConstant( 800'000 );
    static constexpr auto StepPoint = Power::FromConstant( 200'000 );
    static constexpr GensetPowerCurve::Table Nominal
    {
        { StepPoint,  MaximumGensetPower },
    };
    GensetPowerCurve lookup{ Nominal };

    for ( auto power = Zero<Power>; power <= Power::Maximum; power = power + 1 )
    {
        if ( power < StepPoint )
        {
            ASSERT_EQ( Zero<Power>, lookup.Get( power ) );
        }
        else
        {
            ASSERT_EQ( MaximumGensetPower, lookup.Get( power ) );
        }
    }
}

TEST_F( TestLookup, TestTwoPointStepLookup )
{
    // The minimum number of points in a Lookup was 2. Check that a 'Step' Lookup using only 2 points works as expected.
    // This is exactly equivalent to the OnePointStepLookup test, just with two points.
    static constexpr uint32_t GensetPowerCurvePointCapacity = 2;
    using GensetPowerCurve = HamJet::Data::Utilities::OneWayLookup<
        Power,
        Power,
        GensetPowerCurvePointCapacity>;

    static constexpr auto MaximumGensetPower = Power::FromConstant( 800'000 );
    static constexpr auto StepPoint = Power::FromConstant( 200'000 );
    static constexpr GensetPowerCurve::Table Nominal
    {
        { StepPoint - 1, Zero<Power> },
        { StepPoint,  MaximumGensetPower },
    };
    GensetPowerCurve lookup{ Nominal };

    for ( auto power = Zero<Power>; power <= Power::Maximum; power = power + 1 )
    {
        if ( power < StepPoint )
        {
            ASSERT_EQ( Zero<Power>, lookup.Get( power ) );
        }
        else
        {
            ASSERT_EQ( MaximumGensetPower, lookup.Get( power ) );
        }
    }
}

TEST_F( TestLookup, TestTwoPointFlatLookup )
{
    // The minimum number of points in a Lookup was 2. Check that a 'Flat' Lookup using only 2 points works as expected.
    // This is exactly equivalent to the OnePointFlatLookup test, just with two points.
    static constexpr uint32_t GensetPowerCurvePointCapacity = 2;
    using GensetPowerCurve = HamJet::Data::Utilities::OneWayLookup<
        Power,
        Power,
        GensetPowerCurvePointCapacity>;

    static constexpr auto MaximumGensetPower = Power::FromConstant( 800'000 );
    static constexpr GensetPowerCurve::Table Maximum
    {
        { Zero<Power>, MaximumGensetPower  },
        { Power::Maximum, MaximumGensetPower  },
    };
    GensetPowerCurve lookup{ Maximum };

    for ( auto power = Zero<Power>; power <= Power::Maximum; power = power + 1 )
    {
        ASSERT_EQ( MaximumGensetPower, lookup.Get( power ) );
    }
}

TEST_F( TestLookup, TestTwoPointLinearLookup )
{
    // The minimum number of points for a linear Lookup is 2. Check that a 'Linear' Lookup using only 2 points works as expected.
    static constexpr uint32_t GensetPowerCurvePointCapacity = 2;
    using GensetPowerCurve = HamJet::Data::Utilities::OneWayLookup<
        Power,
        Power,
        GensetPowerCurvePointCapacity>;

    static constexpr auto MaximumGensetPower = Power::FromConstant( 800'000 );
    static constexpr GensetPowerCurve::Table Maximum
    {
        { Zero<Power>, Zero<Power>  },
        { Power::Maximum, MaximumGensetPower  },
    };
    GensetPowerCurve lookup{ Maximum };

    // y = mx + c, c=0, m=MaximumGensetPower/Power::Maximum
    const auto gradient = Convert::ToFloat( MaximumGensetPower ) /
                          Convert::ToFloat<Power>( Power::Maximum );

    for ( auto power = Zero<Power>; power <= Power::Maximum; power = power + 1 )
    {
        const float linearPower = gradient * Convert::ToFloat( power );
        const auto expected = Convert::FloatTo<Power>( linearPower );
        ASSERT_EQ( expected, lookup.Get( power ) );
    }
}

TEST_F( TestLookup, TestLookupEquality )
{
    using TemperatureFromFeedbackLookup = OneWayLookup<SignalBipolar, TemperatureBipolar, 5>;
    const TemperatureFromFeedbackLookup::Point table[]
    {
        { SignalBipolar::FromConstant( -100 ), TemperatureBipolar::FromConstant( -30 ) },
        { SignalBipolar::FromConstant( 0 ), TemperatureBipolar::FromConstant( 0 ) },
        { SignalBipolar::FromConstant( 100 ), TemperatureBipolar::FromConstant( 80 ) },
    };
    const TemperatureFromFeedbackLookup::Point differentY[]
    {
        { SignalBipolar::FromConstant( -100 ), TemperatureBipolar::FromConstant( -30 ) },
        { SignalBipolar::FromConstant( 0 ), TemperatureBipolar::FromConstant( 1 ) },
        { SignalBipolar::FromConstant( 100 ), TemperatureBipolar::FromConstant( 80 ) },
    };
    const TemperatureFromFeedbackLookup::Point differentX[]
    {
        { SignalBipolar::FromConstant( -100 ), TemperatureBipolar::FromConstant( -30 ) },
        { SignalBipolar::FromConstant( 1 ), TemperatureBipolar::FromConstant( 0 ) },
        { SignalBipolar::FromConstant( 100 ), TemperatureBipolar::FromConstant( 80 ) },
    };
    const TemperatureFromFeedbackLookup::Point extraPoint[]
    {
        { SignalBipolar::FromConstant( -100 ), TemperatureBipolar::FromConstant( -30 ) },
        { SignalBipolar::FromConstant( 0 ), TemperatureBipolar::FromConstant( 0 ) },
        { SignalBipolar::FromConstant( 100 ), TemperatureBipolar::FromConstant( 80 ) },
        { SignalBipolar::FromConstant( 120 ), TemperatureBipolar::FromConstant( 80 ) },
    };

    const TemperatureFromFeedbackLookup lookup( table );
    const TemperatureFromFeedbackLookup same( table );
    const TemperatureFromFeedbackLookup copy( lookup );
    const TemperatureFromFeedbackLookup invalid;
    const TemperatureFromFeedbackLookup otherInvalid;

    EXPECT_TRUE( lookup == same );
    EXPECT_TRUE( lookup == copy );
    EXPECT_FALSE( lookup != same );

    // Invalid Lookups are never equal, not even to themselves
    EXPECT_FALSE( invalid == otherInvalid );
    EXPECT_TRUE( invalid != otherInvalid );
    EXPECT_FALSE( invalid == invalid );
    EXPECT_TRUE( invalid != invalid );
    EXPECT_FALSE( invalid == TemperatureFromFeedbackLookup( invalid ) );

    EXPECT_TRUE( lookup != TemperatureFromFeedbackLookup( differentY ) );
    EXPECT_TRUE( lookup != TemperatureFromFeedbackLookup( differentX ) );
    EXPECT_FALSE( lookup == invalid );
    EXPECT_FALSE( invalid == lookup );

    // A table that is a prefix of another must not compare equal in either direction
    const TemperatureFromFeedbackLookup longer( extraPoint );
    EXPECT_TRUE( lookup != longer );
    EXPECT_TRUE( longer != lookup );

    // Modifying a point makes an otherwise identical Lookup compare unequal
    TemperatureFromFeedbackLookup modified( lookup );
    EXPECT_EQ( ErrorNo::ErrorOK, modified.SetToPoint( 1, TemperatureBipolar::FromConstant( 1 ) ) );
    EXPECT_EQ( TemperatureBipolar::FromConstant( 1 ), modified.Get( SignalBipolar::FromConstant( 0 ) ) );
    EXPECT_TRUE( lookup != modified );
    EXPECT_TRUE( modified == TemperatureFromFeedbackLookup( differentY ) );

    // Indices past the populated points are rejected
    EXPECT_EQ( ErrorNo::ErrorInvalid, modified.SetToPoint( 3, TemperatureBipolar::FromConstant( 1 ) ) );
}

TEST_F( TestLookup, TestBidirectionalLookupEquality )
{
    using TemperatureFromFeedbackLookup = BidirectionalLookup<SignalBipolar, TemperatureBipolar, 3>;
    const TemperatureFromFeedbackLookup::Point table[]
    {
        { SignalBipolar::FromConstant( -100 ), TemperatureBipolar::FromConstant( -30 ) },
        { SignalBipolar::FromConstant( 0 ), TemperatureBipolar::FromConstant( 0 ) },
        { SignalBipolar::FromConstant( 100 ), TemperatureBipolar::FromConstant( 80 ) },
    };
    const TemperatureFromFeedbackLookup::Point differentY[]
    {
        { SignalBipolar::FromConstant( -100 ), TemperatureBipolar::FromConstant( -30 ) },
        { SignalBipolar::FromConstant( 0 ), TemperatureBipolar::FromConstant( 1 ) },
        { SignalBipolar::FromConstant( 100 ), TemperatureBipolar::FromConstant( 80 ) },
    };

    const TemperatureFromFeedbackLookup lookup( table );
    const TemperatureFromFeedbackLookup same( table );
    const TemperatureFromFeedbackLookup different( differentY );

    EXPECT_TRUE( lookup == same );
    EXPECT_FALSE( lookup != same );
    EXPECT_TRUE( lookup != different );
    EXPECT_FALSE( lookup == TemperatureFromFeedbackLookup() );
}