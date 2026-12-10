/// Test the AVX3 Utilities
///

// Includes
#include "gtest/gtest.h"

#include "Utilities.h"
#include "HJTypes/Types.h"
#include "HamRTime/Math/Arithmetic.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"

using namespace HamJet::Types::HJTypes;
using namespace AVX3::Utilities;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Math;

class TestUtilities : public testing::Test
{
public:
    static const uint32_t ADCRange = 0xFFFF;

};


TEST_F( TestUtilities, TestHelmCurve )
{
    for ( uint_fast8_t curve = 0; curve < 7; curve++ )
    {
        // 0 and +/- 100% should always just pass through
        EXPECT_EQ( (int16_t)ApplyHelmCurve( 0, curve ), 0 );
        EXPECT_EQ( (int16_t)ApplyHelmCurve( (int16_t)100 * PercentageBipolar::Scale, curve ), (int16_t)100 * PercentageBipolar::Scale );
        EXPECT_EQ( (int16_t)ApplyHelmCurve( -100 * (int16_t)PercentageBipolar::Scale, curve ), (int16_t)-100 * PercentageBipolar::Scale );

        for ( float x = -1; x <= 1; x += 0.05f )
        {
            PercentageBipolar input = (int16_t)( x*PercentageBipolar::Scale * 100 );
            float expectedOutputFloat = (float) ( curve / 6.4*x*x*x + ( 1 - curve / 6.4 )*x );
            PercentageBipolar expectedOutput = (int16_t)( expectedOutputFloat*PercentageBipolar::Scale * 100 );
            PercentageBipolar output = ApplyHelmCurve( input, curve );
            // PENDING: The ApplyHelmCurve method gives rounding errors of up to 2 (0.01%)
            // Is this acceptable?
            EXPECT_NEAR( output, expectedOutput, 2 );
        }
    }
}

TEST_F( TestUtilities, TestAdjustBipolarDemand )
{
    // AdjustBipolarDemand() does what it says on the tin - it adjusts a demand according to the supplied Adjustment.
    // NOTE that the extremities are ALWAYS +/-100%, and it's just the Zero point that gets adjusted
    // one way or another. So effectively one 'side' (+ve or -ve) gets a reduced range - i.e the
    // resolution of one side gets 'squashed' while the other gets 'stretched'.
    // I.E.:     |            |            |            |             |
    // Normal: -100..........-50.......... 0 ..........+50..........+100
    // -5 % :  -100.........-52.5.........-5. 0 ......+47.5.........+100
    // +5 % :  -100.........-47.5..... 0 .+5..........+52.5.........+100
    //           |            |            |            |             |
    // These numbers are what I used in a spreadsheet to check the function worked. So this Test is really here so
    // you can see what those numbers were, and check for flaws in my reasoning...
    const int16_t demands[] = { 100,    95,     90,     85,     80,     75,     70,     65,     60,     55,     50,     45,     40,     35,     30,     25,     20,     15,     10,     5,      0,      -5,     -10,    -15,    -20,    -25,    -30,    -35,    -40,    -45,    -50,    -55,    -60,    -65,    -70,    -75,    -80,    -85,    -90,    -95,    -100 };
    const float results5n[] = { 100,    94.75,  89.5,   84.25,  79,     73.75,  68.5,   63.25,  58,     52.75,  47.5,   42.25,  37,     31.75,  26.5,   21.25,  16,     10.75,  5.5,    0.25,  -5,      -9.75,  -14.5,  -19.25, -24,    -28.75, -33.5,  -38.25, -43,    -47.75, -52.5,  -57.25, -62,    -66.75, -71.5,  -76.25, -81,    -85.75, -90.5,  -95.25, -100 };
    const float results5p[] = { 100,    95.25,  90.5,   85.75,  81,     76.25,  71.5,   66.75,  62,     57.25,  52.5,   47.75,  43,     38.25,  33.5,   28.75,  24,     19.25,  14.5,   9.75,   5,      -0.25,  -5.5,   -10.75, -16,    -21.25, -26.5,  -31.75, -37,    -42.25, -47.5,  -52.75, -58,    -63.25, -68.5,  -73.75, -79,    -84.25, -89.5,  -94.75, -100 };

    auto adjustment = Convert::ConstantTo<PercentageBipolar>( -5.0 );
    for ( int i = 0; i < sizeof( demands ) / sizeof( demands[0] ); i++ )
    {
        EXPECT_EQ( AdjustBipolarDemand( Convert::ConstantTo<PercentageBipolar>( demands[i] ), adjustment ),
            Convert::ConstantTo<PercentageBipolar>( results5n[i] ) );
    }

    adjustment = Convert::ConstantTo<PercentageBipolar>( 5.0 );
    for ( int i = 0; i < sizeof( demands ) / sizeof( demands[0] ); i++ )
    {
        EXPECT_EQ( AdjustBipolarDemand( Convert::ConstantTo<PercentageBipolar>( demands[i] ), adjustment ),
            Convert::ConstantTo<PercentageBipolar>( results5p[i] ) );
    }
}

