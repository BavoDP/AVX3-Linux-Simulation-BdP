/// Test the AbsoluteSensor class
///
/// @file   TestAbsoluteSensor.cpp
/// @date   07/11/2018
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"

#include "AbsoluteSensor.h"
#include "HJHAL/Dummies/MockHAL.mock.h"

#include "HJDataUtilities/Convert.h"
#include "HJDataUtilities/DataHelpers.h"
#include "HamRTime/Math/Arithmetic.h"
#include "HJTypes/Types.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Drivers;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Math;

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
    //// mock the ADC channel
    HamJet::Drivers::HWMap::ADCChannel _mockedAbsoluteSensorChannel = HamJet::Drivers::HWMap::ADCChannel( 0 );
}

class TestAbsoluteSensor : public testing::Test
{
public:
    void SetUp() override
    {
        MockHAL::ResetADC();
    }

protected:
    Voltage _ADCVoltageRef = Convert::FloatTo<Voltage>(3.3f);

};

TEST_F( TestAbsoluteSensor, TestAbsoluteSensorVoltageReadings )
{
    // When1: Given valid sensor hardware settings and ADC channel readings
    // Then1: Sensor voltage reading is expected to be:
    //        (VRef) * (ADC reading / 0xFFFF) * ( (resistor H + resistor L) / (resistor L) ) / (Gain)

    // NOTE: the first two sets of values are to test maximum and minimum extreme
    float adcVoltageRefValues[] = { 65.5f, 0.001f, 5.0f, 65.0f, 3.3f };
    float resistorHighValues[] = { 655000.0f, 10.0f, 8000.0f, 10.0f, 100.0f };
    float resistorLowValues[] = { 10.0f, 655000.0f, 200000.0f, 200.0f, 5000.0f };
    float gainValues[] = { 0.001f, 10.0f, 65.5f, 1.0f, 3.14f };
    int32_t adcChannelReadings[] = { 0xFFFF, 0x0001, 0xFFFF, 0x1234, 0x0000 };

    AbsoluteSensorVoltage sensor( _mockedAbsoluteSensorChannel );
    for ( int i = 0; i < NUM_ELEMS( adcChannelReadings ); i++ )
    {
        Voltage adcVoltageRef = Convert::FloatTo<Voltage>( adcVoltageRefValues[i] );
        ResistanceHigh resistorHigh = Convert::FloatTo<ResistanceHigh>( resistorHighValues[i] );
        ResistanceHigh resistorLow = Convert::FloatTo<ResistanceHigh>( resistorLowValues[i] );
        Gain gain = Convert::FloatTo<Gain>( gainValues[i] );

        sensor.Configure( adcVoltageRef, resistorHigh, resistorLow, gain );

        ADCChannelReadings[0] = adcChannelReadings[i];
        sensor.Update();

        ASSERT_NEAR( sensor.Value(),
            Convert::FloatTo<Voltage>( adcVoltageRefValues[i] * ( (float)adcChannelReadings[i] / ( float )0xFFFF ) * ( ( resistorHighValues[i] + resistorLowValues[i] ) / resistorLowValues[i] ) / gainValues[i] ),
            Convert::FloatTo<Voltage>( 0.001f ) );
    }
}

