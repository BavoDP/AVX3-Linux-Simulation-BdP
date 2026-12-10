/// Test the Common PowerMonitor class
///

// Includes
#include "gtest/gtest.h"

#include "HJTypes/Types.h"
#include "HJHAL/HAL.h"
#include "HJHAL/Dummies/MockHAL.mock.h"

#include "PowerMonitor.h"

using namespace AVX3;
using namespace HamJet::Drivers;
using namespace HamJet::Types::HJTypes;


class TestPowerMonitor : public testing::Test
{
public:
    void SetUp() override
    {
        ResetMockedADCs();
    }

    // Mock the ADC Inputs
    static const HWMap::ADCChannel MockedVBus = HWMap::ADCChannel( 0 );
    static const HWMap::ADCChannel MockedVSense = HWMap::ADCChannel( 1 );
    static const HWMap::ADCChannel Mocked14V7 = HWMap::ADCChannel( 2 );

protected:

    static void ResetMockedADCs()
    {
        // Bus V on a mocked ISL28023 VBUS
        MockHAL::ADCChannelReadings[MockedVBus] = 0;
        MockHAL::ADCChannelReadSuccess[MockedVBus] = true;
        MockHAL::ADCChannelFullScaleVoltages[MockedVBus] = VoltageBipolarLong::FromConstant( 65.535f );
        // I Sense V on a mocked ISL28023 VSENSE
        MockHAL::ADCChannelReadings[MockedVSense] = 0;
        MockHAL::ADCChannelReadSuccess[MockedVSense] = true;
        MockHAL::ADCChannelFullScaleVoltages[MockedVSense] = VoltageBipolarLong::FromConstant( 0.065535f );
        // 14V7 on a mocked AD7327 ((thru a R-divider)
        MockHAL::ADCChannelReadings[Mocked14V7] = 0;
        MockHAL::ADCChannelReadSuccess[Mocked14V7] = true;
        MockHAL::ADCChannelFullScaleVoltages[Mocked14V7] = VoltageBipolarLong::FromConstant( 10 );
        // Match the mocked ADC drivers
        MockHAL::ADCDriverIsBipolar = true;
        // Note: This needs to be corrected when reading the Mocked AD7327 driver channel
        MockHAL::ADCDriverFSD = ADCDriver::BaseFSD;
    }
};


TEST_F( TestPowerMonitor, TestReadBusVoltage )
{
    constexpr auto Channel = MockedVBus;

    MockHAL::ADCChannelReadings[Channel] = -1;
    EXPECT_EQ( PowerMonitor::ReadVoltage( Channel ), Voltage::FromConstant( 0 ) );
    MockHAL::ADCChannelReadings[Channel] = 0;
    EXPECT_EQ( PowerMonitor::ReadVoltage( Channel ), Voltage::FromConstant( 0 ) );
    MockHAL::ADCChannelReadings[Channel] = 100;
    EXPECT_EQ( PowerMonitor::ReadVoltage( Channel ), Voltage::FromConstant( 0.1f ) );
    MockHAL::ADCChannelReadings[Channel] = 32767;
    EXPECT_EQ( PowerMonitor::ReadVoltage( Channel ), Voltage::FromConstant( 32.7674f ) );
    MockHAL::ADCChannelReadings[Channel] = 40000;
    EXPECT_EQ( PowerMonitor::ReadVoltage( Channel ), Voltage::FromConstant( 40 ) );
    MockHAL::ADCChannelReadings[Channel] = 65535;
    // We don't clamp-to-range - we return 'Error' for anything too big for Voltage type
    EXPECT_EQ( PowerMonitor::ReadVoltage( Channel ), Voltage::Error );
}