TEST_F( TestUtilities, TestApplyDeadband )
{
    // Lever dead-band, equivalent to 5 degrees
    // Will use the value from the StandardControlSetProcessor in the test, this is for checking the result
    SignalBipolar deadband = (int16_t)( 5.0 / 65.0*102.0*SignalBipolar::Scale );

    SignalBipolar input = 100 * SignalBipolar::Scale;
    SignalBipolar output = ApplyDeadband( input, deadband );
    EXPECT_EQ( output, (int16_t)( 100 * PercentageBipolar::Scale ) );

    // Over range should clamp to 100
    input = 101 * SignalBipolar::Scale;
    output = ApplyDeadband( input, deadband );
    EXPECT_EQ( output, (int16_t)( 100 * PercentageBipolar::Scale ) );

    input = (int16_t)( -100 * SignalBipolar::Scale );
    output = ApplyDeadband( input, deadband );
    EXPECT_EQ( output, (int16_t)( -100 * PercentageBipolar::Scale ) );

    // dead-band should map to 0
    input = deadband;
    output = ApplyDeadband( input, deadband );
    EXPECT_EQ( output, 0 );

    // -ve dead-band should map to 0
    input = -1 * deadband;
    output = ApplyDeadband( input, deadband );
    EXPECT_EQ( output, 0 );

    // inside dead-band should map to 0
    input = deadband / 2;
    output = ApplyDeadband( input, deadband );
    EXPECT_EQ( output, 0 );

    // Try with OOR Dead-band, should be treated as 0
    deadband = SignalBipolar::NotFitted;
    input = 1 * SignalBipolar::Scale;
    output = ApplyDeadband( input, deadband );
    EXPECT_EQ( 1 * PercentageBipolar::Scale, output );

    // Same with error Dead-band
    deadband = SignalBipolar::Error;
    input = 1 * SignalBipolar::Scale;
    output = ApplyDeadband( input, deadband );
    EXPECT_EQ( 1 * PercentageBipolar::Scale, output );
}


TEST_F( TestUtilities, TestCombinedReverseAtLimits )
{
    auto input = Convert::ConstantTo<SignalBipolar>( 100 );
    auto demand = ApplyCombinedLeverReverseCurve( input, CombinedReverseDeadband, CombinedReverseSaturation );
    EXPECT_EQ( Convert::ConstantTo<PercentageBipolar>( 100 ), demand );

    input = Convert::ConstantTo<SignalBipolar>( 120 );
    demand = ApplyCombinedLeverReverseCurve( input, CombinedReverseDeadband, CombinedReverseSaturation );
    EXPECT_EQ( Convert::ConstantTo<PercentageBipolar>( 100 ), demand );

    input = Convert::ConstantTo<SignalBipolar>( -100 );
    demand = ApplyCombinedLeverReverseCurve( input, CombinedReverseDeadband, CombinedReverseSaturation );
    EXPECT_EQ( Convert::ConstantTo<PercentageBipolar>( -100 ), demand );

    input = Convert::ConstantTo<SignalBipolar>( -120 );
    demand = ApplyCombinedLeverReverseCurve( input, CombinedReverseDeadband, CombinedReverseSaturation );
    EXPECT_EQ( Convert::ConstantTo<PercentageBipolar>( -100 ), demand );
}

TEST_F( TestUtilities, TestCombinedReverseDeadband )
{
    auto input = Convert::ConstantTo<SignalBipolar>( 0 );
    auto demand = ApplyCombinedLeverReverseCurve( input, CombinedReverseDeadband, CombinedReverseSaturation );
    EXPECT_EQ( Convert::ConstantTo<PercentageBipolar>( 0 ), demand );

    input = Convert::ConstantTo<SignalBipolar>( -5 );
    demand = ApplyCombinedLeverReverseCurve( input, CombinedReverseDeadband, CombinedReverseSaturation );
    EXPECT_EQ( Convert::ConstantTo<PercentageBipolar>( 0 ), demand );

    input = Convert::ConstantTo<SignalBipolar>( 5 );
    demand = ApplyCombinedLeverReverseCurve( input, CombinedReverseDeadband, CombinedReverseSaturation );
    EXPECT_EQ( Convert::ConstantTo<PercentageBipolar>( 0 ), demand );
}

TEST_F( TestUtilities, TestCombinedReverseSaturation )
{
    auto input = Convert::ConstantTo<SignalBipolar>( 33 );
    auto demand = ApplyCombinedLeverReverseCurve( input, CombinedReverseDeadband, CombinedReverseSaturation );
    EXPECT_EQ( Convert::ConstantTo<PercentageBipolar>( 100 ), demand );

    input = Convert::ConstantTo<SignalBipolar>( -33 );
    demand = ApplyCombinedLeverReverseCurve( input, CombinedReverseDeadband, CombinedReverseSaturation );
    EXPECT_EQ( Convert::ConstantTo<PercentageBipolar>( -100 ), demand );
}

TEST_F( TestUtilities, TestCombinedReverseLinearNegative )
{
    auto input = Convert::ConstantTo<SignalBipolar>( -25 );
    auto demand = ApplyCombinedLeverReverseCurve( input, CombinedReverseDeadband, CombinedReverseSaturation );
    EXPECT_EQ( Convert::ConstantTo<PercentageBipolar>( -71.43 ), demand );

    input = Convert::ConstantTo<SignalBipolar>( -13 );
    demand = ApplyCombinedLeverReverseCurve( input, CombinedReverseDeadband, CombinedReverseSaturation );
    EXPECT_EQ( Convert::ConstantTo<PercentageBipolar>( -28.57 ), demand );
}

