/// Test the HJDataUtilities Utilities functions
///

// Includes
#include "gtest/gtest.h"

#include "Dummies/MockTypes.h"
#include "HamRTime/Dummies/Timing/MockSystemTick.h"
#include "HJDataUtilities/Utilities.h"
#include "HJDataUtilities/Convert.h"

using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Timing;


class TestUtilities : public testing::Test
{
};


TEST_F( TestUtilities, TestIsWithinTolerance )
{
    const SignalBipolar tolerance = Convert::IntegerTo<SignalBipolar>( 5 );
    const SignalBipolar value = Convert::IntegerTo<SignalBipolar>( 20 );
    const SignalBipolar justRightLow = Convert::IntegerTo<SignalBipolar>( 15 );
    const SignalBipolar justRightHigh = Convert::IntegerTo<SignalBipolar>( 25 );
    const SignalBipolar exact = value;

    const SignalBipolar tooLow = justRightLow - 1;
    const SignalBipolar tooHigh = justRightHigh + 1;

    const SignalBipolar error = SignalBipolar::Error;
    const SignalBipolar notFitted = SignalBipolar::NotFitted;

    // Values that are Exactly different by the tolerance are counted as within tolerance
    EXPECT_EQ( true, IsWithinTolerance( value, justRightLow, tolerance ) );
    EXPECT_EQ( true, IsWithinTolerance( value, justRightHigh, tolerance ) );
    EXPECT_EQ( true, IsWithinTolerance( value, exact, tolerance ) );

    // Values that are out by just one are outside the tolerance
    EXPECT_EQ( false, IsWithinTolerance( value, tooLow, tolerance ) );
    EXPECT_EQ( false, IsWithinTolerance( value, tooHigh, tolerance ) );

    // If any value is OOR they can never be within tolerance
    EXPECT_EQ( false, IsWithinTolerance( value, error, tolerance ) );
    EXPECT_EQ( false, IsWithinTolerance( value, notFitted, tolerance ) );
    EXPECT_EQ( false, IsWithinTolerance( error, notFitted, tolerance ) );

    // Even if they are Exactly the same out of range value
    EXPECT_EQ( false, IsWithinTolerance( error, error, tolerance ) );
    EXPECT_EQ( false, IsWithinTolerance( notFitted, notFitted, tolerance ) );
}


TEST_F( TestUtilities, TestIsWithinToleranceOrEqualOutOfRange )
{
    const SignalBipolar tolerance = Convert::IntegerTo<SignalBipolar>( 5 );
    const SignalBipolar value = Convert::IntegerTo<SignalBipolar>( 20 );
    const SignalBipolar justRightLow = Convert::IntegerTo<SignalBipolar>( 15 );
    const SignalBipolar justRightHigh = Convert::IntegerTo<SignalBipolar>( 25 );
    const SignalBipolar exact = value;

    const SignalBipolar tooLow = justRightLow - 1;
    const SignalBipolar tooHigh = justRightHigh + 1;

    const SignalBipolar error = SignalBipolar::Error;
    const SignalBipolar notFitted = SignalBipolar::NotFitted;

    // Values that are Exactly different by the tolerance are counted as within tolerance
    EXPECT_EQ( true, IsWithinToleranceOrEqualOutOfRange( value, justRightLow, tolerance ) );
    EXPECT_EQ( true, IsWithinToleranceOrEqualOutOfRange( value, justRightHigh, tolerance ) );
    EXPECT_EQ( true, IsWithinToleranceOrEqualOutOfRange( value, exact, tolerance ) );

    // Values that are out by just one are outside the tolerance
    EXPECT_EQ( false, IsWithinToleranceOrEqualOutOfRange( value, tooLow, tolerance ) );
    EXPECT_EQ( false, IsWithinToleranceOrEqualOutOfRange( value, tooHigh, tolerance ) );

    // Any OOR values must match exactly
    EXPECT_EQ( false, IsWithinToleranceOrEqualOutOfRange( value, error, tolerance ) );
    EXPECT_EQ( false, IsWithinToleranceOrEqualOutOfRange( notFitted, value, tolerance ) );
    EXPECT_EQ( false, IsWithinToleranceOrEqualOutOfRange( error, notFitted, tolerance ) );
    // Exactly the same out of range values are OK
    EXPECT_EQ( true, IsWithinToleranceOrEqualOutOfRange( error, error, tolerance ) );
    EXPECT_EQ( true, IsWithinToleranceOrEqualOutOfRange( notFitted, notFitted, tolerance ) );
}