TEST_F( TestAbsoluteSensor, TestAbsoluteSensorVoltageError )
{
    // When1: Given invalid sensor hardware settings or ADC channel readings
    // Then1: Sensor voltage reading is expected to be Voltage:Error

    // Data modified from TestAbsoluteSensorVoltageReadings
    // From left to right: ref voltage too high
    //                     resistor high too high
    //                     resistor low is zero
    //                     gain is zero
    //                     gain is too high

    float adcVoltageRefValues[] = { 99.9f, 0.001f, 5.0f, 65.0f, 3.3f };
    float resistorHighValues[] = { 655000.0f, 700000.0f, 8000.0f, 10.0f, 100.0f };
    float resistorLowValues[] = { 10.0f, 655000.0f, 0.0f, 200.0f, 5000.0f };
    float gainValues[] = { 0.001f, 10.0f, 0.5f, 0.0f, 6000.0f };
    int32_t adcChannelReadings[] = { 0xFFFF, 0x0001, 0xFFFF, 0x1234, 0x0000 };

    AbsoluteSensorVoltage sensor( _mockedAbsoluteSensorChannel );
    for ( int i = 0; i < NUM_ELEMS( adcChannelReadings ); i++ )
    {
        Voltage adcVoltageRef = Convert::FloatTo<Voltage>( adcVoltageRefValues[i] );
        ResistanceHigh resistorHigh = Convert::FloatTo<ResistanceHigh>( resistorHighValues[i] );
        ResistanceHigh resistorLow = Convert::FloatTo<ResistanceHigh>( resistorLowValues[i] );
        Gain gain = Convert::FloatTo<Gain>( gainValues[i] );

        sensor.Configure( adcVoltageRef, resistorHigh, resistorLow, gain );

        ADCChannelReadings[0] = adcChannelReadings[i];
        sensor.Update();

        ASSERT_EQ( sensor.Value(), Voltage::Error);
    }
}

TEST_F( TestAbsoluteSensor, TestAbsoluteSensorDiscreteReadings )
{
    // When1: Given valid sensor hardware settings and ADC channel readings
    // Then1: Sensor discrete reading is expected to be:
    //        0V --- Off --- |--- In-between = ERROR ---| --- On ---- Vcc

    float adcVoltageRefValues[] = { 65.5f, 12.0f, 5.0f, 65.0f, 3.3f };
    float onThresholdValues[] = { 2.5f, 10.0f, 4.0f, 30.f, 0.7f };
    float offThresholdValues[] = { 0.2f, 5.0f, 1.0f, 28.0f, 0.1f };
    float resistorHighValues[] = { 655000.0f, 0.0f, 0.0f, 0.0f, 0.0f };
    float resistorLowValues[] = { 10.0f, 9876.0f, 200000.0f, 200.0f, 5000.0f };
    float gainValues[] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };

    float inputVoltage[] = { 0.1f, 10.5f, 2.5f, 65.0f, 0.1f };
    Discrete expectedSensorValues[]{ Discrete::Off, Discrete::On, Discrete::Error, Discrete::On, Discrete::Off };

    AbsoluteSensorDiscrete sensor( _mockedAbsoluteSensorChannel );
    for ( int i = 0; i < NUM_ELEMS( inputVoltage ); i++ )
    {
        Voltage adcVoltageRef = Convert::FloatTo<Voltage>( adcVoltageRefValues[i] );
        Voltage onThreshold = Convert::FloatTo<Voltage> ( onThresholdValues[i] );
        Voltage offThreshold = Convert::FloatTo<Voltage>( offThresholdValues[i] );
        ResistanceHigh resistorHigh = Convert::FloatTo<ResistanceHigh>( resistorHighValues[i] );
        ResistanceHigh resistorLow = Convert::FloatTo<ResistanceHigh>( resistorLowValues[i] );
        Gain gain = Convert::FloatTo<Gain>( gainValues[i] );

        sensor.Configure( adcVoltageRef, onThreshold, offThreshold, resistorHigh, resistorLow, gain );

        ADCChannelReadings[0] = RoundToInt32( ( inputVoltage[i] / adcVoltageRefValues[i] ) * ( resistorLowValues[i] / ( resistorHighValues[i] + resistorLowValues[i] ) ) * gainValues[i] * 0xFFFF );
        sensor.Update();

        ASSERT_EQ( sensor.Value(), expectedSensorValues[i] );
    }
}