TEST_F( TestUtilities, TestCombinedReverseLinearPositive )
{
    auto input = Convert::ConstantTo<SignalBipolar>( 25 );
    auto demand = ApplyCombinedLeverReverseCurve( input, CombinedReverseDeadband, CombinedReverseSaturation );
    EXPECT_EQ( Convert::ConstantTo<PercentageBipolar>( 71.43 ), demand );

    input = Convert::ConstantTo<SignalBipolar>( 13 );
    demand = ApplyCombinedLeverReverseCurve( input, CombinedReverseDeadband, CombinedReverseSaturation );
    EXPECT_EQ( Convert::ConstantTo<PercentageBipolar>( 28.57 ), demand );
}

TEST_F( TestUtilities, TestCombinedReverseErrorHandling )
{
    auto input = SignalBipolar::Error;
    auto demand = ApplyCombinedLeverReverseCurve( input, CombinedReverseDeadband, CombinedReverseSaturation );
    EXPECT_EQ( PercentageBipolar::Error, demand );

    input = SignalBipolar::NotFitted;
    demand = ApplyCombinedLeverReverseCurve( input, CombinedReverseDeadband, CombinedReverseSaturation );
    EXPECT_EQ( PercentageBipolar::NotFitted, demand );
}

TEST_F( TestUtilities, TestCombinedThrottleAtLimits )
{
    auto input = Convert::ConstantTo<SignalBipolar>( 100 );
    auto demand = ApplyCombinedLeverThrottleCurve( input,
                                                              CombinedThrottleDeadband,
                                                              CombinedThrottleSaturation,
                                                              PercentageUnipolar::NominalMaximum );
    EXPECT_EQ( Convert::ConstantTo<PercentageUnipolar>( 100 ), demand );

    input = Convert::ConstantTo<SignalBipolar>( 120 );
    demand = ApplyCombinedLeverThrottleCurve( input,
                                                         CombinedThrottleDeadband,
                                                         CombinedThrottleSaturation,
                                                         PercentageUnipolar::NominalMaximum );
    EXPECT_EQ( Convert::ConstantTo<PercentageUnipolar>( 100 ), demand );

    input = Convert::ConstantTo<SignalBipolar>( -100 );
    demand = ApplyCombinedLeverThrottleCurve( input,
                                                         CombinedThrottleDeadband,
                                                         CombinedThrottleSaturation,
                                                         PercentageUnipolar::NominalMaximum );
    EXPECT_EQ( Convert::ConstantTo<PercentageUnipolar>( 100 ), demand );

    input = Convert::ConstantTo<SignalBipolar>( -120 );
    demand = ApplyCombinedLeverThrottleCurve( input,
                                                         CombinedThrottleDeadband,
                                                         CombinedThrottleSaturation,
                                                         PercentageUnipolar::NominalMaximum );
    EXPECT_EQ( Convert::ConstantTo<PercentageUnipolar>( 100 ), demand );
}

TEST_F( TestUtilities, TestCombinedThrottleDeadband )
{
    auto input = Convert::ConstantTo<SignalBipolar>( 0 );
    auto demand = ApplyCombinedLeverThrottleCurve( input,
                                                              CombinedThrottleDeadband,
                                                              CombinedThrottleSaturation,
                                                              PercentageUnipolar::NominalMaximum );
    EXPECT_EQ( Convert::ConstantTo<PercentageUnipolar>( 0 ), demand );

    input = Convert::ConstantTo<SignalBipolar>( -5 );
    demand = ApplyCombinedLeverThrottleCurve( input,
                                                         CombinedThrottleDeadband,
                                                         CombinedThrottleSaturation,
                                                         PercentageUnipolar::NominalMaximum );
    EXPECT_EQ( Convert::ConstantTo<PercentageUnipolar>( 0 ), demand );

    input = Convert::ConstantTo<SignalBipolar>( 5 );
    demand = ApplyCombinedLeverThrottleCurve( input,
                                                         CombinedThrottleDeadband,
                                                         CombinedThrottleSaturation,
                                                         PercentageUnipolar::NominalMaximum );
    EXPECT_EQ( Convert::ConstantTo<PercentageUnipolar>( 0 ), demand );
}

TEST_F( TestUtilities, TestCombinedThrottleLinearNegative )
{
    auto input = Convert::ConstantTo<SignalBipolar>( -38 );
    auto demand = ApplyCombinedLeverThrottleCurve( input,
                                                              CombinedThrottleDeadband,
                                                              CombinedThrottleSaturation,
                                                              PercentageUnipolar::NominalMaximum );
    EXPECT_EQ( Convert::ConstantTo<PercentageUnipolar>( 7.465 ), demand );

    input = Convert::ConstantTo<SignalBipolar>( -50 );
    demand = ApplyCombinedLeverThrottleCurve( input,
                                                         CombinedThrottleDeadband,
                                                         CombinedThrottleSaturation,
                                                         PercentageUnipolar::NominalMaximum );
    EXPECT_EQ( Convert::ConstantTo<PercentageUnipolar>( 25.375 ), demand );

    input = Convert::ConstantTo<SignalBipolar>( -64 );
    demand = ApplyCombinedLeverThrottleCurve( input,
                                                         CombinedThrottleDeadband,
                                                         CombinedThrottleSaturation,
                                                         PercentageUnipolar::NominalMaximum );
    EXPECT_EQ( Convert::ConstantTo<PercentageUnipolar>( 46.27 ), demand );

    input = Convert::ConstantTo<SignalBipolar>( -75 );
    demand = ApplyCombinedLeverThrottleCurve( input,
                                                         CombinedThrottleDeadband,
                                                         CombinedThrottleSaturation,
                                                         PercentageUnipolar::NominalMaximum );
    EXPECT_EQ( Convert::ConstantTo<PercentageUnipolar>( 62.685 ), demand );

    input = Convert::ConstantTo<SignalBipolar>( -88 );
    demand = ApplyCombinedLeverThrottleCurve( input,
                                                         CombinedThrottleDeadband,
                                                         CombinedThrottleSaturation,
                                                         PercentageUnipolar::NominalMaximum );
    EXPECT_EQ( Convert::ConstantTo<PercentageUnipolar>( 82.09 ), demand );
}

