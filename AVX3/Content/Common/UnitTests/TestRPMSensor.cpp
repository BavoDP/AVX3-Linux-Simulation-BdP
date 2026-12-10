/// Test the RPMSensor class
///

// Includes
#include <gtest/gtest.h>

#include "RPMSensor.h"
#include "HJHAL/Dummies/MockHAL.mock.h"
#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Drivers;
using namespace HamJet::Data::Utilities;

using namespace MockHAL;


class TestRPMSensor : public testing::Test
{
public:

    static uint_fast8_t StoppedThreshold()
    {
        // If the implementation changes, the test should break.
        // This is preferable to forcing the class to be our friend.
        return 3;
    }

    void SetCounts( uint16_t rpm, uint32_t numCounts, ShaftDirection dir, uint32_t numFeatures =3 )
    {
        // This currently only works for 3 Jet Shaft features!
        ASSERT_EQ( numFeatures, 3 );

        NumCaptureCounts = numCounts;
        TotalCaptureCounts += numCounts;
        double modsFwd[3] = { 0.875, 1.0, 1.125 };
        double modsBkwd[3] = { 1.125, 1.0, 0.875 };

        uint32_t count = (uint32_t)( 60.0 * CaptureChannelFrequency / rpm / numFeatures);

        for (uint32_t i = 0; i < NumCaptureCounts; i++)
        {
            double alpha = 1.0;
            if (dir == ShaftDirection::Forward)
            {
                alpha = modsFwd[i % 3];
            }
            else if (dir == ShaftDirection::Reverse)
            {
                alpha = modsBkwd[i % 3];
            }
            else
            {
                // Leave 'alpha' as 1.0
            }
            CaptureCounts[i] = (uint16_t)(count * alpha);
        }
    }

    // Does the same as SetCounts but applies no modifiers for direction
    void SetCountsEquidistant( uint16_t rpm, uint32_t numCounts, uint32_t numFeatures =3 )
    {
        NumCaptureCounts = numCounts;
        TotalCaptureCounts += numCounts;

        uint32_t count = 0;
        //if rpm is zero this calculation divides by zero, so let's not do that
        if ( (rpm != 0) && (numFeatures != 0) )
        {
            count = (uint32_t)(60.0*CaptureChannelFrequency / rpm / numFeatures);
        }

        for (uint32_t i = 0; i < NumCaptureCounts; i++)
        {
            CaptureCounts[i] = (uint16_t)count;
        }
    }

protected:

    // Mock the capture channel
    static constexpr auto _MockedCaptureChannel = HamJet::Drivers::HWMap::CaptureChannel( 0 );
    static constexpr auto _MockedPulseInChannel = HamJet::Drivers::HWMap::PulseInChannel( 0 );

};


TEST_F( TestRPMSensor, TestConfigure )
{
    PulseSequenceBasedRPMSensor sensor;
    sensor.Assign( _MockedCaptureChannel );
    // Do not Configure yet

    ASSERT_EQ( sensor.Value(), RPM::Error );

    sensor.Update();
    ASSERT_EQ( sensor.Value(), RPM::Error );

    uint16_t rpm = 1000;

    SetCounts( rpm, NumStandardCounts, ShaftDirection::Unknown );
    sensor.Update();
    ASSERT_EQ( sensor.Value(), RPM::Error );

    sensor.Configure( NumStandardIntervals );

    ASSERT_EQ( sensor.Value(), RPM::Error );
    SetCounts( rpm, NumStandardCounts, ShaftDirection::Unknown );
    sensor.Update();
    ASSERT_NEAR( sensor.Value(), rpm*RPM::Scale, 1 );


    PulseSequenceBasedRPMSensor sensor2;
    sensor2.Assign( _MockedCaptureChannel );
    sensor2.Configure( NumStandardIntervals );

    ASSERT_EQ( sensor2.Value(), RPM::Error );
    SetCounts( rpm, NumStandardCounts, ShaftDirection::Unknown );
    sensor2.Update();
    ASSERT_NEAR( sensor2.Value(), rpm*RPM::Scale, 1 );

}


TEST_F(TestRPMSensor, TestRotatingConstantSpeed)
{
    PulseSequenceBasedRPMSensor sensor;
    sensor.Assign( _MockedCaptureChannel );
    sensor.Configure( NumStandardIntervals );

    uint16_t rpm = 1000;

    SetCounts(rpm, NumStandardCounts, ShaftDirection::Unknown);
    sensor.Update();
    ASSERT_NEAR(sensor.Value(), rpm*RPM::Scale, 1);

    SetCounts(rpm, NumStandardCounts, ShaftDirection::Forward);
    sensor.Update();
    ASSERT_NEAR(sensor.Value(), rpm*RPM::Scale, 1);

    SetCounts(rpm, NumStandardCounts, ShaftDirection::Reverse);
    sensor.Update();
    ASSERT_NEAR(sensor.Value(), rpm*RPM::Scale, 1);
}


