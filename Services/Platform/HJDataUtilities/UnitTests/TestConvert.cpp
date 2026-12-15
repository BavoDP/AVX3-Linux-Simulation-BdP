/// Test the HJDataUtilities Convert functions
///

// Includes
#include "gtest/gtest.h"

#include "Dummies/MockTypes.h"
#include "HJDataUtilities/Convert.h"


using namespace HamJet::Data::Utilities;

class TestConvert : public testing::Test
{
};


TEST_F( TestConvert, TestToIntegerUnipolar )
{
    // Min/Max
    int32_t percent = Convert::ToInteger<int32_t, PercentageUnipolar>( PercentageUnipolar::Minimum );
    EXPECT_EQ( 0, percent );
    percent = Convert::ToInteger<int32_t, PercentageUnipolar>( PercentageUnipolar::Maximum );
    EXPECT_EQ( 100, percent );

    // Half
    percent = Convert::ToInteger<int32_t>( PercentageUnipolar{ 10000 } );
    EXPECT_EQ( 50, percent );

    // Rounding
    percent = Convert::ToInteger<int32_t>( PercentageUnipolar{ 10 } );
    EXPECT_EQ( 0, percent );
    percent = Convert::ToInteger<int32_t>( PercentageUnipolar{ 99 } );
    EXPECT_EQ( 0, percent );
    percent = Convert::ToInteger<int32_t>( PercentageUnipolar{ 100 } );
    EXPECT_EQ( 1, percent );
    percent = Convert::ToInteger<int32_t>( PercentageUnipolar{ 200 } );
    EXPECT_EQ( 1, percent );
}

TEST_F( TestConvert, TestToIntegerBipolar )
{
    // Min/Max
    int32_t percent = Convert::ToInteger<int32_t, PercentageBipolar>( PercentageBipolar::Minimum );
    EXPECT_EQ( -100, percent );
    percent = Convert::ToInteger<int32_t, PercentageBipolar>( PercentageBipolar::Maximum );
    EXPECT_EQ( 100, percent );

    // Half
    percent = Convert::ToInteger<int32_t, PercentageBipolar>( 10000 );
    EXPECT_EQ( 50, percent );
    percent = Convert::ToInteger<int32_t, PercentageBipolar>( -10000 );
    EXPECT_EQ( -50, percent );

    // Rounding +ve
    percent = Convert::ToInteger<int32_t, PercentageBipolar>( 10 );
    EXPECT_EQ( 0, percent );
    percent = Convert::ToInteger<int32_t, PercentageBipolar>( 99 );
    EXPECT_EQ( 0, percent );
    percent = Convert::ToInteger<int32_t, PercentageBipolar>( 100 );
    EXPECT_EQ( 1, percent );
    percent = Convert::ToInteger<int32_t, PercentageBipolar>( 200 );
    EXPECT_EQ( 1, percent );

    // Rounding -ve
    percent = Convert::ToInteger<int32_t, PercentageBipolar>( -10 );
    EXPECT_EQ( 0, percent );
    percent = Convert::ToInteger<int32_t, PercentageBipolar>( -99 );
    EXPECT_EQ( 0, percent );
    percent = Convert::ToInteger<int32_t, PercentageBipolar>( -100 );
    EXPECT_EQ( -1, percent );
    percent = Convert::ToInteger<int32_t, PercentageBipolar>( -200 );
    EXPECT_EQ( -1, percent );
}

TEST_F( TestConvert, TestToIntegerBipolarOversaturation )
{
    // Min/Max
    int32_t percent = Convert::ToInteger<int32_t, SignalBipolar>( SignalBipolar::Minimum );
    EXPECT_EQ( -120, percent );
    percent = Convert::ToInteger<int32_t, SignalBipolar>( SignalBipolar::Maximum );
    EXPECT_EQ( 120, percent );

    // Nominal Min/Max
    percent = Convert::ToInteger<int32_t, SignalBipolar>( -20000 );
    EXPECT_EQ( -100, percent );
    percent = Convert::ToInteger<int32_t, SignalBipolar>( 20000 );
    EXPECT_EQ( 100, percent );
}

TEST_F( TestConvert, TestToIntegerOutOfRange )
{
    int32_t percent = Convert::ToInteger<int32_t, SignalBipolar>( SignalBipolar::Error );
    EXPECT_EQ( 0, percent );
    percent = Convert::ToInteger<int32_t, SignalBipolar>( SignalBipolar::OutOfRange );
    EXPECT_EQ( 0, percent );
    percent = Convert::ToInteger<int32_t, SignalBipolar>( -20010 );
    EXPECT_EQ( -100, percent );
    percent = Convert::ToInteger<int32_t, SignalBipolar>( 20010 );
    EXPECT_EQ( 100, percent );
}

TEST_F( TestConvert, TestToIntegerWithScale )
{
    int64_t milliposition = Convert::ToInteger<int64_t, Position>( Position::NominalMinimum, 1000 );
    EXPECT_EQ( 0, milliposition );
    milliposition = Convert::ToInteger<int64_t, Position>( Position::NominalMaximum, 1000 );
    EXPECT_EQ( 1000, milliposition );

    int64_t deciposition = Convert::ToInteger<int64_t, Position>( Position::Minimum, 10 );
    EXPECT_EQ( -2, deciposition );
    deciposition = Convert::ToInteger<int64_t, Position>( Position::Maximum, 10 );
    EXPECT_EQ( 12, deciposition );
}

TEST_F( TestConvert, TestIntegerToUnipolar )
{
    PercentageUnipolar percent = Convert::IntegerTo<PercentageUnipolar>( 100 );
    EXPECT_EQ( PercentageUnipolar::Maximum, percent );
    percent = Convert::IntegerTo<PercentageUnipolar>( 0 );
    EXPECT_EQ( PercentageUnipolar::Minimum, percent );

    percent = Convert::IntegerTo<PercentageUnipolar>( 120 );
    EXPECT_EQ( PercentageUnipolar::Error, percent );

    percent = Convert::IntegerTo<PercentageUnipolar>( -100 );
    EXPECT_EQ( PercentageUnipolar::Error, percent );
}

TEST_F( TestConvert, TestIntegerToBipolar )
{
    PercentageBipolar percent = Convert::IntegerTo<PercentageBipolar>( 100 );
    EXPECT_EQ( PercentageBipolar::Maximum, percent );
    percent = Convert::IntegerTo<PercentageBipolar>( -100 );
    EXPECT_EQ( PercentageBipolar::Minimum, percent );

    percent = Convert::IntegerTo<PercentageBipolar>( -120 );
    EXPECT_EQ( PercentageUnipolar::Error, percent );

    percent = Convert::IntegerTo<PercentageBipolar>( 120 );
    EXPECT_EQ( PercentageUnipolar::Error, percent );
}

TEST_F( TestConvert, TestFractionToUnipolar )
{
    PercentageUnipolar percent = Convert::FractionTo<PercentageUnipolar>( 100, 2 );
    EXPECT_EQ( PercentageUnipolar::Maximum / 2, percent );

    percent = Convert::FractionTo<PercentageUnipolar>( 1, 200 );
    EXPECT_EQ( PercentageUnipolar::Scale / 200, percent );

    percent = Convert::FractionTo<PercentageUnipolar>( 50, 3 );
    EXPECT_EQ( PercentageUnipolar::Maximum / 6, percent );

    percent = Convert::FractionTo<PercentageUnipolar>( 120, 1 );
    EXPECT_EQ( PercentageUnipolar::Error, percent );

    percent = Convert::FractionTo<PercentageUnipolar>( 100, -1 );
    EXPECT_EQ( PercentageUnipolar::Error, percent );

    percent = Convert::FractionTo<PercentageUnipolar>( 100, 0 );
    EXPECT_EQ( PercentageUnipolar::Error, percent );
}

