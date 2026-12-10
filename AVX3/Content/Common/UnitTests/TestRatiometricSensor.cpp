/// Test the RatiometricSensor class
///
/// @file   TestRatiometricSensor.cpp
/// @date   06/11/2018
///

// Includes
#include <gtest/gtest.h>
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"

#include "RatiometricSensor.h"
#include "HJHAL/Dummies/MockHAL.mock.h"

#include "HJDataUtilities/Convert.h"
#include "HJDataUtilities/DataHelpers.h"
#include "HJTypes/Types.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Drivers;
using namespace HamJet::Data::Utilities;

using namespace MockHAL;

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

namespace
{
    // mock the ADC channels
    HamJet::Drivers::HWMap::ADCChannel _mockedSensorChannel = HamJet::Drivers::HWMap::ADCChannel( 0 );
    HamJet::Drivers::HWMap::ADCChannel _mockedReferenceChannel = HamJet::Drivers::HWMap::ADCChannel( 1 );
}

class TestRatiometricSensor : public testing::Test
{
public:
    void SetUp() override
    {
        MockHAL::ResetADC();
    }
};

HJ_CONTAINS_DEATH( TestRatiometricSensor );

TEST_F( TestRatiometricSensor, TestSensorReadings )
{
    // When1: Assign ADC values to sensor and reference channels
    // Then1: Sensor reading is expected to be sensor/reference (or clamped to min/max if not valid)

    int32_t sensorADCChannelReadings[] =    { 0x0000, 0xFFFF, 0x0000, 0x1234, 0xFFFF, 0xFFFF, 0x0001 };
    int32_t referenceADCChannelReadings[] = { 0x0000, 0xFFFF, 0xFFFF, 0x9999, 0x0000, 0x0001, 0xFFFF };

    RatiometricSensor sensor( _mockedSensorChannel, _mockedReferenceChannel );
    for ( int i = 0; i < NUM_ELEMS( sensorADCChannelReadings ); i++ )
    {
        MockHAL::ADCChannelReadings[0] = sensorADCChannelReadings[i];
        MockHAL::ADCChannelReadings[1] = referenceADCChannelReadings[i];

        sensor.Update();

        ASSERT_EQ( sensor.Value(), Convert::FractionTo<Ratio>( ADCChannelReadings[0], ADCChannelReadings[1], true ));
    }
}

TEST_F( TestRatiometricSensor, TestInversionConfiguration )
{
    RatiometricSensor sensor( _mockedSensorChannel, _mockedReferenceChannel );

    // Inverted
    sensor.ValueInversion = Discrete::On;
    sensor.Update();
    ASSERT_EQ( sensor.Value(), Ratio::Minimum );

    // "Normal"
    sensor.ValueInversion = Discrete::Off;
    sensor.Update();
    ASSERT_EQ( sensor.Value(), Ratio::Maximum );

    // Invalidated by Error
    sensor.ValueInversion = Discrete::Error;
    sensor.Update();
    ASSERT_EQ( sensor.Value(), Ratio::Error );

    // Invalidated by NotFitted
    sensor.ValueInversion = Discrete::NotFitted;
    sensor.Update();
    ASSERT_EQ( sensor.Value(), Ratio::Error );
}

HJ_DEATH_TEST_F( TestRatiometricSensor, TestUnsupportedChannelReading )
{
    // WHEN1: Update is called with ADC resolution higher than 16bits or negative reading
    // THEN1: DEBUG_ASSERT is called. In Release mode, value is set to error
    int32_t sensorADCChannelReadings[] = { UINT16_MAX + 10, -0x0001 };
    int32_t referenceADCChannelReadings[] = { UINT16_MAX + 10, UINT16_MAX };

    RatiometricSensor sensor( _mockedSensorChannel, _mockedReferenceChannel );
    for ( int i = 0; i < NUM_ELEMS( sensorADCChannelReadings ); i++ )
    {
        MockHAL::ADCChannelReadings[0] = sensorADCChannelReadings[i];
        MockHAL::ADCChannelReadings[1] = referenceADCChannelReadings[i];

        ASSERT_HJ_DEBUG_ASSERTS( sensor.Update(); );

        ASSERT_EQ( sensor.Value(), Ratio::Error );
    }
}