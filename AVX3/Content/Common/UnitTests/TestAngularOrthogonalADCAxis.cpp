/// Test the ADC-based angular axis provided by orthogonal pair measurement class
///

// Includes

#include "gtest/gtest.h"

#include "AngularOrthogonalADCAxis.h"
#include "HJHAL/Dummies/MockHAL.mock.h"

using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Drivers;
using namespace AVX3;


// Mock the HWMap
namespace HamJet::Drivers::HWMap
{
    enum ADCChannel : uint32_t
    {
        ADCxCos = 0,
        ADCySin = 1,
    };
}


class TestAngularOrthogonalADCAxis : public testing::Test
{
public:
    void SetUp() override
    {
        MockHAL::ResetADC();
    }

};

TEST_F( TestAngularOrthogonalADCAxis, TestBasicZero )
{
    AngularOrthogonalADCAxis axis( HWMap::ADCChannel::ADCxCos, HWMap::ADCChannel::ADCySin, 1 );

    EXPECT_EQ( axis.Angle, AngleDegreesBipolar::Values::NotFitted );
    EXPECT_EQ( axis.Value, SignalBipolar::Values::NotFitted );
    EXPECT_EQ( axis.Field, FieldValue::Values::NotFitted );
    EXPECT_EQ( axis.Fault, false );
    EXPECT_EQ( axis.Changed, false );
    EXPECT_EQ( axis.OOR, false );
    EXPECT_EQ( axis.OverLimit, false );

    // Zero : X = 100% ; Y = 50%
    MockHAL::ADCChannelReadings[0] = ADCDriver::BaseFSD;
    MockHAL::ADCChannelReadings[1] = ADCDriver::BaseFSD / 2;
    axis.Read();
    axis.Update();
    EXPECT_EQ( axis.Angle, AngleDegreesBipolar::FromConstant( 0 ) );
    EXPECT_EQ( axis.Value, SignalBipolar::FromConstant( 0 ) );
    EXPECT_EQ( axis.Field, FieldValue::FromConstant( 32768 ) );
    EXPECT_EQ( axis.Fault, false );
    EXPECT_EQ( axis.Changed, true );
    EXPECT_EQ( axis.OOR, false );
    EXPECT_EQ( axis.OverLimit, false );

    axis.AcknowledgeChanged();
    EXPECT_EQ( axis.Changed, false );
    axis.Read();
    axis.Update();
    EXPECT_EQ( axis.Changed, false );
}

TEST_F( TestAngularOrthogonalADCAxis, TestKeyPoints )
{
    AngularOrthogonalADCAxis axis( HWMap::ADCChannel::ADCxCos, HWMap::ADCChannel::ADCySin, 1 );

    // Extremities...
    // +180 : X = 0% : Y = 50%
    MockHAL::ADCChannelReadings[0] = 0;
    MockHAL::ADCChannelReadings[1] = ADCDriver::BaseFSD / 2;
    axis.Read();
    axis.Update();
    EXPECT_EQ( axis.Angle, AngleDegreesBipolar::Maximum );
    EXPECT_EQ( axis.Value, SignalBipolar::NominalMaximum );
    EXPECT_EQ( axis.Field, FieldValue::Maximum );
    EXPECT_EQ( axis.Fault, false );
    EXPECT_EQ( axis.Changed, true );
    EXPECT_EQ( axis.OOR, false );
    EXPECT_EQ( axis.OverLimit, false );
    axis.AcknowledgeChanged();

    // -180 : X = 0% : Y = 50% - 1
    MockHAL::ADCChannelReadings[1] -= 1;
    axis.Read();
    axis.Update();
    EXPECT_EQ( axis.Angle, AngleDegreesBipolar::Minimum );
    EXPECT_EQ( axis.Value, SignalBipolar::NominalMinimum );
    EXPECT_EQ( axis.Field, FieldValue::Minimum );
    EXPECT_EQ( axis.Fault, false );
    EXPECT_EQ( axis.Changed, true );
    EXPECT_EQ( axis.OOR, false );
    EXPECT_EQ( axis.OverLimit, false );
    axis.AcknowledgeChanged();

    // Cross-Overs / Inflexion Points...
    // -90 : X = 50% ; Y = 0%
    MockHAL::ADCChannelReadings[0] = ADCDriver::BaseFSD / 2;
    MockHAL::ADCChannelReadings[1] = 0;
    axis.Read();
    axis.Update();
    EXPECT_EQ( axis.Angle, AngleDegreesBipolar::FromConstant( -90 ) );
    EXPECT_EQ( axis.Value, SignalBipolar::FromConstant( -50 ) );
    // Allow for integer maths...
    EXPECT_NEAR( axis.Field, FieldValue::Maximum / 4, 2 );
    EXPECT_EQ( axis.Fault, false );
    EXPECT_EQ( axis.Changed, true );
    EXPECT_EQ( axis.OOR, false );
    EXPECT_EQ( axis.OverLimit, false );
    axis.AcknowledgeChanged();

    // +90 : X = 50% ; Y = 100%
    MockHAL::ADCChannelReadings[1] = ADCDriver::BaseFSD;
    axis.Read();
    axis.Update();
    EXPECT_EQ( axis.Angle, AngleDegreesBipolar::FromConstant( 90 ) );
    EXPECT_EQ( axis.Value, SignalBipolar::FromConstant( 50 ) );
    // Allow for integer maths...
    EXPECT_NEAR( axis.Field, ( FieldValue::Maximum / 4 ) * 3, 2 );
    EXPECT_EQ( axis.Fault, false );
    EXPECT_EQ( axis.Changed, true );
    EXPECT_EQ( axis.OOR, false );
    EXPECT_EQ( axis.OverLimit, false );
}