TEST_F( TestUtilities, TestAddWithClamp )
{

    // Test an in-range addition
    const auto v1 = Convert::ConstantTo<SignalBipolar>( 10 );
    const auto v2 = Convert::ConstantTo<SignalBipolar>( 20 );
    EXPECT_EQ( AddWithClamp( v1, v2 ), Convert::ConstantTo<SignalBipolar>( 30 ) );

    // Test an in-range addition with a negative value
    const auto v3 = Convert::ConstantTo<SignalBipolar>( -50 );
    EXPECT_EQ( AddWithClamp( v1, v3 ), Convert::ConstantTo<SignalBipolar>( -40 ) );

    // Test an addition that will go OOR high
    const auto v4 = Convert::ConstantTo<SignalBipolar>( 80 );
    EXPECT_EQ( AddWithClamp( v4, v4 ), SignalBipolar::Maximum );

    // Test an addition that will go OOR low
    const auto v5 = Convert::ConstantTo<SignalBipolar>( -61 );
    EXPECT_EQ( AddWithClamp( v5, v5 ), SignalBipolar::Minimum );

    // Test passing OOR inputs
    EXPECT_EQ( AddWithClamp( v1, (SignalBipolar)SignalBipolar::Error ), SignalBipolar::Error );
    EXPECT_EQ( AddWithClamp( (SignalBipolar)SignalBipolar::NotFitted, v1 ), SignalBipolar::Error );
    const auto v6 = Convert::ConstantTo<SignalBipolar>( 125 );
    EXPECT_EQ( AddWithClamp( v6, v1 ), SignalBipolar::Error );
}

TEST_F( TestUtilities, TestAddWithWrap )
{
    // Test an in-range addition
    const auto v1 = Convert::ConstantTo<ValidatedUInt8>( 10 );
    const auto v2 = Convert::ConstantTo<ValidatedUInt8>( 20 );
    EXPECT_EQ( AddWithWrap( v1, v2 ), Convert::ConstantTo<ValidatedUInt8>( 30 ) );

    // Test adding just over the wrap point
    const auto one = Convert::ConstantTo<ValidatedUInt8>( 1 );
    const auto maximum = Convert::ConstantTo<ValidatedUInt8>( 253 );
    EXPECT_EQ( AddWithWrap( maximum, one ), Convert::ConstantTo<ValidatedUInt8>( 0 ) );

    // Test an addition that will wrap high
    const auto v3 = Convert::ConstantTo<ValidatedUInt8>( 150 );
    EXPECT_EQ( AddWithWrap( v3, v3 ), Convert::ConstantTo<ValidatedUInt8>( 46 ) );

    // Test passing OOR inputs
    EXPECT_EQ( AddWithWrap( v1, (ValidatedUInt8)ValidatedUInt8::Error ), ValidatedUInt8::Error );
    EXPECT_EQ( AddWithWrap( (ValidatedUInt8)ValidatedUInt8::NotFitted, v1 ), ValidatedUInt8::Error );
}

