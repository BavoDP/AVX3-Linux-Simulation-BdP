/// Tests for the MaskedErrors class
///

#include "gtest/gtest.h"

#include "MaskedErrors.h"

using namespace AVX3;

namespace
{
    // For this set of tests, let the Errors be Suits and the SubCodes be cards
    enum class Suit
    {
        Hearts,
        Diamonds,
        Clubs,
        Spades
    };

    enum class Card
    {
        Ace = 1,
        // 2..10 are numeric
        Jack = 11,
        Queen = 12,
        King = 13
    };

    constexpr auto Capacity = 5;
    constexpr auto TicksUntilExpiry = 4;

    using Hand = MaskedErrors<Suit, Card, TicksUntilExpiry, Capacity>;
}

class TestMaskedErrors : public testing::Test
{};

TEST_F( TestMaskedErrors, TestDefault )
{
    const Hand hand;
    EXPECT_EQ( Capacity, hand.Capacity() );

    EXPECT_TRUE( hand.IsEmpty() );
    EXPECT_EQ( 0, hand.Count() );

    EXPECT_FALSE( hand.Contains( Suit::Hearts ) );
    EXPECT_FALSE( hand.Contains( Suit::Diamonds ) );
    EXPECT_FALSE( hand.Contains( Suit::Spades ) );

    EXPECT_EQ( 0, hand.Count( Suit::Hearts ) );
    EXPECT_EQ( 0, hand.Count( Suit::Diamonds ) );
    EXPECT_EQ( 0, hand.Count( Suit::Spades ) );
}

TEST_F( TestMaskedErrors, TestPopulated )
{
    Hand hand;
    hand.RecordMask( Suit::Hearts, Card::King );
    hand.RecordMask( Suit::Hearts, Card::Queen );
    hand.RecordMask( Suit::Hearts, Card::Jack );
    hand.RecordMask( Suit::Spades, Card::Ace );

    EXPECT_FALSE( hand.IsEmpty() );
    EXPECT_EQ( 4, hand.Count() );

    EXPECT_TRUE( hand.Contains( Suit::Hearts ) );
    EXPECT_FALSE( hand.Contains( Suit::Diamonds ) );
    EXPECT_FALSE( hand.Contains( Suit::Clubs ) );
    EXPECT_TRUE( hand.Contains( Suit::Spades ) );

    EXPECT_EQ( 3, hand.Count( Suit::Hearts ) );
    EXPECT_EQ( 0, hand.Count( Suit::Diamonds ) );
    EXPECT_EQ( 1, hand.Count( Suit::Spades ) );
}

TEST_F( TestMaskedErrors, TestSingleMask )
{
    // Masks only last for a single Tick:
    Hand hand;

    hand.RecordMask( Suit::Spades, Card::Ace );
    hand.RecordMask( Suit::Spades, Card::Ace );

    EXPECT_EQ( 1, hand.Count() );
    EXPECT_EQ( 1, hand.Count( Suit::Spades ) );

    EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );

    // 1:
    hand.Tick();
    EXPECT_FALSE( hand.IsMasked( Suit::Spades, Card::Ace ) );

    // 2:
    hand.Tick();
    hand.RecordMask( Suit::Spades, Card::Ace );
    EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );

    // 3:
    hand.Tick();
    EXPECT_FALSE( hand.IsMasked( Suit::Spades, Card::Ace ) );

    // 4:
    hand.Tick();
    EXPECT_FALSE( hand.IsMasked( Suit::Spades, Card::Ace ) );

    hand.RecordMask( Suit::Spades, Card::Ace );
    EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );
}