TEST_F( TestAngularOrthogonalADCAxis, TestError )
{
    AngularOrthogonalADCAxis axis( HWMap::ADCChannel::ADCxCos, HWMap::ADCChannel::ADCySin, 1 );

    MockHAL::ADCChannelReadings[0] = ADCDriver::BaseFSD;
    MockHAL::ADCChannelReadings[1] = ADCDriver::BaseFSD / 2;
    axis.Read();
    axis.Update();
    EXPECT_EQ( axis.Angle, AngleDegreesBipolar::FromConstant( 0 ) );
    EXPECT_EQ( axis.Value, SignalBipolar::FromConstant( 0 ) );
    EXPECT_EQ( axis.Field, FieldValue::FromConstant( 32768 ) );
    EXPECT_EQ( axis.Fault, false );
    EXPECT_EQ( axis.Changed, true );
    EXPECT_EQ( axis.OOR, false );
    EXPECT_EQ( axis.OverLimit, false );
    axis.AcknowledgeChanged();
    EXPECT_EQ( axis.Changed, false );

    MockHAL::ADCChannelReadSuccess[0] = false;
    axis.Read();
    axis.Update();
    EXPECT_EQ( axis.Angle, AngleDegreesBipolar::Error );
    EXPECT_EQ( axis.Value, SignalBipolar::Error );
    EXPECT_EQ( axis.Field, FieldValue::Error );
    EXPECT_EQ( axis.Fault, true );
    EXPECT_EQ( axis.Changed, true );
    EXPECT_EQ( axis.OOR, false );
    EXPECT_EQ( axis.OverLimit, false );

    axis.Read();
    axis.Update();
    EXPECT_EQ( axis.Angle, AngleDegreesBipolar::Error );
    EXPECT_EQ( axis.Value, SignalBipolar::Error );
    EXPECT_EQ( axis.Field, FieldValue::Error );
    EXPECT_EQ( axis.Fault, true );
    EXPECT_EQ( axis.Changed, true );
    EXPECT_EQ( axis.OOR, false );
    EXPECT_EQ( axis.OverLimit, false );
    axis.AcknowledgeChanged();

    MockHAL::ADCChannelReadSuccess[0] = true;
    MockHAL::ADCChannelReadSuccess[1] = false;
    axis.Read();
    axis.Update();
    EXPECT_EQ( axis.Angle, AngleDegreesBipolar::Error );
    EXPECT_EQ( axis.Value, SignalBipolar::Error );
    EXPECT_EQ( axis.Field, FieldValue::Error );
    EXPECT_EQ( axis.Fault, true );
    EXPECT_EQ( axis.Changed, false );
    EXPECT_EQ( axis.OOR, false );
    EXPECT_EQ( axis.OverLimit, false );

    // Now come good again... Fault goes away and we see a 'Change'...
    MockHAL::ADCChannelReadSuccess[1] = true;
    axis.Read();
    axis.Update();
    EXPECT_EQ( axis.Angle, AngleDegreesBipolar::FromConstant( 0 ) );
    EXPECT_EQ( axis.Value, SignalBipolar::FromConstant( 0 ) );
    EXPECT_EQ( axis.Field, FieldValue::FromConstant( 32768 ) );
    EXPECT_EQ( axis.Fault, false );
    EXPECT_EQ( axis.Changed, true );
    EXPECT_EQ( axis.OOR, false );
    EXPECT_EQ( axis.OverLimit, false );
    axis.AcknowledgeChanged();
    EXPECT_EQ( axis.Changed, false );
}

