/// Test the Flags type
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HamRTime/Collections/Flags.h"

using namespace HamJet::RTE::Collections;

class TestFlags : public testing::Test
{
public:
    enum class TestFaultFlagID : uint8_t
    {
        ZeroFault,
        OneFault,
        TwoFault,
        FiveFault = 5,
        ThirtyFive = 35,
        FiftyFour = 54,
        Sixtythree = 63,
        SixtyFour = 64,
        SixtySix = 66,
        SixtyEight = 68,
        NinetyFive = 95,
        OneTwentyFour = 124,
        MaxFault = 127,
        TooManyFault
    };
};

HJ_CONTAINS_DEATH( TestFlags );

TEST_F( TestFlags, NormalEmptyConstructor )
{
    Flags<TestFaultFlagID> flagTest;
    ASSERT_EQ( true, flagTest.IsEmpty() );

    flagTest.Add( Flags( TestFaultFlagID::TwoFault ) );
    ASSERT_EQ( false, flagTest.IsEmpty() );
    ASSERT_EQ( false, flagTest.Contains(TestFaultFlagID::ZeroFault) );

    flagTest.Add( Flags( TestFaultFlagID::FiftyFour ) );

    Flags<TestFaultFlagID> other( { TestFaultFlagID::ZeroFault, TestFaultFlagID::TwoFault } );
    ASSERT_EQ( true, flagTest.ContainsAny( other ) );

    ASSERT_EQ( false, flagTest.Contains( TestFaultFlagID::ZeroFault ) );
}

TEST_F( TestFlags, NormalSingleFlagConstructor )
{
    Flags<TestFaultFlagID> flagTest( TestFaultFlagID::TwoFault );
    ASSERT_EQ( false, flagTest.IsEmpty() );

    {
        // 35 is 0b0010'0011
        Flags<TestFaultFlagID> other;
        other.SetBaseValue<0>( 35 );
        flagTest.Add( other );
        ASSERT_EQ( false, flagTest.IsEmpty() );
    }

    // ZeroFault, OneFault and FiveFault are expected to be present now with the Add( 35 ) step above.
    ASSERT_EQ( true, flagTest.Contains( TestFaultFlagID::ZeroFault ) );
    ASSERT_EQ( true, flagTest.Contains( TestFaultFlagID::OneFault ) );
    ASSERT_EQ( true, flagTest.Contains( TestFaultFlagID::FiveFault ) );

    // exiting fault flag still exist.
    ASSERT_EQ( true, flagTest.Contains( TestFaultFlagID::TwoFault ) );

    // This is false as the 35 added is not the 35 enum
    ASSERT_EQ( false, flagTest.Contains( TestFaultFlagID::ThirtyFive ) );

    flagTest.Add( Flags( TestFaultFlagID::FiftyFour ) );

    {
        Flags<TestFaultFlagID> other( { TestFaultFlagID::FiftyFour, TestFaultFlagID::TwoFault } );
        ASSERT_EQ( true, flagTest.ContainsAny( other ) );
        ASSERT_EQ( true, flagTest.Contains( TestFaultFlagID::FiftyFour ) );
    }
}

TEST_F( TestFlags, NormalArrayConstructor )
{
    Flags<TestFaultFlagID> flagTest( { TestFaultFlagID::ZeroFault, TestFaultFlagID::TwoFault } );
    ASSERT_EQ( true, flagTest.Contains( TestFaultFlagID::ZeroFault) );

    Flags<TestFaultFlagID> other;
    ASSERT_EQ( true, other.IsEmpty() );
    other.Add( Flags( TestFaultFlagID::FiftyFour ) );
    other.Add( Flags( TestFaultFlagID::OneFault ) );

    ASSERT_EQ( false, flagTest.ContainsAny( other ) );
    ASSERT_EQ( true, flagTest.Contains( TestFaultFlagID::ZeroFault ) );
}