TEST_F( TestConvert, TestFractionToAnotherTypeUnipolar )
{
    Ratio ratio = Convert::FractionTo<Ratio>( 5, 10 );
    // Converting Ratio (0.0 - 1.0) to Percent (0.0 - 100.0) means * 100
    PercentageUnipolar percent = Convert::FractionTo<PercentageUnipolar>( ratio.BaseValue() * 100LL, Ratio::NominalMaximum );
    EXPECT_EQ( PercentageUnipolar::NominalMaximum / 2, percent );

    ratio = Convert::FractionTo<Ratio>( 1, 100 );
    percent = Convert::FractionTo<PercentageUnipolar>( ratio.BaseValue() * 100LL, Ratio::NominalMaximum );
    EXPECT_EQ( PercentageUnipolar::NominalMaximum / 100, percent );

    ratio = Convert::FractionTo<Ratio>( 1, 1 );
    percent = Convert::FractionTo<PercentageUnipolar>( ratio.BaseValue() * 100LL, Ratio::NominalMaximum );
    EXPECT_EQ( PercentageUnipolar::NominalMaximum, percent );

    ratio = Convert::FractionTo<Ratio>( 2, 1 );
    percent = Convert::FractionTo<PercentageUnipolar>( ratio.BaseValue() * 100LL, Ratio::NominalMaximum );
    EXPECT_EQ( PercentageUnipolar::Error, percent );


    percent = Convert::IntegerTo<PercentageUnipolar>( 50 );
    ratio = Convert::FractionTo<Ratio>( percent, PercentageUnipolar::NominalMaximum );
    EXPECT_EQ( Ratio::NominalMaximum / 2, ratio );

    percent = Convert::FloatTo<PercentageUnipolar>( 0.5 );
    ratio = Convert::FractionTo<Ratio>( percent, PercentageUnipolar::NominalMaximum );
    EXPECT_EQ( Ratio::NominalMaximum * 5 / 1000, ratio );

    percent = Convert::FloatTo<PercentageUnipolar>( 99.5 );
    ratio = Convert::FractionTo<Ratio>( percent, PercentageUnipolar::NominalMaximum );
    EXPECT_EQ( Ratio::NominalMaximum * 995 / 1000, ratio );

    percent = Convert::IntegerTo<PercentageUnipolar>( 200 );
    ratio = Convert::FractionTo<Ratio>( percent, PercentageUnipolar::NominalMaximum );
    EXPECT_EQ( Ratio::Error, ratio );
}

TEST_F( TestConvert, TestFractionToBipolar )
{
    PercentageBipolar percent = Convert::FractionTo<PercentageBipolar>( 100, 2 );
    EXPECT_EQ( PercentageBipolar::Maximum / 2, percent );
    percent = Convert::FractionTo<PercentageBipolar>( -100, 2 );
    EXPECT_EQ( PercentageBipolar::Minimum / 2, percent );
    percent = Convert::FractionTo<PercentageBipolar>( 100, -2 );
    EXPECT_EQ( PercentageBipolar::Minimum / 2, percent );

    percent = Convert::FractionTo<PercentageBipolar>( -120, 1 );
    EXPECT_EQ( PercentageUnipolar::Error, percent );

    percent = Convert::FractionTo<PercentageBipolar>( 120, 1 );
    EXPECT_EQ( PercentageUnipolar::Error, percent );

    percent = Convert::FractionTo<PercentageBipolar>( 120, 0 );
    EXPECT_EQ( PercentageUnipolar::Error, percent );
}

TEST_F( TestConvert, TestToFloatUnipolar )
{
    // Min/Max
    float percent = Convert::ToFloat<PercentageUnipolar>( PercentageUnipolar::Minimum );
    EXPECT_EQ( 0.0f, percent );
    percent = Convert::ToFloat<PercentageUnipolar>( PercentageUnipolar::Maximum );
    EXPECT_EQ( 100.0f, percent );

    // Half
    percent = Convert::ToFloat( PercentageUnipolar{ 10000 } );
    EXPECT_EQ( 50.0f, percent );

    // Small numbers
    percent = Convert::ToFloat( PercentageUnipolar{ 10 } );
    EXPECT_EQ( 0.05f, percent );
    percent = Convert::ToFloat( PercentageUnipolar{ 99 } );
    EXPECT_EQ( 0.495f, percent );
    percent = Convert::ToFloat( PercentageUnipolar{ 100 } );
    EXPECT_EQ( 0.5f, percent );
    percent = Convert::ToFloat( PercentageUnipolar{ 200 } );
    EXPECT_EQ( 1.0f, percent );
}

TEST_F( TestConvert, TestToFloatBipolar )
{
    // Min/Max
    float percent = Convert::ToFloat<PercentageBipolar>( PercentageBipolar::Minimum );
    EXPECT_EQ( -100.0f, percent );
    percent = Convert::ToFloat<PercentageBipolar>( PercentageBipolar::Maximum );
    EXPECT_EQ( 100.0f, percent );

    // Half
    percent = Convert::ToFloat<PercentageBipolar>( 10000 );
    EXPECT_EQ( 50.0f, percent );
    percent = Convert::ToFloat<PercentageBipolar>( -10000 );
    EXPECT_EQ( -50.0f, percent );

    // Small +ve numbers
    percent = Convert::ToFloat<PercentageBipolar>( 10 );
    EXPECT_EQ( 0.05f, percent );
    percent = Convert::ToFloat<PercentageBipolar>( 99 );
    EXPECT_EQ( 0.495f, percent );
    percent = Convert::ToFloat<PercentageBipolar>( 100 );
    EXPECT_EQ( 0.5f, percent );
    percent = Convert::ToFloat<PercentageBipolar>( 200 );
    EXPECT_EQ( 1.0f, percent );

    // Small -ve numbers
    percent = Convert::ToFloat<PercentageBipolar>( -10 );
    EXPECT_EQ( -0.05f, percent );
    percent = Convert::ToFloat<PercentageBipolar>( -99 );
    EXPECT_EQ( -0.495f, percent );
    percent = Convert::ToFloat<PercentageBipolar>( -100 );
    EXPECT_EQ( -0.5f, percent );
    percent = Convert::ToFloat<PercentageBipolar>( -200 );
    EXPECT_EQ( -1.0f, percent );
}

TEST_F( TestConvert, TestFloatToUnipolar )
{
    PercentageUnipolar percent = Convert::FloatTo<PercentageUnipolar>( 100.0f );
    EXPECT_EQ( PercentageUnipolar::Maximum, percent );
    percent = Convert::FloatTo<PercentageUnipolar>( 0.0f);
    EXPECT_EQ( PercentageUnipolar::Minimum, percent );

    percent = Convert::FloatTo<PercentageUnipolar>( 120.0f );
    EXPECT_EQ( PercentageUnipolar::Error, percent );

    percent = Convert::FloatTo<PercentageUnipolar>( -100.0f );
    EXPECT_EQ( PercentageUnipolar::Error, percent );
}
TEST_F( TestConvert, TestFloatToBipolar )
{
    PercentageBipolar percent = Convert::FloatTo<PercentageBipolar>( 100.0f );
    EXPECT_EQ( PercentageBipolar::Maximum, percent );
    percent = Convert::FloatTo<PercentageBipolar>( -100.0f );
    EXPECT_EQ( PercentageBipolar::Minimum, percent );

    percent = Convert::FloatTo<PercentageBipolar>( -120.0f );
    EXPECT_EQ( PercentageUnipolar::Error, percent );

    percent = Convert::FloatTo<PercentageBipolar>( 120.0f );
    EXPECT_EQ( PercentageUnipolar::Error, percent );
}

TEST_F( TestConvert, TestTypeToUnipolar )
{
    PercentageUnipolar percent = Convert::TypeTo<PercentageUnipolar, Signal>( Signal::Maximum );
    EXPECT_EQ( PercentageUnipolar::Maximum, percent );
    percent = Convert::TypeTo<PercentageUnipolar, Signal>( Signal::Minimum );
    EXPECT_EQ( PercentageUnipolar::Minimum, percent );

    percent = Convert::TypeTo<PercentageUnipolar>( Signal{ 10000 } );
    EXPECT_EQ( 10000, percent );
}

TEST_F( TestConvert, TestTypeToBipolar )
{
    PercentageBipolar percent = Convert::TypeTo<PercentageBipolar, SignalBipolar>( SignalBipolar::Maximum );
    EXPECT_EQ( PercentageBipolar::Maximum, percent );
    percent = Convert::TypeTo<PercentageBipolar, SignalBipolar>( SignalBipolar::Minimum );
    EXPECT_EQ( PercentageBipolar::Minimum, percent );

    percent = Convert::TypeTo<PercentageBipolar, SignalBipolar>( 10000 );
    EXPECT_EQ( 10000, percent );
}

TEST_F( TestConvert, TestTypeToPercentageLowShort )
{
    PercentageLowShort percent = Convert::TypeTo<PercentageLowShort, Signal>( Signal::Maximum );
    EXPECT_EQ( PercentageLowShort::Maximum, percent );
    percent = Convert::TypeTo<PercentageLowShort, Signal>( Signal::Minimum );
    EXPECT_EQ( PercentageLowShort::Minimum, percent );

    percent = Convert::TypeTo<PercentageLowShort>( Signal{ 10000 } );
    EXPECT_EQ( PercentageLowShort::Maximum, percent );

    percent = Convert::TypeTo<PercentageLowShort>( Signal{ 2000 } );
    EXPECT_EQ( 100, percent );

    // 3.33 % => 3.3
    percent = Convert::TypeTo<PercentageLowShort>( Signal{ 666 } );
    EXPECT_EQ( 33, percent );
    // 6.66 % => 6.7
    percent = Convert::TypeTo<PercentageLowShort>( Signal{ 1332 } );
    EXPECT_EQ( 67, percent );
    // 30.0 % => Maximum
    percent = Convert::TypeTo<PercentageLowShort>( Signal{ 6000 } );
    EXPECT_EQ( PercentageLowShort::Maximum, percent );
    // 30.0 % => Error
    percent = Convert::TypeTo<PercentageLowShort>( Signal{ 6000 }, false );
    EXPECT_EQ( PercentageLowShort::Error, percent );
}