TEST_F( TestAbsoluteSensor, TestAbsoluteSensorDiscreteCorrectedVoltageOutOfRange )
{
    // When1: Given valid sensor hardware settings and a ADC channel reading to have
    //        a corrected (before voltage divider and gain applied) voltage that is greater
    //        than Voltage::Maximum.
    // Then1: Sensor discrete reading is expected to be Discrete::Error

    Voltage adcVoltageRef = Voltage::Maximum;
    Voltage onThreshold = Convert::FloatTo<Voltage>( 2.0f );
    Voltage offThreshold = Convert::FloatTo<Voltage>( 1.0f );
    ResistanceHigh resistorHigh = ResistanceHigh::Maximum;
    ResistanceHigh resistorLow = Convert::FloatTo<ResistanceHigh>( 10.0f );
    Gain gain = Convert::FloatTo<Gain>( 0.001f );

    AbsoluteSensorDiscrete sensor( _mockedAbsoluteSensorChannel );
    sensor.Configure( adcVoltageRef, onThreshold, offThreshold, resistorHigh, resistorLow, gain );

    // This will give 4290315500 volts
    ADCChannelReadings[0] = 0xFFFF;
    sensor.Update();

    ASSERT_EQ( sensor.Value(), Discrete::Error );
}

TEST_F( TestAbsoluteSensor, TestAbsoluteSensorDiscreteError )
{
    // When1: Given valid sensor hardware settings and ADC channel readings
    // Then1: Sensor discrete reading is expected to be Discrete::Error

    // Data modified from TestAbsoluteSensorDiscreteReadings
    // From left to right: resistor high too high
    //                     resistor low is zero
    //                     gain is zero
    //                     on threshold is too high
    //                     on threshold is less than off threshold

    float adcVoltageRefValues[] = { 65.5f, 12.0f, 5.0f, 65.0f, 3.3f };
    float onThresholdValues[] = { 2.5f, 10.0f, 4.0f, 100.0f, 0.1f };
    float offThresholdValues[] = { 0.2f, 5.0f, 1.0f, 28.0f, 0.5f };
    float resistorHighValues[] = { 755000.0f, 0.0f, 0.0f, 0.0f, 0.0f };
    float resistorLowValues[] = { 10.0f, 0.0f, 200000.0f, 200.0f, 5000.0f };
    float gainValues[] = { 1.0f, 1.0f, 0.0f, 1.0f, 1.0f };

    float inputVoltage[] = { 0.1f, 10.5f, 2.5f, 65.0f, 0.1f };
    Discrete expectedSensorValues[]{ Discrete::Error, Discrete::Error, Discrete::Error, Discrete::Error, Discrete::Error };

    AbsoluteSensorDiscrete sensor( _mockedAbsoluteSensorChannel );
    for ( int i = 0; i < NUM_ELEMS( inputVoltage ); i++ )
    {
        Voltage adcVoltageRef = Convert::FloatTo<Voltage>( adcVoltageRefValues[i] );
        Voltage onThreshold = Convert::FloatTo<Voltage>( onThresholdValues[i] );
        Voltage offThreshold = Convert::FloatTo<Voltage>( offThresholdValues[i] );
        ResistanceHigh resistorHigh = Convert::FloatTo<ResistanceHigh>( resistorHighValues[i] );
        ResistanceHigh resistorLow = Convert::FloatTo<ResistanceHigh>( resistorLowValues[i] );
        Gain gain = Convert::FloatTo<Gain>( gainValues[i] );

        sensor.Configure( adcVoltageRef, onThreshold, offThreshold, resistorHigh, resistorLow, gain );

        ADCChannelReadings[0] = RoundToInt32( ( inputVoltage[i] / adcVoltageRefValues[i] ) * ( resistorLowValues[i] / ( resistorHighValues[i] + resistorLowValues[i] ) ) * gainValues[i] * 0xFFFF );
        sensor.Update();

        ASSERT_EQ( sensor.Value(), expectedSensorValues[i] );
    }
}