TEST_F( TestFlags, DeserialisationFromBaseValue0 )
{
    // 5 is 0b000'0101
    Flags<TestFaultFlagID> flagTest;
    flagTest.SetBaseValue<0>( 5 );
    ASSERT_EQ( true, flagTest.Contains( TestFaultFlagID::TwoFault ) );
    ASSERT_EQ( true, flagTest.Contains( TestFaultFlagID::ZeroFault ) );

    ASSERT_EQ( false, flagTest.Contains( TestFaultFlagID::OneFault ) );
    ASSERT_EQ( false, flagTest.Contains( TestFaultFlagID::FiveFault ) );

    ASSERT_EQ( 2, flagTest.Count() );

    // 48 is 0b0011'0000
    Flags<TestFaultFlagID> other;
    other.SetBaseValue<0>( 48 );

    // append faults with 2 more flags set.
    flagTest.Add( other );

    ASSERT_EQ( 4, flagTest.Count() );

    //test that original flags still present.
    ASSERT_EQ( true, flagTest.Contains( TestFaultFlagID::TwoFault ) );
}

TEST_F( TestFlags, DefaultConstructorIsEmpty )
{
    {
        Flags<TestFaultFlagID> flagTest;
        ASSERT_EQ( true, flagTest.IsEmpty() );
        flagTest.Add( Flags( TestFaultFlagID::TwoFault ) );
        ASSERT_EQ( false, flagTest.IsEmpty() );
    }
}