TEST_F( TestMaskedErrors, TestMultipleMasks )
{
    Hand hand;

    hand.RecordMask( Suit::Spades, Card::Ace );
    hand.RecordMask( Suit::Hearts, Card::Ace );
    hand.RecordMask( Suit::Spades, Card::King );

    EXPECT_EQ( 3, hand.Count() );
    EXPECT_EQ( 2, hand.Count( Suit::Spades ) );
    EXPECT_EQ( 1, hand.Count( Suit::Hearts ) );

    EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );
    EXPECT_TRUE( hand.IsMasked( Suit::Hearts, Card::Ace ) );
    EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::King ) );

    // All at the same time:
    {
        // 1:
        hand.Tick();
        EXPECT_FALSE( hand.IsMasked( Suit::Spades, Card::Ace ) );
        EXPECT_FALSE( hand.IsMasked( Suit::Hearts, Card::Ace ) );
        EXPECT_FALSE( hand.IsMasked( Suit::Spades, Card::King ) );

    }

    // At different times:
    {
        hand.RecordMask( Suit::Spades, Card::Ace );
        EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );
        EXPECT_FALSE( hand.IsMasked( Suit::Hearts, Card::Ace ) );
        EXPECT_FALSE( hand.IsMasked( Suit::Spades, Card::King ) );

        // 1:
        hand.Tick();

        hand.RecordMask( Suit::Spades, Card::King );
        EXPECT_FALSE( hand.IsMasked( Suit::Spades, Card::Ace ) );
        EXPECT_FALSE( hand.IsMasked( Suit::Hearts, Card::Ace ) );
        EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::King ) );

        // 2:
        hand.Tick();
        EXPECT_FALSE( hand.IsMasked( Suit::Spades, Card::Ace ) );
        EXPECT_FALSE( hand.IsMasked( Suit::Hearts, Card::Ace ) );
        EXPECT_FALSE( hand.IsMasked( Suit::Spades, Card::King ) );
    }
}

TEST_F( TestMaskedErrors, TestSingleActive )
{
    // Test no double-adds:
    {
        Hand hand;

        hand.RecordActive( Suit::Spades, Card::Ace );
        hand.RecordActive( Suit::Spades, Card::Ace );

        EXPECT_EQ( 1, hand.Count() );
        EXPECT_EQ( 1, hand.Count( Suit::Spades ) );

        EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );
    }

    // Run the Delay all the way through:
    {
        Hand hand;
        hand.RecordActive( Suit::Spades, Card::Ace );

        // 1:
        hand.Tick();
        hand.RecordActive( Suit::Spades, Card::Ace );
        EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );

        // 2:
        hand.Tick();
        hand.RecordActive( Suit::Spades, Card::Ace );
        EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );

        // 3:
        hand.Tick();
        hand.RecordActive( Suit::Spades, Card::Ace );
        EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );

        // 4:
        hand.Tick();
        hand.RecordActive( Suit::Spades, Card::Ace );
        EXPECT_FALSE( hand.IsMasked( Suit::Spades, Card::Ace ) );
    }

    // Alarm goes away halfway through, Delay restarts:
    {
        Hand hand;
        hand.RecordActive( Suit::Spades, Card::Ace );

        // 1:
        hand.Tick();
        hand.RecordActive( Suit::Spades, Card::Ace );
        EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );

        // 2:
        hand.Tick();
        hand.RecordActive( Suit::Spades, Card::Ace );
        EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );

        // 3: Not active
        hand.Tick();
        EXPECT_FALSE( hand.IsMasked( Suit::Spades, Card::Ace ) );

        // 0: Reintroduce
        hand.Tick();
        hand.RecordActive( Suit::Spades, Card::Ace );
        EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );

        // 1 again:
        hand.Tick();
        hand.RecordActive( Suit::Spades, Card::Ace );
        EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );

        // 2 again:
        hand.Tick();
        hand.RecordActive( Suit::Spades, Card::Ace );
        EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );

        // 3 again:
        hand.Tick();
        hand.RecordActive( Suit::Spades, Card::Ace );
        EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );

        // 4:
        hand.Tick();
        hand.RecordActive( Suit::Spades, Card::Ace );
        EXPECT_FALSE( hand.IsMasked( Suit::Spades, Card::Ace ) );
    }

    // Alarm goes away for multiple Ticks halfway through, Mask is released and Delay restarts:
    {
        Hand hand;
        hand.RecordActive( Suit::Spades, Card::Ace );

        // 1:
        hand.Tick();
        hand.RecordActive( Suit::Spades, Card::Ace );
        EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );

        // 2:
        hand.Tick();
        hand.RecordActive( Suit::Spades, Card::Ace );
        EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );

        // 3: Not active
        hand.Tick();
        EXPECT_FALSE( hand.IsMasked( Suit::Spades, Card::Ace ) );

        // 0: Reintroduce
        hand.Tick();
        hand.RecordActive( Suit::Spades, Card::Ace );
        EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );

        // 1 again:
        hand.Tick();
        hand.RecordActive( Suit::Spades, Card::Ace );
        EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );

        // 2 again:
        hand.Tick();
        hand.RecordActive( Suit::Spades, Card::Ace );
        EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );

        // 3 again:
        hand.Tick();
        hand.RecordActive( Suit::Spades, Card::Ace );
        EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );

        // 4:
        hand.Tick();
        hand.RecordActive( Suit::Spades, Card::Ace );
        EXPECT_FALSE( hand.IsMasked( Suit::Spades, Card::Ace ) );
    }
}