TEST_F( TestAbsoluteSensor, TestAbsoluteSensorCurrentReadings )
{
    // When1: Given valid sensor hardware settings and ADC channel readings (not unplugged values)
    // Then1: Sensor current reading is expected to be:
    //         (Pin Voltage) / (Shunt Resistor)

    float adcVoltageRefValues[] = { 3.3f, 12.0f, 10.0f, 65.0f, 1.0f };
    float resistorHighValues[] = { 2000.0f, 8000.0f, 0.0f, 0.0f, 0.0f };
    float resistorLowValues[] = { 100000.0f, 9876.0f, 200000.0f, 200.0f, 5000.0f };
    float gainValues[] = { 6.0f, 4.0f, 1.0f, 0.9f, 1.0f };
    float resistorShuntValues[] = { 10.0f, 26.0f, 5.0f, 22.0f, 50.0f };
    float unpluggedThresholdLowValues[] = { 0.1f, 0.2f, 0.3f, 10.0f, 0.1f };
    float unpluggedThresholdHighValues[] = { 2.8f, 12.0f, 5.0f, 64.0f, 0.9f };

    int32_t adcChannelReadings[] = { 0x2000, 0x1010, 0xEEEE, 0x1234, 0xA000 };

    AbsoluteSensorCurrent sensor( _mockedAbsoluteSensorChannel );
    for ( int i = 0; i < NUM_ELEMS( adcChannelReadings ); i++ )
    {
        Voltage adcVoltageRef = Convert::FloatTo<Voltage>( adcVoltageRefValues[i] );
        ResistanceHigh resistorHigh = Convert::FloatTo<ResistanceHigh>( resistorHighValues[i] );
        ResistanceHigh resistorLow = Convert::FloatTo<ResistanceHigh>( resistorLowValues[i] );
        Gain gain = Convert::FloatTo<Gain>( gainValues[i] );
        ResistanceVeryLow resistorShunt = Convert::FloatTo<ResistanceVeryLow>( resistorShuntValues[i] );
        Voltage unpluggedThresholdLow = Convert::FloatTo<Voltage>( unpluggedThresholdLowValues[i] );
        Voltage unpluggedThresholdHigh = Convert::FloatTo<Voltage>( unpluggedThresholdHighValues[i] );

        sensor.Configure( adcVoltageRef, resistorHigh, resistorLow, gain, resistorShunt, unpluggedThresholdLow, unpluggedThresholdHigh );

        ADCChannelReadings[0] = adcChannelReadings[i];
        sensor.Update();

        float voltageValue = adcVoltageRefValues[i] * ( ( float )adcChannelReadings[i] / ( float )0xFFFF ) * ( ( resistorHighValues[i] + resistorLowValues[i] ) / resistorLowValues[i] ) / gainValues[i];
        float expectedCurrent = voltageValue / resistorShuntValues[i];

        ASSERT_NEAR( sensor.Value(),
                     Convert::FloatTo<CurrentUltraLow>( expectedCurrent ),
                     Convert::FloatTo<CurrentUltraLow>( 0.0001f ) );
    }
}

TEST_F( TestAbsoluteSensor, TestAbsoluteSensorCurrentOutOfRange )
{
    // When1: Given valid sensor hardware settings and a ADC channel reading to have
    //        a corrected (before voltage divider and gain applied) voltage that is greater
    //        than Voltage::Maximum.
    // Then1: sensor value is Current::Error

    Voltage adcVoltageRef = Voltage::Maximum;
    Voltage onThreshold = Convert::FloatTo<Voltage>( 2.0f );
    Voltage offThreshold = Convert::FloatTo<Voltage>( 1.0f );
    ResistanceHigh resistorHigh = ResistanceHigh::Maximum;
    ResistanceHigh resistorLow = Convert::FloatTo<ResistanceHigh>( 10.0f );
    Voltage unpluggedThresholdLow = Voltage::NotFitted;
    Voltage unpluggedThresholdHigh = Voltage::NotFitted;
    Gain gain = Convert::FloatTo<Gain>( 0.001f );
    ResistanceVeryLow resistorShunt = Convert::FloatTo<ResistanceVeryLow>( 0.01f );

    AbsoluteSensorCurrent sensor( _mockedAbsoluteSensorChannel );
    sensor.Configure( adcVoltageRef, resistorHigh, resistorLow, gain, resistorShunt, unpluggedThresholdLow, unpluggedThresholdHigh );

    // This will give 4290315500 volts
    ADCChannelReadings[0] = 0xFFFF;

    ASSERT_EQ( sensor.Value(), Current::Error );
}