TEST_F( TestUtilities, TestAddWithWrapBipolar )
{
    // Test an in-range addition
    const auto v1 = Convert::ConstantTo<SignalBipolar>( 10 );
    const auto v2 = Convert::ConstantTo<SignalBipolar>( 20 );
    EXPECT_EQ( AddWithWrap( v1, v2 ), Convert::ConstantTo<SignalBipolar>( 30 ) );

    // Test an in-range addition with a negative value
    const auto v3 = Convert::ConstantTo<SignalBipolar>( -50 );
    EXPECT_EQ( AddWithWrap( v1, v3 ), Convert::ConstantTo<SignalBipolar>( -40 ) );

    // Test an addition that will wrap high
    // 1 in the base type wraps to Minimum
    const auto oneBaseType = static_cast<SignalBipolar>( 1 );
    const auto maximum = Convert::ConstantTo<SignalBipolar>( 120 );
    EXPECT_EQ( AddWithWrap( maximum, oneBaseType ), Convert::ConstantTo<SignalBipolar>( -120 ) );
    // .. but 1% wraps to 1-oneBaseType% above the minimum
    const auto onePercent = Convert::ConstantTo<SignalBipolar>( 1 );
    EXPECT_EQ( AddWithWrap( maximum, onePercent ), Convert::FloatTo<SignalBipolar>( -119.005f ) );

    // Test an addition that will wrap low
    const auto minimum = Convert::ConstantTo<SignalBipolar>( -120 );
    const auto minusOneBaseType = static_cast<SignalBipolar>( -1 );
    // -1 in the base type wraps to Maximum
    EXPECT_EQ( AddWithWrap( minimum, minusOneBaseType ), Convert::ConstantTo<SignalBipolar>( 120 ) );
    // .. but -1% wraps to 1-oneBaseType% below the maximum
    const auto minusOnePercent = Convert::ConstantTo<SignalBipolar>( -1 );
    EXPECT_EQ( AddWithWrap( minimum, minusOnePercent ), Convert::FloatTo<SignalBipolar>( 119.005f ) );

    // Test passing OOR inputs
    EXPECT_EQ( AddWithWrap( v1, (SignalBipolar)SignalBipolar::Error ), SignalBipolar::Error );
    EXPECT_EQ( AddWithWrap( (SignalBipolar)SignalBipolar::NotFitted, v1 ), SignalBipolar::Error );
    const auto v6 = Convert::ConstantTo<SignalBipolar>( 125 );
    EXPECT_EQ( AddWithWrap( v6, v1 ), SignalBipolar::Error );
}