TEST_F( TestConvert, TestTypeToRounding )
{
    TemperatureBipolar temp = TemperatureBipolar::FromConstant( 123.4 );
    TemperatureBipolarShortish roundedTemp = Convert::TypeTo<TemperatureBipolarShortish>( temp );
    EXPECT_EQ( 123, roundedTemp );

    temp = TemperatureBipolar::FromConstant( 123.5 );
    roundedTemp = Convert::TypeTo<TemperatureBipolarShortish>( temp );
    EXPECT_EQ( 124, roundedTemp );

    temp = TemperatureBipolar::FromConstant( -32.1 );
    roundedTemp = Convert::TypeTo<TemperatureBipolarShortish>( temp );
    EXPECT_EQ( -32, roundedTemp );

    temp = TemperatureBipolar::FromConstant( -32.5 );
    roundedTemp = Convert::TypeTo<TemperatureBipolarShortish>( temp );
    EXPECT_EQ( -33, roundedTemp );

    VoltageBipolarNoError roundedVolts;
    VoltageBipolar volts = VoltageBipolar::FromConstant( 12.444 );
    EXPECT_TRUE( Convert::TypeTo<VoltageBipolarNoError>( volts, roundedVolts ) );
    EXPECT_EQ( 1244, roundedVolts );

    volts = VoltageBipolar::FromConstant( 12.449 );
    EXPECT_TRUE( Convert::TypeTo<VoltageBipolarNoError>( volts, roundedVolts ) );
    EXPECT_EQ( 1245, roundedVolts );

    volts = VoltageBipolar::FromConstant( 23 );
    EXPECT_TRUE( Convert::TypeTo<VoltageBipolarNoError>( volts, roundedVolts ) );
    EXPECT_EQ( VoltageBipolarNoError::Maximum, roundedVolts );

    roundedVolts = 4321;
    EXPECT_FALSE( Convert::TypeTo<VoltageBipolarNoError>( volts, roundedVolts, false ) );
    EXPECT_EQ( 4321, roundedVolts );
}

TEST_F( TestConvert, TestTypeToSignal )
{
    Signal signal{ (Signal::BaseT)( Convert::TypeTo<Signal>( Position{ Position::Maximum } ) * 100 ) };
    EXPECT_EQ( Signal::Maximum, signal );
    signal = Signal{ (Signal::BaseT)( Convert::TypeTo<Signal, Position>( Position::Minimum ) * 100 ) };
    EXPECT_EQ( Signal::Minimum, signal );

    signal = Signal{ (Signal::BaseT)( Convert::TypeTo<Signal, Position>( 60000 ) * 100 ) };
    EXPECT_EQ( Signal::Maximum, signal );

    signal = Signal{ (Signal::BaseT)( Convert::TypeTo<Signal, Position>( 50000 ) * 100 ) };
    EXPECT_EQ( 100 * Signal::Scale, signal );
}

TEST_F( TestConvert, TestTypeToPosition )
{
    Position position = Convert::TypeTo<Position>( Signal{ Signal::Maximum / 100 } );
    EXPECT_EQ( Position::Maximum, position );
    position = Convert::TypeTo<Position>( Signal{ Position::Minimum / 100 } );
    EXPECT_EQ( Position::Minimum, position );

    // 1.2f * Signal::Scale = 240
    position = Convert::TypeTo<Position>( Signal{ 240 } );
    EXPECT_EQ( Position::Maximum, position );

    position = Convert::TypeTo<Position>( Signal{ 1 * Signal::Scale }  );
    EXPECT_EQ( 1 * Position::Scale, position );
}

TEST_F( TestConvert, TestConstantToSignal )
{
    Signal signal = Convert::ConstantTo<Signal>( 120 );
    EXPECT_EQ( Signal::Maximum, signal );
    signal = Convert::ConstantTo<Signal>( -20 );
    EXPECT_EQ( Signal::Minimum, signal );
}

TEST_F( TestConvert, TestConstantToConstexprSignal )
{
    constexpr Signal signal = Convert::ConstantTo<Signal>( 120 );
    static_assert( signal == Signal::Maximum, "TestConstantToConstexprSignal failed" );
    constexpr Signal signal2 = Convert::ConstantTo<Signal>( -20 );
    static_assert( signal2 == Signal::Minimum, "TestConstantToConstexprSignal failed" );
}

TEST_F( TestConvert, TestConstantToConstexprDisanceLowerBipolarOffset )
{
    {
        constexpr DistanceLowerBipolarOffset value = Convert::ConstantTo<DistanceLowerBipolarOffset>( 3000.0 );
        static_assert( value == DistanceLowerBipolarOffset::Maximum, "TestConstantToConstexprDisanceLowerBipolarOffset failed" );
    }
    {
        constexpr DistanceLowerBipolarOffset value = Convert::ConstantTo<DistanceLowerBipolarOffset>( -3000.0 );
        static_assert( value == DistanceLowerBipolarOffset::Minimum, "TestConstantToConstexprDisanceLowerBipolarOffset failed" );
    }
}

TEST_F( TestConvert, TestToStringDecimalPlacesRounding )
{
    SignalBipolar signal = Convert::DoubleTo<SignalBipolar>( -0.1 );
    char textBuffer[10];
    Convert::ToString( signal, textBuffer, 10, 0 );
    EXPECT_STREQ( textBuffer, "0%" );
    EXPECT_STRNE( textBuffer, "-0%" );

    signal = Convert::DoubleTo<SignalBipolar>( -0.6 );
    Convert::ToString( signal, textBuffer, 10, 0 );
    EXPECT_STREQ( textBuffer, "-1%" );

    signal = Convert::DoubleTo<SignalBipolar>( -0.666 );
    Convert::ToString( signal, textBuffer, 10, 2 );
    EXPECT_STREQ( textBuffer, "-0.67%" );
}

TEST_F( TestConvert, TestToStringDeviance )
{
    PercentageUnipolar value = Convert::IntegerTo<PercentageUnipolar>( 10 );
    PercentageUnipolar tolerance = Convert::IntegerTo<PercentageUnipolar>( 10 );

    // Regular
    char textBuffer0[24];
    Convert::ToString( value, tolerance, textBuffer0, sizeof(textBuffer0), 2, 0, Convert::UnitsInclusion::Include );
    EXPECT_STREQ( textBuffer0, reinterpret_cast<const char*>(u8"10.00% \u00B1 10%") );

    // Non-ASCII output
    TemperatureBipolar devianceTemperature = Convert::IntegerTo<TemperatureBipolar>( 10 );
    value = Convert::IntegerTo<PercentageUnipolar>( 42 );
    char textBuffer1[24];
    Convert::ToString( value, devianceTemperature, textBuffer1, sizeof( textBuffer1 ), 0, 0, Convert::UnitsInclusion::Include );
    EXPECT_STREQ( textBuffer1, reinterpret_cast<const char*>(u8"42% \u00B1 10\u00B0C") );

    // Including ASCII
    TemperatureBipolar valueTemp = Convert::IntegerTo<TemperatureBipolar>( 10 );
    devianceTemperature = Convert::IntegerTo<TemperatureBipolar>( 20 );
    char textBuffer2[24];
    Convert::ToString( valueTemp, devianceTemperature, textBuffer2, sizeof( textBuffer2 ), 1, 0, Convert::UnitsInclusion::IncludeASCII );
    EXPECT_STREQ( textBuffer2, "10.0 C +/- 20 C" );

    // Excluding Units
    valueTemp = Convert::IntegerTo<TemperatureBipolar>( 20 );
    devianceTemperature = Convert::IntegerTo<TemperatureBipolar>( 30 );
    char textBuffer3[24];
    Convert::ToString( valueTemp, devianceTemperature, textBuffer3, sizeof( textBuffer3 ), 2, 0, Convert::UnitsInclusion::Exclude );
    EXPECT_STREQ( textBuffer3, "20.00 +/- 30" );
}

TEST_F( TestConvert, TestClampToSmallerTypeWithOffset )
{
    DistanceLowerBipolarOffset result = Convert::TypeTo<DistanceLowerBipolarOffset, DistanceLowBipolar>( DistanceLowBipolar::Maximum );
    EXPECT_EQ( DistanceLowerBipolarOffset::Maximum, result );

    result = Convert::TypeTo<DistanceLowerBipolarOffset, DistanceLowBipolar>( DistanceLowBipolar::Minimum );
    EXPECT_EQ( DistanceLowerBipolarOffset::Minimum, result );

    result = Convert::TypeTo<DistanceLowerBipolarOffset, DistanceLowBipolar>( DistanceLowBipolar::NominalMaximum );
    EXPECT_EQ( DistanceLowerBipolarOffset::Maximum, result );

    result = Convert::TypeTo<DistanceLowerBipolarOffset, DistanceLowBipolar>( DistanceLowBipolar::NominalMinimum );
    EXPECT_EQ( DistanceLowerBipolarOffset::Minimum, result );

    result = Convert::TypeTo<DistanceLowerBipolarOffset, DistanceLowBipolar>( DistanceLowBipolar::NominalMaximum - 100 );
    EXPECT_EQ( DistanceLowerBipolarOffset::Maximum - 100, result );

    result = Convert::TypeTo<DistanceLowerBipolarOffset, DistanceLowBipolar>( DistanceLowBipolar::NominalMinimum + 100);
    EXPECT_EQ( DistanceLowerBipolarOffset::Minimum + 100, result );
}