TEST_F( TestAbsoluteSensor, TestAbsoluteSensorCurrentError )
{
    // When1: Given valid sensor hardware settings and ADC channel readings (not unplugged values)
    // Then1: Sensor current reading is expected to be CurrentUltraLow::Error

    // Data modified from TestAbsoluteSensorCurrentReadings
    // From left to right: resistor shunt too high
    //                     voltage reading is below unplugged threshold low
    //                     voltage reading is above unplugged threshold high
    float adcVoltageRefValues[] = { 3.3f, 12.0f, 10.0f };
    float resistorHighValues[] = { 2000.0f, 8000.0f, 0.0f };
    float resistorLowValues[] = { 100000.0f, 9876.0f, 200000.0f };
    float gainValues[] = { 1.0f, 2.0f, 1.0f, 0.001f };
    float resistorShuntValues[] = { 999999.0f, 26.0f, 5.0f };
    float unpluggedThresholdLowValues[] = { 0.1f, 0.2f, 0.3f };
    float unpluggedThresholdHighValues[] = { 2.8f, 12.0f, 5.0f };

    int32_t adcChannelReadings[] = { 0x2000, 0x0010, 0xFFEE };

    AbsoluteSensorCurrent sensor( _mockedAbsoluteSensorChannel );
    for ( int i = 0; i < NUM_ELEMS( adcChannelReadings ); i++ )
    {
        Voltage adcVoltageRef = Convert::FloatTo<Voltage>( adcVoltageRefValues[i] );
        ResistanceHigh resistorHigh = Convert::FloatTo<ResistanceHigh>( resistorHighValues[i] );
        ResistanceHigh resistorLow = Convert::FloatTo<ResistanceHigh>( resistorLowValues[i] );
        Gain gain = Convert::FloatTo<Gain>( gainValues[i] );
        ResistanceVeryLow resistorShunt = Convert::FloatTo<ResistanceVeryLow>( resistorShuntValues[i] );
        Voltage unpluggedThresholdLow = Convert::FloatTo<Voltage>( unpluggedThresholdLowValues[i] );
        Voltage unpluggedThresholdHigh = Convert::FloatTo<Voltage>( unpluggedThresholdHighValues[i] );

        sensor.Configure( adcVoltageRef, resistorHigh, resistorLow, gain, resistorShunt, unpluggedThresholdLow, unpluggedThresholdHigh );

        ADCChannelReadings[0] = adcChannelReadings[i];
        sensor.Update();

        ASSERT_EQ( sensor.Value(), CurrentUltraLow::Error );
    }
}