TEST_F( TestFlags, DeserialisationFromMaxValue )
{
    Flags<TestFaultFlagID> flagTest;
    flagTest.SetBaseValue<3>( 0x8000'0000 );
    ASSERT_EQ( false, flagTest.IsEmpty() );

    // should not be present as this fault is on the other list
    ASSERT_EQ( false, flagTest.Contains( TestFaultFlagID::Sixtythree ) );

    // therefore this is the MaxFault. 127 value in enum.
    ASSERT_EQ( true, flagTest.Contains( TestFaultFlagID::MaxFault ) );

    Flags<TestFaultFlagID> otherTest;
    otherTest.SetBaseValue<1>( 0x8000'0000 );
    ASSERT_EQ( true, otherTest.Contains( TestFaultFlagID::Sixtythree ) );
}

TEST_F( TestFlags, ExtendedEmptyConstructor )
{
    Flags<TestFaultFlagID> flagTest;
    ASSERT_EQ( true, flagTest.IsEmpty() );

    flagTest.Add( Flags( TestFaultFlagID::SixtyEight ) );
    ASSERT_EQ( true, flagTest.Contains( TestFaultFlagID::SixtyEight ) );
    ASSERT_EQ( true, flagTest.ContainsAny( Flags( TestFaultFlagID::SixtyEight ) ) );
    ASSERT_EQ( false, flagTest.ContainsAny( Flags( TestFaultFlagID::OneFault ) ) );

    flagTest.Add( Flags( TestFaultFlagID::TwoFault ) );
    ASSERT_EQ( true, flagTest.Contains( TestFaultFlagID::TwoFault ) );
    ASSERT_EQ( true, flagTest.ContainsAny( Flags( TestFaultFlagID::TwoFault ) ) );
    ASSERT_EQ( false, flagTest.ContainsAny( Flags( TestFaultFlagID::OneFault ) ) );

    // this would be true if the TwoFault was incorrectly added in the other group
    ASSERT_EQ( false, flagTest.ContainsAny( Flags( TestFaultFlagID::SixtySix ) ) );

    Flags<TestFaultFlagID> other( { TestFaultFlagID::TwoFault, TestFaultFlagID::OneTwentyFour, TestFaultFlagID::NinetyFive } );
    ASSERT_EQ( true, flagTest.ContainsAny( other ) );
    ASSERT_EQ( true, other.ContainsAny( flagTest ) );
}

TEST_F( TestFlags, ExtendedArrayConstructor )
{
    Flags<TestFaultFlagID> flagTest( { TestFaultFlagID::SixtyEight, TestFaultFlagID::NinetyFive } );
    ASSERT_EQ( false, flagTest.IsEmpty() );

    {
        // 34 is 0b0010'0010
        Flags<TestFaultFlagID> other;
        other.SetBaseValue<0>( 34 );
        flagTest.Add( other );
        ASSERT_EQ( true, flagTest.Contains( TestFaultFlagID::NinetyFive ) );
        ASSERT_EQ( true, flagTest.Contains( TestFaultFlagID::SixtyEight ) );
    }

    // This is true due to Add( 34 ) earlier.
    ASSERT_EQ( true, flagTest.Contains( TestFaultFlagID::OneFault ) );
    ASSERT_EQ( 4, flagTest.Count() );

    {
        Flags<TestFaultFlagID> other( { TestFaultFlagID::TwoFault, TestFaultFlagID::OneTwentyFour, TestFaultFlagID::NinetyFive } );
        // both true because of TestFaultFlagID::NinetyFive
        ASSERT_EQ( true, flagTest.ContainsAny( other ) );
        ASSERT_EQ( true, other.ContainsAny( flagTest ) );
    }
}

TEST_F( TestFlags, RepeatedSettingFlag )
{
    Flags<TestFaultFlagID> flagTest( { TestFaultFlagID::Sixtythree, TestFaultFlagID::TwoFault, TestFaultFlagID::NinetyFive } );
    ASSERT_EQ( false, flagTest.IsEmpty() );
    ASSERT_EQ( 3, flagTest.Count() );

    ASSERT_EQ( true, flagTest.Contains( TestFaultFlagID::Sixtythree ) );
    ASSERT_EQ( true, flagTest.Contains( TestFaultFlagID::NinetyFive ) );
    ASSERT_EQ( true, flagTest.Contains( TestFaultFlagID::TwoFault ) );

    // add TestFaultFlagID::TwoFault again
    flagTest.Add( Flags<TestFaultFlagID>( TestFaultFlagID::TwoFault ) );

    // add TestFaultFlagID::Sixtythree again
    flagTest.Add( Flags<TestFaultFlagID>( TestFaultFlagID::Sixtythree ) );

    // add TestFaultFlagID::NinetyFive again
    Flags<TestFaultFlagID> otherNineFive( TestFaultFlagID::NinetyFive );
    flagTest.Add( otherNineFive );

    // same number of set flags.
    ASSERT_EQ( 3, flagTest.Count() );
}

TEST_F( TestFlags, AddingZeroFlag )
{
    Flags<TestFaultFlagID> flagTest;
    ASSERT_EQ( true, flagTest.IsEmpty() );

    //Add zero Flag
    flagTest.Add( Flags<TestFaultFlagID>{} );
    ASSERT_EQ( true, flagTest.IsEmpty() );

    Flags<TestFaultFlagID> other;
    other.SetBaseValue<0>( 0 );
    other.SetBaseValue<1>( 0 );
    other.SetBaseValue<2>( 0 );
    other.SetBaseValue<3>( 0 );
    flagTest.Add( other );
    ASSERT_EQ( true, flagTest.IsEmpty() );
}

TEST_F( TestFlags, CompareTest )
{
    Flags<TestFaultFlagID> flagTest( { TestFaultFlagID::Sixtythree, TestFaultFlagID::TwoFault, TestFaultFlagID::NinetyFive } );
    Flags<TestFaultFlagID> other( { TestFaultFlagID::Sixtythree, TestFaultFlagID::TwoFault, TestFaultFlagID::NinetyFive } );

    ASSERT_EQ( true, flagTest == other );

    Flags<TestFaultFlagID> copyConstruct( other );
    ASSERT_EQ( true, copyConstruct == other );

    Flags<TestFaultFlagID> other2( { TestFaultFlagID::TwoFault, TestFaultFlagID::NinetyFive } );
    ASSERT_EQ( false, copyConstruct == other2 );
}

TEST_F( TestFlags, AssignmentTest )
{
    Flags<TestFaultFlagID> flagTest;
    Flags<TestFaultFlagID> other( { TestFaultFlagID::Sixtythree, TestFaultFlagID::TwoFault, TestFaultFlagID::NinetyFive } );

    ASSERT_EQ( true, flagTest.IsEmpty() );
    ASSERT_EQ( false, other.IsEmpty() );

    flagTest = other;
    ASSERT_EQ( false, flagTest.IsEmpty() );

    ASSERT_EQ( true, flagTest == other );
}

TEST_F( TestFlags, CompareNotEqualOperator )
{
    Flags<TestFaultFlagID> flagTest;
    Flags<TestFaultFlagID> other( { TestFaultFlagID::Sixtythree, TestFaultFlagID::TwoFault, TestFaultFlagID::NinetyFive } );
    ASSERT_EQ( true, flagTest != other );

    ASSERT_EQ( 3, other.Count());

    flagTest.Add( Flags( TestFaultFlagID::Sixtythree ) );
    flagTest.Add( Flags( TestFaultFlagID::TwoFault ) );

    ASSERT_EQ( true, flagTest != other );

    flagTest.Add( Flags( TestFaultFlagID::NinetyFive ) );
    ASSERT_EQ( false, flagTest != other );
}

TEST_F( TestFlags, AssignmentofUint )
{
    // set TestFaultFlagID::Sixtythree and TestFaultFlagID::FiveFault
    Flags<TestFaultFlagID> flag;
    flag.SetBaseValue<0>( 0x0000'0020 );
    flag.SetBaseValue<1>( 0x8000'0000 );

    Flags<TestFaultFlagID> flagTest;
    flagTest = flag;

    ASSERT_EQ( true, flagTest.Contains( TestFaultFlagID::Sixtythree ) );
    ASSERT_EQ( true, flagTest.Contains( TestFaultFlagID::FiveFault ) );

    // set All bits but TestFaultFlagID::Sixtythree and TestFaultFlagID::FiveFault
    Flags<TestFaultFlagID> flag2;
    flag2.SetBaseValue<0>( ~0xFFFF'FFDF );
    flag2.SetBaseValue<1>( ~0x7FFF'FFFF );

    Flags<TestFaultFlagID> flagTest2;
    flagTest2 = flag2;

    ASSERT_EQ( true, flagTest2.Contains( TestFaultFlagID::Sixtythree ) );
    ASSERT_EQ( true, flagTest2.Contains( TestFaultFlagID::FiveFault ) );
}

TEST_F( TestFlags, RemoveBit )
{
    // set TestFaultFlagID::Sixtythree and TestFaultFlagID::FiveFault
    Flags<TestFaultFlagID> flag;
    flag.SetBaseValue<0>( 0x0000'0020 );
    flag.SetBaseValue<1>( 0x8000'0000 );

    ASSERT_EQ( 2, flag.Count() );

    //remove TestFaultFlagID::Sixtythree
    Flags<TestFaultFlagID> flagToRemove;
    flagToRemove.SetBaseValue<1>( 0x8000'0000 );
    ASSERT_EQ( false, flagToRemove.IsEmpty() );

    flag.Remove( flagToRemove );
    ASSERT_EQ( 1, flag.Count() );
    ASSERT_EQ( false, flag.Contains( TestFaultFlagID::Sixtythree ) );
    ASSERT_EQ( true, flag.Contains( TestFaultFlagID::FiveFault ) );
}

TEST_F( TestFlags, RemoveExtendedBit )
{
    // set TestFaultFlagID::Sixtythree and TestFaultFlagID::FiveFault
    // extend flags are  TestFaultFlagID::SixtyEight, TestFaultFlagID::NinetyFive, TestFaultFlagID::OneTwentyFour
    Flags<TestFaultFlagID> flag;
    flag.SetBaseValue<0>( 0x0000'0020 );
    flag.SetBaseValue<1>( 0x8000'0000 );
    flag.SetBaseValue<2>( 0x8000'0010 );
    flag.SetBaseValue<3>( 0x1000'0000 );

    ASSERT_EQ( 5, flag.Count() );

    //remove TestFaultFlagID::SixtyEight and TestFaultFlagID::NinetyFive
    Flags<TestFaultFlagID> flagToRemove;
    flagToRemove.SetBaseValue<2>( 0x8000'0010 );
    ASSERT_EQ( false, flagToRemove.IsEmpty() );
    ASSERT_EQ( 2, flagToRemove.Count() );

    flag.Remove( flagToRemove );
    ASSERT_EQ( 3, flag.Count() );

    //check ExtendedValue() are correct after Remove
    ASSERT_EQ( false, flag.Contains( TestFaultFlagID::SixtyEight ) );
    ASSERT_EQ( false, flag.Contains( TestFaultFlagID::NinetyFive ) );
    ASSERT_EQ( true, flag.Contains( TestFaultFlagID::OneTwentyFour ) );

    // check the Value() are still present
    ASSERT_EQ( true, flag.Contains( TestFaultFlagID::Sixtythree ) );
}

TEST_F( TestFlags, Cast )
{
    constexpr Flags<TestFaultFlagID> flag( { TestFaultFlagID::FiftyFour, TestFaultFlagID::OneFault, TestFaultFlagID::OneTwentyFour } );
    // This will normally be an enum, but there's nothing stopping you casting to a plain integer,
    // as long as it can represent any Flag in the original capacity (no data will be lost if it can't, there will just be some
    // potential values that won't be accessible via Contains etc):
    using GenericFaultFlagID = uint8_t;
    static_assert( UINT8_MAX >= Flags<TestFaultFlagID>::Capacity );
    auto genericFlags = flag.Cast<GenericFaultFlagID>();

    ASSERT_TRUE( genericFlags.Contains( 1 ) );
    ASSERT_TRUE( genericFlags.Contains( 54 ) );
    ASSERT_TRUE( genericFlags.Contains( 124 ) );
    ASSERT_FALSE( genericFlags.Contains( 42 ) );

    ASSERT_EQ( genericFlags.BaseValue<0>(), flag.BaseValue<0>() );
    ASSERT_EQ( genericFlags.BaseValue<1>(), flag.BaseValue<1>() );
}

TEST_F( TestFlags, OR )
{
    constexpr Flags flagOne( { TestFaultFlagID::FiftyFour, TestFaultFlagID::TwoFault, TestFaultFlagID::OneFault, TestFaultFlagID::OneTwentyFour } );
    constexpr Flags flagTwo( { TestFaultFlagID::SixtyEight, TestFaultFlagID::TwoFault, TestFaultFlagID::ZeroFault } );
    constexpr Flags sum = flagOne | flagTwo;

    ASSERT_TRUE( sum.Contains( TestFaultFlagID::FiftyFour ) );
    ASSERT_TRUE( sum.Contains( TestFaultFlagID::OneFault ) );
    ASSERT_TRUE( sum.Contains( TestFaultFlagID::OneTwentyFour ) );
    ASSERT_TRUE( sum.Contains( TestFaultFlagID::SixtyEight ) );
    ASSERT_TRUE( sum.Contains( TestFaultFlagID::TwoFault ) );
    ASSERT_TRUE( sum.Contains( TestFaultFlagID::ZeroFault ) );
    ASSERT_FALSE( sum.Contains( TestFaultFlagID::ThirtyFive ) );

    ASSERT_EQ( 6, sum.Count() );
}

TEST_F( TestFlags, AND )
{
    constexpr Flags flagOne( { TestFaultFlagID::FiftyFour, TestFaultFlagID::TwoFault, TestFaultFlagID::OneFault, TestFaultFlagID::OneTwentyFour } );
    constexpr Flags flagTwo( { TestFaultFlagID::SixtyEight, TestFaultFlagID::TwoFault, TestFaultFlagID::ZeroFault } );
    constexpr Flags flagUnion = flagOne & flagTwo;

    ASSERT_FALSE( flagUnion.Contains( TestFaultFlagID::FiftyFour ) );
    ASSERT_FALSE( flagUnion.Contains( TestFaultFlagID::OneFault ) );
    ASSERT_FALSE( flagUnion.Contains( TestFaultFlagID::OneTwentyFour ) );
    ASSERT_FALSE( flagUnion.Contains( TestFaultFlagID::SixtyEight ) );
    ASSERT_TRUE( flagUnion.Contains( TestFaultFlagID::TwoFault ) );
    ASSERT_FALSE( flagUnion.Contains( TestFaultFlagID::ZeroFault ) );
    ASSERT_FALSE( flagUnion.Contains( TestFaultFlagID::ThirtyFive ) );

    ASSERT_EQ( 1, flagUnion.Count() );
}

TEST_F( TestFlags, XOR )
{
    constexpr Flags flagOne( { TestFaultFlagID::FiftyFour, TestFaultFlagID::TwoFault, TestFaultFlagID::OneFault, TestFaultFlagID::OneTwentyFour } );
    constexpr Flags flagTwo( { TestFaultFlagID::SixtyEight, TestFaultFlagID::TwoFault, TestFaultFlagID::ZeroFault } );
    constexpr Flags symmetricDifference = flagOne ^ flagTwo;

    ASSERT_TRUE( symmetricDifference.Contains( TestFaultFlagID::FiftyFour ) );
    ASSERT_TRUE( symmetricDifference.Contains( TestFaultFlagID::OneFault ) );
    ASSERT_TRUE( symmetricDifference.Contains( TestFaultFlagID::OneTwentyFour ) );
    ASSERT_TRUE( symmetricDifference.Contains( TestFaultFlagID::SixtyEight ) );
    ASSERT_FALSE( symmetricDifference.Contains( TestFaultFlagID::TwoFault ) );
    ASSERT_TRUE( symmetricDifference.Contains( TestFaultFlagID::ZeroFault ) );
    ASSERT_FALSE( symmetricDifference.Contains( TestFaultFlagID::ThirtyFive ) );

    ASSERT_EQ( 5, symmetricDifference.Count() );
}

TEST_F( TestFlags, NOT )
{
    constexpr Flags flagOne( { TestFaultFlagID::FiftyFour, TestFaultFlagID::TwoFault, TestFaultFlagID::OneFault, TestFaultFlagID::OneTwentyFour } );
    constexpr Flags inverse = ~flagOne;

    ASSERT_FALSE( inverse.Contains( TestFaultFlagID::FiftyFour ) );
    ASSERT_FALSE( inverse.Contains( TestFaultFlagID::OneFault ) );
    ASSERT_FALSE( inverse.Contains( TestFaultFlagID::OneTwentyFour ) );
    ASSERT_TRUE( inverse.Contains( TestFaultFlagID::SixtyEight ) );
    ASSERT_FALSE( inverse.Contains( TestFaultFlagID::TwoFault ) );
    ASSERT_TRUE( inverse.Contains( TestFaultFlagID::ZeroFault ) );
    ASSERT_TRUE( inverse.Contains( TestFaultFlagID::ThirtyFive ) );

    ASSERT_EQ( inverse.Capacity - flagOne.Count(), inverse.Count() );
}

TEST_F( TestFlags, Union )
{
    constexpr Flags flagOne( { TestFaultFlagID::FiftyFour, TestFaultFlagID::OneFault, TestFaultFlagID::OneTwentyFour } );
    constexpr Flags flagTwo( { TestFaultFlagID::SixtyEight, TestFaultFlagID::TwoFault, TestFaultFlagID::ZeroFault } );
    constexpr Flags sum = flagOne + flagTwo;

    ASSERT_TRUE( sum.Contains( TestFaultFlagID::FiftyFour ) );
    ASSERT_TRUE( sum.Contains( TestFaultFlagID::OneFault ) );
    ASSERT_TRUE( sum.Contains( TestFaultFlagID::OneTwentyFour ) );
    ASSERT_TRUE( sum.Contains( TestFaultFlagID::SixtyEight ) );
    ASSERT_TRUE( sum.Contains( TestFaultFlagID::TwoFault ) );
    ASSERT_TRUE( sum.Contains( TestFaultFlagID::ZeroFault ) );
    ASSERT_FALSE( sum.Contains( TestFaultFlagID::ThirtyFive ) );

    ASSERT_EQ( 6, sum.Count() );
}

TEST_F( TestFlags, Difference )
{
    constexpr Flags flagOne( { TestFaultFlagID::FiftyFour, TestFaultFlagID::TwoFault, TestFaultFlagID::OneFault, TestFaultFlagID::SixtyEight, TestFaultFlagID::OneTwentyFour } );
    constexpr Flags flagTwo( { TestFaultFlagID::SixtyEight, TestFaultFlagID::TwoFault, TestFaultFlagID::ZeroFault } );
    constexpr Flags sum = flagOne - flagTwo;

    ASSERT_TRUE( sum.Contains( TestFaultFlagID::FiftyFour ) );
    ASSERT_TRUE( sum.Contains( TestFaultFlagID::OneFault ) );
    ASSERT_TRUE( sum.Contains( TestFaultFlagID::OneTwentyFour ) );
    ASSERT_FALSE( sum.Contains( TestFaultFlagID::SixtyEight ) );
    ASSERT_FALSE( sum.Contains( TestFaultFlagID::TwoFault ) );
    ASSERT_FALSE( sum.Contains( TestFaultFlagID::ZeroFault ) );
    ASSERT_FALSE( sum.Contains( TestFaultFlagID::ThirtyFive ) );

    ASSERT_EQ( 3, sum.Count() );
}