TEST_F( TestConvert, TestScaleToInteger )
{
    const auto MinimumVoltage = Convert::IntegerTo<Voltage>( 25 );
    const auto MaximumVoltage = Convert::IntegerTo<Voltage>( 50 );

    auto voltage = Convert::IntegerTo<Voltage>( 30 );
    uint16_t dacValue = Convert::ScaleToInteger<uint16_t>( voltage, MinimumVoltage, MaximumVoltage, 0, 0xFFFF );
    EXPECT_EQ( 0x3333, dacValue );

    voltage = Convert::IntegerTo<Voltage>( 50 );
    dacValue = Convert::ScaleToInteger<uint16_t>( voltage, MinimumVoltage, MaximumVoltage, 0, 0xFFFF );
    EXPECT_EQ( 0xFFFF, dacValue );

    voltage = Convert::IntegerTo<Voltage>( 25 );
    dacValue = Convert::ScaleToInteger<uint16_t>( voltage, MinimumVoltage, MaximumVoltage, 0, 0xFFFF );
    EXPECT_EQ( 0x0000, dacValue );

    // Test out of range results in clamping, even if it would result in overflow.
    voltage = Convert::IntegerTo<Voltage>( 20 );
    dacValue = Convert::ScaleToInteger<uint16_t>( voltage, MinimumVoltage, MaximumVoltage, 0, 0xFFFF );
    EXPECT_EQ( 0x0000, dacValue );

    voltage = Convert::IntegerTo<Voltage>( 60 );
    dacValue = Convert::ScaleToInteger<uint16_t>( voltage, MinimumVoltage, MaximumVoltage, 0, 0xFFFF );
    EXPECT_EQ( 0xFFFF, dacValue );

    // Even with a sign mismatch
    const auto MinimumVoltageBipolar = Convert::TypeTo<VoltageBipolar>( MinimumVoltage );
    const auto MaximumVoltageBipolar = Convert::IntegerTo<VoltageBipolar>( MaximumVoltage );
    auto voltageBipolar = Convert::IntegerTo<VoltageBipolar>( -20 );
    dacValue = Convert::ScaleToInteger<uint16_t>( voltageBipolar, MinimumVoltageBipolar, MaximumVoltageBipolar, 0, 0xFFFF );
    EXPECT_EQ( 0x0000, dacValue );

    // Test Error value to minimum
    voltage = Voltage::Error;
    dacValue = Convert::ScaleToInteger<uint16_t>( voltage, MinimumVoltage, MaximumVoltage, 0, 0xFFFF );
    EXPECT_EQ( 0x0000, dacValue );

    voltage = Voltage::Error;
    dacValue = Convert::ScaleToInteger<uint16_t>( voltage, MinimumVoltage, MaximumVoltage, 0x7FFF, 0xFFFF );
    EXPECT_EQ( 0x7FFF, dacValue );
}

TEST_F( TestConvert, TestScaleToNominalToT )
{
    const auto MinimumVoltage = Convert::IntegerTo<Voltage>( 25 );
    const auto MaximumVoltage = Convert::IntegerTo<Voltage>( 50 );

    auto voltage = Convert::IntegerTo<Voltage>( 30 );
    Signal signal = Convert::ScaleTo<Signal>( voltage, MinimumVoltage, MaximumVoltage );
    EXPECT_EQ( Convert::IntegerTo<Signal>( 20 ), signal );

    voltage = Convert::IntegerTo<Voltage>( 50 );
    signal = Convert::ScaleTo<Signal>( voltage, MinimumVoltage, MaximumVoltage );
    EXPECT_EQ( Convert::IntegerTo<Signal>( 100 ), signal );

    voltage = Convert::IntegerTo<Voltage>( 25 );
    signal = Convert::ScaleTo<Signal>( voltage, MinimumVoltage, MaximumVoltage );
    EXPECT_EQ( Convert::IntegerTo<Signal>( 0 ), signal );

    // Test slightly out of range values over-saturate
    voltage = Convert::IntegerTo<Voltage>( 55 );
    signal = Convert::ScaleTo<Signal>( voltage, MinimumVoltage, MaximumVoltage );
    EXPECT_EQ( Convert::IntegerTo<Signal>( 120 ), signal );

    voltage = Convert::IntegerTo<Voltage>( 20 );
    signal = Convert::ScaleTo<Signal>( voltage, MinimumVoltage, MaximumVoltage );
    EXPECT_EQ( Convert::IntegerTo<Signal>( -20 ), signal );

    // Test really out of range values clamp to range
    voltage = Convert::IntegerTo<Voltage>( 60 );
    signal = Convert::ScaleTo<Signal>( voltage, MinimumVoltage, MaximumVoltage );
    EXPECT_EQ( Convert::IntegerTo<Signal>( 120 ), signal );

    voltage = Convert::IntegerTo<Voltage>( 0 );
    signal = Convert::ScaleTo<Signal>( voltage, MinimumVoltage, MaximumVoltage );
    EXPECT_EQ( Convert::IntegerTo<Signal>( -20 ), signal );

    // Test Error value preservation/escalation
    voltage = Voltage::Error;
    signal = Convert::ScaleTo<Signal>( voltage, MinimumVoltage, MaximumVoltage );
    EXPECT_EQ( Signal::Error, signal );

    voltage = Voltage::NotFitted;
    signal = Convert::ScaleTo<Signal>( voltage, MinimumVoltage, MaximumVoltage );
    EXPECT_EQ( Signal::Error, signal );
}

TEST_F( TestConvert, TestScaleToNominalFromT )
{
    const auto MinimumVoltage = Convert::IntegerTo<Voltage>( 25 );
    const auto MaximumVoltage = Convert::IntegerTo<Voltage>( 50 );

    auto signal = Convert::IntegerTo<Signal>( 20 );
    Voltage voltage = Convert::ScaleTo<Voltage>( signal, MinimumVoltage, MaximumVoltage );
    EXPECT_EQ( Convert::IntegerTo<Voltage>( 30 ), voltage );

    signal = Convert::IntegerTo<Signal>( 100 );
    voltage = Convert::ScaleTo<Voltage>( signal, MinimumVoltage, MaximumVoltage );
    EXPECT_EQ( Convert::IntegerTo<Voltage>( 50 ), voltage );

    signal = Convert::IntegerTo<Signal>( 0 );
    voltage = Convert::ScaleTo<Voltage>( signal, MinimumVoltage, MaximumVoltage );
    EXPECT_EQ( Convert::IntegerTo<Voltage>( 25 ), voltage );

    // Test slightly out of range values over-saturate
    signal = Convert::IntegerTo<Signal>( 120 );
    voltage = Convert::ScaleTo<Voltage>( signal, MinimumVoltage, MaximumVoltage );
    EXPECT_EQ( Convert::IntegerTo<Voltage>( 55 ), voltage );

    signal = Convert::IntegerTo<Signal>( -20 );
    voltage = Convert::ScaleTo<Voltage>( signal, MinimumVoltage, MaximumVoltage );
    EXPECT_EQ( Convert::IntegerTo<Voltage>( 20 ), voltage );

    // Test really out of range (of the resulting type) values clamp to range
    signal = Convert::IntegerTo<Signal>( 120 );
    voltage = Convert::ScaleTo<Voltage>( signal, Voltage::Minimum, Voltage::Maximum );
    EXPECT_EQ( Voltage::Maximum, voltage );

    signal = Convert::IntegerTo<Signal>( -20 );
    voltage = Convert::ScaleTo<Voltage>( signal, Voltage::Minimum, Voltage::Maximum );
    EXPECT_EQ( Voltage::Minimum, voltage );

    // Test Error value preservation/escalation
    signal = Signal::Error;
    voltage = Convert::ScaleTo<Voltage>( signal, Voltage::Minimum, Voltage::Maximum );
    EXPECT_EQ( Voltage::Error, voltage );

    signal = Signal::NotFitted;
    voltage = Convert::ScaleTo<Voltage>( signal, Voltage::Minimum, Voltage::Maximum );
    EXPECT_EQ( Voltage::Error, voltage );
}