TEST_F( TestAbsoluteSensor, TestAbsoluteSensorCurrentReadingsClipped )
{
    // When1: Given valid sensor hardware settings and ADC channel readings with allowed range
    // Then1: Sensor current reading is expected to be:
    //         (Pin Voltage) / (Shunt Resistor)
    // When2: Given valid sensor hardware settings and ADC channel readings with outside allowed range
    // Then2: Sensor current reading is expected to be either clipped value or Error:

    float adcVoltageRefValues = 3.3f;
    float resistorHighValues = 2000.0f;
    float resistorLowValues = 100000.0f;
    float gainValues = 1.0f;
    float resistorShuntValues = 50.0f;
    float unpluggedThresholdLowValues = 0.1f;
    float unpluggedThresholdHighValues = 3.3f;

    Voltage adcVoltageRef = Convert::FloatTo<Voltage>( adcVoltageRefValues );
    ResistanceHigh resistorHigh = Convert::FloatTo<ResistanceHigh>( resistorHighValues );
    ResistanceHigh resistorLow = Convert::FloatTo<ResistanceHigh>( resistorLowValues );
    Gain gain = Convert::FloatTo<Gain>( gainValues );
    ResistanceVeryLow resistorShunt = Convert::FloatTo<ResistanceVeryLow>( resistorShuntValues );
    Voltage unpluggedThresholdLow = Convert::FloatTo<Voltage>( unpluggedThresholdLowValues );
    Voltage unpluggedThresholdHigh = Convert::FloatTo<Voltage>( unpluggedThresholdHighValues );

    float voltageGain = adcVoltageRefValues * ( ( resistorHighValues + resistorLowValues ) / resistorLowValues ) / gainValues;

    // in Amps
    float inputCurrents[] = { 0.005f, 0.019f, 0.01f, 0.0035f, 0.0205f, 0.002f, 0.022f };
    // in Amps
    CurrentUltraLow expectedCurrents[] = { Convert::FloatTo<CurrentUltraLow>( 0.005f ), Convert::FloatTo<CurrentUltraLow>( 0.019f ),
                                           Convert::FloatTo<CurrentUltraLow>( 0.01f ), Convert::FloatTo<CurrentUltraLow>( 0.004f ),
                                           Convert::FloatTo<CurrentUltraLow>( 0.02f ), CurrentUltraLow::Error, CurrentUltraLow::Error };

    AbsoluteSensorCurrent sensor( _mockedAbsoluteSensorChannel );
    for ( int i = 0; i < NUM_ELEMS( inputCurrents ); i++ )
    {
        sensor.Configure( adcVoltageRef, resistorHigh, resistorLow, gain, resistorShunt, unpluggedThresholdLow, unpluggedThresholdHigh );

        ADCChannelReadings[0] = (int32_t)(( ( inputCurrents[i] * resistorShuntValues ) / voltageGain ) * (float)0xFFFF);
        sensor.Update();

        ASSERT_NEAR( sensor.Value(),
            expectedCurrents[i],
            Convert::FloatTo<CurrentUltraLow>( 0.0001f ) );
    }
}

TEST_F( TestAbsoluteSensor, TestAbsoluteSensorResistanceReadings )
{
    // When1: Given valid sensor hardware settings and ADC channel readings (not unplugged values)
    // Then1: Sensor reading is expected to be:
    //         (Pin Voltage) * Gain + Offset

    float adcVoltageRefValues[] = { 3.3f, 12.0f, 10.0f, 65.0f, 1.0f };
    float voltageToResistanceGainValues[] = { 0.9f, 20.0, 65.0f, 1.0f, 10.0f };
    float voltageToResistanceOffsetValues[] = { 0.9f, 10.0f, 11.0f, 0.2f, 56.0f };
    float unpluggedThresholdLowValues[] = { 0.1f, 0.2f, 0.3f, 10.0f, 0.1f };
    float unpluggedThresholdHighValues[] = { 2.8f, 12.0f, 5.0f, 64.0f, 0.9f };

    int32_t adcChannelReadings[] = { 0x2000, 0x1010, 0xEEEE, 0xA234, 0xA000 };

    AbsoluteSensorResistance sensor( _mockedAbsoluteSensorChannel );
    for ( int i = 0; i < NUM_ELEMS( adcChannelReadings ); i++ )
    {
        Voltage adcVoltageRef = Convert::FloatTo<Voltage>( adcVoltageRefValues[i] );
        Gain voltageToResistanceGain = Convert::FloatTo<Gain>( voltageToResistanceGainValues[i] );
        ResistanceVeryLow voltageToResistanceOffset = Convert::FloatTo<ResistanceVeryLow>( voltageToResistanceOffsetValues[i] );
        Voltage unpluggedThresholdLow = Convert::FloatTo<Voltage>( unpluggedThresholdLowValues[i] );
        Voltage unpluggedThresholdHigh = Convert::FloatTo<Voltage>( unpluggedThresholdHighValues[i] );

        sensor.Configure( adcVoltageRef, voltageToResistanceGain, voltageToResistanceOffset, Discrete::On, unpluggedThresholdLow, unpluggedThresholdHigh );

        ADCChannelReadings[0] = adcChannelReadings[i];
        sensor.Update();

        float voltageValue = adcVoltageRefValues[i] * ( ( float )adcChannelReadings[i] / ( float )0xFFFF );
        float expectedResistance = ( voltageValue * voltageToResistanceGain + voltageToResistanceOffset ) / ResistanceVeryLow::Scale;

        EXPECT_NEAR( sensor.Value(),
            Convert::FloatTo<ResistanceVeryLow>( expectedResistance ),
            Convert::FloatTo<ResistanceVeryLow>( 0.1f ) );
    }
}

