/// Tests the BaseTypes implementation.
///

// Includes
#include "HJDataUtilities/BaseTypes.h"
#include <gtest/gtest.h>
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"

namespace
{
    // Sample "BaseTypes" Style Enums, with Width and IsValid implementations make these available for use with BaseTypes functions:
    enum class Suits : uint8_t
    {
        Clubs = 0,
        Diamonds,
        Hearts,
        Spades
    };

    enum class Empty : uint8_t
    {
    };

    enum class Full : uint8_t
    {
        Zero,
        One,
        Two,
        Three,
        Four,
        Five,
        Six,
        Seven
    };

    enum class WithErrorAtEnd : uint8_t
    {
        Off,
        On,
        Error = 0xFF
    };

    // 17 bits, 16 bits valid with the top bit set being error (UINT16_MAX + 1 values)
    // This is (by experimentation) the largest enum Count will work with on MSVC before the constexpr evaluation limit is hit.
    // This should be well beyond what is practically required (surely).
    enum class ValidatedUInt16 : uint32_t
    {
        Error = 0x10000
    };

    enum class WithNegativeValues : int8_t
    {
        Sad = -1,
        Neutral = 0,
        Happy = 1
    };

    enum class WithGap : uint8_t
    {
        A,
        B,
        C,
        D,
        // E is defined as !Valid, but the rest are valid
        E,
        F,
        G,
        H
    };

    enum class ZeroIsInvalid : uint8_t
    {
        Invalid,
        One,
        Two,
        Three
    };
}

// BaseTypes specialisation for the sample Enums:
namespace HamJet::Types
{
    template<>
    constexpr inline uint32_t Width<Suits>() { return 3; }

    template<>
    constexpr inline bool IsValid( Suits value )
    {
        switch ( value )
        {
            case Suits::Clubs:
            case Suits::Diamonds:
            case Suits::Hearts:
            case Suits::Spades:
                return true;
            default:
                return false;
        }
    }

    template<>
    constexpr inline uint32_t Width<Empty>() { return 1; }

    template<>
    constexpr inline bool IsValid( Empty value )
    {
        return false;
    }

    template<>
    constexpr inline uint32_t Width<Full>() { return 3; }

    template<>
    constexpr inline bool IsValid( Full value )
    {
        switch ( value )
        {
            case Full::Zero:
            case Full::One:
            case Full::Two:
            case Full::Three:
            case Full::Four:
            case Full::Five:
            case Full::Six:
            case Full::Seven:
                return true;
            default:
                return false;
        }
    }

    template<>
    constexpr inline uint32_t Width<WithErrorAtEnd>() { return 8; }

    template<>
    constexpr inline bool IsValid( WithErrorAtEnd value )
    {
        switch ( value )
        {
            case WithErrorAtEnd::Off:
            case WithErrorAtEnd::On:
                return true;
            default:
                return false;
        }
    }

    template<>
    constexpr inline uint32_t Width<ValidatedUInt16>() { return 17; }

    template<>
    constexpr inline bool IsValid( ValidatedUInt16 value )
    {
        return value <= ValidatedUInt16{ UINT16_MAX };
    }

    template<>
    constexpr inline uint32_t Width<WithNegativeValues>() { return 2; }

    template<>
    constexpr inline bool IsValid( WithNegativeValues value )
    {
        switch ( value )
        {
            case WithNegativeValues::Sad:
            case WithNegativeValues::Neutral:
            case WithNegativeValues::Happy:
                return true;
            default:
                return false;
        }
    }

    template<>
    constexpr inline uint32_t Width<WithGap>() { return 3; }

    template<>
    constexpr inline bool IsValid( WithGap value )
    {
        switch ( value )
        {
            case WithGap::A:
            case WithGap::B:
            case WithGap::C:
            case WithGap::D:
            // E is !Valid:
            case WithGap::F:
            case WithGap::G:
                return true;
            default:
                return false;
        }
    }


    template<>
    constexpr inline uint32_t Width<ZeroIsInvalid>() { return 2; }

    template<>
    constexpr inline bool IsValid( ZeroIsInvalid value )
    {
        switch ( value )
        {
            case ZeroIsInvalid::One:
            case ZeroIsInvalid::Two:
            case ZeroIsInvalid::Three:
                return true;
            default:
                return false;
        }
    }

    // We can't write tests that fail to compile. Instead, fail to compile if the tests would compile:
    static_assert( !IsContiguous<WithGap>(), "This is expected to not be contiguous, as there is a gap" );
    static_assert( !IsContiguous<ZeroIsInvalid>(), "This is expected to not be contiguous, as the item at 0 is invalid" );
}

class TestEnumCount : public testing::Test
{};

TEST_F( TestEnumCount, TestCountSimple )
{
    constexpr uint32_t Count = HamJet::Types::Count<Suits>();
    ASSERT_EQ( 4, Count );
}

TEST_F( TestEnumCount, TestCountEmpty )
{
    constexpr uint32_t Count = HamJet::Types::Count<Empty>();
    ASSERT_EQ( 0, Count );
}

TEST_F( TestEnumCount, TestCountFull)
{
    constexpr uint32_t Count = HamJet::Types::Count<Full>();
    ASSERT_EQ( 8, Count );
}

TEST_F( TestEnumCount, TestCountWithErrorAtEnd )
{
    constexpr uint32_t Count = HamJet::Types::Count<WithErrorAtEnd>();
    ASSERT_EQ( 2, Count );
}

TEST_F( TestEnumCount, TestCountWithMaximumSize )
{
    constexpr uint32_t Count = HamJet::Types::Count<ValidatedUInt16>();
    ASSERT_EQ( UINT16_MAX + 1, Count );
}

TEST_F( TestEnumCount, TestCountIgnoresNegativeValues )
{
    // Negative values are ignored: the Count is designed to be used as an index.
    // However, sometimes it can be handy to use negative values for error cases, so trust the user knows what they're doing.
    // In any case, they can check and see if Count is what they expect.
    // Most importantly, the width needs to be taken into account based on the fact it is signed, so 1 bit is lost!
    constexpr uint32_t Count = HamJet::Types::Count<WithNegativeValues>();
    // There are 2 positive values:
    ASSERT_EQ( 2, Count );
}