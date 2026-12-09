/// Test the PWM Autopilot Feedback Actuator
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

#include "AutopilotFeedbackActuatorPWM.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::RTE::Math;
using namespace AVX3;

class TestAutopilotFeedbackActuatorPWM : public testing::Test
{
public:
    void SetUp() override
    {
        ResetMockHAL();
    }

    static const AutopilotFeedbackOutputHardware MockOutputHardware;

    // Mock the PWM Channels
    static const HamJet::Drivers::HWMap::PWMChannel MockedActuatorDACSwitchChannel = HamJet::Drivers::HWMap::PWMChannel( 0 );
    static const HamJet::Drivers::HWMap::PWMChannel MockedActuatorOpenDrainChannel = HamJet::Drivers::HWMap::PWMChannel( 1 );

protected:

    static void ResetMockHAL()
    {
        MockHAL::ResetDAC();
        MockHAL::ResetAAC();
        MockHAL::ResetPWM();
    }
};

const AutopilotFeedbackOutputHardware TestAutopilotFeedbackActuatorPWM::MockOutputHardware
(
    HWMap::DACChannel::DACAPI_DAC1,
    HWMap::DACChannel::DACAPI_DAC2,
    HWMap::AACChannel::AACAPI_OUT,
    MockedActuatorDACSwitchChannel,
    MockedActuatorOpenDrainChannel
);


//WLF:-Not yet, but probably... HJ_CONTAINS_DEATH( TestAutopilotFeedbackActuatorPWM );

TEST_F( TestAutopilotFeedbackActuatorPWM, TestInstantiation )
{
    AutopilotFeedbackActuatorPWM good( MockOutputHardware,
                                       {
                                            Convert::ConstantTo<PercentageUnipolar>( 10 ),
                                            Convert::ConstantTo<PercentageUnipolar>( 50 ),
                                            Convert::ConstantTo<PercentageUnipolar>( 90 )
                                       },
                                       Convert::ConstantTo<Frequency>( 500 ),
                                       Convert::ConstantTo<VoltageBipolar>( 9 ) );

    EXPECT_EQ( good.TypeOfAutopilotFeedback(), AutopilotFeedbackType::PWM );
    EXPECT_EQ( MockHAL::DACIsSet[0], true );
    EXPECT_EQ( MockHAL::DACValues[0], 0u );
    EXPECT_EQ( MockHAL::DACIsSet[1], true );
    EXPECT_EQ( MockHAL::DACValues[1], DACDriver::BaseFSD );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::ZeroToTenVolts );
    EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorDACSwitchChannel], 0u );
    EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorDACSwitchChannel], 500uL );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorDACSwitchChannel], false );
    EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorOpenDrainChannel], 0u );
    EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorOpenDrainChannel], 0uL );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorOpenDrainChannel], false );
    EXPECT_EQ( good.Output(), PercentageBipolar::Error );
    EXPECT_EQ( good.MonitoredOutput(), SignalBipolar::Error );
    EXPECT_EQ( good.MonitoredOutputVoltage(), VoltageBipolar::NotFitted );
}

TEST_F( TestAutopilotFeedbackActuatorPWM, TestBasic )
{
    AutopilotFeedbackActuatorPWM good( MockOutputHardware,
                                       {
                                            Convert::ConstantTo<PercentageUnipolar>( 10 ),
                                            Convert::ConstantTo<PercentageUnipolar>( 50 ),
                                            Convert::ConstantTo<PercentageUnipolar>( 90 )
                                       },
                                       Convert::ConstantTo<Frequency>( 500 ),
                                       Convert::ConstantTo<VoltageBipolar>( 9 ) );

    good.SetOutput( Convert::ConstantTo<PercentageBipolar>( 0 ) );
    EXPECT_EQ( MockHAL::DACIsSet[1], true );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::ZeroToTenVolts );
    EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorDACSwitchChannel], PWMDriver::BaseFSD * 50 / 100 + 1 );
    EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorDACSwitchChannel], Convert::ConstantTo<Frequency>( 500 ) );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorDACSwitchChannel], true );
    EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorOpenDrainChannel], 0u );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorOpenDrainChannel], false );
    EXPECT_EQ( good.Output(), Convert::ConstantTo<PercentageBipolar>( 0 ) );
    good.UpdateOutputMonitor();
    EXPECT_EQ( good.MonitoredOutput(), Convert::ConstantTo<SignalBipolar>( 0 ) );

    good.SetOutput( PercentageBipolar::Minimum );
    EXPECT_EQ( MockHAL::DACIsSet[1], true );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::ZeroToTenVolts );
    EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorDACSwitchChannel], PWMDriver::BaseFSD * 10 / 100 + 1 );
    EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorDACSwitchChannel], Convert::ConstantTo<Frequency>( 500 ) );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorDACSwitchChannel], true );
    EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorOpenDrainChannel], 0u );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorOpenDrainChannel], false );
    EXPECT_EQ( good.Output(), PercentageBipolar::Minimum );
    good.UpdateOutputMonitor();
    EXPECT_EQ( good.MonitoredOutput(), SignalBipolar::NominalMinimum );

    good.SetOutput( PercentageBipolar::Maximum );
    EXPECT_EQ( MockHAL::DACIsSet[1], true );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::ZeroToTenVolts );
    EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorDACSwitchChannel], PWMDriver::BaseFSD * 90 / 100 + 1 );
    EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorDACSwitchChannel], Convert::ConstantTo<Frequency>( 500 ) );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorDACSwitchChannel], true );
    EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorOpenDrainChannel], 0u );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorOpenDrainChannel], false );
    EXPECT_EQ( good.Output(), PercentageBipolar::Maximum );
    good.UpdateOutputMonitor();
    EXPECT_EQ( good.MonitoredOutput(), SignalBipolar::NominalMaximum );
}

