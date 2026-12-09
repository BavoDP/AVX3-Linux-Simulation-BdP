/// Test the Voltage Autopilot Feedback Actuator
///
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

#include "AutopilotFeedbackActuatorVoltage.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::RTE::Math;
using namespace AVX3;

class TestAutopilotFeedbackActuatorVoltage : public testing::Test
{
public:
    void SetUp() override
    {
        ResetMockHAL();
    }

    static const AutopilotFeedbackOutputHardware MockOutputHardware;

    // Mock the actuator ADC channel
    static const HamJet::Drivers::HWMap::ADCChannel MockedActuatorADCChannel = HamJet::Drivers::HWMap::ADCChannel( 0 );

    // Mock the PWM Channels
    static const HamJet::Drivers::HWMap::PWMChannel MockedActuatorDACSwitchChannel = HamJet::Drivers::HWMap::PWMChannel( 0 );
    static const HamJet::Drivers::HWMap::PWMChannel MockedActuatorOpenDrainChannel = HamJet::Drivers::HWMap::PWMChannel( 1 );

protected:

    static void ResetMockHAL()
    {
        MockHAL::ResetDAC();
        MockHAL::ResetAAC();
        MockHAL::ResetPWM();
        MockHAL::ResetADC();
        // In reality this is 10 V, but in the tests we're using the full range up to 65535 (whereas the real ADC only goes to 32767)
        MockHAL::ADCChannelFullScaleVoltages[MockedActuatorADCChannel] = VoltageBipolarLong::FromConstant( 20 );
    }
};

const AutopilotFeedbackOutputHardware TestAutopilotFeedbackActuatorVoltage::MockOutputHardware
(
    HWMap::DACChannel::DACAPI_DAC1,
    HWMap::DACChannel::DACAPI_DAC2,
    HWMap::AACChannel::AACAPI_OUT,
    MockedActuatorDACSwitchChannel,
    MockedActuatorOpenDrainChannel
);


//WLF:-Not yet, but probably... HJ_CONTAINS_DEATH( TestAutopilotFeedbackActuatorVoltage );

TEST_F( TestAutopilotFeedbackActuatorVoltage, TestInstantiation )
{
    AutopilotFeedbackActuatorVoltage good( MockOutputHardware,
                                           {
                                                Convert::ConstantTo<VoltageBipolar>( 1.5 ),
                                                Convert::ConstantTo<VoltageBipolar>( 3.0 ),
                                                Convert::ConstantTo<VoltageBipolar>( 4.5 ),
                                           },
                                           MockedActuatorADCChannel );

    EXPECT_EQ( good.TypeOfAutopilotFeedback(), AutopilotFeedbackType::Voltage );
    EXPECT_EQ( MockHAL::DACIsSet[0], false );
    EXPECT_EQ( MockHAL::DACIsSet[1], false );
    EXPECT_EQ( MockHAL::AACEnabled, false );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::ZeroToFiveVolts );
    EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorDACSwitchChannel], 0u );
    EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorDACSwitchChannel], 0uL );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorDACSwitchChannel], false );
    EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorOpenDrainChannel], 0u );
    EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorOpenDrainChannel], 0uL );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorOpenDrainChannel], false );
    EXPECT_EQ( good.Output(), PercentageBipolar::Error );
    EXPECT_EQ( good.MonitoredOutput(), SignalBipolar::Error );
    EXPECT_EQ( good.MonitoredOutputVoltage(), VoltageBipolar::Error );
    MockHAL::ADCChannelReadings[0] = 0xFFFFu;
    good.UpdateOutputMonitor();
    EXPECT_EQ( good.MonitoredOutput(), SignalBipolar::OutOfRangeHigh );
    EXPECT_EQ( good.MonitoredOutputVoltage(), Convert::ConstantTo<VoltageBipolar>( 20 ) );
}