TEST_F( TestMaskedErrors, TestMultipleActive )
{
    Hand hand;

    hand.RecordActive( Suit::Spades, Card::Ace );
    hand.RecordActive( Suit::Hearts, Card::Ace );
    hand.RecordActive( Suit::Spades, Card::King );

    EXPECT_EQ( 3, hand.Count() );
    EXPECT_EQ( 2, hand.Count( Suit::Spades ) );
    EXPECT_EQ( 1, hand.Count( Suit::Hearts ) );

    // All at once:
    {
        EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );
        EXPECT_TRUE( hand.IsMasked( Suit::Hearts, Card::Ace ) );
        EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::King ) );

        // 1:
        hand.Tick();
        hand.RecordActive( Suit::Spades, Card::Ace );
        hand.RecordActive( Suit::Hearts, Card::Ace );
        hand.RecordActive( Suit::Spades, Card::King );
        EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );
        EXPECT_TRUE( hand.IsMasked( Suit::Hearts, Card::Ace ) );
        EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::King ) );

        // 2:
        hand.Tick();
        hand.RecordActive( Suit::Spades, Card::Ace );
        hand.RecordActive( Suit::Hearts, Card::Ace );
        hand.RecordActive( Suit::Spades, Card::King );
        EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );
        EXPECT_TRUE( hand.IsMasked( Suit::Hearts, Card::Ace ) );
        EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::King ) );

        // 3:
        hand.Tick();
        hand.RecordActive( Suit::Spades, Card::Ace );
        hand.RecordActive( Suit::Hearts, Card::Ace );
        hand.RecordActive( Suit::Spades, Card::King );
        EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );
        EXPECT_TRUE( hand.IsMasked( Suit::Hearts, Card::Ace ) );
        EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::King ) );

        // 4:
        hand.Tick();
        hand.RecordActive( Suit::Spades, Card::Ace );
        hand.RecordActive( Suit::Hearts, Card::Ace );
        hand.RecordActive( Suit::Spades, Card::King );
        EXPECT_FALSE( hand.IsMasked( Suit::Spades, Card::Ace ) );
        EXPECT_FALSE( hand.IsMasked( Suit::Hearts, Card::Ace ) );
        EXPECT_FALSE( hand.IsMasked( Suit::Spades, Card::King ) );
    }

    // All drop out except one:
    hand.Tick();
    hand.RecordActive( Suit::Spades, Card::Ace );
    EXPECT_FALSE( hand.IsMasked( Suit::Spades, Card::Ace ) );
    EXPECT_FALSE( hand.IsMasked( Suit::Hearts, Card::Ace ) );
    EXPECT_FALSE( hand.IsMasked( Suit::Spades, Card::King ) );

    // On the next tick, the delay starts again for those that were missing:
    hand.Tick();
    hand.RecordActive( Suit::Spades, Card::Ace );
    hand.RecordActive( Suit::Hearts, Card::Ace );
    hand.RecordActive( Suit::Spades, Card::King );
    EXPECT_FALSE( hand.IsMasked( Suit::Spades, Card::Ace ) );
    EXPECT_TRUE( hand.IsMasked( Suit::Hearts, Card::Ace ) );
    EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::King ) );
}

TEST_F( TestMaskedErrors, TestMaskOverwritesDelay )
{
    Hand hand;

    hand.RecordActive( Suit::Spades, Card::Ace );
    hand.RecordMask( Suit::Spades, Card::Ace );

    EXPECT_EQ( 1, hand.Count() );
    EXPECT_EQ( 1, hand.Count( Suit::Spades ) );

    EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );

    // 1:
    hand.Tick();
    hand.RecordActive( Suit::Spades, Card::Ace );
    EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );

    // 2:
    hand.Tick();
    hand.RecordActive( Suit::Spades, Card::Ace );
    EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );

    // 3:
    hand.Tick();
    hand.RecordActive( Suit::Spades, Card::Ace );
    EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );

    // 4:
    hand.Tick();
    hand.RecordActive( Suit::Spades, Card::Ace );
    // Now the mask has timed out there's no extra delay:
    EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );

    // 5:
    hand.Tick();
    hand.RecordActive( Suit::Spades, Card::Ace );
    // Now the mask has timed out there's no extra delay:
    EXPECT_FALSE( hand.IsMasked( Suit::Spades, Card::Ace ) );
}