TEST_F( TestAutopilotFeedbackActuatorPWM, TestInverted )
{
    AutopilotFeedbackActuatorPWM good( MockOutputHardware,
                                       {
                                            Convert::ConstantTo<PercentageUnipolar>( 90 ),
                                            Convert::ConstantTo<PercentageUnipolar>( 60 ),
                                            Convert::ConstantTo<PercentageUnipolar>( 30 )
                                       },
                                       Convert::ConstantTo<Frequency>( 1000 ),
                                       Convert::ConstantTo<VoltageBipolar>( 5 ) );

    good.SetOutput( Convert::ConstantTo<PercentageBipolar>( 0 ) );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::ZeroToFiveVolts );
    EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorDACSwitchChannel], Convert::ConstantTo<Frequency>( 1000 ) );
    EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorDACSwitchChannel], PWMDriver::BaseFSD * 60 / 100 );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorDACSwitchChannel], true );
    EXPECT_EQ( good.Output(), Convert::ConstantTo<PercentageBipolar>( 0 ) );
    good.UpdateOutputMonitor();
    EXPECT_EQ( good.MonitoredOutput(), Convert::ConstantTo<SignalBipolar>( 0 ) );

    good.SetOutput( PercentageBipolar::Minimum );
    EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorDACSwitchChannel], PWMDriver::BaseFSD * 90 / 100 + 1 );
    EXPECT_EQ( good.Output(), PercentageBipolar::Minimum );
    good.UpdateOutputMonitor();
    EXPECT_EQ( good.MonitoredOutput(), SignalBipolar::NominalMinimum );

    good.SetOutput( PercentageBipolar::Maximum );
    EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorDACSwitchChannel], PWMDriver::BaseFSD * 30 / 100 + 1 );
    EXPECT_EQ( good.Output(), PercentageBipolar::Maximum );
    good.UpdateOutputMonitor();
    EXPECT_EQ( good.MonitoredOutput(), SignalBipolar::NominalMaximum );
}

TEST_F( TestAutopilotFeedbackActuatorPWM, TestDestruction )
{
    {
        AutopilotFeedbackActuatorPWM good( MockOutputHardware,
                                           {
                                                Convert::ConstantTo<PercentageUnipolar>( 10 ),
                                                Convert::ConstantTo<PercentageUnipolar>( 50 ),
                                                Convert::ConstantTo<PercentageUnipolar>( 90 )
                                           },
                                           Convert::ConstantTo<Frequency>( 500 ),
                                           Convert::ConstantTo<VoltageBipolar>( 9 ) );

        good.SetOutput( Convert::ConstantTo<PercentageBipolar>( 50 ) );
        EXPECT_EQ( MockHAL::DACIsSet[0], true );
        EXPECT_EQ( MockHAL::DACValues[0], 0u );
        EXPECT_EQ( MockHAL::DACIsSet[1], true );
        EXPECT_EQ( MockHAL::DACValues[1], DACDriver::BaseFSD );
        EXPECT_EQ( MockHAL::AACEnabled, true );
        EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::ZeroToTenVolts );
        EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorDACSwitchChannel], PWMDriver::BaseFSD * 70 / 100 + 1 );
        EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorDACSwitchChannel], Convert::ConstantTo<Frequency>( 500 ) );
        EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorDACSwitchChannel], true );
        EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorOpenDrainChannel], 0u );
        EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorOpenDrainChannel], false );
        EXPECT_EQ( good.Output(), Convert::ConstantTo<PercentageBipolar>( 50 ) );
    }
    EXPECT_EQ( MockHAL::DACValues[0], 0u );
    EXPECT_EQ( MockHAL::DACValues[1], 0u );
    EXPECT_EQ( MockHAL::AACEnabled, false );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::ZeroToTenVolts );
    EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorDACSwitchChannel], 0u );
    EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorDACSwitchChannel], Convert::ConstantTo<Frequency>( 500 ) );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorDACSwitchChannel], false );
    EXPECT_EQ( MockHAL::PWMDutyCycle[MockedActuatorOpenDrainChannel], 0u );
    EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorOpenDrainChannel], 0uL );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorOpenDrainChannel], false );
}