TEST_F( TestUtilities, TestCombinedThrottleLinearPositive )
{
    auto input = Convert::ConstantTo<SignalBipolar>( 38 );
    auto demand = ApplyCombinedLeverThrottleCurve( input,
                                                              CombinedThrottleDeadband,
                                                              CombinedThrottleSaturation,
                                                              PercentageUnipolar::NominalMaximum );
    EXPECT_EQ( Convert::ConstantTo<PercentageUnipolar>( 7.465 ), demand );

    input = Convert::ConstantTo<SignalBipolar>( 50 );
    demand = ApplyCombinedLeverThrottleCurve( input,
                                                         CombinedThrottleDeadband,
                                                         CombinedThrottleSaturation,
                                                         PercentageUnipolar::NominalMaximum );
    EXPECT_EQ( Convert::ConstantTo<PercentageUnipolar>( 25.375 ), demand );

    input = Convert::ConstantTo<SignalBipolar>( 64 );
    demand = ApplyCombinedLeverThrottleCurve( input,
                                                         CombinedThrottleDeadband,
                                                         CombinedThrottleSaturation,
                                                         PercentageUnipolar::NominalMaximum );
    EXPECT_EQ( Convert::ConstantTo<PercentageUnipolar>( 46.27 ), demand );

    input = Convert::ConstantTo<SignalBipolar>( 75 );
    demand = ApplyCombinedLeverThrottleCurve( input,
                                                         CombinedThrottleDeadband,
                                                         CombinedThrottleSaturation,
                                                         PercentageUnipolar::NominalMaximum );
    EXPECT_EQ( Convert::ConstantTo<PercentageUnipolar>( 62.685 ), demand );

    input = Convert::ConstantTo<SignalBipolar>( 88 );
    demand = ApplyCombinedLeverThrottleCurve( input,
                                                         CombinedThrottleDeadband,
                                                         CombinedThrottleSaturation,
                                                         PercentageUnipolar::NominalMaximum );
    EXPECT_EQ( Convert::ConstantTo<PercentageUnipolar>( 82.09 ), demand );
}

TEST_F( TestUtilities, TestCombinedThrottleErrorHandling )
{
    auto input = SignalBipolar::Error;
    auto demand = ApplyCombinedLeverThrottleCurve( input,
                                                              CombinedThrottleDeadband,
                                                              CombinedThrottleSaturation,
                                                              PercentageUnipolar::NominalMaximum );
    EXPECT_EQ( PercentageUnipolar::Error, demand );

    input = SignalBipolar::NotFitted;
    demand = ApplyCombinedLeverThrottleCurve( input,
                                                         CombinedThrottleDeadband,
                                                         CombinedThrottleSaturation,
                                                         PercentageUnipolar::NominalMaximum );
    EXPECT_EQ( PercentageUnipolar::NotFitted, demand );
}

TEST_F( TestUtilities, TestScaleThrustTremendouslyHighLongerToPercentageTooHigh )
{
    const float RawMaximumThrust = 823.278f;
    auto maximumThrust = Convert::FloatTo<ThrustTremendouslyHighLonger>( RawMaximumThrust );

    // Positive max
    float thrust = 830.0f;
    auto thrustAsPercent = ScaleThrustTremendouslyHighLongerToPercentage( thrust, maximumThrust );
    EXPECT_EQ( Convert::IntegerTo<PercentageBipolar>( 100 ), thrustAsPercent );
    EXPECT_EQ( RawMaximumThrust, thrust );

    // Negative max
    thrust = -830.0f;
    thrustAsPercent = ScaleThrustTremendouslyHighLongerToPercentage( thrust, maximumThrust );
    EXPECT_EQ( Convert::IntegerTo<PercentageBipolar>( -100 ), thrustAsPercent );
    EXPECT_EQ( RawMaximumThrust * -1, thrust );

    // Error value: should return Error and set thrust to NAN
    thrustAsPercent = ScaleThrustTremendouslyHighLongerToPercentage( thrust, ThrustTremendouslyHighLonger::Error );
    EXPECT_EQ( PercentageBipolar::Error, thrustAsPercent );
    EXPECT_TRUE( std::isnan( thrust ) );
}