TEST_F( TestAngularOrthogonalADCAxis, TestCalibrationNodeA )
{
    //   :  Lo  -  25%  -  50%  -  75%  -  Hi
    // X : 1024 - 16640 - 32256 - 47871 - 63487
    // Y : 2048 - 16384 - 30720 - 45055 - 59391
    AxisCalibration calX( FieldValue::FromConstant( 1024 ), SignalBipolar::FromConstant( -100 ),
                          FieldValue::FromConstant( 63487 ), SignalBipolar::FromConstant( 0 ) );
    AxisCalibration calY( FieldValue::FromConstant( 2048 ), SignalBipolar::FromConstant( -50 ),
                          FieldValue::FromConstant( 59391 ), SignalBipolar::FromConstant( 50 ) );
    AngularOrthogonalADCAxis axis( HWMap::ADCChannel::ADCxCos, HWMap::ADCChannel::ADCySin,
                                   1, calX, calY );

    // Zero : X = 100% ; Y = 50%
    MockHAL::ADCChannelReadings[0] = 63487;
    MockHAL::ADCChannelReadings[1] = 30720;
    axis.Read();
    axis.Update();
    EXPECT_EQ( axis.Angle, AngleDegreesBipolar::FromConstant( 0 ) );
    EXPECT_EQ( axis.Value, SignalBipolar::FromConstant( 0 ) );
    EXPECT_EQ( axis.Field, FieldValue::FromConstant( 32768 ) );
    EXPECT_EQ( axis.Fault, false );

    // Extremities...
    // +180 : X = 0% : Y = 50%
    MockHAL::ADCChannelReadings[0] = 1024;
    MockHAL::ADCChannelReadings[1] = 30720;
    axis.Read();
    axis.Update();
    EXPECT_EQ( axis.Angle, AngleDegreesBipolar::Maximum );
    EXPECT_EQ( axis.Value, SignalBipolar::NominalMaximum );
    EXPECT_EQ( axis.Field, FieldValue::Maximum );
    EXPECT_EQ( axis.Fault, false );

    // -180 : X = 0% : Y = 50% - 2
    MockHAL::ADCChannelReadings[1] -= 2;
    axis.Read();
    axis.Update();
    EXPECT_EQ( axis.Angle, AngleDegreesBipolar::Minimum );
    EXPECT_EQ( axis.Value, SignalBipolar::NominalMinimum );
    EXPECT_EQ( axis.Field, FieldValue::Minimum );
    EXPECT_EQ( axis.Fault, false );

    // Interesting points...
    // -120 : X = 25% ; Y = 6.7%
    MockHAL::ADCChannelReadings[0] = 16640;
    MockHAL::ADCChannelReadings[1] = (int32_t)( ( 0.067f * (59391 - 2048) ) + 2048 );
    axis.Read();
    axis.Update();
    EXPECT_EQ( axis.Angle, AngleDegreesBipolar::FromConstant( -120 ) );
    EXPECT_EQ( axis.Value, SignalBipolar::FromConstant( -66.667 ) );
    // Allow for integer maths...
    EXPECT_NEAR( axis.Field, FieldValue::Maximum / (360 / 60), 2 );
    EXPECT_EQ( axis.Fault, false );

    // +60 : X = 75% ; Y = 93.3%
    MockHAL::ADCChannelReadings[0] = 47871;
    MockHAL::ADCChannelReadings[1] = (int32_t)( ( 0.933f * ( 59391 - 2048 ) ) + 2048 );
    axis.Read();
    axis.Update();
    EXPECT_EQ( axis.Angle, AngleDegreesBipolar::FromConstant( 60 ) );
    // Allow for integer maths...
    EXPECT_NEAR( axis.Value, SignalBipolar::FromConstant( 33.333 ), 3 );
    // Allow for integer maths...
    EXPECT_NEAR( axis.Field, ( FieldValue::Maximum / ( 360 / 60 ) ) * 4, 3 );
    EXPECT_EQ( axis.Fault, false );
}