TEST_F( TestPowerMonitor, TestReadCurrent )
{
    constexpr auto Channel = MockedVSense;

    MockHAL::ADCChannelReadings[Channel] = -10;
    // Simulate a 0.1 Ohm resistor
    EXPECT_EQ( PowerMonitor::ReadCurrent( Channel, ResistanceSuperLow{ 1000 } ), CurrentBipolar::FromConstant( 0 ) );
    MockHAL::ADCChannelReadings[Channel] = -100;
    EXPECT_EQ( PowerMonitor::ReadCurrent( Channel, ResistanceSuperLow{ 1000 } ), CurrentBipolar::FromConstant( -0.001f ) );
    MockHAL::ADCChannelReadings[Channel] = -23456;
    EXPECT_EQ( PowerMonitor::ReadCurrent( Channel, ResistanceSuperLow{ 1000 } ), CurrentBipolar::FromConstant( -0.235f ) );

    MockHAL::ADCChannelReadings[Channel] = 0;
    // Simulate a 22 mOhm resistor
    EXPECT_EQ( PowerMonitor::ReadCurrent( Channel, ResistanceSuperLow{ 220 } ), CurrentBipolar::FromConstant( 0 ) );
    MockHAL::ADCChannelReadings[Channel] = 100;
    EXPECT_EQ( PowerMonitor::ReadCurrent( Channel, ResistanceSuperLow{ 220 } ), CurrentBipolar::FromConstant( 0.005f ) );
    MockHAL::ADCChannelReadings[Channel] = 1234;
    EXPECT_EQ( PowerMonitor::ReadCurrent( Channel, ResistanceSuperLow{ 220 } ), CurrentBipolar::FromConstant( 0.056f ) );
    MockHAL::ADCChannelReadings[Channel] = 23456;
    EXPECT_EQ( PowerMonitor::ReadCurrent( Channel, ResistanceSuperLow{ 220 } ), CurrentBipolar::FromConstant( 1.066f ) );
    MockHAL::ADCChannelReadings[Channel] = 65000;
    EXPECT_EQ( PowerMonitor::ReadCurrent( Channel, ResistanceSuperLow{ 220 } ), CurrentBipolar::FromConstant( 2.955f ) );
    MockHAL::ADCChannelReadings[Channel] = 80000;
    EXPECT_EQ( PowerMonitor::ReadCurrent( Channel, ResistanceSuperLow{ 220 } ), CurrentBipolar::FromConstant( 3.636f ) );
}

TEST_F( TestPowerMonitor, TestRead14v7Voltage )
{
    constexpr auto Channel = Mocked14V7;

    MockHAL::ADCChannelReadings[Channel] = -10;
    EXPECT_EQ( PowerMonitor::ReadVoltage( Channel, ResistanceHigh{ 10 }, ResistanceHigh{ 10 } ),
                                          Voltage::FromConstant( 0 ) );
    MockHAL::ADCChannelReadings[Channel] = 0;
    EXPECT_EQ( PowerMonitor::ReadVoltage( Channel, ResistanceHigh{ 10 }, ResistanceHigh{ 10 } ),
                                          Voltage::FromConstant( 0 ) );

    // Set FSD to match the mocked AD7327 driver channel
    MockHAL::ADCDriverFSD = 0x0FFF;
    // Mock 1V at the ADC => 2V "real"
    MockHAL::ADCChannelReadings[Channel] = 3277;
    EXPECT_EQ( PowerMonitor::ReadVoltage( Channel, ResistanceHigh{ 10 }, ResistanceHigh{ 10 } ),
                                          Voltage::FromConstant( 2 ) );
    // Mock 7v35 at the ADC => 14v7 "real"
    MockHAL::ADCChannelReadings[Channel] = 24084;
    EXPECT_EQ( PowerMonitor::ReadVoltage( Channel, ResistanceHigh{ 10 }, ResistanceHigh{ 10 } ),
                                          Voltage::FromConstant( 14.7f ) );
    // Full scale
    MockHAL::ADCChannelReadings[Channel] = 32767;
    EXPECT_EQ( PowerMonitor::ReadVoltage( Channel, ResistanceHigh{ 10 }, ResistanceHigh{ 10 } ),
                                          Voltage::FromConstant( 20 ) );
}
