/// Test the PWM Throttle Actuator
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"
#include "Dummies/MockHWMap.h"
#include "HJHAL/HAL.h"

#include "HJHAL/Dummies/MockHAL.mock.h"
#include "ThrottleActuatorPulse.h"
#include "HamRTime/Math/Math.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::RTE::Math;
using namespace AVX3;

class TestThrottleActuatorPWM : public testing::Test
{
public:
    static const ThrottleOutputHardware MockThrottleOutputHardware;
    static const ThrottleMonitorHardware MockThrottleMonitorHardware;

    // Mock the PWM Channels
    static const HamJet::Drivers::HWMap::PWMChannel MockedActuatorDACSwitchChannel = HamJet::Drivers::HWMap::PWMChannel( 0 );
    static const HamJet::Drivers::HWMap::PWMChannel MockedActuatorOpenDrainChannel = HamJet::Drivers::HWMap::PWMChannel( 1 );

    // Mock the Pulse In Channel
    static const HamJet::Drivers::HWMap::PulseInChannel MockedPulseInChannel = HamJet::Drivers::HWMap::PulseInChannel( 0 );

protected:

    static void ResetTest()
    {
        MockHAL::ResetDAC();
        MockHAL::ResetAAC();
    }
};

const ThrottleOutputHardware TestThrottleActuatorPWM::MockThrottleOutputHardware(
    HWMap::DACChannel::DACT_P_DAC1,
    HWMap::DACChannel::DACT_P_DAC2,
    HWMap::AACChannel::AACT_P_xOUT_DRIVE,
    MockedActuatorDACSwitchChannel,
    MockedActuatorOpenDrainChannel
);

const ThrottleMonitorHardware TestThrottleActuatorPWM::MockThrottleMonitorHardware(
    HWMap::ADCChannel::ADCT_P_MON_OUT_L,
    HWMap::ADCChannel::ADCT_P_MON_OUT_H,
    ResistanceHigh::Minimum,
    ResistanceHigh::Maximum,
    ResistanceHigh::Minimum,
    ResistanceHigh::Maximum,
    MockedPulseInChannel
);


//WLF:-Not yet, but probably... HJ_CONTAINS_DEATH( TestThrottleActuatorPWM );

TEST_F( TestThrottleActuatorPWM, TestGoodInstantiation )
{
    ResetTest();

    ThrottleActuatorPulse good( ThrottleType::PWM,
                                     MockThrottleOutputHardware,
                                     MockThrottleMonitorHardware,
                                     Convert::ConstantTo<Voltage>( 4.5 ),
                                     Convert::ConstantTo<Frequency>( 500 ),
                                     Convert::ConstantTo<Frequency>( 500 ),
                                     Convert::ConstantTo<PercentageUnipolar>( 5 ),
                                     Convert::ConstantTo<PercentageUnipolar>( 95 ) );

    EXPECT_EQ( good.TypeOfThrottle(), ThrottleType::PWM );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, PWMDriver::BaseFSD );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::ZeroToFiveVolts );
    EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorDACSwitchChannel], Convert::ConstantTo<Frequency>( 500 ) );
    EXPECT_NEAR( MockHAL::PWMDutyCycle[MockedActuatorDACSwitchChannel], PWMDriver::BaseFSD * 5 / 100, 1 );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorDACSwitchChannel], true );
    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Error );

    ResetTest();

    good.SetThrottle( PercentageUnipolar::Minimum );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::ZeroToFiveVolts );
    EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorDACSwitchChannel], Convert::ConstantTo<Frequency>( 500 ) );
    EXPECT_NEAR( MockHAL::PWMDutyCycle[MockedActuatorDACSwitchChannel], PWMDriver::BaseFSD * 5 / 100, 1 );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorDACSwitchChannel], true );
    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Minimum );

    ResetTest();

    good.SetThrottle( Convert::ConstantTo<PercentageUnipolar>( 50 ) );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::ZeroToFiveVolts );
    EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorDACSwitchChannel], Convert::ConstantTo<Frequency>( 500 ) );
    EXPECT_NEAR( MockHAL::PWMDutyCycle[MockedActuatorDACSwitchChannel], PWMDriver::BaseFSD * 50 / 100, 1 );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorDACSwitchChannel], true );
    EXPECT_EQ( good.Throttle(), Convert::ConstantTo<PercentageUnipolar>( 50 ) );

    ResetTest();

    good.SetThrottle( PercentageUnipolar::Maximum );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::ZeroToFiveVolts );
    EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorDACSwitchChannel], Convert::ConstantTo<Frequency>( 500 ) );
    EXPECT_NEAR( MockHAL::PWMDutyCycle[MockedActuatorDACSwitchChannel], PWMDriver::BaseFSD * 95 / 100, 1 );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorDACSwitchChannel], true );
    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Maximum );
}

TEST_F( TestThrottleActuatorPWM, TestMonitoring )
{
    ResetTest();

    ThrottleActuatorPulse pwmThrottle( ThrottleType::PWM,
                                            MockThrottleOutputHardware,
                                            MockThrottleMonitorHardware,
                                            Convert::ConstantTo<Voltage>( 4.5 ),
                                            Convert::ConstantTo<Frequency>( 500 ),
                                            Convert::ConstantTo<Frequency>( 500 ),
                                            Convert::ConstantTo<PercentageUnipolar>( 5 ),
                                            Convert::ConstantTo<PercentageUnipolar>( 95 ) );

    pwmThrottle.SetThrottle( PercentageUnipolar::Minimum );
    // Mock feedback
    MockHAL::PulseInDutyCycle[MockedPulseInChannel] = 5 * PulseInDriver::BaseFSD / 100;
    pwmThrottle.UpdateFeedback( true, true );
    EXPECT_NEAR( pwmThrottle.Feedback(), PercentageUnipolar::Minimum, 1 );
    EXPECT_EQ( pwmThrottle.HasFault(), false );

    pwmThrottle.SetThrottle( PercentageUnipolar::Maximum );
    // Mock feedback
    MockHAL::PulseInDutyCycle[MockedPulseInChannel] = 95 * PulseInDriver::BaseFSD / 100;
    pwmThrottle.UpdateFeedback( true, true );
    EXPECT_NEAR( pwmThrottle.Feedback(), PercentageUnipolar::Maximum, 1 );
    EXPECT_EQ( pwmThrottle.HasFault(), false );

    // Wrong reading
    MockHAL::PulseInDutyCycle[MockedPulseInChannel] = 5 * PulseInDriver::BaseFSD / 100;
    // Fill the Fault Leaky Bucket
    for ( uint32_t i = 0; i < 10; i++ )
    {
        pwmThrottle.UpdateFeedback( true, true );
    }

    // The reported feedback always follows the output.
    // The fault will be triggered if the feedback reading goes out of the fault tolerance range.
    EXPECT_EQ( pwmThrottle.Feedback(), PercentageUnipolar::Maximum );
    EXPECT_EQ( pwmThrottle.HasFault(), true );
}

