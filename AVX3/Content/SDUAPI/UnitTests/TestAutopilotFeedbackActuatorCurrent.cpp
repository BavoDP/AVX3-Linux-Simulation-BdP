/// Test the Current Autopilot Feedback Actuator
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

#include "AutopilotFeedbackActuatorCurrent.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::RTE::Math;
using namespace AVX3;

class TestAutopilotFeedbackActuatorCurrent : public testing::Test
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

const AutopilotFeedbackOutputHardware TestAutopilotFeedbackActuatorCurrent::MockOutputHardware
(
    HWMap::DACChannel::DACAPI_DAC1,
    HWMap::DACChannel::DACAPI_DAC2,
    HWMap::AACChannel::AACAPI_OUT,
    MockedActuatorDACSwitchChannel,
    MockedActuatorOpenDrainChannel
);


//WLF:-Not yet, but probably... HJ_CONTAINS_DEATH( TestAutopilotFeedbackActuatorCurrent );

TEST_F( TestAutopilotFeedbackActuatorCurrent, TestInstantiation )
{
    AutopilotFeedbackActuatorCurrent good( MockOutputHardware,
                                           {
                                                Convert::ConstantTo<CurrentUltraLow>( 0.004 ),
                                                Convert::ConstantTo<CurrentUltraLow>( 0.012),
                                                Convert::ConstantTo<CurrentUltraLow>( 0.020),
                                           } );

    EXPECT_EQ( good.TypeOfAutopilotFeedback(), AutopilotFeedbackType::Current );
    EXPECT_EQ( MockHAL::DACIsSet[0], false );
    EXPECT_EQ( MockHAL::DACIsSet[1], false );
    EXPECT_EQ( MockHAL::AACEnabled, false );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::FourToTwentyMilliAmps );
    EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorDACSwitchChannel], 0u );
    EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorDACSwitchChannel], 0uL );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorDACSwitchChannel], false );
    EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorOpenDrainChannel], 0u );
    EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorOpenDrainChannel], 0uL );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorOpenDrainChannel], false );
    EXPECT_EQ( good.Output(), PercentageBipolar::Error );
    EXPECT_EQ( good.MonitoredOutput(), SignalBipolar::Error );
    good.UpdateOutputMonitor();
    EXPECT_EQ( good.MonitoredOutput(), SignalBipolar::Error );
}

TEST_F( TestAutopilotFeedbackActuatorCurrent, TestBasic )
{
    AutopilotFeedbackActuatorCurrent good( MockOutputHardware,
                                           {
                                                Convert::ConstantTo<CurrentUltraLow>( 0.004 ),
                                                Convert::ConstantTo<CurrentUltraLow>( 0.012),
                                                Convert::ConstantTo<CurrentUltraLow>( 0.020),
                                           } );

    good.SetOutput( Convert::ConstantTo<PercentageBipolar>( 0 ) );
    EXPECT_EQ( MockHAL::DACIsSet[0], true );
    EXPECT_EQ( MockHAL::DACValues[0], ( DACDriver::BaseFSD / 2u ) + 1u );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::FourToTwentyMilliAmps );
    EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorDACSwitchChannel], 0u );
    EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorDACSwitchChannel], 0uL );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorDACSwitchChannel], false );
    EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorOpenDrainChannel], 0u );
    EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorOpenDrainChannel], 0uL );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorOpenDrainChannel], false );
    EXPECT_EQ( good.Output(), Convert::ConstantTo<PercentageBipolar>( 0 ) );
    good.UpdateOutputMonitor();
    EXPECT_EQ( good.MonitoredOutput(), Convert::ConstantTo<SignalBipolar>( 0 ) );

    good.SetOutput( PercentageBipolar::Minimum );
    EXPECT_EQ( MockHAL::DACValues[0], 0u );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::FourToTwentyMilliAmps );
    EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorDACSwitchChannel], 0u );
    EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorDACSwitchChannel], 0uL );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorDACSwitchChannel], false );
    EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorOpenDrainChannel], 0u );
    EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorOpenDrainChannel], 0uL );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorOpenDrainChannel], false );
    EXPECT_EQ( good.Output(), PercentageBipolar::Minimum );
    good.UpdateOutputMonitor();
    EXPECT_EQ( good.MonitoredOutput(), SignalBipolar::NominalMinimum );

    good.SetOutput( PercentageBipolar::Maximum );
    EXPECT_EQ( MockHAL::DACValues[0], DACDriver::BaseFSD );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::FourToTwentyMilliAmps );
    EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorDACSwitchChannel], 0u );
    EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorDACSwitchChannel], 0uL );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorDACSwitchChannel], false );
    EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorOpenDrainChannel], 0u );
    EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorOpenDrainChannel], 0uL );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorOpenDrainChannel], false );
    EXPECT_EQ( good.Output(), PercentageBipolar::Maximum );
    good.UpdateOutputMonitor();
    EXPECT_EQ( good.MonitoredOutput(), SignalBipolar::NominalMaximum );
}

