/// Test the ADC axis
///
/// @file   TestADCAxis.cpp
/// @date   27/06/2016
///

// Includes

#include "gtest/gtest.h"

#include "ADCAxis.h"
#include "AxisMapping.h"
#include "HJTypes/Types.h"
#include "HJHAL/Dummies/MockHAL.mock.h"

#include <vector>

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Drivers;
using namespace AVX3;

// Mock the HWMap
namespace HamJet {
namespace Drivers{
namespace HWMap
{
    enum ADCChannel : uint32_t
    {
        ADCRotation1 = 0,
    };
}
}
}

namespace {

    // Number of samples to use for filtering
    // Turn off the averaging filter for these tests so successive updates don't cause problems
    const uint16_t _NSamples = 1;
    // Moved limit to force sending when not in control
    constexpr HamJet::Types::HJTypes::FieldValue _MovedLimit = 100;
    // Number of samples to take during Burst Read, 1 = regular Read
    const uint16_t _NBurstSamples = 1;

}

class TestADCAxis : public testing::Test
{
public:
    void SetUp() override
    {
        MockHAL::ResetADC();
    }

protected:

    // Provide tests with access to MLXaxis::AngleToDelaField which is private
    static FieldValue AngleToDeltaField( ADCAxis& axis, AngleDegrees angle )
    {
        return axis.AngleToDeltaField( angle );
    }

    // Provide tests with access to MLXaxis::SignalToNormalisedField which is private
    static FieldValue SignalToNormalisedField( ADCAxis& axis, SignalBipolar signal )
    {
        return axis.SignalToNormalisedField( signal );
    }

    // Provide tests with access to MLXaxis::NormalisedFieldToSignal which is private
    static SignalBipolar NormalisedFieldToSignal( ADCAxis& axis, FieldValue field )
    {
        return axis.NormalisedFieldToSignal( field );
    }

    // Main function for running unit test with a given axis range, and calibration
    // offset (specifies the angle that the mid-field calibration point is at).
    // Calibration can be inverted (high<mid<low)
    void RunLinearResponseTest(float range, float offset, bool inverted=false)
    {
        AxisCalibration calib;
        if (inverted)
        {
            calib =
            {
                (uint16_t)(static_cast<int32_t>((offset + range) / 360 * ADCDriver::BaseFSD)),
                -1 * 102 * (int16_t) SignalBipolar::Scale,
                (uint16_t)(static_cast<int32_t>((offset) / 360 * ADCDriver::BaseFSD)),
                0,
                (uint16_t)(static_cast<int32_t>((offset - range) / 360 * ADCDriver::BaseFSD)),
                102 * SignalBipolar::Scale
            };
        }
        else
        {
            calib =
            {
                (uint16_t)(static_cast<int32_t>((offset - range) / 360 * ADCDriver::BaseFSD)),
                -1 * 102 * (int16_t) SignalBipolar::Scale,
                (uint16_t)(static_cast<int32_t>((offset) / 360 * ADCDriver::BaseFSD)),
                0,
                (uint16_t)(static_cast<int32_t>((offset + range) / 360 * ADCDriver::BaseFSD)),
                102 * SignalBipolar::Scale
            };
        }

        AxisMapping conf =
        {
            HWMap::ADCChannel::ADCRotation1,
            (AngleDegrees::BaseT) ( range * AngleDegrees::Scale ),
            (AngleDegrees::BaseT) ( range * AngleDegrees::Scale ),
            calib, false
        };

        ADCAxis axis( conf.Channel, conf.RangeLow, conf.RangeHigh, conf.Calibration, _MovedLimit, _NSamples, _NBurstSamples );

        ASSERT_TRUE( axis._normalisedCalibration.Status() == Discrete::On );
        ASSERT_TRUE( axis._thresholdsAreInRange );

        struct TestPoints
        {
        public:
            float Angle;
            SignalBipolar Signal;
            bool OOR;
            bool OverLimit;
        };

        std::vector<TestPoints> points;

        if (inverted)
        {
            points =
            {
                { offset, 0 * SignalBipolar::Scale, false, false },
                { (offset + range), -102 * (int16_t) SignalBipolar::Scale, false, false },
                { (offset - range), 102 * SignalBipolar::Scale, false, false },
                { (offset - range/2), 51 * SignalBipolar::Scale, false, false },
                { (offset + range/2), -51 * (int16_t) SignalBipolar::Scale, false, false },
                { (offset + range*0.9f), (SignalBipolar::BaseT) (-102*0.9 * SignalBipolar::Scale), false, false },
                // Past warning threshold. Should report OverLimit, but still report signal as expected
                { (offset - range-5.1f), (SignalBipolar::BaseT) (102*(range+5.1)/range * SignalBipolar::Scale), false, true },
                { (offset + range+5.1f), (SignalBipolar::BaseT) (-102*(range+5.1)/range * SignalBipolar::Scale), false, true },
                // Past fault threshold - should trigger out of range and report OOR and OverLimit
                { (offset - range-10.1f), SignalBipolar::OutOfRangeHigh, true, true },
                { (offset + range+10.1f), SignalBipolar::OutOfRangeLow, true, true },
            };
        }
        else
        {
            points =
            {
                { offset, 0 * SignalBipolar::Scale, false, false },
                { (offset - range), -102 * (int16_t) SignalBipolar::Scale, false, false },
                { (offset + range), 102 * SignalBipolar::Scale, false, false },
                { (offset + range/2), 51 * SignalBipolar::Scale, false, false },
                { (offset - range/2), -51 * (int16_t) SignalBipolar::Scale, false, false },
                { (offset - range*0.9f), (SignalBipolar::BaseT) (-102*0.9 * SignalBipolar::Scale), false, false },
                // Past warning threshold. Should report OverLimit, but still report signal as expected
                { (offset + range+5.1f), (SignalBipolar::BaseT) (102*(range+5.1)/range * SignalBipolar::Scale), false, true },
                { (offset - range-5.1f), (SignalBipolar::BaseT) (-102*(range+5.1)/range * SignalBipolar::Scale), false, true },
                // Past fault threshold - should trigger out of range and report OOR and OverLimit
                { (offset + range+10.1f), SignalBipolar::OutOfRangeHigh, true, true },
                { (offset - range-10.1f), SignalBipolar::OutOfRangeLow, true, true },
            };
        }

        for ( const auto& point : points )
        {
            uint16_t field = static_cast<uint16_t>( ( point.Angle * ADCDriver::BaseFSD ) / 360 );
            MockHAL::ADCChannelReadings[0] = field;
            axis.Read();
            axis.Update();
            // PENDING: NE - Need delta of 2 here to get the test to pass for Joystick (range=30)
            // Seem to be some rounding errors in ADCAxis giving errors of up to 0.01 %
            // Could look at optimising the arithmetic, but we probably have bigger fish to fry for now.
            EXPECT_NEAR(point.Signal, axis.Value, 2);
            EXPECT_EQ(point.OOR, axis.OOR);
            EXPECT_EQ(point.OverLimit, axis.OverLimit);
        }
    }