TEST_F( TestMaskedErrors, TestMaskEndsBeforeDelayStarts )
{
    Hand hand;
    hand.RecordMask( Suit::Spades, Card::Ace );

    EXPECT_EQ( 1, hand.Count() );
    EXPECT_EQ( 1, hand.Count( Suit::Spades ) );

    EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );

    // 1 tick masked, 0 ticks active:
    hand.Tick();
    hand.RecordActive( Suit::Spades, Card::Ace );
    hand.RecordMask( Suit::Spades, Card::Ace );
    EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );

    // 2 ticks masked, 1 tick active:
    hand.Tick();
    hand.RecordActive( Suit::Spades, Card::Ace );
    EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );

    // 1 tick mask persisting, 2 ticks active:
    hand.Tick();
    hand.RecordActive( Suit::Spades, Card::Ace );
    EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );

    // 2 ticks mask persisting, 3 ticks active:
    hand.Tick();
    hand.RecordActive( Suit::Spades, Card::Ace );
    EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );

    // 3 ticks mask persisting, 4 ticks active:
    hand.Tick();
    hand.RecordActive( Suit::Spades, Card::Ace );
    // Now the mask has timed out there's no extra delay:
    EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );

    // 4 ticks mask now ended, 5 ticks active total.
    // Now the mask has timed out there's no extra delay:
    hand.Tick();
    hand.RecordActive( Suit::Spades, Card::Ace );
    // Now the mask has timed out there's no extra delay:
    EXPECT_FALSE( hand.IsMasked( Suit::Spades, Card::Ace ) );
}

TEST_F( TestMaskedErrors, TestDoubleRecordActive )
{
    // Recording Active twice doesn't affect the Mask:
    Hand hand;
    hand.RecordMask( Suit::Spades, Card::Ace );
    hand.RecordActive( Suit::Spades, Card::Ace );
    hand.RecordActive( Suit::Spades, Card::Ace );

    // Masked 1:
    hand.Tick();
    hand.RecordMask( Suit::Spades, Card::Ace );
    hand.RecordActive( Suit::Spades, Card::Ace );
    hand.RecordActive( Suit::Spades, Card::Ace );
    EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );

    // Masked 2:
    hand.Tick();
    hand.RecordMask( Suit::Spades, Card::Ace );
    hand.RecordActive( Suit::Spades, Card::Ace );
    hand.RecordActive( Suit::Spades, Card::Ace );
    EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );

    // Masked 3:
    hand.Tick();
    hand.RecordMask( Suit::Spades, Card::Ace );
    hand.RecordActive( Suit::Spades, Card::Ace );
    hand.RecordActive( Suit::Spades, Card::Ace );
    EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );

    // Masked 4:
    hand.Tick();
    hand.RecordMask( Suit::Spades, Card::Ace );
    hand.RecordActive( Suit::Spades, Card::Ace );
    hand.RecordActive( Suit::Spades, Card::Ace );
    EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );

    // Recording Active twice while unmasked doesn't accelerate the Delay:
    // 0:
    hand.Tick();
    hand.RecordActive( Suit::Spades, Card::Ace );
    hand.RecordActive( Suit::Spades, Card::Ace );
    EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );

    // 1:
    hand.Tick();
    hand.RecordActive( Suit::Spades, Card::Ace );
    hand.RecordActive( Suit::Spades, Card::Ace );
    EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );

    // 2:
    hand.Tick();
    hand.RecordActive( Suit::Spades, Card::Ace );
    hand.RecordActive( Suit::Spades, Card::Ace );
    EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );

    // 3:
    hand.Tick();
    hand.RecordActive( Suit::Spades, Card::Ace );
    hand.RecordActive( Suit::Spades, Card::Ace );
    EXPECT_TRUE( hand.IsMasked( Suit::Spades, Card::Ace ) );

    // 4:
    hand.Tick();
    hand.RecordActive( Suit::Spades, Card::Ace );
    hand.RecordActive( Suit::Spades, Card::Ace );
    EXPECT_FALSE( hand.IsMasked( Suit::Spades, Card::Ace ) );
}