TEST_F( TestConvert, TestScaleToNominalFromTSmallRange )
{
    const auto MinimumVoltage = Convert::IntegerTo<Voltage>( 1 );
    const auto MaximumVoltage = Convert::IntegerTo<Voltage>( 4 );

    auto percentage = Convert::IntegerTo<PercentageUnipolar>( 20 );
    Voltage voltage = Convert::ScaleTo<Voltage>( percentage, MinimumVoltage, MaximumVoltage );
    EXPECT_EQ( Convert::FloatTo<Voltage>( 1.6f ), voltage );

    percentage = Convert::IntegerTo<PercentageUnipolar>( 100 );
    voltage = Convert::ScaleTo<Voltage>( percentage, MinimumVoltage, MaximumVoltage );
    EXPECT_EQ( Convert::IntegerTo<Voltage>( 4 ), voltage );

    percentage = Convert::IntegerTo<PercentageUnipolar>( 0 );
    voltage = Convert::ScaleTo<Voltage>( percentage, MinimumVoltage, MaximumVoltage );
    EXPECT_EQ( Convert::IntegerTo<Voltage>( 1 ), voltage );

    // Test Error value preservation/escalation
    percentage = PercentageUnipolar::Error;
    voltage = Convert::ScaleTo<Voltage>( percentage, Voltage::Minimum, Voltage::Maximum );
    EXPECT_EQ( Voltage::Error, voltage );

    percentage = PercentageUnipolar::NotFitted;
    voltage = Convert::ScaleTo<Voltage>( percentage, Voltage::Minimum, Voltage::Maximum );
    EXPECT_EQ( Voltage::Error, voltage );
}

TEST_F( TestConvert, TestScaleToWithInversionAndDefault )
{
    const auto currentMin = Convert::IntegerTo<Current>( 4 );
    const auto currentThird = Convert::FloatTo<Current>( 9.334f );
    const auto currentMid = Convert::IntegerTo<Current>( 12 );
    const auto currentTwoThirds = Convert::FloatTo<Current>( 14.666f );
    const auto currentMax = Convert::IntegerTo<Current>( 20 );

    auto percentage = Convert::IntegerTo<PercentageUnipolar>( 0 );
    Current result = Convert::ScaleTo( percentage, currentMin, currentMax,
                                       false, { Current::Error } );
    EXPECT_EQ( currentMin, result );

    percentage = Convert::IntegerTo<PercentageUnipolar>( 100 );
    result = Convert::ScaleTo( percentage, currentMin, currentMax,
                                       false, { Current::Error } );
    EXPECT_EQ( currentMax, result );

    percentage = Convert::IntegerTo<PercentageUnipolar>( 50 );
    result = Convert::ScaleTo( percentage, currentMin, currentMax,
                                       false, { Current::Error } );
    EXPECT_EQ( currentMid, result );

    percentage = Convert::FloatTo<PercentageUnipolar>( 33.333f );
    result = Convert::ScaleTo( percentage, currentMin, currentMax,
                                       false, { Current::Error } );
    EXPECT_EQ( currentThird, result );

    // Test Inversion
    percentage = Convert::IntegerTo<PercentageUnipolar>( 0 );
    result = Convert::ScaleTo( percentage, currentMin, currentMax,
                                       true, { Current::Error } );
    EXPECT_EQ( currentMax, result );

    percentage = Convert::IntegerTo<PercentageUnipolar>( 100 );
    result = Convert::ScaleTo( percentage, currentMin, currentMax,
                                       true, { Current::Error } );
    EXPECT_EQ( currentMin, result );

    percentage = Convert::IntegerTo<PercentageUnipolar>( 50 );
    result = Convert::ScaleTo( percentage, currentMin, currentMax,
                                       true, { Current::Error } );
    EXPECT_EQ( currentMid, result );

    percentage = Convert::FloatTo<PercentageUnipolar>( 33.333f );
    result = Convert::ScaleTo( percentage, currentMin, currentMax,
                                       true, { Current::Error } );
    EXPECT_EQ( currentTwoThirds, result );

    // Test Defaulting
    percentage = PercentageUnipolar::Error;
    result = Convert::ScaleTo( percentage, currentMin, currentMax,
                                       true, { Current::Error } );
    EXPECT_EQ( Current::Error, result );
    result = Convert::ScaleTo( percentage, currentMin, currentMax,
                                       false, { Current::Error } );
    EXPECT_EQ( Current::Error, result );
}

TEST_F( TestConvert, TestScaleToWithInversionBipolar )
{
    const auto currentMin = Convert::IntegerTo<Current>( 4 );
    const auto currentThirdNeg = Convert::FloatTo<Current>( 9.333f );
    const auto currentMid = Convert::IntegerTo<Current>( 12 );
    const auto currentThirdPos = Convert::FloatTo<Current>( 14.667f );
    const auto currentMax = Convert::IntegerTo<Current>( 20 );

    auto percentage = Convert::IntegerTo<PercentageBipolar>( 0 );
    Current result = Convert::ScaleTo( percentage, currentMin, currentMax,
                                       false, { Current::Error } );
    EXPECT_EQ( currentMid, result );

    percentage = Convert::IntegerTo<PercentageBipolar>( 100 );
    result = Convert::ScaleTo( percentage, currentMin, currentMax,
                                       false, { Current::Error } );
    EXPECT_EQ( currentMax, result );

    percentage = Convert::FloatTo<PercentageBipolar>( -33.333f );
    result = Convert::ScaleTo( percentage, currentMin, currentMax,
                                       false, { Current::Error } );
    EXPECT_EQ( currentThirdNeg, result );

    percentage = Convert::FloatTo<PercentageBipolar>( 33.333f );
    result = Convert::ScaleTo( percentage, currentMin, currentMax,
                                       false, { Current::Error } );
    EXPECT_EQ( currentThirdPos, result );

    // Test Inversion
    percentage = Convert::IntegerTo<PercentageBipolar>( -100 );
    result = Convert::ScaleTo( percentage, currentMin, currentMax,
                                       true, { Current::Error } );
    EXPECT_EQ( currentMax, result );

    percentage = Convert::IntegerTo<PercentageBipolar>( 100 );
    result = Convert::ScaleTo( percentage, currentMin, currentMax,
                                       true, { Current::Error } );
    EXPECT_EQ( currentMin, result );

    percentage = Convert::IntegerTo<PercentageBipolar>( 0 );
    result = Convert::ScaleTo( percentage, currentMin, currentMax,
                                       true, { Current::Error } );
    EXPECT_EQ( currentMid, result );

    percentage = Convert::FloatTo<PercentageBipolar>( 33.333f );
    result = Convert::ScaleTo( percentage, currentMin, currentMax,
                                       true, { Current::Error } );
    EXPECT_EQ( currentThirdNeg, result );

    percentage = Convert::FloatTo<PercentageBipolar>( -33.333f );
    result = Convert::ScaleTo( percentage, currentMin, currentMax,
        true, { Current::Error } );
    EXPECT_EQ( currentThirdPos, result );

}

TEST_F( TestConvert, TestScaleToReducedRange )
{
    const auto MinimumOutput = Convert::IntegerTo<Signal>( 20 );
    const auto MaximumOutput = Convert::IntegerTo<Signal>( 80 );

    auto output = Convert::IntegerTo<Signal>( 75 );
    auto adjustedOutput = Convert::ScaleToReducedRange( output, MinimumOutput, MaximumOutput );
    EXPECT_EQ( Convert::IntegerTo<Signal>( 65 ), adjustedOutput );

    output = Convert::IntegerTo<Signal>( 100 );
    adjustedOutput = Convert::ScaleToReducedRange( output, MinimumOutput, MaximumOutput );
    EXPECT_EQ( Convert::IntegerTo<Signal>( 80 ), adjustedOutput );

    output = Convert::IntegerTo<Signal>( 0 );
    adjustedOutput = Convert::ScaleToReducedRange( output, MinimumOutput, MaximumOutput );
    EXPECT_EQ( Convert::IntegerTo<Signal>( 20 ), adjustedOutput );

    // Test slightly out of range values over-saturate
    output = Convert::IntegerTo<Signal>( 120 );
    adjustedOutput = Convert::ScaleToReducedRange( output, MinimumOutput, MaximumOutput );
    EXPECT_EQ( Convert::IntegerTo<Signal>( 92 ), adjustedOutput );

    output = Convert::IntegerTo<Signal>( -20 );
    adjustedOutput = Convert::ScaleToReducedRange( output, MinimumOutput, MaximumOutput );
    EXPECT_EQ( Convert::IntegerTo<Signal>( 8 ), adjustedOutput );

    // Should be impossible (or at-least difficult) to achieve OOR values when reducing the range, only special Error values

    // Test Error value preservation
    output = Signal::Error;
    adjustedOutput = Convert::ScaleToReducedRange<Signal>( output, Signal::Minimum, Signal::Maximum );
    EXPECT_EQ( Signal::Error, adjustedOutput );

    output = Signal::NotFitted;
    adjustedOutput = Convert::ScaleToReducedRange<Signal>( output, Signal::Minimum, Signal::Maximum );
    EXPECT_EQ( Signal::NotFitted, adjustedOutput );
}