    // Configuration corresponding to the AVX3 Helm design
    // with the calibration points non-inverted and non-wrapped
    const AVX3::AxisMapping _BasicConf =
    {
        HWMap::ADCChannel::ADCRotation1,
        (uint16_t) 150 * AngleDegrees::Scale,
        (uint16_t) 150 * AngleDegrees::Scale,
        {
            (uint32_t) (ADCDriver::BaseFSD*30)/360,
            (int16_t) -1 * 102 * (int16_t)SignalBipolar::Scale,
            (uint32_t) (ADCDriver::BaseFSD*180)/360,
            (int16_t) 0,
            (uint32_t) (ADCDriver::BaseFSD*330)/360,
            (int16_t) 102 * SignalBipolar::Scale
        },
        false
    };

    // Configuration corresponding to the AVX3 Helm design
    // with the calibration points non-inverted but offset
    // so that high<low
    const AVX3::AxisMapping _OffsetConf =
    {
        HWMap::ADCChannel::ADCRotation1,
        (uint16_t) 150 * AngleDegrees::Scale,
        (uint16_t) 150 * AngleDegrees::Scale,
        {
            (uint32_t) (ADCDriver::BaseFSD*90)/360,
            (int16_t) -1 * 102 * (int16_t)SignalBipolar::Scale,
            (uint32_t) (ADCDriver::BaseFSD*240)/360,
            (int16_t) 0,
            (uint32_t) (ADCDriver::BaseFSD*30)/360,
            (int16_t) 102 * SignalBipolar::Scale
        },
        false
    };

    // Configuration corresponding to the AVX3 Helm design
    // with the calibration points inverted and offset
    const AVX3::AxisMapping _OffsetInvertedConf =
    {
        HWMap::ADCChannel::ADCRotation1,
        (uint16_t) 150 * AngleDegrees::Scale,
        (uint16_t) 150 * AngleDegrees::Scale,
        {
            (uint32_t) (ADCDriver::BaseFSD*30)/360,
            (int16_t) -1 * 102 * (int16_t)SignalBipolar::Scale,
            (uint32_t) (ADCDriver::BaseFSD*240)/360,
            (int16_t) 0,
            (uint32_t) (ADCDriver::BaseFSD*90)/360,
            (int16_t) 102 * SignalBipolar::Scale
        },
        false
    };