TEST_F(TestRPMSensor, TestRotatingConstantSpeedEquidistant)
{
    PulseSequenceBasedRPMSensor sensor;
    sensor.Assign( _MockedCaptureChannel );
    sensor.Configure( NumStandardIntervals );

    uint16_t rpm = 1000;

    SetCountsEquidistant(rpm, NumStandardCounts);
    sensor.Update();
    ASSERT_NEAR(sensor.Value(), rpm*RPM::Scale, 1);

    SetCountsEquidistant(rpm, NumStandardCounts);
    sensor.Update();
    ASSERT_NEAR(sensor.Value(), rpm*RPM::Scale, 1);

    SetCountsEquidistant(rpm, NumStandardCounts);
    sensor.Update();
    ASSERT_NEAR(sensor.Value(), rpm*RPM::Scale, 1);
}


TEST_F(TestRPMSensor, TestStopped)
{
    PulseSequenceBasedRPMSensor sensor;
    sensor.Assign( _MockedCaptureChannel );
    sensor.Configure( NumStandardIntervals );

    SetCounts(0, 0, ShaftDirection::Forward);
    for (uint32_t i = 0; i < StoppedThreshold(); i++)
    {
        sensor.Update();
    }
    ASSERT_EQ(sensor.Value(), 0);
}


TEST_F(TestRPMSensor, TestStoppedEquidistant)
{
    PulseSequenceBasedRPMSensor sensor;
    sensor.Assign( _MockedCaptureChannel );
    sensor.Configure( NumStandardIntervals );

    SetCountsEquidistant(0, 0);
    for (uint32_t i = 0; i < StoppedThreshold(); i++)
    {
        sensor.Update();
    }
    ASSERT_EQ(sensor.Value(), 0);
}


TEST_F(TestRPMSensor, TestNoDataError)
{
    PulseSequenceBasedRPMSensor sensor;
    sensor.Assign( _MockedCaptureChannel );
    sensor.Configure( NumStandardIntervals );

    // Fill the buffer with zero counts
    SetCountsEquidistant( 0, CaptureCountBufferCapacity );
    sensor.Update();

    ASSERT_EQ(sensor.Value(), RPM::Error);
}


TEST_F(TestRPMSensor, TestStoppedUnder50RPM)
{
    PulseSequenceBasedRPMSensor sensor;
    sensor.Assign( _MockedCaptureChannel );
    sensor.Configure( NumStandardIntervals );

    uint16_t rpm = 2000;
    // Set next reads as under 50RPM
    SetCounts( rpm, NumStandardCounts, ShaftDirection::Forward );
    sensor.Update();
    ASSERT_NEAR( sensor.Value(), rpm * RPM::Scale, 1 );

    rpm = 49;
    // Set next reads as under 50RPM
    SetCounts(rpm, NumStandardCounts, ShaftDirection::Unknown);
    sensor.Update();
    ASSERT_EQ(sensor.Value(), 0);
}


TEST_F(TestRPMSensor, TestStoppedUnder50RPMEquidistant)
{
    PulseSequenceBasedRPMSensor sensor;
    sensor.Assign( _MockedCaptureChannel );
    sensor.Configure( NumStandardIntervals );

    uint16_t rpm = 2000;
    // Set next reads as under 50RPM
    SetCounts( rpm, NumStandardCounts, ShaftDirection::Forward );
    sensor.Update();
    ASSERT_NEAR( sensor.Value(), rpm * RPM::Scale, 1 );

    rpm = 49;
    // Set next reads as under 50RPM
    SetCountsEquidistant(rpm, NumStandardCounts);
    sensor.Update();
    ASSERT_EQ(sensor.Value(), 0);
}


TEST_F(TestRPMSensor, TestTooFast)
{
    PulseSequenceBasedRPMSensor sensor;
    sensor.Assign( _MockedCaptureChannel );
    sensor.Configure( NumStandardIntervals );

    uint16_t rpm = (RPM::Maximum / RPM::Scale) + 1;

    SetCounts(rpm, NumStandardCounts, ShaftDirection::Unknown);
    sensor.Update();
    ASSERT_EQ(sensor.Value(), RPM::Error);

    SetCounts(rpm, NumStandardCounts, ShaftDirection::Forward);
    sensor.Update();
    ASSERT_EQ(sensor.Value(), RPM::Error);

    SetCounts(rpm, NumStandardCounts, ShaftDirection::Reverse);
    sensor.Update();
    ASSERT_EQ(sensor.Value(), RPM::Error);
}


TEST_F(TestRPMSensor, TestTooFastEquidistant)
{
    PulseSequenceBasedRPMSensor sensor;
    sensor.Assign( _MockedCaptureChannel );
    sensor.Configure( NumStandardIntervals );

    uint16_t rpm = (RPM::Maximum / RPM::Scale) + 1;

    SetCountsEquidistant(rpm, NumStandardCounts);
    sensor.Update();
    ASSERT_EQ(sensor.Value(), RPM::Error);
}