TEST_F( TestUtilities, TestScaleTorqueTremendouslyHighLongerToPercentageTooHigh )
{
    const float RawMaximumTorque = 823.278f;
    auto maximumTorque = Convert::FloatTo<TorqueTremendouslyHighLonger>( RawMaximumTorque );

    // Positive max
    float torque = 830.0f;
    auto torqueAsPercent = ScaleTorqueTremendouslyHighLongerToPercentage( torque, maximumTorque );
    EXPECT_EQ( Convert::IntegerTo<PercentageBipolar>( 100 ), torqueAsPercent );
    EXPECT_EQ( RawMaximumTorque, torque );

    // Negative max
    torque = -830.0f;
    torqueAsPercent = ScaleTorqueTremendouslyHighLongerToPercentage( torque, maximumTorque );
    EXPECT_EQ( Convert::IntegerTo<PercentageBipolar>( -100 ), torqueAsPercent );
    EXPECT_EQ( RawMaximumTorque * -1, torque );

    // Error value: should return Error and set thrust to NAN
    torqueAsPercent = ScaleTorqueTremendouslyHighLongerToPercentage( torque, TorqueTremendouslyHighLonger::Error );
    EXPECT_EQ( PercentageBipolar::Error, torqueAsPercent );
    EXPECT_TRUE( std::isnan( torque ) );
}