TEST_F( TestAngularOrthogonalADCAxis, TestCalibrationNodeB )
{
    //   :  Lo  -  25%  -  50%  -  75%  -  Hi
    // X : 1024 - 16640 - 32256 - 47871 - 63487
    // Y : 2048 - 16384 - 30720 - 45055 - 59391
    AxisCalibration calX( FieldValue::FromConstant( 1024 ), SignalBipolar::FromConstant( 0 ),
                          FieldValue::FromConstant( 63487 ), SignalBipolar::FromConstant( -100 ) );
    AxisCalibration calY( FieldValue::FromConstant( 2048 ), SignalBipolar::FromConstant( 50 ),
                          FieldValue::FromConstant( 59391 ), SignalBipolar::FromConstant( -50 ) );
    AngularOrthogonalADCAxis axis( HWMap::ADCChannel::ADCxCos, HWMap::ADCChannel::ADCySin,
                                   1, calX, calY );

    // I could either test this by inverting the ADC Readings and expecting the same Angles; or by using the same
    // ADC Readings and expecting Angle 180° out-of-phase.
    // I went with the latter 'cos it was simpler to implement at the time...

    // Zero => +180 : X = 100% ; Y = 50%
    MockHAL::ADCChannelReadings[0] = 63487;
    MockHAL::ADCChannelReadings[1] = 30720;
    axis.Read();
    axis.Update();
    EXPECT_EQ( axis.Angle, AngleDegreesBipolar::Maximum );
    EXPECT_EQ( axis.Value, SignalBipolar::NominalMaximum );
    EXPECT_EQ( axis.Field, FieldValue::Maximum );
    EXPECT_EQ( axis.Fault, false );

    // Extremities...
    // -180 : X = 100% : Y = 50% + 1
    MockHAL::ADCChannelReadings[1] += 1;
    axis.Read();
    axis.Update();
    EXPECT_EQ( axis.Angle, AngleDegreesBipolar::Minimum );
    EXPECT_EQ( axis.Value, SignalBipolar::NominalMinimum );
    EXPECT_EQ( axis.Field, FieldValue::Minimum );
    EXPECT_EQ( axis.Fault, false );

    // +180 => 0 : X = 0% : Y = 50%
    MockHAL::ADCChannelReadings[0] = 1024;
    MockHAL::ADCChannelReadings[1] = 30720;
    axis.Read();
    axis.Update();
    EXPECT_EQ( axis.Angle, AngleDegreesBipolar::FromConstant( 0 ) );
    EXPECT_EQ( axis.Value, SignalBipolar::FromConstant( 0 ) );
    EXPECT_EQ( axis.Field, FieldValue::FromConstant( 32768 ) );
    EXPECT_EQ( axis.Fault, false );

    // Interesting points...
    // -120 => +60 : X = 25% ; Y = 6.7%
    MockHAL::ADCChannelReadings[0] = 16640;
    MockHAL::ADCChannelReadings[1] = (int32_t)( ( 0.067f * ( 59391 - 2048 ) ) + 2048 );
    axis.Read();
    axis.Update();
    EXPECT_EQ( axis.Angle, AngleDegreesBipolar::FromConstant( 60 ) );
    // Allow for integer maths...
    EXPECT_NEAR( axis.Value, SignalBipolar::FromConstant( 33.333 ), 3 );
    // Allow for integer maths...
    EXPECT_NEAR( axis.Field, ( FieldValue::Maximum / ( 360 / 60 ) ) * 4, 3 );
    EXPECT_EQ( axis.Fault, false );

    // +60 => -120 : X = 75% ; Y = 93.3%
    MockHAL::ADCChannelReadings[0] = 47871;
    MockHAL::ADCChannelReadings[1] = (int32_t)( ( 0.933f * ( 59391 - 2048 ) ) + 2048 );
    axis.Read();
    axis.Update();
    EXPECT_EQ( axis.Angle, AngleDegreesBipolar::FromConstant( -120 ) );
    EXPECT_EQ( axis.Value, SignalBipolar::FromConstant( -66.667 ) );
    // Allow for integer maths...
    EXPECT_NEAR( axis.Field, FieldValue::Maximum / ( 360 / 60 ), 2 );
    EXPECT_EQ( axis.Fault, false );
}