TEST_F( TestUtilities, TestAdditiveInverse )
{
    SignalBipolar testWithOOR = SignalBipolar::OutOfRangeHigh;
    EXPECT_EQ( AdditiveInverse( testWithOOR ), SignalBipolar::OutOfRangeLow );
    testWithOOR = SignalBipolar::OutOfRangeLow;
    EXPECT_EQ( AdditiveInverse( testWithOOR ), SignalBipolar::OutOfRangeHigh );
    testWithOOR = SignalBipolar::NotFitted;
    EXPECT_EQ( AdditiveInverse( testWithOOR ), SignalBipolar::NotFitted );
    testWithOOR = SignalBipolar::Error;
    EXPECT_EQ( AdditiveInverse( testWithOOR ), SignalBipolar::Error );
    testWithOOR = SignalBipolar::Maximum;
    EXPECT_EQ( AdditiveInverse( testWithOOR ), SignalBipolar::Minimum );
    testWithOOR = SignalBipolar::Minimum;
    EXPECT_EQ( AdditiveInverse( testWithOOR ), SignalBipolar::Maximum );
    testWithOOR = SignalBipolar::NominalMaximum;
    EXPECT_EQ( AdditiveInverse( testWithOOR ), SignalBipolar::NominalMinimum );
    testWithOOR = SignalBipolar::NominalMinimum;
    EXPECT_EQ( AdditiveInverse( testWithOOR ), SignalBipolar::NominalMaximum );
    testWithOOR = Convert::ConstantTo<SignalBipolar>( 0 );
    EXPECT_EQ( AdditiveInverse( testWithOOR ), Convert::ConstantTo<SignalBipolar>( 0 ) );
    testWithOOR = Convert::ConstantTo<SignalBipolar>( -50 );
    EXPECT_EQ( AdditiveInverse( testWithOOR ), Convert::ConstantTo<SignalBipolar>( 50 ) );
    testWithOOR = Convert::ConstantTo<SignalBipolar>( 50 );
    EXPECT_EQ( AdditiveInverse( testWithOOR ), Convert::ConstantTo<SignalBipolar>( -50 ) );
    // Crap values are left as crap
    testWithOOR = SignalBipolar::Maximum + 1;
    EXPECT_EQ( AdditiveInverse( testWithOOR ), SignalBipolar::Maximum + 1 );
    testWithOOR = SignalBipolar::Minimum - 1;
    EXPECT_EQ( AdditiveInverse( testWithOOR ), SignalBipolar::Minimum - 1 );

    PercentageBipolar test = PercentageBipolar::NotFitted;
    EXPECT_EQ( AdditiveInverse( test ), PercentageBipolar::NotFitted );
    test = PercentageBipolar::Error;
    EXPECT_EQ( AdditiveInverse( test ), PercentageBipolar::Error );
    test = PercentageBipolar::Maximum;
    EXPECT_EQ( AdditiveInverse( test ), PercentageBipolar::Minimum );
    test = PercentageBipolar::Minimum;
    EXPECT_EQ( AdditiveInverse( test ), PercentageBipolar::Maximum );
    test = PercentageBipolar::NominalMaximum;
    EXPECT_EQ( AdditiveInverse( test ), PercentageBipolar::NominalMinimum );
    test = PercentageBipolar::NominalMinimum;
    EXPECT_EQ( AdditiveInverse( test ), PercentageBipolar::NominalMaximum );
    test = Convert::ConstantTo<PercentageBipolar>( 0 );
    EXPECT_EQ( AdditiveInverse( test ), Convert::ConstantTo<PercentageBipolar>( 0 ) );
    test = Convert::ConstantTo<PercentageBipolar>( -50 );
    EXPECT_EQ( AdditiveInverse( test ), Convert::ConstantTo<PercentageBipolar>( 50 ) );
    test = Convert::ConstantTo<PercentageBipolar>( 50 );
    EXPECT_EQ( AdditiveInverse( test ), Convert::ConstantTo<PercentageBipolar>( -50 ) );
    // Crap values are left as crap
    test = PercentageBipolar::Maximum + 1;
    EXPECT_EQ( AdditiveInverse( test ), PercentageBipolar::Maximum + 1 );
    test = PercentageBipolar::Minimum - 1;
    EXPECT_EQ( AdditiveInverse( test ), PercentageBipolar::Minimum - 1 );

    Signal testLopsidedOOR = Signal::OutOfRangeHigh;
    EXPECT_EQ( AdditiveInverse( testLopsidedOOR ), Signal::OutOfRangeLow );
    testLopsidedOOR = Signal::OutOfRangeLow;
    EXPECT_EQ( AdditiveInverse( testLopsidedOOR ), Signal::OutOfRangeHigh );
    testLopsidedOOR = Signal::NotFitted;
    EXPECT_EQ( AdditiveInverse( testLopsidedOOR ), Signal::NotFitted );
    testLopsidedOOR = Signal::Error;
    EXPECT_EQ( AdditiveInverse( testLopsidedOOR ), Signal::Error );
    // Test the lopsidedness
    testLopsidedOOR = Signal::Maximum;
    EXPECT_EQ( AdditiveInverse( testLopsidedOOR ), Signal::OutOfRangeLow );
    testLopsidedOOR = Signal::Minimum;
    EXPECT_EQ( AdditiveInverse( testLopsidedOOR ), Convert::ConstantTo<Signal>( 20 ) );
    testLopsidedOOR = Signal::NominalMaximum;
    EXPECT_EQ( AdditiveInverse( testLopsidedOOR ), Signal::OutOfRangeLow );
    testLopsidedOOR = Signal::NominalMinimum;
    EXPECT_EQ( AdditiveInverse( testLopsidedOOR ), Convert::ConstantTo<Signal>( 0 ) );

    testLopsidedOOR = Convert::ConstantTo<Signal>( 0 );
    EXPECT_EQ( AdditiveInverse( testLopsidedOOR ), Convert::ConstantTo<Signal>( 0 ) );
    testLopsidedOOR = Convert::ConstantTo<Signal>( -5 );
    EXPECT_EQ( AdditiveInverse( testLopsidedOOR ), Convert::ConstantTo<Signal>( 5 ) );
    testLopsidedOOR = Convert::ConstantTo<Signal>( 5 );
    EXPECT_EQ( AdditiveInverse( testLopsidedOOR ), Convert::ConstantTo<Signal>( -5 ) );
    // Test with explicitly setting out-of-range
    testLopsidedOOR = Convert::IntegerTo<Signal>( -25, true );
    EXPECT_EQ( AdditiveInverse( testLopsidedOOR ), Convert::ConstantTo<Signal>( 20 ) );
    testLopsidedOOR = Convert::IntegerTo<Signal>( -25 );
    EXPECT_EQ( AdditiveInverse( testLopsidedOOR ), Signal::Error );
    // Test the lopsidedness
    testLopsidedOOR = Convert::ConstantTo<Signal>( 25 );
    EXPECT_EQ( AdditiveInverse( testLopsidedOOR ), Signal::OutOfRangeLow );
    // Crap values are left as crap
    testLopsidedOOR = Signal( Signal::Maximum + 1 );
    EXPECT_EQ( AdditiveInverse( testLopsidedOOR ), Signal::Maximum + 1 );
    testLopsidedOOR = Signal( Signal::Minimum - 1 );
    EXPECT_EQ( AdditiveInverse( testLopsidedOOR ), Signal::Minimum - 1 );

    // Test values where the BaseT is unsigned but the offset is used to "introduce" signedness:
    PercentageBipolarUsingOffset testOffset = PercentageBipolarUsingOffset::NotFitted;
    EXPECT_EQ( AdditiveInverse( testOffset ), PercentageBipolarUsingOffset::NotFitted );
    testOffset = PercentageBipolarUsingOffset::Error;
    EXPECT_EQ( AdditiveInverse( testOffset ), PercentageBipolarUsingOffset::Error );
    testOffset = PercentageBipolarUsingOffset::Maximum;
    EXPECT_EQ( AdditiveInverse( testOffset ), PercentageBipolarUsingOffset::Minimum );
    testOffset = PercentageBipolarUsingOffset::Minimum;
    EXPECT_EQ( AdditiveInverse( testOffset ), PercentageBipolarUsingOffset::Maximum );
    testOffset = PercentageBipolarUsingOffset::NominalMaximum;
    EXPECT_EQ( AdditiveInverse( testOffset ), PercentageBipolarUsingOffset::NominalMinimum );
    testOffset = PercentageBipolarUsingOffset::NominalMinimum;
    EXPECT_EQ( AdditiveInverse( testOffset ), PercentageBipolarUsingOffset::NominalMaximum );
    testOffset = Convert::ConstantTo<PercentageBipolarUsingOffset>( 0 );
    EXPECT_EQ( AdditiveInverse( testOffset ), Convert::ConstantTo<PercentageBipolarUsingOffset>( 0 ) );
    testOffset = Convert::ConstantTo<PercentageBipolarUsingOffset>( -50 );
    EXPECT_EQ( AdditiveInverse( testOffset ), Convert::ConstantTo<PercentageBipolarUsingOffset>( 50 ) );
    testOffset = Convert::ConstantTo<PercentageBipolarUsingOffset>( 50 );
    EXPECT_EQ( AdditiveInverse( testOffset ), Convert::ConstantTo<PercentageBipolarUsingOffset>( -50 ) );
    // Crap values are left as crap
    testOffset = PercentageBipolarUsingOffset::Maximum + 1;
    EXPECT_EQ( AdditiveInverse( testOffset ), PercentageBipolarUsingOffset::Maximum + 1 );
    // Cannot test Minimum - 1 as it is not representable

    SignalUsingOffset testLopsidedOffset = SignalUsingOffset::OutOfRangeHigh;
    EXPECT_EQ( AdditiveInverse( testLopsidedOffset ), SignalUsingOffset::OutOfRangeLow );
    testLopsidedOffset = SignalUsingOffset::OutOfRangeLow;
    EXPECT_EQ( AdditiveInverse( testLopsidedOffset ), SignalUsingOffset::OutOfRangeHigh );
    testLopsidedOffset = SignalUsingOffset::NotFitted;
    EXPECT_EQ( AdditiveInverse( testLopsidedOffset ), SignalUsingOffset::NotFitted );
    testLopsidedOffset = SignalUsingOffset::Error;
    EXPECT_EQ( AdditiveInverse( testLopsidedOffset ), SignalUsingOffset::Error );
    // Test the lopsidedness
    testLopsidedOffset = SignalUsingOffset::Maximum;
    EXPECT_EQ( AdditiveInverse( testLopsidedOffset ), SignalUsingOffset::OutOfRangeLow );
    testLopsidedOffset = SignalUsingOffset::Minimum;
    EXPECT_EQ( AdditiveInverse( testLopsidedOffset ), Convert::ConstantTo<SignalUsingOffset>( 20 ) );
    testLopsidedOffset = SignalUsingOffset::NominalMaximum;
    EXPECT_EQ( AdditiveInverse( testLopsidedOffset ), SignalUsingOffset::OutOfRangeLow );
    testLopsidedOffset = SignalUsingOffset::NominalMinimum;
    EXPECT_EQ( AdditiveInverse( testLopsidedOffset ), Convert::ConstantTo<SignalUsingOffset>( 0 ) );

    testLopsidedOffset = Convert::ConstantTo<SignalUsingOffset>( 0 );
    EXPECT_EQ( AdditiveInverse( testLopsidedOffset ), Convert::ConstantTo<SignalUsingOffset>( 0 ) );
    testLopsidedOffset = Convert::ConstantTo<SignalUsingOffset>( -5 );
    EXPECT_EQ( AdditiveInverse( testLopsidedOffset ), Convert::ConstantTo<SignalUsingOffset>( 5 ) );
    testLopsidedOffset = Convert::ConstantTo<SignalUsingOffset>( 5 );
    EXPECT_EQ( AdditiveInverse( testLopsidedOffset ), Convert::ConstantTo<SignalUsingOffset>( -5 ) );
    // Test with explicitly setting out-of-range
    testLopsidedOffset = Convert::IntegerTo<SignalUsingOffset>( -25, true );
    EXPECT_EQ( AdditiveInverse( testLopsidedOffset ), Convert::ConstantTo<SignalUsingOffset>( 20 ) );
    testLopsidedOffset = Convert::IntegerTo<SignalUsingOffset>( -25 );
    EXPECT_EQ( AdditiveInverse( testLopsidedOffset ), SignalUsingOffset::Error );
    // Test the lopsidedness
    testLopsidedOffset = Convert::ConstantTo<SignalUsingOffset>( 25 );
    EXPECT_EQ( AdditiveInverse( testLopsidedOffset ), SignalUsingOffset::OutOfRangeLow );
    // Crap values are left as crap
    testLopsidedOffset = SignalUsingOffset( SignalUsingOffset::Maximum + 1 );
    EXPECT_EQ( AdditiveInverse( testLopsidedOffset ), SignalUsingOffset::Maximum + 1 );
    // Cannot test Minimum - 1 as it is not representable
}