TEST_F( TestConvert, TestScaleToReducedRangeWithAutoInversion )
{
    const auto MinimumOutput = Convert::IntegerTo<Signal>( 100 );
    const auto MaximumOutput = Convert::IntegerTo<Signal>( 0 );

    auto output = Convert::IntegerTo<Signal>( 20 );
    auto adjustedOutput = Convert::ScaleToReducedRangeWithAutoInversion( output, MinimumOutput, MaximumOutput, MinimumOutput );
    // 20% from 100% to 0% is 80%
    EXPECT_EQ( Convert::IntegerTo<Signal>( 80 ), adjustedOutput );

    // Error. Returns the default value.
    adjustedOutput = Convert::ScaleToReducedRangeWithAutoInversion( { Signal::Error }, MinimumOutput, MaximumOutput, MinimumOutput );
    EXPECT_EQ( MinimumOutput, adjustedOutput );
}

TEST_F( TestConvert, TestScaleToNominalRange )
{
    const auto MinimumOutput = Convert::IntegerTo<Signal>( 20 );
    const auto MaximumOutput = Convert::IntegerTo<Signal>( 80 );

    auto adjustedOutput = Convert::IntegerTo<Signal>( 65 );
    auto output = Convert::ScaleToNominalRange( adjustedOutput, MinimumOutput, MaximumOutput );
    EXPECT_EQ( Convert::IntegerTo<Signal>( 75 ), output );

    adjustedOutput = Convert::IntegerTo<Signal>( 20 );
    output = Convert::ScaleToNominalRange( adjustedOutput, MinimumOutput, MaximumOutput );
    EXPECT_EQ( Convert::IntegerTo<Signal>( 0 ), output );

    adjustedOutput = Convert::IntegerTo<Signal>( 80 );
    output = Convert::ScaleToNominalRange( adjustedOutput, MinimumOutput, MaximumOutput );
    EXPECT_EQ( Convert::IntegerTo<Signal>( 100 ), output );

    // Test slightly out of range values over-saturate
    adjustedOutput = Convert::IntegerTo<Signal>( 92 );
    output = Convert::ScaleToNominalRange( adjustedOutput, MinimumOutput, MaximumOutput );
    EXPECT_EQ( Convert::IntegerTo<Signal>( 120 ), output );

    adjustedOutput = Convert::IntegerTo<Signal>( 8 );
    output = Convert::ScaleToNominalRange( adjustedOutput, MinimumOutput, MaximumOutput );
    EXPECT_EQ( Convert::IntegerTo<Signal>( -20 ), output );

    // Test out of range result values clamp
    adjustedOutput = Convert::IntegerTo<Signal>( 100 );
    output = Convert::ScaleToNominalRange( adjustedOutput, MinimumOutput, MaximumOutput );
    EXPECT_EQ( Convert::IntegerTo<Signal>( 120 ), output );

    adjustedOutput = Convert::IntegerTo<Signal>( 0 );
    output = Convert::ScaleToNominalRange( adjustedOutput, MinimumOutput, MaximumOutput );
    EXPECT_EQ( Convert::IntegerTo<Signal>( -20 ), output );

    // Test Error value preservation
    adjustedOutput = Signal::Error;
    output = Convert::ScaleToNominalRange( adjustedOutput, MinimumOutput, MaximumOutput );
    EXPECT_EQ( Signal::Error, output );

    adjustedOutput = Signal::NotFitted;
    output = Convert::ScaleToNominalRange( adjustedOutput, MinimumOutput, MaximumOutput );
    EXPECT_EQ( Signal::NotFitted, output );
}

TEST_F( TestConvert, TestScaleToWithAutoInversionOnToTypePoints )
{
    {
        // Input 10%
        // Min 0 V
        // Max 10 V
        // expect 1 V
        auto value = PercentageUnipolar::FromConstant( 10 );
        auto min = Voltage::FromConstant( 0 );
        auto max = Voltage::FromConstant( 10 );
        auto output = Voltage::FromConstant( 1 );
        EXPECT_EQ( Convert::ScaleToWithAutoInversion( value, min, max, min ), output );
    }

    // Inverted
    {
        // Input 10%
        // Min 10 V
        // Max 0 V
        // expect 9 V
        auto value = PercentageUnipolar::FromConstant( 10 );
        auto min = Voltage::FromConstant( 10 );
        auto max = Voltage::FromConstant( 0 );
        auto output = Voltage::FromConstant( 9 );
        EXPECT_EQ( Convert::ScaleToWithAutoInversion( value, min, max, min ), output );
    }

    // Min = Max
    {
        // Input 0% / 10%
        // Min 10 V
        // Max 10 V
        // expect 10 V
        auto zeroPercent = PercentageUnipolar::FromConstant( 0 );
        auto tenPercent = PercentageUnipolar::FromConstant( 0 );
        auto min = Voltage::FromConstant( 10 );
        auto max = Voltage::FromConstant( 10 );
        auto output = Voltage::FromConstant( 10 );
        EXPECT_EQ( Convert::ScaleToWithAutoInversion( zeroPercent, min, max, min ), output );
        EXPECT_EQ( Convert::ScaleToWithAutoInversion( tenPercent, min, max, min ), output );
    }

    // Inverted
    {
        // Input 2V (between the points 0V and 65.5V)
        // Min 0%
        // Max 100 %
        // expect 3.0534% around to 3.055 because of resolution
        auto value = Voltage::FromConstant( 2 );
        auto min = PercentageUnipolar::FromConstant( 0 );
        auto max = PercentageUnipolar::FromConstant( 100 );
        auto output = PercentageUnipolar::FromConstant( 3.055 );
        EXPECT_EQ( Convert::ScaleToWithAutoInversion( value, min, max, min ), output );
    }

    {
        // Input 2V (between the points 0V and 65.5V)
        // Min 100%
        // Max 0 %
        // expect 96.945%
        auto value = Voltage::FromConstant( 2 );
        auto min = PercentageUnipolar::FromConstant( 100 );
        auto max = PercentageUnipolar::FromConstant( 0 );
        auto output = PercentageUnipolar::FromConstant( 96.945 );
        EXPECT_EQ( Convert::ScaleToWithAutoInversion( value, min, max, min ), output );
    }

    // Signed to Unsigned Inverted
    {
        // Input 20V (between the points -32.7V and 32.7V)
        // Min 100%
        // Max 0 %
        // expect 19.420%
        auto value = VoltageBipolar::FromConstant( 20 );
        auto min = PercentageUnipolar::FromConstant( 100 );
        auto max = PercentageUnipolar::FromConstant( 0 );
        auto output = PercentageUnipolar::FromConstant( 19.420 );
        EXPECT_EQ( Convert::ScaleToWithAutoInversion( value, min, max, min ), output );
    }
    {
        // Input -20V (between the points -32.7V and 32.7V)
        // Min 100%
        // Max 0 %
        // expect 80.581%
        auto value = VoltageBipolar::FromConstant( -20 );
        auto min = PercentageUnipolar::FromConstant( 100 );
        auto max = PercentageUnipolar::FromConstant( 0 );
        auto output = PercentageUnipolar::FromConstant( 80.581 );
        EXPECT_EQ( Convert::ScaleToWithAutoInversion( value, min, max, min ), output );
    }

    // Signed to Signed Inverted
    {
        // Input 20V (between the points -32.7V and 32.7V)
        // Min 100%
        // Max -100 %
        // expect -61.162%
        auto value = VoltageBipolar::FromConstant( 20 );
        auto min = PercentageBipolar::FromConstant( 100 );
        auto max = PercentageBipolar::FromConstant( -100 );
        auto output = PercentageBipolar::FromConstant( -61.162 );
        EXPECT_EQ( Convert::ScaleToWithAutoInversion( value, min, max, min ), output );
    }
    {
        // Input -20V (between the points -32.7V and 32.7V)
        // Min 100%
        // Max -100 %
        // expect 61.162%
        auto value = VoltageBipolar::FromConstant( -20 );
        auto min = PercentageBipolar::FromConstant( 100 );
        auto max = PercentageBipolar::FromConstant( -100 );
        auto output = PercentageBipolar::FromConstant( 61.162 );
        EXPECT_EQ( Convert::ScaleToWithAutoInversion( value, min, max, min ), output );
    }

    // Unsigned to Signed Inverted
    {
        // Input 20V (between the points 0V and 65.5V)
        // Min 100%
        // Max -100 %
        // expect 38.931%
        auto value = Voltage::FromConstant( 20 );
        auto min = PercentageBipolar::FromConstant( 100 );
        auto max = PercentageBipolar::FromConstant( -100 );
        auto output = PercentageBipolar::FromConstant( 38.931 );
        EXPECT_EQ( Convert::ScaleToWithAutoInversion( value, min, max, min ), output );
    }
    {
        // Input 40V (between the points 0V and 65.5V)
        // Min 100%
        // Max -100 %
        // expect -22.137%
        auto value = Voltage::FromConstant( 40 );
        auto min = PercentageBipolar::FromConstant( 100 );
        auto max = PercentageBipolar::FromConstant( -100 );
        auto output = PercentageBipolar::FromConstant( -22.137 );
        EXPECT_EQ( Convert::ScaleToWithAutoInversion( value, min, max, min ), output );
    }

    // Error
    {
        // Input Error
        // Min 10 V
        // Max 0 V
        // default 10V
        // expect 10 V
        auto min = Voltage::FromConstant( 10 );
        auto max = Voltage::FromConstant( 10 );
        EXPECT_EQ( Convert::ScaleToWithAutoInversion( PercentageUnipolar( PercentageUnipolar::Error ), min, max, min ), min );
    }
}