TEST_F( TestUtilities, TestInterpretADCReadingAsVoltage )
{
    {
        // 2 V over 100 Ohm = 20 mA
        const Voltage voltage = Voltage::FromConstant( 2 );
        const VoltageBipolarLong voltageL = VoltageBipolarLong::FromConstant( 2 );
        const VoltageVeryHigh voltageVH = VoltageVeryHigh::FromConstant( 2 );
        const Resistance shuntR = Resistance::FromConstant( 100 );
        const ResistanceVeryLow shuntRvl = ResistanceVeryLow::FromConstant( 100 );
        const ResistanceHigh shuntRH = ResistanceHigh::FromConstant( 100 );

        {
            const Current expected = Current::FromConstant( 2.0f / 100 );
            EXPECT_EQ( expected, VoltageTo<Current>( voltage, shuntR ) );
            EXPECT_EQ( expected, VoltageTo<Current>( voltage, shuntRvl ) );
            EXPECT_EQ( expected, VoltageTo<Current>( voltage, shuntRH ) );
            EXPECT_EQ( expected, VoltageTo<Current>( voltageL, shuntR ) );
            EXPECT_EQ( expected, VoltageTo<Current>( voltageL, shuntRvl ) );
            EXPECT_EQ( expected, VoltageTo<Current>( voltageL, shuntRH ) );
            EXPECT_EQ( expected, VoltageTo<Current>( voltageVH, shuntR ) );
            EXPECT_EQ( expected, VoltageTo<Current>( voltageVH, shuntRvl ) );
            EXPECT_EQ( expected, VoltageTo<Current>( voltageVH, shuntRH ) );
        }
        {
            const CurrentBipolar expected = CurrentBipolar::FromConstant( 2.0f / 100 );
            EXPECT_EQ( expected, VoltageTo<CurrentBipolar>( voltage, shuntR ) );
            EXPECT_EQ( expected, VoltageTo<CurrentBipolar>( voltage, shuntRvl ) );
            EXPECT_EQ( expected, VoltageTo<CurrentBipolar>( voltage, shuntRH ) );
            EXPECT_EQ( expected, VoltageTo<CurrentBipolar>( voltageL, shuntR ) );
            EXPECT_EQ( expected, VoltageTo<CurrentBipolar>( voltageL, shuntRvl ) );
            EXPECT_EQ( expected, VoltageTo<CurrentBipolar>( voltageL, shuntRH ) );
            EXPECT_EQ( expected, VoltageTo<CurrentBipolar>( voltageVH, shuntR ) );
            EXPECT_EQ( expected, VoltageTo<CurrentBipolar>( voltageVH, shuntRvl ) );
            EXPECT_EQ( expected, VoltageTo<CurrentBipolar>( voltageVH, shuntRH ) );
        }
        {
            const CurrentUltraLow expected = CurrentUltraLow::FromConstant( 2.0f / 100 );
            EXPECT_EQ( expected, VoltageTo<CurrentUltraLow>( voltage, shuntR ) );
            EXPECT_EQ( expected, VoltageTo<CurrentUltraLow>( voltage, shuntRvl ) );
            EXPECT_EQ( expected, VoltageTo<CurrentUltraLow>( voltage, shuntRH ) );
            EXPECT_EQ( expected, VoltageTo<CurrentUltraLow>( voltageL, shuntR ) );
            EXPECT_EQ( expected, VoltageTo<CurrentUltraLow>( voltageL, shuntRvl ) );
            EXPECT_EQ( expected, VoltageTo<CurrentUltraLow>( voltageL, shuntRH ) );
            EXPECT_EQ( expected, VoltageTo<CurrentUltraLow>( voltageVH, shuntR ) );
            EXPECT_EQ( expected, VoltageTo<CurrentUltraLow>( voltageVH, shuntRvl ) );
            EXPECT_EQ( expected, VoltageTo<CurrentUltraLow>( voltageVH, shuntRH ) );
        }
        {
            const ResistanceSuperLow shuntRsl = ResistanceSuperLow::FromConstant( 1 );
            const Current expected = Current::FromConstant( 2 );
            const CurrentBipolar expectedBp = CurrentBipolar::FromConstant( 2 );

            EXPECT_EQ( expected, VoltageTo<Current>( voltage, shuntRsl ) );
            EXPECT_EQ( expectedBp, VoltageTo<CurrentBipolar>( voltageL, shuntRsl ) );
        }
    }
    {
        // Test extreme - this gives 0.0655 A (65.5 mA) which is CurrentUltraLow::Maximum
        const Voltage voltage = Voltage::FromConstant( 6.55f );
        const VoltageBipolarLong voltageL = VoltageBipolarLong::FromConstant( 6.55f );
        const Resistance shuntR = Resistance::FromConstant( 100 );
        const ResistanceVeryLow shuntRvl = ResistanceVeryLow::FromConstant( 100 );

        const VoltageVeryHigh voltageVH = VoltageVeryHigh::FromConstant( 65.5f );
        const ResistanceHigh shuntRH = ResistanceHigh::FromConstant( 1000 );

        const CurrentUltraLow expected = CurrentUltraLow::Maximum;
        EXPECT_EQ( expected, VoltageTo<CurrentUltraLow>( voltage, shuntR ) );
        EXPECT_EQ( expected, VoltageTo<CurrentUltraLow>( voltage, shuntRvl ) );
        EXPECT_EQ( expected, VoltageTo<CurrentUltraLow>( voltageL, shuntR ) );
        EXPECT_EQ( expected, VoltageTo<CurrentUltraLow>( voltageL, shuntRvl ) );

        EXPECT_EQ( expected, VoltageTo<CurrentUltraLow>( voltageVH, shuntRH ) );
    }
    {
        const Voltage voltage = Voltage::FromConstant( 2 );
        const Resistance shuntR = Resistance::FromConstant( 100 );

        // NotFitted maps to NotFitted
        EXPECT_EQ( Current::NotFitted, VoltageTo<Current>( Voltage{ Voltage::NotFitted }, shuntR ) );
        EXPECT_EQ( Current::NotFitted, VoltageTo<Current>( voltage, Resistance{ Resistance::NotFitted } ) );

        // OOR maps to Error
        EXPECT_EQ( Current::Error, VoltageTo<Current>( Voltage{ Voltage::Floating }, shuntR ) );
        EXPECT_EQ( Current::Error, VoltageTo<Current>( voltage, Resistance{ Resistance::Futile } ) );

        // No shunt maps to Error
        EXPECT_EQ( Current::Error, VoltageTo<Current>( voltage, Resistance{ 0 } ) );
        // No voltage maps to 0
        EXPECT_EQ( Current{ 0 }, VoltageTo<Current>( Voltage{ 0 }, shuntR ) );
    }
    {
        // Test out of type range

        // This will exceed 65.5 mA (CurrentUltraLow Maximum)
        EXPECT_EQ( CurrentUltraLow::Error, VoltageTo<CurrentUltraLow>( Voltage::FromConstant( 10 ), Resistance::FromConstant( 100 ) ) );
        // This will exceed 65.5 A (Current Maximum)
        EXPECT_EQ( Current::Error, VoltageTo<Current>( VoltageBipolarLong::FromConstant( 1000 ), ResistanceVeryLow::FromConstant( 10 ) ) );
        // This will exceed +32.5 A (CurrentBipolar Maximum)
        EXPECT_EQ( CurrentBipolar::Error, VoltageTo<CurrentBipolar>( VoltageBipolarLong::FromConstant( 3.3f ), ResistanceVeryLow::FromConstant( 0.1f ) ) );
        // This will exceed -32.5 A (CurrentBipolar Minimum)
        EXPECT_EQ( CurrentBipolar::Error, VoltageTo<CurrentBipolar>( VoltageBipolarLong::FromConstant( -3.3f ), ResistanceVeryLow::FromConstant( 0.1f ) ) );
    }
    {
        // Test extremes of scale factors

        // Highest V + Lowest I and R
        // 2000 V over 0.0001 Ohm => 20,000 KA
        EXPECT_EQ( CurrentUltraLow::Error,
                    VoltageTo<CurrentUltraLow>( VoltageBipolarLong{ VoltageBipolarLong::Maximum }, ResistanceSuperLow{ 1 } ) );
        // Highest V + Highest I and Lowest R
        // 2000 V over 0.0001 Ohm => 20,000 KA
        EXPECT_EQ( CurrentBipolarUltraHigh::Error,
                    VoltageTo<CurrentBipolarUltraHigh>( VoltageBipolarLong{ VoltageBipolarLong::Maximum }, ResistanceSuperLow{ 1 } ) );
        // 2000 V over 0.1234 Ohm => 16207 KA
        EXPECT_EQ( CurrentBipolarUltraHigh::FromConstant( 16207 ),
                    VoltageTo<CurrentBipolarUltraHigh>( VoltageBipolarLong{ VoltageBipolarLong::Maximum }, ResistanceSuperLow::FromConstant( 0.1234f ) ) );

        // Lowest V + Highest I and R
        // 1 mV over 655 KOhm = 0 A
        EXPECT_EQ( CurrentBipolarUltraHigh::FromConstant( 0 ),
                    VoltageTo<CurrentBipolarUltraHigh>( VoltageBipolar{ 1 }, ResistanceHigh{ ResistanceHigh::Maximum } ) );
        // 14 V over 10 Ohm = 1 A
        EXPECT_EQ( CurrentBipolarUltraHigh::FromConstant( 1 ),
                    VoltageTo<CurrentBipolarUltraHigh>( VoltageBipolar::FromConstant( 14 ), ResistanceHigh::FromConstant( 10 ) ) );
        // 15 V over 10 Ohm = 2 A
        EXPECT_EQ( CurrentBipolarUltraHigh::FromConstant( 2 ),
                    VoltageTo<CurrentBipolarUltraHigh>( VoltageBipolar::FromConstant( 15 ), ResistanceHigh::FromConstant( 10 ) ) );
        // -14 V over 10 Ohm = -1 A
        EXPECT_EQ( CurrentBipolarUltraHigh::FromConstant( -1 ),
                    VoltageTo<CurrentBipolarUltraHigh>( VoltageBipolar::FromConstant( -14 ), ResistanceHigh::FromConstant( 10 ) ) );
        // -15 V over 10 Ohm = -2 A
        EXPECT_EQ( CurrentBipolarUltraHigh::FromConstant( -2 ),
                    VoltageTo<CurrentBipolarUltraHigh>( VoltageBipolar::FromConstant( -15 ), ResistanceHigh::FromConstant( 10 ) ) );
    }
    {
        // Bipolar V to unipolar I gives absolute value
        EXPECT_EQ( Current::FromConstant( 12.345f ),
                    VoltageTo<Current>( VoltageBipolarLong::FromConstant( 1.2345f ), ResistanceVeryLow::FromConstant( 0.1f ) ) );
        EXPECT_EQ( Current::FromConstant( 23.456f ),
                    VoltageTo<Current>( VoltageBipolarLong::FromConstant( -2.3456f ), ResistanceVeryLow::FromConstant( 0.1f ) ) );
        EXPECT_EQ( CurrentBipolar::FromConstant( -23.456f ),
                    VoltageTo<CurrentBipolar>( VoltageBipolarLong::FromConstant( -2.3456f ), ResistanceVeryLow::FromConstant( 0.1f ) ) );
        EXPECT_EQ( Current::FromConstant( 12.34f ),
                    VoltageTo<Current>( VoltageBipolar::FromConstant( 1.234f ), ResistanceVeryLow::FromConstant( 0.1f ) ) );
        EXPECT_EQ( Current::FromConstant( 23.45f ),
                    VoltageTo<Current>( VoltageBipolar::FromConstant( -2.345f ), ResistanceVeryLow::FromConstant( 0.1f ) ) );
        EXPECT_EQ( CurrentBipolar::FromConstant( -23.45f ),
                    VoltageTo<CurrentBipolar>( VoltageBipolar::FromConstant( -2.345f ), ResistanceVeryLow::FromConstant( 0.1f ) ) );
    }
}