TEST_F( TestUtilities, TestRampableHamJetTypeBipolar )
{
    RampableHamJetType<SignalBipolar> ramp;
    // 4000 Ticks
    ramp.SetMaxRampTime( 4000 );

    const auto low = SignalBipolar::FromConstant( -50 );
    const auto high = SignalBipolar::FromConstant( 50 );

    EXPECT_EQ( ramp.Value().BaseValue(), SignalBipolar::Values::Error );
    EXPECT_EQ( ramp.Update( SignalBipolar::Minimum, SignalBipolar::Values::Error, true ), SignalBipolar::Values::Error );

    // Ramp UP
    auto value = ramp.Update( low, high, true );
    EXPECT_EQ( value, low );
    EXPECT_FALSE( ramp.IsRamping() );
    EXPECT_EQ( ramp.Value(), low );
    EXPECT_TRUE( ramp.IsRamping() );

    // Should take 2000 Ticks (1/2 span) - divide into quarters
    MockSystemTick::Wait( 500 );
    EXPECT_EQ( ramp.Update( value, high, true ), SignalBipolar::FromConstant( -25 ) );
    MockSystemTick::Wait( 500 );
    EXPECT_EQ( ramp.Update( value, high, true ), SignalBipolar::FromConstant( 0 ) );
    MockSystemTick::Wait( 500 );
    EXPECT_EQ( ramp.Update( value, high, true ), SignalBipolar::FromConstant( 25 ) );
    MockSystemTick::Wait( 500 );
    EXPECT_EQ( value = ramp.Update( value, high, true ), high );
    EXPECT_TRUE( ramp.IsRamping() );
    EXPECT_EQ( value = ramp.Update( value, high, false ), high );
    EXPECT_FALSE( ramp.IsRamping() );

    // Ramp DOWN
    value = ramp.Update( value, low, true );
    EXPECT_EQ( value, high );
    EXPECT_FALSE( ramp.IsRamping() );

    // Should take 2000 Ticks (1/2 span) - divide into quarters
    MockSystemTick::Wait( 500 );
    EXPECT_EQ( ramp.Update( value, low, true ), SignalBipolar::FromConstant( 25 ) );
    EXPECT_TRUE( ramp.IsRamping() );
    MockSystemTick::Wait( 500 );
    EXPECT_EQ( ramp.Update( value, low, true ), SignalBipolar::FromConstant( 0 ) );
    MockSystemTick::Wait( 500 );
    EXPECT_EQ( ramp.Update( value, low, true ), SignalBipolar::FromConstant( -25 ) );
    MockSystemTick::Wait( 500 );
    EXPECT_EQ( value = ramp.Update( value, low, true ), low );
    EXPECT_TRUE( ramp.IsRamping() );
    EXPECT_EQ( value = ramp.Update( value, low, false ), low );
    EXPECT_FALSE( ramp.IsRamping() );
}

