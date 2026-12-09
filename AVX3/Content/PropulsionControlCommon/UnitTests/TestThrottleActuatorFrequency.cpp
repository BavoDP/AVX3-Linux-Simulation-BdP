/// Test the Frequency Throttle Actuator
///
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

class TestThrottleActuatorFrequency : public testing::Test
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

const ThrottleOutputHardware TestThrottleActuatorFrequency::MockThrottleOutputHardware(
    HWMap::DACChannel::DACT_P_DAC1,
    HWMap::DACChannel::DACT_P_DAC2,
    HWMap::AACChannel::AACT_P_xOUT_DRIVE,
    MockedActuatorDACSwitchChannel,
    MockedActuatorOpenDrainChannel
);

const ThrottleMonitorHardware TestThrottleActuatorFrequency::MockThrottleMonitorHardware(
    HWMap::ADCChannel::ADCT_P_MON_OUT_L,
    HWMap::ADCChannel::ADCT_P_MON_OUT_H,
    ResistanceHigh::Minimum,
    ResistanceHigh::Maximum,
    ResistanceHigh::Minimum,
    ResistanceHigh::Maximum,
    MockedPulseInChannel
);


//WLF:-Not yet, but probably... HJ_CONTAINS_DEATH( TestThrottleActuatorFrequency );

TEST_F( TestThrottleActuatorFrequency, TestGoodInstantiation )
{
    ResetTest();

    ThrottleActuatorPulse good( ThrottleType::Frequency,
                                     MockThrottleOutputHardware, MockThrottleMonitorHardware,
                                     Convert::ConstantTo<Voltage>( 9 ),
                                     Convert::ConstantTo<Frequency>( 100 ),
                                     Convert::ConstantTo<Frequency>( 900 ),
                                     Convert::ConstantTo<PercentageUnipolar>( 50 ),
                                     Convert::ConstantTo<PercentageUnipolar>( 50 ) );

    EXPECT_EQ( good.TypeOfThrottle(), ThrottleType::Frequency );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, PWMDriver::BaseFSD );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::ZeroToTenVolts );
    EXPECT_NEAR( MockHAL::PWMDutyCycle[MockedActuatorDACSwitchChannel], PWMDriver::BaseFSD / 2, 1 );
    EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorDACSwitchChannel], Convert::ConstantTo<Frequency>( 100 ) );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorDACSwitchChannel], true );
    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Error );

    ResetTest();

    good.SetThrottle( PercentageUnipolar::Minimum );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::ZeroToTenVolts );
    EXPECT_NEAR( MockHAL::PWMDutyCycle[MockedActuatorDACSwitchChannel], PWMDriver::BaseFSD / 2, 1 );
    EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorDACSwitchChannel], Convert::ConstantTo<Frequency>( 100 ) );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorDACSwitchChannel], true );
    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Minimum );

    ResetTest();

    good.SetThrottle( Convert::ConstantTo<PercentageUnipolar>( 50 ) );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::ZeroToTenVolts );
    EXPECT_NEAR( MockHAL::PWMDutyCycle[MockedActuatorDACSwitchChannel], PWMDriver::BaseFSD / 2, 1 );
    EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorDACSwitchChannel], Convert::ConstantTo<Frequency>( 500 ) );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorDACSwitchChannel], true );
    EXPECT_EQ( good.Throttle(), Convert::ConstantTo<PercentageUnipolar>( 50 ) );
    ResetTest();

    good.SetThrottle( PercentageUnipolar::Maximum );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::ZeroToTenVolts );
    EXPECT_NEAR( MockHAL::PWMDutyCycle[MockedActuatorDACSwitchChannel], PWMDriver::BaseFSD / 2, 1 );
    EXPECT_EQ( MockHAL::PWMFrequency[MockedActuatorDACSwitchChannel], Convert::ConstantTo<Frequency>( 900 ) );
    EXPECT_EQ( MockHAL::PWMEnabled[MockedActuatorDACSwitchChannel], true );
    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Maximum );
}

TEST_F( TestThrottleActuatorFrequency, TestMonitoring )
{
    ResetTest();

    ThrottleActuatorPulse frequencyThrottle( ThrottleType::Frequency,
                                                  MockThrottleOutputHardware, MockThrottleMonitorHardware,
                                                  Convert::ConstantTo<Voltage>( 9 ),
                                                  Convert::ConstantTo<Frequency>( 100 ),
                                                  Convert::ConstantTo<Frequency>( 900 ),
                                                  Convert::ConstantTo<PercentageUnipolar>( 50 ),
                                                  Convert::ConstantTo<PercentageUnipolar>( 50 ) );

    frequencyThrottle.SetThrottle( PercentageUnipolar::Minimum );
    // Mock feedback
    MockHAL::PulseInFrequency[MockedPulseInChannel] = Convert::ConstantTo<Frequency>( 100 );
    frequencyThrottle.UpdateFeedback( true, true );
    EXPECT_EQ( frequencyThrottle.Feedback(), PercentageUnipolar::Minimum );
    EXPECT_EQ( frequencyThrottle.HasFault(), false );

    // Wrong reading
    MockHAL::PulseInFrequency[MockedPulseInChannel] = Convert::ConstantTo<Frequency>( 900 );
    // Fill the Fault Leaky Bucket
    for ( uint32_t i = 0; i < 10; i++ )
    {
        frequencyThrottle.UpdateFeedback( true, true );
    }
    EXPECT_NE( frequencyThrottle.Feedback(), PercentageUnipolar::Minimum );
    EXPECT_EQ( frequencyThrottle.HasFault(), true );
}