TEST_F( TestAutopilotFeedbackActuatorCurrent, TestInverted )
{
    AutopilotFeedbackActuatorCurrent good( MockOutputHardware,
                                           {
                                                Convert::ConstantTo<CurrentUltraLow>( 0.020 ),
                                                Convert::ConstantTo<CurrentUltraLow>( 0.012),
                                                Convert::ConstantTo<CurrentUltraLow>( 0.004),
                                           } );

    good.SetOutput( Convert::ConstantTo<PercentageBipolar>( 0 ) );
    EXPECT_EQ( MockHAL::DACValues[0], ( DACDriver::BaseFSD / 2u ) + 1u );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::FourToTwentyMilliAmps );
    EXPECT_EQ( good.Output(), Convert::ConstantTo<PercentageBipolar>( 0 ) );
    good.UpdateOutputMonitor();
    EXPECT_EQ( good.MonitoredOutput(), Convert::ConstantTo<SignalBipolar>( 0 ) );

    good.SetOutput( PercentageBipolar::Minimum );
    EXPECT_EQ( MockHAL::DACValues[0], DACDriver::BaseFSD );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::FourToTwentyMilliAmps );
    EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorDACSwitchChannel], 0u );
    EXPECT_EQ( good.Output(), PercentageBipolar::Minimum );
    good.UpdateOutputMonitor();
    EXPECT_EQ( good.MonitoredOutput(), SignalBipolar::NominalMinimum );

    good.SetOutput( PercentageBipolar::Maximum );
    EXPECT_EQ( MockHAL::DACValues[0], 0u );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::FourToTwentyMilliAmps );
    EXPECT_EQ( good.Output(), PercentageBipolar::Maximum );
    good.UpdateOutputMonitor();
    EXPECT_EQ( good.MonitoredOutput(), SignalBipolar::NominalMaximum );

    good.SetOutput( Convert::ConstantTo<PercentageBipolar>( 50 ) );
    EXPECT_EQ( MockHAL::DACValues[0], ( DACDriver::BaseFSD / 4u ) + 1u );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::FourToTwentyMilliAmps );
    EXPECT_EQ( good.Output(), Convert::ConstantTo<PercentageBipolar>( 50 ) );
    good.UpdateOutputMonitor();
    EXPECT_EQ( good.MonitoredOutput(), Convert::ConstantTo<SignalBipolar>( 50 ) );

    good.SetOutput( Convert::ConstantTo<PercentageBipolar>( -50 ) );
    EXPECT_EQ( MockHAL::DACValues[0], ( DACDriver::BaseFSD * 3u / 4u ) );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::FourToTwentyMilliAmps );
    EXPECT_EQ( good.Output(), Convert::ConstantTo<PercentageBipolar>( -50 ) );
    good.UpdateOutputMonitor();
    EXPECT_EQ( good.MonitoredOutput(), Convert::ConstantTo<SignalBipolar>( -50 ) );
}

TEST_F( TestAutopilotFeedbackActuatorCurrent, TestDestruction )
{
    {
        AutopilotFeedbackActuatorCurrent good( MockOutputHardware,
                                               {
                                                   Convert::ConstantTo<CurrentUltraLow>( 0.004 ),
                                                   Convert::ConstantTo<CurrentUltraLow>( 0.012),
                                                   Convert::ConstantTo<CurrentUltraLow>( 0.020),
                                               } );

        good.SetOutput( Convert::ConstantTo<PercentageBipolar>( 50 ) );
        EXPECT_EQ( MockHAL::DACIsSet[0], true );
        EXPECT_EQ( MockHAL::DACValues[0], DACDriver::BaseFSD * 3750uL / 5000uL );
        EXPECT_EQ( MockHAL::DACIsSet[1], true );
        EXPECT_EQ( MockHAL::DACValues[1], MockHAL::DACValues[0] );
        EXPECT_EQ( MockHAL::AACEnabled, true );
        EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::FourToTwentyMilliAmps );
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
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::FourToTwentyMilliAmps );
    EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorDACSwitchChannel], 0u );
    EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorDACSwitchChannel], 0uL );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorDACSwitchChannel], false );
    EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorOpenDrainChannel], 0u );
    EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorOpenDrainChannel], 0uL );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorOpenDrainChannel], false );
}