TEST_F( TestAbsoluteSensor, TestAbsoluteSensorResistanceReadingsNegativeOffset )
{
    // When1: Given valid sensor hardware settings and ADC channel readings (not unplugged values)
    // Then1: Sensor reading is expected to be:
    //         (Pin Voltage) * Gain - Offset

    float adcVoltageRefValues[] = { 3.3f, 12.0f, 10.0f, 65.0f, 1.0f };
    float voltageToResistanceGainValues[] = { 0.9f, 20.0, 65.0f, 1.0f, 10.0f };
    float voltageToResistanceOffsetValues[] = { 0.9f, 10.0f, 11.0f, 0.2f, 56.0f };
    float unpluggedThresholdLowValues[] = { 0.1f, 0.2f, 0.3f, 10.0f, 0.1f };
    float unpluggedThresholdHighValues[] = { 2.8f, 12.0f, 5.0f, 64.0f, 0.9f };

    int32_t adcChannelReadings[] = { 0x2000, 0x1010, 0xEEEE, 0xA234, 0xA000 };

    AbsoluteSensorResistance sensor( _mockedAbsoluteSensorChannel );
    for ( int i = 0; i < NUM_ELEMS( adcChannelReadings ); i++ )
    {
        Voltage adcVoltageRef = Convert::FloatTo<Voltage>( adcVoltageRefValues[i] );
        Gain voltageToResistanceGain = Convert::FloatTo<Gain>( voltageToResistanceGainValues[i] );
        ResistanceVeryLow voltageToResistanceOffset = Convert::FloatTo<ResistanceVeryLow>( voltageToResistanceOffsetValues[i] );
        Voltage unpluggedThresholdLow = Convert::FloatTo<Voltage>( unpluggedThresholdLowValues[i] );
        Voltage unpluggedThresholdHigh = Convert::FloatTo<Voltage>( unpluggedThresholdHighValues[i] );

        sensor.Configure( adcVoltageRef, voltageToResistanceGain, voltageToResistanceOffset, Discrete::Off, unpluggedThresholdLow, unpluggedThresholdHigh );

        ADCChannelReadings[0] = adcChannelReadings[i];
        sensor.Update();

        float voltageValue = adcVoltageRefValues[i] * ( (float) adcChannelReadings[i] / (float) 0xFFFF );
        float expectedResistance = ( voltageValue * voltageToResistanceGain - voltageToResistanceOffset ) / ResistanceVeryLow::Scale;

        ASSERT_NEAR( sensor.Value(),
            Convert::FloatTo<ResistanceVeryLow>( expectedResistance ),
            Convert::FloatTo<ResistanceVeryLow>( 0.1f ) );
    }
}