TEST_F( TestUtilities, TestScaleToVoltage )
{
    ResistanceHigh RHi = 0;
    ResistanceHigh RLo = 1;
    ResistanceHigh RIn = ResistanceHigh::NotFitted;
    Voltage volts = ScaleToVoltage( Convert::TypeTo<VoltageBipolarLong>( Voltage{ Voltage::Maximum } ), RHi, RLo, RIn );
    EXPECT_EQ( Voltage::Maximum, volts );

    volts = ScaleToVoltage( VoltageBipolarLong{ -1L }, RHi, RLo, RIn );
    EXPECT_EQ( Voltage::Minimum, volts );
}


TEST_F( TestUtilities, TestAdjustWithClampNoAdjustment )
{
    auto adjustee = Convert::IntegerTo<PercentageShort>( 50 );
    auto adjustment = Convert::IntegerTo<PercentageShortBipolar>( 0 );
    auto adjusted = AdjustWithClamp<PercentageShort>( adjustee, adjustment );
    auto result = Convert::ToInteger<uint32_t, PercentageShort>( adjusted );
    ASSERT_EQ( result, 50 );
}

TEST_F( TestUtilities, TestAdjustWithClampPositiveAdjustment )
{
    auto adjustee = Convert::IntegerTo<PercentageShort>( 50 );
    auto adjustment = Convert::IntegerTo<PercentageShortBipolar>( 20 );
    auto adjusted = AdjustWithClamp<PercentageShort>( adjustee, adjustment );
    auto result = Convert::ToInteger<uint32_t, PercentageShort>( adjusted );
    ASSERT_EQ( result, 60 );
}

TEST_F( TestUtilities, TestAdjustWithClampNegativeAdjustment )
{
    auto adjustee = Convert::IntegerTo<PercentageBipolar>( 50 );
    auto adjustment = Convert::IntegerTo<PercentageShortBipolar>( -20 );
    auto adjusted = AdjustWithClamp<PercentageBipolar>( adjustee, adjustment );
    auto result = Convert::ToInteger<uint32_t, PercentageBipolar>( adjusted );
    ASSERT_EQ( result, 40 );
}

TEST_F( TestUtilities, TestAdjustWithClampPositiveAdjustmentAlternateValue )
{
    auto adjustee = Convert::IntegerTo<PercentageShort>( 40 );
    auto adjustment = Convert::IntegerTo<PercentageShortBipolar>( 20 );
    auto adjusted = AdjustWithClamp<PercentageShort>( adjustee, adjustment );
    auto result = Convert::ToInteger<uint32_t, PercentageShort>( adjusted );
    ASSERT_EQ( result, 48 );
}

