/// Basic CIUmainCalibration test
///
/// @file   TestCIUmainCalibration.cpp
/// @date   22/06/2016
///

// Includes
#include "gtest/gtest.h"

#include "AVX3Calibration/CIUMainCalibration.h"
#include "HJTypes/Types.h"
#include "HamRTime/ErrorNo.h"

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Types::HJTypes;

class TestCIUmainCalibration : public testing::Test
{
};

TEST_F( TestCIUmainCalibration, TestWin32Defaults )
{
    // NB - this has to all be in one test, because the CIUmainCalibration is
    // static so once Initialised cannot go back to unintialised, and there is no
    // guarantee about the order in which the test run.

    // Should be uinitialised initially
    ASSERT_EQ( CIUmainCalibration::Status, ErrorNotInitialised );

    // Check get error values when accessing fields before initialisation
    ASSERT_EQ( (AngleDegrees)CIUmainCalibration::Axis1RangeLow, AngleDegrees::Error );
    ASSERT_EQ( (AngleDegrees)CIUmainCalibration::Axis1RangeHigh, AngleDegrees::Error );
    ASSERT_EQ( (FieldValue)CIUmainCalibration::MLX1Low, FieldValue::Error );
    ASSERT_EQ( (SignalBipolar)CIUmainCalibration::Axis1Low, SignalBipolar::Error );
    ASSERT_EQ( (FieldValue)CIUmainCalibration::MLX1Mid, FieldValue::Error );
    ASSERT_EQ( (SignalBipolar)CIUmainCalibration::Axis1Mid, SignalBipolar::Error );
    ASSERT_EQ( (FieldValue)CIUmainCalibration::MLX1High, FieldValue::Error );
    ASSERT_EQ( (SignalBipolar)CIUmainCalibration::Axis1High, SignalBipolar::Error );
    ASSERT_EQ( (AngleDegrees)CIUmainCalibration::Axis2RangeLow, AngleDegrees::Error );
    ASSERT_EQ( (AngleDegrees)CIUmainCalibration::Axis2RangeHigh, AngleDegrees::Error );
    ASSERT_EQ( (FieldValue)CIUmainCalibration::MLX2Low, FieldValue::Error );
    ASSERT_EQ( (SignalBipolar)CIUmainCalibration::Axis2Low, SignalBipolar::Error );
    ASSERT_EQ( (FieldValue)CIUmainCalibration::MLX2Mid, FieldValue::Error );
    ASSERT_EQ( (SignalBipolar)CIUmainCalibration::Axis2Mid, SignalBipolar::Error );
    ASSERT_EQ( (FieldValue)CIUmainCalibration::MLX2High, FieldValue::Error );
    ASSERT_EQ( (SignalBipolar)CIUmainCalibration::Axis2High, SignalBipolar::Error );
    ASSERT_EQ( (Voltage)CIUmainCalibration::InternalADCVREF, Voltage::Error );

    // Do initialise
    CIUmainCalibration::Init();

    // Should be OK now
    ASSERT_EQ( CIUmainCalibration::Status, ErrorOK );

    const uint16_t axisRangeHighDefault = 150 * AngleDegrees::Scale;
    const uint16_t axisRangeLowDefault = 150 * AngleDegrees::Scale;
    const uint16_t fieldLowDefault = ( 0xFFFF / 2 ) - ((uint32_t)0xFFFF * 150uL / 360uL);
    const uint16_t fieldMidDefault = (0xFFFF / 2);
    const uint16_t fieldHighDefault = (0xFFFF / 2) + ((uint32_t)0xFFFF * 150uL / 360uL);
    const int16_t axisLowDefault = -102 * (int16_t)SignalBipolar::Scale;
    const int16_t axisMidDefault = 0 * SignalBipolar::Scale;
    const int16_t axisHighDefault = 102 * SignalBipolar::Scale;
    const uint16_t internalADCVREF = (uint16_t)( 3.3 * Voltage::Scale );

    // Check can access calibration values and get expected simulation defaults
    ASSERT_EQ( (AngleDegrees)CIUmainCalibration::Axis1RangeLow, axisRangeLowDefault );
    ASSERT_EQ( (AngleDegrees)CIUmainCalibration::Axis1RangeHigh, axisRangeHighDefault );
    ASSERT_EQ( (FieldValue)CIUmainCalibration::MLX1Low, fieldLowDefault );
    ASSERT_EQ( (SignalBipolar)CIUmainCalibration::Axis1Low, axisLowDefault );
    ASSERT_EQ( (FieldValue)CIUmainCalibration::MLX1Mid, fieldMidDefault );
    ASSERT_EQ( (SignalBipolar)CIUmainCalibration::Axis1Mid, axisMidDefault );
    ASSERT_EQ( (FieldValue)CIUmainCalibration::MLX1High, fieldHighDefault );
    ASSERT_EQ( (SignalBipolar)CIUmainCalibration::Axis1High, axisHighDefault );
    ASSERT_EQ( (AngleDegrees)CIUmainCalibration::Axis2RangeLow, AngleDegrees::NotFitted );
    ASSERT_EQ( (AngleDegrees)CIUmainCalibration::Axis2RangeHigh, AngleDegrees::NotFitted );
    ASSERT_EQ( (FieldValue)CIUmainCalibration::MLX2Low, FieldValue::Minimum );
    ASSERT_EQ( (SignalBipolar)CIUmainCalibration::Axis2Low, axisLowDefault );
    ASSERT_EQ( (FieldValue)CIUmainCalibration::MLX2Mid, FieldValue::Maximum / 2 );
    ASSERT_EQ( (SignalBipolar)CIUmainCalibration::Axis2Mid, axisMidDefault );
    ASSERT_EQ( (FieldValue)CIUmainCalibration::MLX2High, FieldValue::Maximum );
    ASSERT_EQ( (SignalBipolar)CIUmainCalibration::Axis2High, axisHighDefault );
    ASSERT_EQ( (Voltage)CIUmainCalibration::InternalADCVREF, internalADCVREF );

}