TEST_F( TestUtilities, TestRampableHamJetTypeUnipolar )
{
    RampableHamJetType<PercentageLowShort> ramp;
    // 10000 Ticks
    ramp.SetMaxRampTime( 10000 );

    const auto low = PercentageLowShort::FromConstant( 0 );
    const auto high = PercentageLowShort::FromConstant( 20 );

    EXPECT_EQ( ramp.Value().BaseValue(), PercentageLowShort::Values::Error );
    EXPECT_EQ( ramp.Update( PercentageLowShort::Minimum, PercentageLowShort::Values::Error, true ), PercentageLowShort::Values::Error );

    // Ramp UP
    PercentageLowShort value = ramp.Update( low, high, true );
    EXPECT_EQ( value, low );
    EXPECT_FALSE( ramp.IsRamping() );
    EXPECT_EQ( ramp.Value(), low );
    EXPECT_TRUE( ramp.IsRamping() );

    // Should take 8000 Ticks (4/5 span) - divide into quarters
    MockSystemTick::Wait( 2000 );
    EXPECT_EQ( ramp.Update( value, high, true ), PercentageLowShort::FromConstant( 5 ) );
    MockSystemTick::Wait( 2000 );
    EXPECT_EQ( ramp.Update( value, high, true ), PercentageLowShort::FromConstant( 10 ) );
    MockSystemTick::Wait( 2000 );
    EXPECT_EQ( ramp.Update( value, high, true ), PercentageLowShort::FromConstant( 15 ) );
    MockSystemTick::Wait( 2000 );
    EXPECT_EQ( value = ramp.Update( value, high, true ), high );
    EXPECT_TRUE( ramp.IsRamping() );
    EXPECT_EQ( value = ramp.Update( value, high, false ), high );
    EXPECT_FALSE( ramp.IsRamping() );

    // Ramp DOWN
    value = ramp.Update( value, low, true );
    EXPECT_EQ( value, high );
    EXPECT_FALSE( ramp.IsRamping() );

    // Should take 8000 Ticks (4/5 span) - divide into quarters
    MockSystemTick::Wait( 2000 );
    EXPECT_EQ( ramp.Update( value, low, true ), PercentageLowShort::FromConstant( 15 ) );
    EXPECT_TRUE( ramp.IsRamping() );
    MockSystemTick::Wait( 2000 );
    EXPECT_EQ( ramp.Update( value, low, true ), PercentageLowShort::FromConstant( 10 ) );
    MockSystemTick::Wait( 2000 );
    EXPECT_EQ( ramp.Update( value, low, true ), PercentageLowShort::FromConstant( 5 ) );
    MockSystemTick::Wait( 2000 );
    EXPECT_EQ(  value = ramp.Update( value, low, true ), low );
    EXPECT_TRUE( ramp.IsRamping() );
    EXPECT_EQ( value = ramp.Update( value, low, false ), low );
    EXPECT_FALSE( ramp.IsRamping() );
}