TEST_F( TestConvert, TestScaleToWithAutoInversionOnFromTypePoints )
{
    {
        // Input 1 V
        // Min 0 V
        // Max 10 V
        // expect 10%
        auto value = Voltage::FromConstant( 1 );
        auto min = Voltage::FromConstant( 0 );
        auto max = Voltage::FromConstant( 10 );
        auto output = Signal::FromConstant( 10 );
        EXPECT_EQ( Convert::ScaleToWithAutoInversion<Signal>( value, min, max ), output );
    }

    // Inverted
    {
        // Input 1 V
        // Min 10 V
        // Max 0 V
        // expect 90%
        auto value = Voltage::FromConstant( 1 );
        auto min = Voltage::FromConstant( 10 );
        auto max = Voltage::FromConstant( 0 );
        auto output = Signal::FromConstant( 90 );
        EXPECT_EQ( Convert::ScaleToWithAutoInversion<Signal>( value, min, max ), output );
    }

    // OOR High
    {
        // Input 25 V
        // Min 10 V
        // Max 20 V
        // expect OOR High
        auto value = Voltage::FromConstant( 25 );
        auto min = Voltage::FromConstant( 10 );
        auto max = Voltage::FromConstant( 20 );
        auto output = Signal::OutOfRangeHigh;
        EXPECT_EQ( Convert::ScaleToWithAutoInversion<Signal>( value, min, max ), output );
    }

    // Inverted
    // OOR Low
    {
        // Input 25 V
        // Min 20 V
        // Max 10 V
        // expect OOR Low
        auto value = Voltage::FromConstant( 25 );
        auto min = Voltage::FromConstant( 20 );
        auto max = Voltage::FromConstant( 10 );
        auto output = Signal::OutOfRangeLow;
        EXPECT_EQ( Convert::ScaleToWithAutoInversion<Signal>( value, min, max ), output );
    }

    {
        // Input 1 V
        // Min 0 V
        // Max 10 V
        // expect 10% of Current type range = 65.5 * 10%
        auto value = Voltage::FromConstant( 1 );
        auto min = Voltage::FromConstant( 0 );
        auto max = Voltage::FromConstant( 10 );
        auto output = Current::FromConstant( 6.55 );
        EXPECT_EQ( Convert::ScaleToWithAutoInversion<Current>( value, min, max ), output );
    }

    // Inverted
    {
        // Input 1 V
        // Min 10 V
        // Max 0 V
        // expect 90% of Current type range = 65.5 * 90%
        auto value = Voltage::FromConstant( 1 );
        auto min = Voltage::FromConstant( 10 );
        auto max = Voltage::FromConstant( 0 );
        auto output = Current::FromConstant( 58.95 );
        EXPECT_EQ( Convert::ScaleToWithAutoInversion<Current>( value, min, max ), output );
    }

    // Signed to Unsigned Inverted
    {
        // Input -2.5 V
        // Min 5 V
        // Max -5 V
        // expect 75% of Current type range = 65.5 * 75%
        auto value = VoltageBipolar::FromConstant(-2.5 );
        auto min = VoltageBipolar::FromConstant( 5 );
        auto max = VoltageBipolar::FromConstant( -5 );
        auto output = Current::FromConstant( 49.125 );
        EXPECT_EQ( Convert::ScaleToWithAutoInversion<Current>( value, min, max ), output );
    }

    // Signed to Signed Inverted
    {
        // Input -2.5 V
        // Min 5 V
        // Max -5 V
        // expect 50% of Signal Bipolar type range = 100 * 50%
        auto value = VoltageBipolar::FromConstant( -2.5 );
        auto min = VoltageBipolar::FromConstant( 5 );
        auto max = VoltageBipolar::FromConstant( -5 );
        auto output = SignalBipolar::FromConstant( 50 );
        EXPECT_EQ( Convert::ScaleToWithAutoInversion<SignalBipolar>( value, min, max ), output );
    }

    // Unsigned to Signed Inverted
    {
        // Input 7.5 V
        // Min 10 V
        // Max 0 V
        // expect -50% of Signal Bipolar type range
        auto value = Voltage::FromConstant( 7.5 );
        auto min = Voltage::FromConstant( 10 );
        auto max = Voltage::FromConstant( 0 );
        auto output = SignalBipolar::FromConstant( -50 );
        EXPECT_EQ( Convert::ScaleToWithAutoInversion<SignalBipolar>( value, min, max ), output );
    }
    {
        // Input 2.5 V
        // Min 10 V
        // Max 0 V
        // expect +50% of Signal Bipolar type range
        auto value = Voltage::FromConstant( 2.5 );
        auto min = Voltage::FromConstant( 10 );
        auto max = Voltage::FromConstant( 0 );
        auto output = SignalBipolar::FromConstant( 50 );
        EXPECT_EQ( Convert::ScaleToWithAutoInversion<SignalBipolar>( value, min, max ), output );
    }

    // Error case
    {
        // Input Voltage::Error
        // Min 0 V
        // Max 10 V
        // expect Current::Error
        Voltage value = Voltage::Error;
        auto min = Voltage::FromConstant( 0 );
        auto max = Voltage::FromConstant( 10 );
        auto output = Current::Error;
        EXPECT_EQ( Convert::ScaleToWithAutoInversion<Current>( value, min, max ), output );
    }
}

TEST_F( TestConvert, TestScaleWithGainAndOffset )
{
    {
        // Input 1 V
        // Gain = 10 degC/V
        // Offset = 5 degC
        // expect 15 degC
        auto value = Convert::IntegerTo<Voltage>( 1 );
        auto gain = Convert::FloatTo<GainSuperHighLong>( 10.0f );
        auto offset = Convert::IntegerTo<TemperatureBipolarShortish>( 5 );
        auto output = Convert::ScaleToWithGainAndOffset<TemperatureBipolarShortish>( value, gain, offset );

        EXPECT_EQ( Convert::IntegerTo<TemperatureBipolarShortish>( 15 ), output );
    }
    {
        // Input 0.1 Ohm
        // Gain = 50 degC/Ohm
        // Offset = -1 degC
        // expect 4 degC
        auto value = Convert::FloatTo<ResistanceVeryLow>( 0.1f );
        auto gain = Convert::FloatTo<GainSuperHighLong>( 50.0f );
        auto offset = Convert::IntegerTo<TemperatureBipolarShortish>( -1 );
        auto output = Convert::ScaleToWithGainAndOffset<TemperatureBipolarShortish>( value, gain, offset );

        EXPECT_EQ( Convert::IntegerTo<TemperatureBipolarShortish>( 4 ), output );
    }
    {
        // Input 1 Ohm
        // Gain = 100 degC/Ohm
        // Offset = -100 degC
        // expect 0 degC
        auto value = Convert::FloatTo<ResistanceVeryLow>( 1.0f );
        auto gain = Convert::FloatTo<GainSuperHighLong>( 100.0f );
        auto offset = Convert::IntegerTo<TemperatureBipolarShortish>( -100 );
        auto output = Convert::ScaleToWithGainAndOffset<TemperatureBipolarShortish>( value, gain, offset );

        EXPECT_EQ( Convert::IntegerTo<TemperatureBipolarShortish>( 0 ), output );
    }
    {
        // Input 1 V
        // Gain = 1000 degC/V
        // Offset = 5 degC
        // expect Error
        auto value = Convert::IntegerTo<Voltage>( 1 );
        auto gain = Convert::FloatTo<GainSuperHighLong>( 1000.0f );
        auto offset = Convert::IntegerTo<TemperatureBipolarShortish>( 5 );
        auto output = Convert::ScaleToWithGainAndOffset<TemperatureBipolarShortish>( value, gain, offset );

        EXPECT_EQ( TemperatureBipolarShortish::Error, output );
    }
    {
        // Input ResistanceVeryLow::NotFitted
        // Gain = 100 degC/Ohm
        // Offset = -100 degC
        // expect TemperatureBipolarShortish::Error
        ResistanceVeryLow value = ResistanceVeryLow::Error;
        auto gain = Convert::FloatTo<GainSuperHighLong>( 100.0f );
        auto offset = Convert::IntegerTo<TemperatureBipolarShortish>( -100 );
        auto output = Convert::ScaleToWithGainAndOffset<TemperatureBipolarShortish>( value, gain, offset );

        EXPECT_EQ( TemperatureBipolarShortish::Error, output );
    }
    {
        // Input Current::Error
        // Gain = 1000 degC/A
        // Offset = -100 degC
        // expect TemperatureBipolarShortish::Error
        Current value = Current::Error;
        auto gain = Convert::FloatTo<GainSuperHighLong>( 100.0f );
        auto offset = Convert::IntegerTo<TemperatureBipolarShortish>( -100 );
        auto output = Convert::ScaleToWithGainAndOffset<TemperatureBipolarShortish>( value, gain, offset );

        EXPECT_EQ( TemperatureBipolarShortish::Error, output );
    }
}