TEST_F( TestAutopilotFeedbackActuatorVoltage, TestBasic )
{
    AutopilotFeedbackActuatorVoltage good( MockOutputHardware,
                                           {
                                               Convert::ConstantTo<VoltageBipolar>( 1.5 ),
                                               Convert::ConstantTo<VoltageBipolar>( 3.0 ),
                                               Convert::ConstantTo<VoltageBipolar>( 4.5 )
                                           },
                                           MockedActuatorADCChannel );

    good.SetOutput( Convert::ConstantTo<PercentageBipolar>( 0 ) );
    EXPECT_EQ( MockHAL::DACIsSet[0], true );
    EXPECT_EQ( MockHAL::DACValues[0], DACDriver::BaseFSD * 3000uL / 5000uL );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::ZeroToFiveVolts );
    EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorDACSwitchChannel], 0u );
    EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorDACSwitchChannel], 0uL );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorDACSwitchChannel], false );
    EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorOpenDrainChannel], 0u );
    EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorOpenDrainChannel], 0uL );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorOpenDrainChannel], false );
    EXPECT_EQ( good.Output(), Convert::ConstantTo<PercentageBipolar>( 0 ) );
    MockHAL::ADCChannelReadings[0] = 9831; // (3000 / 20000 * 65535) + 1
    good.UpdateOutputMonitor();
    EXPECT_EQ( good.MonitoredOutput(), Convert::ConstantTo<SignalBipolar>( 0 ) );
    EXPECT_EQ( good.MonitoredOutputVoltage(), Convert::ConstantTo<VoltageBipolar>( 3.0 ) );

    good.SetOutput( PercentageBipolar::Minimum );
    EXPECT_EQ( MockHAL::DACValues[0], DACDriver::BaseFSD * 1500uL / 5000uL );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::ZeroToFiveVolts );
    EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorDACSwitchChannel], 0u );
    EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorDACSwitchChannel], 0uL );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorDACSwitchChannel], false );
    EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorOpenDrainChannel], 0u );
    EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorOpenDrainChannel], 0uL );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorOpenDrainChannel], false );
    EXPECT_EQ( good.Output(), PercentageBipolar::Minimum );
    MockHAL::ADCChannelReadings[0] = 4916; // (1500 / 20000 * 65535) + 1
    good.UpdateOutputMonitor();
    EXPECT_EQ( good.MonitoredOutput(), SignalBipolar::NominalMinimum );
    EXPECT_EQ( good.MonitoredOutputVoltage(), Convert::ConstantTo<VoltageBipolar>( 1.5 ) );

    good.SetOutput( PercentageBipolar::Maximum );
    EXPECT_EQ( MockHAL::DACValues[0], DACDriver::BaseFSD * 4500uL / 5000uL );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::ZeroToFiveVolts );
    EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorDACSwitchChannel], 0u );
    EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorDACSwitchChannel], 0uL );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorDACSwitchChannel], false );
    EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorOpenDrainChannel], 0u );
    EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorOpenDrainChannel], 0uL );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorOpenDrainChannel], false );
    EXPECT_EQ( good.Output(), PercentageBipolar::Maximum );
    MockHAL::ADCChannelReadings[0] = 14746; // (4500 / 20000 * 65535) + 1
    good.UpdateOutputMonitor();
    EXPECT_EQ( good.MonitoredOutput(), SignalBipolar::NominalMaximum );
    EXPECT_EQ( good.MonitoredOutputVoltage(), Convert::ConstantTo<VoltageBipolar>( 4.5 ) );
}