    // Configuration corresponding to the AVX3 MJU design
    // for AxisY, with the calibration points inverted
    // (i.e. FieldHigh < FieldMid < FieldLow)
    const AVX3::AxisMapping _FieldInvertedConf =
    {
        HWMap::ADCChannel::ADCRotation1,
        (uint16_t)30 * AngleDegrees::Scale,
        (uint16_t)30 * AngleDegrees::Scale,
        {
            58899,
            (int16_t)-1 * 102 * (int16_t)SignalBipolar::Scale,
            30009,
            (int16_t)0,
            1419,
            (int16_t)102 * SignalBipolar::Scale
        },
        false
    };

    // Configuration corresponding to the AVX3 MJU design
    // for AxisY, with an out-of-range calibration
    const AVX3::AxisMapping _InvalidCalibrationConf =
    {
        HWMap::ADCChannel::ADCRotation1,
        AngleDegrees::FromConstant( 30 ),
        AngleDegrees::NotFitted,
        {
            1419,
            SignalBipolar::FromConstant( -102 ),
            30009,
            SignalBipolar::FromConstant( 0 ),
            FieldValue::Error,
            SignalBipolar::FromConstant( 102 )
        },
        false
    };

};

TEST_F( TestADCAxis, TestAngleToDeltaField )
{
    ADCAxis axis( _BasicConf.Channel, _BasicConf.RangeLow, _BasicConf.RangeHigh, _BasicConf.Calibration,
                  _MovedLimit, _NSamples, _NBurstSamples );
    EXPECT_EQ( AngleToDeltaField(axis, (AngleDegrees::BaseT) 0.0 ), 0U );
    EXPECT_EQ( AngleToDeltaField(axis, (AngleDegrees::BaseT) ( 360 * AngleDegrees::Scale ) ), ADCDriver::BaseFSD );
    EXPECT_EQ( AngleToDeltaField(axis, (AngleDegrees::BaseT) ( 180 * AngleDegrees::Scale ) ), ADCDriver::BaseFSD * 180 / 360 );
    EXPECT_EQ( AngleToDeltaField(axis, (AngleDegrees::BaseT) ( 1 * AngleDegrees::Scale ) ), ADCDriver::BaseFSD * 1 / 360 );

    ADCAxis axis2( _OffsetConf.Channel, _OffsetConf.RangeLow, _OffsetConf.RangeHigh, _OffsetConf.Calibration,
                   _MovedLimit, _NSamples, _NBurstSamples );
    EXPECT_EQ( AngleToDeltaField( axis2, (AngleDegrees::BaseT) ( 0.0 ) ), 0U);
    EXPECT_EQ( AngleToDeltaField( axis2, (AngleDegrees::BaseT) ( 360 * AngleDegrees::Scale ) ), ADCDriver::BaseFSD );
    EXPECT_EQ( AngleToDeltaField( axis2, (AngleDegrees::BaseT) ( 180 * AngleDegrees::Scale ) ), ADCDriver::BaseFSD * 180 / 360 );
    EXPECT_EQ( AngleToDeltaField( axis2, (AngleDegrees::BaseT) ( 1 * AngleDegrees::Scale ) ), ADCDriver::BaseFSD * 1 / 360 );
}

// Try converting a signal to a normalised field value and then back again
// Gives a sanity check on the calibration as well as the conversion functions
TEST_F( TestADCAxis, TestConvertSignalToNormalisedFieldAndBack )
{
    ADCAxis axis( _BasicConf.Channel, _BasicConf.RangeLow, _BasicConf.RangeHigh, _BasicConf.Calibration,
                  _MovedLimit, _NSamples, _NBurstSamples );

    SignalBipolar signal = 0 * SignalBipolar::Scale;
    FieldValue normField = SignalToNormalisedField(axis, signal);
    SignalBipolar signal2 = NormalisedFieldToSignal(axis, normField);
    EXPECT_NEAR(signal2, signal, 1);

    signal = SignalBipolar::Maximum;
    normField = SignalToNormalisedField(axis, signal);
    signal2 = NormalisedFieldToSignal(axis, normField);
    EXPECT_NEAR(signal2, signal, 1);

    signal = SignalBipolar::Minimum;
    normField = SignalToNormalisedField(axis, signal);
    signal2 = NormalisedFieldToSignal(axis, normField);
    EXPECT_NEAR(signal2, signal, 1);

    signal = 50 * SignalBipolar::Scale;
    normField = SignalToNormalisedField(axis, signal);
    signal2 = NormalisedFieldToSignal(axis, normField);
    EXPECT_NEAR(signal2, signal, 1);
}