TEST_F(TestRPMSensor, TestEquidistantPulses)
{
    PulseSequenceBasedRPMSensor sensor;
    sensor.Assign( _MockedCaptureChannel );
    sensor.Configure( NumStandardIntervals );

    uint16_t rpm = 1333;
    uint16_t rpm2 = 667;

    SetCounts(rpm, NumStandardCounts, ShaftDirection::Forward);
    sensor.Update();
    ASSERT_NEAR(sensor.Value(), rpm, 1);

    SetCountsEquidistant(rpm, NumStandardCounts);
    sensor.Update();
    ASSERT_NEAR(sensor.Value(), rpm, 1);

    SetCountsEquidistant(rpm2, NumStandardCounts);
    sensor.Update();
    ASSERT_NEAR(sensor.Value(), rpm2, 1);
}


TEST_F( TestRPMSensor, Test4Features )
{
    PulseSequenceBasedRPMSensor sensor;
    sensor.Assign( _MockedCaptureChannel );
    sensor.Configure( 4 );
    ASSERT_EQ( sensor.Value(), RPM::Error );

    uint16_t rpm = 1000;
    SetCountsEquidistant( rpm, 4 * NumCountsPerInterval, 4 );
    sensor.Update();
    ASSERT_NEAR( sensor.Value(), rpm, 1 );

    rpm = 1234;
    SetCountsEquidistant( rpm, 4 * NumCountsPerInterval, 4 );
    sensor.Update();
    ASSERT_NEAR( sensor.Value(), rpm, 2 );
}

TEST_F( TestRPMSensor, TestFrequencyBasedRPMSensor )
{
    FrequencyBasedRPMSensor sensor;
    sensor.Assign( _MockedPulseInChannel );
    sensor.Configure( Convert::ConstantTo<Gain>( 2.88 ),
                      Convert::ConstantTo<RPMBipolar>( 50 ) );

    MockHAL::PulseInFrequency[_MockedPulseInChannel] = 1000;
    sensor.Update();

    ASSERT_EQ( sensor.Value(), Convert::ConstantTo<RPM>( 2930 ) );
}

TEST_F( TestRPMSensor, TestFrequencyBasedRPMSensorNoOffset )
{
    FrequencyBasedRPMSensor sensor;
    sensor.Assign( _MockedPulseInChannel );
    sensor.Configure( Convert::ConstantTo<Gain>( 2.88 ),
                      RPMBipolar::NotFitted );

    MockHAL::PulseInFrequency[_MockedPulseInChannel] = 1000;
    sensor.Update();

    ASSERT_EQ( sensor.Value(), Convert::ConstantTo<RPM>( 2880 ) );
}

TEST_F( TestRPMSensor, TestFrequencyBasedRPMAlmostTooFast )
{
    FrequencyBasedRPMSensor sensor;
    sensor.Assign( _MockedPulseInChannel );
    sensor.Configure( Gain::Maximum,
                      RPMBipolar::NotFitted );
    // 123 * 65.5 = 8056.5 (in range)
    // 124 * 65.5 = 8122 (out of range)
    MockHAL::PulseInFrequency[_MockedPulseInChannel] = 123;
    sensor.Update();

    ASSERT_EQ( sensor.Value(), Convert::ConstantTo<RPM>( 8057 ) );
}

TEST_F( TestRPMSensor, TestFrequencyBasedRPMTooFast )
{
    FrequencyBasedRPMSensor sensor;
    sensor.Assign( _MockedPulseInChannel );
    sensor.Configure( Gain::Maximum,
                      RPMBipolar::NotFitted );

    // 123 * 65.5 = 8056.5 (in range)
    // 124 * 65.5 = 8122 (out of range)
    MockHAL::PulseInFrequency[_MockedPulseInChannel] = 124;
    sensor.Update();

    ASSERT_EQ( sensor.Value(), RPM::Error );
}

TEST_F( TestRPMSensor, TestFrequencyBasedRPMTooFastBecauseOffset )
{
    FrequencyBasedRPMSensor sensor;
    sensor.Assign( _MockedPulseInChannel );
    sensor.Configure( Gain::Maximum,
                      Convert::ConstantTo<RPMBipolar>( 44 ) );
    // 123 * 65.5 = 8056.5 (in range)
    // 124 * 65.5 = 8122 (out of range)
    MockHAL::PulseInFrequency[_MockedPulseInChannel] = 123;
    sensor.Update();
    // 8057 + 43 = 8101 = OOR
    ASSERT_EQ( sensor.Value(), RPM::Error );
}

TEST_F( TestRPMSensor, TestFrequencyBasedNoOverflow )
{
    FrequencyBasedRPMSensor sensor;
    sensor.Assign( _MockedPulseInChannel );
    sensor.Configure( Gain::Maximum,
                      RPMBipolar::Maximum );

    MockHAL::PulseInFrequency[_MockedPulseInChannel] = UINT32_MAX;
    sensor.Update();

    ASSERT_EQ( sensor.Value(), RPM::Error );
}