TEST_F( TestUtilities, TestAlwaysPositiveNegative )
{
    Signal input = Signal::Values::NotFitted;
    // Not Fitted is preserved...
    EXPECT_EQ( AlwaysPositive( input ), Signal::Values::NotFitted );
    EXPECT_EQ( AlwaysNegative( input ), Signal::Values::NotFitted );

    // Error is error...
    input = Signal::Values::Error;
    EXPECT_EQ( AlwaysPositive( input ), Signal::Values::Error );
    EXPECT_EQ( AlwaysNegative( input ), Signal::Values::Error );

    // Out-Of-Range is returned un-changed...
    input = Signal::FromConstant( 125 );
    EXPECT_EQ( AlwaysPositive( input ), Signal::FromConstant( 125 ) );
    EXPECT_EQ( AlwaysNegative( input ), Signal::FromConstant( 125 ) );

    input = Signal::FromConstant( -30 );
    EXPECT_EQ( AlwaysPositive( input ), Signal::FromConstant( -30 ) );
    EXPECT_EQ( AlwaysNegative( input ), Signal::FromConstant( -30 ) );

    // Zero is zero...
    input = Signal::FromConstant( 0 );
    EXPECT_EQ( AlwaysPositive( input ), Signal::FromConstant( 0 ) );
    EXPECT_EQ( AlwaysNegative( input ), Signal::FromConstant( 0 ) );

    // Good is good...
    input = Signal::FromConstant( 20 );
    EXPECT_EQ( AlwaysPositive( input ), Signal::FromConstant( 20 ) );
    EXPECT_EQ( AlwaysNegative( input ), Signal::FromConstant( -20 ) );

    input = Signal::FromConstant( -15 );
    EXPECT_EQ( AlwaysPositive( input ), Signal::FromConstant( 15 ) );
    EXPECT_EQ( AlwaysNegative( input ), Signal::FromConstant( -15 ) );

    // Good is good in one direction, but can be bad in the other...
    input = Signal::FromConstant( 50 );
    EXPECT_EQ( AlwaysPositive( input ), Signal::FromConstant( 50 ) );
    EXPECT_EQ( AlwaysNegative( input ), Signal::Values::Error );
}