TEST_F( TestAbsoluteSensor, TestAbsoluteSensorResistanceOutOfRange )
{
    // When1: Given valid sensor hardware settings and ADC channel readings (not unplugged values)
    //        which will exceed the range of ResistanceVeryLow during calculation.
    // Then1: Sensor reading is expected to be Resistance::Error

    float adcVoltageRefValues[] = { 65.5f, 12.0f };
    float voltageToResistanceGainValues[] = { 65.5f, 0.01f };
    float voltageToResistanceOffsetValues[] = { 10.0f, 655.0f };
    float unpluggedThresholdLowValues[] = { 0.1f, 0.2f, 0.3f };
    float unpluggedThresholdHighValues[] = { 65.4f, 11.9f };

    int32_t adcChannelReadings[] = { 0xFF00, 0x1010 };

    AbsoluteSensorResistance sensor( _mockedAbsoluteSensorChannel );
    for ( int i = 0; i < NUM_ELEMS( adcChannelReadings ); i++ )
    {
        Voltage adcVoltageRef = Convert::FloatTo<Voltage>( adcVoltageRefValues[i] );
        Gain voltageToResistanceGain = Convert::FloatTo<Gain>( voltageToResistanceGainValues[i] );
        ResistanceVeryLow voltageToResistanceOffset = Convert::FloatTo<ResistanceVeryLow>( voltageToResistanceOffsetValues[i] );
        Voltage unpluggedThresholdLow = Convert::FloatTo<Voltage>( unpluggedThresholdLowValues[i] );
        Voltage unpluggedThresholdHigh = Convert::FloatTo<Voltage>( unpluggedThresholdHighValues[i] );

        sensor.Configure( adcVoltageRef, voltageToResistanceGain, voltageToResistanceOffset, Discrete::On, unpluggedThresholdLow, unpluggedThresholdHigh );

        ADCChannelReadings[0] = adcChannelReadings[i];
        sensor.Update();

        ASSERT_EQ( sensor.Value(), ResistanceVeryLow::Error );
    }
}

TEST_F( TestAbsoluteSensor, TestAbsoluteSensorResistanceError )
{
    // When1: Given valid sensor hardware settings and ADC channel readings (not unplugged values)
    // Then1: Sensor reading is expected to be Resistance::Error

    // Data modified from TestAbsoluteSensorResistanceReadings
    // From left to right: Gain is too high
    //                     Offset is too high
    //                     voltage reading is below unplugged threshold low
    //                     voltage reading is above unplugged threshold high
    float adcVoltageRefValues[] = { 3.3f, 12.0f, 10.0f, 65.0f };
    float voltageToResistanceGainValues[] = { 100.0f, 20.0, 65.0f, 1.0f };
    float voltageToResistanceOffsetValues[] = { 99.0f, 1000.0f, 11.0f, 0.2f };
    float unpluggedThresholdLowValues[] = { 0.1f, 0.2f, 0.3f, 10.0f };
    float unpluggedThresholdHighValues[] = { 2.8f, 12.0f, 5.0f, 64.0f };

    int32_t adcChannelReadings[] = { 0x2000, 0x1010, 0x0004, 0xFFF0 };

    AbsoluteSensorResistance sensor( _mockedAbsoluteSensorChannel );
    for ( int i = 0; i < NUM_ELEMS( adcChannelReadings ); i++ )
    {
        Voltage adcVoltageRef = Convert::FloatTo<Voltage>( adcVoltageRefValues[i] );
        Gain voltageToResistanceGain = Convert::FloatTo<Gain>( voltageToResistanceGainValues[i] );
        ResistanceVeryLow voltageToResistanceOffset = Convert::FloatTo<ResistanceVeryLow>( voltageToResistanceOffsetValues[i] );
        Voltage unpluggedThresholdLow = Convert::FloatTo<Voltage>( unpluggedThresholdLowValues[i] );
        Voltage unpluggedThresholdHigh = Convert::FloatTo<Voltage>( unpluggedThresholdHighValues[i] );

        sensor.Configure( adcVoltageRef, voltageToResistanceGain, voltageToResistanceOffset, Discrete::On, unpluggedThresholdLow, unpluggedThresholdHigh );

        ADCChannelReadings[0] = adcChannelReadings[i];
        sensor.Update();
        ASSERT_EQ( sensor.Value(), ResistanceVeryLow::Error );
    }
}