TEST_F( TestConvert, TestDepolarise )
{
    SignalBipolar input = 100 * SignalBipolar::Scale;
    PercentageUnipolar output = Convert::Depolarise<PercentageUnipolar>( input );
    EXPECT_EQ( output, (int16_t)( 100 * PercentageUnipolar::Scale ) );

    // Out-of-range should report as Error
    input = SignalBipolar::FromConstant( 121 );
    output = Convert::Depolarise<PercentageUnipolar>( input );
    EXPECT_EQ( output, PercentageUnipolar::Error );

    input = SignalBipolar::Values::Error;
    output = Convert::Depolarise<PercentageUnipolar>( input );
    EXPECT_EQ( output, PercentageUnipolar::Error );

    // Not Fitted is preserved
    input = SignalBipolar::Values::NotFitted;
    output = Convert::Depolarise<PercentageUnipolar>( input );
    EXPECT_EQ( output, PercentageUnipolar::NotFitted );

    // Over ToT range should clamp to Maximum
    input = 101 * SignalBipolar::Scale;
    output = Convert::Depolarise<PercentageUnipolar>( input );
    EXPECT_EQ( output, (int16_t)( 100 * PercentageUnipolar::Scale ) );

    // -100 should map to 0
    input = (int16_t)( -100 * SignalBipolar::Scale );
    output = Convert::Depolarise<PercentageUnipolar>( input );
    EXPECT_EQ( output, (int16_t)( 0 ) );

    // -119 should map to 0
    input = (int16_t)( -119 * SignalBipolar::Scale );
    output = Convert::Depolarise<PercentageUnipolar>( input );
    EXPECT_EQ( output, (int16_t)( 0 ) );

    // +119 should map to 100
    input = (int16_t)( 119 * SignalBipolar::Scale );
    output = Convert::Depolarise<PercentageUnipolar>( input );
    EXPECT_EQ( output, (int16_t)( 100 * PercentageUnipolar::Scale ) );

    // -10 should map to 45
    input = (int16_t)( -10 * SignalBipolar::Scale );
    output = Convert::Depolarise<PercentageUnipolar>( input );
    EXPECT_EQ( output, (int16_t)( 45 * PercentageUnipolar::Scale ) );

    // Zero should be 50
    input = (int16_t)( 0 * SignalBipolar::Scale );
    output = Convert::Depolarise<PercentageUnipolar>( input );
    EXPECT_EQ( output, (int16_t)( 50 * PercentageUnipolar::Scale ) );
}

TEST_F( TestConvert, TestDepolariseToOversaturatableType )
{
    SignalBipolar input = 100 * SignalBipolar::Scale;
    Signal output = Convert::Depolarise<Signal>( input );
    EXPECT_EQ( output, (int16_t)( 100 * Signal::Scale ) );

    // Over range should clamp to 100
    input = 101 * SignalBipolar::Scale;
    output = Convert::Depolarise<Signal>( input );
    EXPECT_EQ( output, (int16_t)( 100 * Signal::Scale ) );

    // -100 should map to 0
    input = (int16_t)( -100 * SignalBipolar::Scale );
    output = Convert::Depolarise<Signal>( input );
    EXPECT_EQ( output, (int16_t)( 0 ) );

    // -119 should map to 0
    input = (int16_t)( -119 * SignalBipolar::Scale );
    output = Convert::Depolarise<Signal>( input );
    EXPECT_EQ( output, (int16_t)( 0 ) );

    // +119 should map to 100
    input = (int16_t)( 119 * SignalBipolar::Scale );
    output = Convert::Depolarise<Signal>( input );
    EXPECT_EQ( output, (int16_t)( 100 * Signal::Scale ) );

    // -10 should map to 45
    input = (int16_t)( -10 * SignalBipolar::Scale );
    output = Convert::Depolarise<Signal>( input );
    EXPECT_EQ( output, (int16_t)( 45 * Signal::Scale ) );

    // Zero should be 50
    input = (int16_t)( 0 * SignalBipolar::Scale );
    output = Convert::Depolarise<Signal>( input );
    EXPECT_EQ( output, (int16_t)( 50 * Signal::Scale ) );
}

TEST_F( TestConvert, TestPolarise )
{
    auto input = PercentageUnipolar::FromConstant( 100 );
    PercentageBipolar output = Convert::Polarise<PercentageBipolar>( input );
    EXPECT_EQ( output, (int16_t)( 100 * PercentageBipolar::Scale ) );

    // Out-of-range should report as Error
    input = PercentageUnipolar::FromConstant( 101 );
    output = Convert::Polarise<PercentageBipolar>( input );
    EXPECT_EQ( output, PercentageBipolar::Error );

    input = PercentageUnipolar::Values::Error;
    output = Convert::Polarise<PercentageBipolar>( input );
    EXPECT_EQ( output, PercentageBipolar::Error );

    // Not Fitted is preserved
    input = PercentageUnipolar::Values::NotFitted;
    output = Convert::Polarise<PercentageBipolar>( input );
    EXPECT_EQ( output, PercentageBipolar::NotFitted );

    // 0 should map to -100
    input = PercentageUnipolar::FromConstant( 0 );
    output = Convert::Polarise<PercentageBipolar>( input );
    EXPECT_EQ( output, (int16_t)( -100 * PercentageBipolar::Scale ) );

    // 50 should be Zero
    input = PercentageUnipolar::FromConstant( 50 );
    output = Convert::Polarise<PercentageBipolar>( input );
    EXPECT_EQ( output, 0 );
}

TEST_F( TestConvert, TestPolariseFromOversaturatableType )
{
    Signal input = Signal::FromConstant( 100 );
    PercentageBipolar output = Convert::Polarise<PercentageBipolar>( input );
    EXPECT_EQ( output, (int16_t)( 100 * PercentageBipolar::Scale ) );

    // Over range should clamp to 100
    input = Signal::FromConstant( 101 );
    output = Convert::Polarise<PercentageBipolar>( input );
    EXPECT_EQ( output, (int16_t)( 100 * PercentageBipolar::Scale ) );

    // 0 should map to -100
    input = Signal::FromConstant( 0 );
    output = Convert::Polarise<PercentageBipolar>( input );
    EXPECT_EQ( output, (int16_t)( -100 * PercentageBipolar::Scale ) );

    // Under range should clamp to -100
    input = Signal::FromConstant( -19 );
    output = Convert::Polarise<PercentageBipolar>( input );
    EXPECT_EQ( output, (int16_t)( -100 * PercentageBipolar::Scale ) );

    // +119 should map to 100
    input = Signal::FromConstant( 119 );
    output = Convert::Polarise<PercentageBipolar>( input );
    EXPECT_EQ( output, (int16_t)( 100 * PercentageBipolar::Scale ) );

    // 50 should be Zero
    input = Signal::FromConstant( 50 );
    output = Convert::Polarise<PercentageBipolar>( input );
    EXPECT_EQ( output, 0 );
}

TEST_F( TestConvert, TestPolariseFromOversaturatableTypeWithDifferentScale )
{
    Signal input = Signal::FromConstant( 100 );
    PercentageShortBipolar output = Convert::Polarise<PercentageShortBipolar>( input );
    EXPECT_EQ( output, (int16_t)( 100 * PercentageShortBipolar::Scale ) );

    // Over range should clamp to 100
    input = Signal::FromConstant( 101 );
    output = Convert::Polarise<PercentageShortBipolar>( input );
    EXPECT_EQ( output, (int16_t)( 100 * PercentageShortBipolar::Scale ) );

    // 0 should map to -100
    input = Signal::FromConstant( 0 );
    output = Convert::Polarise<PercentageShortBipolar>( input );
    EXPECT_EQ( output, (int16_t)( -100 * PercentageShortBipolar::Scale ) );

    // Under range should clamp to -100
    input = Signal::FromConstant( -19 );
    output = Convert::Polarise<PercentageShortBipolar>( input );
    EXPECT_EQ( output, (int16_t)( -100 * PercentageShortBipolar::Scale ) );

    // +119 should map to 100
    input = Signal::FromConstant( 119 );
    output = Convert::Polarise<PercentageShortBipolar>( input );
    EXPECT_EQ( output, (int16_t)( 100 * PercentageShortBipolar::Scale ) );

    // 50 should be Zero
    input = Signal::FromConstant( 50 );
    output = Convert::Polarise<PercentageShortBipolar>( input );
    EXPECT_EQ( output, 0 );
}

TEST_F( TestConvert, TestZero )
{
    EXPECT_EQ( Zero<PercentageBipolar>, -1*PercentageBipolar::Offset );
    EXPECT_EQ( Zero<Power>, -1*Power::Offset );
}