TEST_F( TestAutopilotFeedbackActuatorVoltage, TestInvertedBipolar )
{
    AutopilotFeedbackActuatorVoltage good( MockOutputHardware,
                                           {
                                               Convert::ConstantTo<VoltageBipolar>( 3.5 ),
                                               Convert::ConstantTo<VoltageBipolar>( 0.0 ),
                                               Convert::ConstantTo<VoltageBipolar>( -3.5 )
                                           },
                                           MockedActuatorADCChannel );

    good.SetOutput( Convert::ConstantTo<PercentageBipolar>( 0 ) );
    EXPECT_EQ( MockHAL::DACValues[0], ( DACDriver::BaseFSD * 5000uL / 10000uL ) + 1 );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::PlusMinusFiveVolts );
    EXPECT_EQ( good.Output(), Convert::ConstantTo<PercentageBipolar>( 0 ) );
    MockHAL::ADCChannelReadings[0] = 0;
    good.UpdateOutputMonitor();
    EXPECT_EQ( good.MonitoredOutput(), Convert::ConstantTo<SignalBipolar>( 0 ) );

    good.SetOutput( PercentageBipolar::Minimum );
    EXPECT_EQ( MockHAL::DACValues[0], ( DACDriver::BaseFSD * 8500uL / 10000uL ) + 1 );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::PlusMinusFiveVolts );
    EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorDACSwitchChannel], 0u );
    EXPECT_EQ( good.Output(), PercentageBipolar::Minimum );
    MockHAL::ADCChannelReadings[0] = 11469; // (3500 / 20000 * 65535) + 1
    good.UpdateOutputMonitor();
    EXPECT_EQ( good.MonitoredOutput(), SignalBipolar::NominalMinimum );

    good.SetOutput( PercentageBipolar::Maximum );
    EXPECT_EQ( MockHAL::DACValues[0], ( DACDriver::BaseFSD * 1500uL / 10000uL ) + 1 );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::PlusMinusFiveVolts );
    EXPECT_EQ( good.Output(), PercentageBipolar::Maximum );
    MockHAL::ADCChannelReadings[0] = -11469; // (-3500 / 20000 * 65535) - 1
    good.UpdateOutputMonitor();
    EXPECT_EQ( good.MonitoredOutput(), SignalBipolar::NominalMaximum );
}

TEST_F( TestAutopilotFeedbackActuatorVoltage, TestDestruction )
{
    {
        AutopilotFeedbackActuatorVoltage good( MockOutputHardware,
                                               {
                                                   Convert::ConstantTo<VoltageBipolar>( 1.5 ),
                                                   Convert::ConstantTo<VoltageBipolar>( 3.0 ),
                                                   Convert::ConstantTo<VoltageBipolar>( 4.5 )
                                               },
                                               MockedActuatorADCChannel );

        good.SetOutput( Convert::ConstantTo<PercentageBipolar>( 50 ) );
        EXPECT_EQ( MockHAL::DACIsSet[0], true );
        EXPECT_EQ( MockHAL::DACValues[0], DACDriver::BaseFSD * 3750uL / 5000uL );
        EXPECT_EQ( MockHAL::DACIsSet[1], true );
        EXPECT_EQ( MockHAL::DACValues[1], MockHAL::DACValues[0] );
        EXPECT_EQ( MockHAL::AACEnabled, true );
        EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::ZeroToFiveVolts );
        EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorDACSwitchChannel], 0u );
        EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorDACSwitchChannel], 0uL );
        EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorDACSwitchChannel], false );
        EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorOpenDrainChannel], 0u );
        EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorOpenDrainChannel], 0uL );
        EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorOpenDrainChannel], false );
        EXPECT_EQ( good.Output(), Convert::ConstantTo<PercentageBipolar>( 50 ) );
    }
    EXPECT_EQ( MockHAL::DACValues[0], 0u );
    EXPECT_EQ( MockHAL::DACValues[1], 0u );
    EXPECT_EQ( MockHAL::AACEnabled, false );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::ZeroToFiveVolts );
    EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorDACSwitchChannel], 0u );
    EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorDACSwitchChannel], 0uL );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorDACSwitchChannel], false );
    EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorOpenDrainChannel], 0u );
    EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorOpenDrainChannel], 0uL );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorOpenDrainChannel], false );
}
