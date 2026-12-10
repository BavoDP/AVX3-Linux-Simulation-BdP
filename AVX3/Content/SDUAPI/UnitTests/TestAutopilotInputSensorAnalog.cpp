/// Test the Analog Autopilot Input Sensor
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"
#include "Generated/HWMap.h"
#include "HJHAL/HAL.h"

#include "HJHAL/Dummies/MockHAL.mock.h"
#include "HamRTime/Math/Math.h"

#include "AutopilotInputSensorAnalog.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::RTE::Math;
using namespace AVX3;


class TestAutopilotInputSensorAnalog : public testing::Test
{
public:
    void SetUp() override
    {
        ResetTest();
    }

    // Mock the ADC Sensor Input
    static const HWMap::ADCChannel MockedRUDDER_IN = HWMap::ADCChannel( 0 );

protected:

    static void ResetTest()
    {
        MockHAL::ADCChannelReadings[0] = 0;
        MockHAL::ADCChannelReadSuccess[0] = true;
        MockHAL::ADCChannelFullScaleVoltages[0] = VoltageBipolarLong::FromConstant( 10 );
        // Mock to match AD7327
        MockHAL::ADCDriverIsBipolar = true;
        MockHAL::ADCDriverFSD = 0x0FFF;
    }
};


//WLF:-Not yet, but probably... HJ_CONTAINS_DEATH( TestAutopilotInputSensorAnalog );

TEST_F( TestAutopilotInputSensorAnalog, TestInstantiation )
{
    AutopilotInputSensorAnalog good( Convert::ConstantTo<VoltageBipolar>( -5.0 ),
                                    Convert::ConstantTo<VoltageBipolar>( 0.0 ),
                                    Convert::ConstantTo<VoltageBipolar>( 5.0 ),
                                    MockedRUDDER_IN );

    EXPECT_EQ( good.TypeOfAutopilotInput(), AutopilotInputType::Analog );
    EXPECT_EQ( good.Input(), SignalBipolar::Error );
    EXPECT_EQ( good.InputVoltage(), VoltageBipolar::Error );
}

TEST_F( TestAutopilotInputSensorAnalog, TestBasic )
{
    AutopilotInputSensorAnalog good( Convert::ConstantTo<VoltageBipolar>( -5.0 ),
        Convert::ConstantTo<VoltageBipolar>( 0.0 ),
        Convert::ConstantTo<VoltageBipolar>( 5.0 ),
        MockedRUDDER_IN );

    // ADC is 0 - Signal stays at '0' (REGARDLESS of 'Activated')
    good.UpdateInput( false );
    EXPECT_EQ( good.Input(), SignalBipolar( 0 ) );
    EXPECT_EQ( good.InputVoltage(), VoltageBipolar( 0 ) );
    good.UpdateInput( true );
    EXPECT_EQ( good.Input(), SignalBipolar( 0 ) );
    EXPECT_EQ( good.InputVoltage(), VoltageBipolar( 0 ) );

    // Set to 1V
    MockHAL::ADCChannelReadings[0] = (ADCDriver::BaseFSD / 2) / 10;
    good.UpdateInput( true );
    // Input should be +20%
    EXPECT_NEAR( good.Input(), Convert::ConstantTo<SignalBipolar>( 20 ), 10 );
    EXPECT_NEAR( good.InputVoltage(), Convert::ConstantTo<VoltageBipolar>( 1.0 ), 10 );

    // Set to -1V
    MockHAL::ADCChannelReadings[0] = (ADCDriver::BaseFSD / -2) / 10;
    good.UpdateInput( true );
    // Input should be -20%
    EXPECT_NEAR( good.Input(), Convert::ConstantTo<SignalBipolar>( -20 ), 10 );
    EXPECT_NEAR( good.InputVoltage(), Convert::ConstantTo<VoltageBipolar>( -1.0 ), 10 );

    // Set to 5V
    MockHAL::ADCChannelReadings[0] = (((int32_t)ADCDriver::BaseFSD * 5L) / 2) / 10;
    good.UpdateInput( true );
    // Input should be +100%
    EXPECT_NEAR( good.Input(), Convert::ConstantTo<SignalBipolar>( 100 ), 10 );
    EXPECT_NEAR( good.InputVoltage(), Convert::ConstantTo<VoltageBipolar>( 5.0 ), 10 );

    // Set to -5V
    MockHAL::ADCChannelReadings[0] = (((int32_t)ADCDriver::BaseFSD * 5L) / -2) / 10;
    good.UpdateInput( true );
    // Input should be -100%
    EXPECT_NEAR( good.Input(), Convert::ConstantTo<SignalBipolar>( -100 ), 10 );
    EXPECT_NEAR( good.InputVoltage(), Convert::ConstantTo<VoltageBipolar>( -5.0 ), 10 );

    // Set to 5.2V
    MockHAL::ADCChannelReadings[0] = (((int32_t)ADCDriver::BaseFSD * 52L) / 2) / 100;
    good.UpdateInput( true );
    // Input should be +104%
    EXPECT_NEAR( good.Input(), Convert::ConstantTo<SignalBipolar>( 104 ), 10 );
    EXPECT_NEAR( good.InputVoltage(), Convert::ConstantTo<VoltageBipolar>( 5.2 ), 10 );

    // Set to -5.2V
    MockHAL::ADCChannelReadings[0] = (((int32_t)ADCDriver::BaseFSD * 52L) / -2) / 100;
    good.UpdateInput( true );
    // Input should be -104%
    EXPECT_NEAR( good.Input(), Convert::ConstantTo<SignalBipolar>( -104 ), 10 );
    EXPECT_NEAR( good.InputVoltage(), Convert::ConstantTo<VoltageBipolar>( -5.2 ), 10 );

    // Set to 6.1V
    MockHAL::ADCChannelReadings[0] = (((int32_t)ADCDriver::BaseFSD * 61L) / 2) / 100;
    good.UpdateInput( true );
    // Input should be Out-Of-Range-High
    EXPECT_EQ( good.Input(), SignalBipolar::OutOfRangeHigh );
    EXPECT_NEAR( good.InputVoltage(), Convert::ConstantTo<VoltageBipolar>( 6.1 ), 10 );

    // Set to -6.1V
    MockHAL::ADCChannelReadings[0] = (((int32_t)ADCDriver::BaseFSD * 61L) / -2) / 100;
    good.UpdateInput( true );
    // Input should be Out-Of-Range-Low
    EXPECT_EQ( good.Input(), SignalBipolar::OutOfRangeLow );
    EXPECT_NEAR( good.InputVoltage(), Convert::ConstantTo<VoltageBipolar>( -6.1 ), 10 );
}