TEST_F( TestUtilities, TestAdjustWithClampNegativeAdjustmentAlternateValue )
{
    auto adjustee = Convert::IntegerTo<PercentageBipolar>( 40 );
    auto adjustment = Convert::IntegerTo<PercentageShortBipolar>( -20 );
    auto adjusted = AdjustWithClamp<PercentageBipolar>( adjustee, adjustment );
    auto result = Convert::ToInteger<uint32_t, PercentageBipolar>( adjusted );
    ASSERT_EQ( result, 32 );
}

TEST_F( TestUtilities, TestAdjustWithClampNegativeAdjustmentNegativeBipolar )
{
    auto adjustee = Convert::IntegerTo<PercentageBipolar>( -50 );
    auto adjustment = Convert::IntegerTo<PercentageShortBipolar>( -20 );
    auto adjusted = AdjustWithClamp<PercentageBipolar>( adjustee, adjustment );
    auto result = Convert::ToInteger<int32_t, PercentageBipolar>( adjusted );
    ASSERT_EQ( result, -60 );
}

TEST_F( TestUtilities, TestAdjustWithClampOverMaximum )
{
    auto adjustment = Convert::IntegerTo<PercentageShortBipolar>( 10 );
    auto adjusted = AdjustWithClamp<Voltage>( Voltage::Maximum, adjustment );
    ASSERT_EQ( adjusted, Voltage::Maximum );
}

TEST_F( TestUtilities, TestAdjustWithClampUnderMinimum )
{
    auto adjustment = Convert::IntegerTo<PercentageShortBipolar>( -10 );
    auto adjusted = AdjustWithClamp<AngleDegrees>( AngleDegrees::Minimum, adjustment );
    ASSERT_EQ( adjusted, AngleDegrees::Minimum );
}

TEST_F( TestUtilities, TestAdjustWithClampUnderMinimumBipolar )
{
    auto adjustment = Convert::IntegerTo<PercentageShortBipolar>( -10 );
    auto adjusted = AdjustWithClamp<CurrentBipolar>( CurrentBipolar::Minimum, adjustment );
    ASSERT_EQ( adjusted, CurrentBipolar::Minimum );
}

TEST_F( TestUtilities, TestAdjustWithClampAdjustError )
{
    auto adjustment = Convert::IntegerTo<PercentageShortBipolar>( -1 );
    auto adjusted = AdjustWithClamp<PercentageShort>( PercentageShort::Error, adjustment );
    ASSERT_EQ( adjusted, PercentageShort::Error );
}

TEST_F( TestUtilities, TestAdjustWithClampAdjustNotFitted )
{
    auto adjustment = Convert::IntegerTo<PercentageShortBipolar>( -1 );
    auto adjusted = AdjustWithClamp<PercentageShort>( PercentageShort::NotFitted, adjustment );
    ASSERT_EQ( adjusted, PercentageShort::NotFitted );
}


TEST_F( TestUtilities, TestToFriendlySerialNumberString )
{
    const char* presult = ToFriendlySerialNumberString( 19123456, 6 );
    EXPECT_STREQ( presult, "119123...456" );
    presult = ToFriendlySerialNumberString( 19123456, 5 );
    EXPECT_STREQ( presult, "11912...456" );
    presult = ToFriendlySerialNumberString( 19123456, 3 );
    EXPECT_STREQ( presult, "119...456" );
    presult = ToFriendlySerialNumberString( 19123456, 1 );
    EXPECT_STREQ( presult, "1...456" );
    presult = ToFriendlySerialNumberString( 20123456, 2 );
    EXPECT_STREQ( presult, "12...456" );
    presult = ToFriendlySerialNumberString( 20123456, 4 );
    EXPECT_STREQ( presult, "1201...456" );

    presult = ToFriendlySerialNumberString( 268435454, 6 );
    EXPECT_STREQ( presult, "268435...454" );
    presult = ToFriendlySerialNumberString( 268435098, 2 );
    EXPECT_STREQ( presult, "26...098" );
    presult = ToFriendlySerialNumberString( 123456789, 1 );
    EXPECT_STREQ( presult, "1...789" );
    presult = ToFriendlySerialNumberString( 1, 1 );
    EXPECT_STREQ( presult, "0...001" );
    presult = ToFriendlySerialNumberString( 1, 2 );
    EXPECT_STREQ( presult, "0...001" );
    presult = ToFriendlySerialNumberString( 1, 6 );
    EXPECT_STREQ( presult, "0...001" );

    presult = ToFriendlySerialNumberString( 12, 6 );
    EXPECT_STREQ( presult, "0...012" );
    presult = ToFriendlySerialNumberString( 8012, 6 );
    EXPECT_STREQ( presult, "8...012" );
    presult = ToFriendlySerialNumberString( 80012, 5 );
    EXPECT_STREQ( presult, "80...012" );
    presult = ToFriendlySerialNumberString( 800012, 4 );
    EXPECT_STREQ( presult, "800...012" );
    presult = ToFriendlySerialNumberString( 8765012, 3 );
    EXPECT_STREQ( presult, "876...012" );
    presult = ToFriendlySerialNumberString( 8765012, 1 );
    EXPECT_STREQ( presult, "8...012" );
    presult = ToFriendlySerialNumberString( 87654012, 2 );
    EXPECT_STREQ( presult, "18...012" );
}