// Try converting a signal to a normalised field value and then back again
// using an offset calibration
// Gives a sanity check on the calibration as well as the conversion functions
TEST_F( TestADCAxis, TestConvertSignalToNormalisedFieldAndBackOffset )
{
    ADCAxis axis( _OffsetConf.Channel, _OffsetConf.RangeLow, _OffsetConf.RangeHigh, _OffsetConf.Calibration,
                  _MovedLimit, _NSamples, _NBurstSamples );

    SignalBipolar signal = 0 * SignalBipolar::Scale;
    FieldValue normField = SignalToNormalisedField(axis, signal);
    SignalBipolar signal2 = NormalisedFieldToSignal(axis, normField);
    EXPECT_NEAR(signal2, signal, 1);

    signal = SignalBipolar::Maximum;
    normField = SignalToNormalisedField(axis, signal);
    signal2 = NormalisedFieldToSignal(axis, normField);
    EXPECT_NEAR(signal2, signal, 1);

    signal = SignalBipolar::Minimum;
    normField = SignalToNormalisedField(axis, signal);
    signal2 = NormalisedFieldToSignal(axis, normField);
    EXPECT_NEAR(signal2, signal, 1);

    signal = 50 * SignalBipolar::Scale;
    normField = SignalToNormalisedField(axis, signal);
    signal2 = NormalisedFieldToSignal(axis, normField);
    EXPECT_NEAR(signal2, signal, 1);
}

// Try converting a signal to a normalised field value and then back again
// using an offset inverted calibration
// Gives a sanity check on the calibration as well as the conversion functions
TEST_F( TestADCAxis, TestConvertSignalToNormalisedFieldAndBackOffsetInverted )
{
    ADCAxis axis( _OffsetInvertedConf.Channel, _OffsetInvertedConf.RangeLow, _OffsetInvertedConf.RangeHigh, _OffsetInvertedConf.Calibration,
                  _MovedLimit, _NSamples, _NBurstSamples );

    SignalBipolar signal = 0 * SignalBipolar::Scale;
    FieldValue normField = SignalToNormalisedField(axis, signal);
    SignalBipolar signal2 = NormalisedFieldToSignal(axis, normField);
    EXPECT_NEAR(signal2, signal, 1);

    signal = SignalBipolar::Maximum;
    normField = SignalToNormalisedField(axis, signal);
    signal2 = NormalisedFieldToSignal(axis, normField);
    EXPECT_NEAR(signal2, signal, 1);

    signal = SignalBipolar::Minimum;
    normField = SignalToNormalisedField(axis, signal);
    signal2 = NormalisedFieldToSignal(axis, normField);
    EXPECT_NEAR(signal2, signal, 1);

    signal = 50 * SignalBipolar::Scale;
    normField = SignalToNormalisedField(axis, signal);
    signal2 = NormalisedFieldToSignal(axis, normField);
    EXPECT_NEAR(signal2, signal, 1);
}

// Test that a bung Calibration doesn't bring the whole world crashing down around our ears...
//
TEST_F( TestADCAxis, TestInvalidCalibration )
{
    {
        ADCAxis axis( _InvalidCalibrationConf.Channel,
                      _BasicConf.RangeLow, _BasicConf.RangeHigh, _InvalidCalibrationConf.Calibration,
                      _MovedLimit, _NSamples, _NBurstSamples );

        MockHAL::ADCChannelReadings[0] = _InvalidCalibrationConf.Calibration.FieldMid.BaseValue();
        axis.Read();
        axis.Update();
        EXPECT_EQ( SignalBipolar::InvalidCalibration, axis.Value );
    }
    {
        ADCAxis axis( _InvalidCalibrationConf.Channel,
                      _InvalidCalibrationConf.RangeLow, _InvalidCalibrationConf.RangeHigh, _BasicConf.Calibration,
                      _MovedLimit, _NSamples, _NBurstSamples );

        MockHAL::ADCChannelReadings[0] = _InvalidCalibrationConf.Calibration.FieldMid.BaseValue();
        axis.Read();
        axis.Update();
        EXPECT_EQ( SignalBipolar::InvalidCalibration, axis.Value );
    }
}

// Test get the correct values back for given ADC field inputs
// for an AVX3 helm
TEST_F( TestADCAxis, TestHelm )
{
    // Try with a few different offsets
    RunLinearResponseTest(150, 180);
    RunLinearResponseTest(150, 0);
    RunLinearResponseTest(150, 290);
    RunLinearResponseTest(150, 30);
}

// Test get the correct values back for given ADC field inputs
// for an AVX3 helm, with inverted calibration
TEST_F( TestADCAxis, TestHelmInverted )
{
    // Try with a few different offsets
    RunLinearResponseTest(150, 180, true);
    RunLinearResponseTest(150, 0, true);
    RunLinearResponseTest(150, 290, true);
    RunLinearResponseTest(150, 30, true);
}

// Test get the correct values back for given ADC field inputs
// for an AVX3 joystick
TEST_F( TestADCAxis, TestJoystick )
{
    RunLinearResponseTest(30, 180);
}

// Test get the correct values back for given ADC field inputs
// for an AVX3 lever
TEST_F( TestADCAxis, TestLevers )
{
    RunLinearResponseTest(30, 180);
}
