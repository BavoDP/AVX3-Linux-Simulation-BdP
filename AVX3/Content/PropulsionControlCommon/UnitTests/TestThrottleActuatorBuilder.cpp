/// Test the Throttle Actuator Builder
///
/// @file   TestThrottleActuatorBuilder.cpp
/// @date   15/11/2018
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"
#include "HJHAL/HAL.h"

#include "Dummies/MockHWMap.h"

#include "ThrottleActuatorBuilder.h"
#include "PropulsionControlParameters.h"
#include "HamRTime/Math/Math.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::RTE::Math;
using namespace AVX3;

class TestThrottleActuatorBuilder : public testing::Test
{
protected:
    static const ThrottleOutputHardware MockThrottleOutputHardware;
    static const ThrottleMonitorHardware MockThrottleMonitorHardware;
};

const ThrottleOutputHardware TestThrottleActuatorBuilder::MockThrottleOutputHardware(
    HWMap::DACChannel::DACT_P_DAC1,
    HWMap::DACChannel::DACT_P_DAC2,
    HWMap::AACChannel::AACT_P_xOUT_DRIVE,
    HWMap::PWMChannel::PWMT_P_DAC_SW,
    HWMap::PWMChannel::PWMT_P_OPEN_D
);

const ThrottleMonitorHardware TestThrottleActuatorBuilder::MockThrottleMonitorHardware(
    HWMap::ADCChannel::ADCT_P_MON_OUT_L,
    HWMap::ADCChannel::ADCT_P_MON_OUT_H,
    ResistanceHigh::Minimum,
    ResistanceHigh::Maximum,
    ResistanceHigh::Minimum,
    ResistanceHigh::Maximum,
    HWMap::PulseInChannel::PulseInT_P_MON_FREQ
);

TEST_F( TestThrottleActuatorBuilder, TestVoltage )
{
    ThrottleActuatorBuilder builder( MockThrottleOutputHardware,
                                     MockThrottleMonitorHardware );

    ThrottleActuator* pgood = builder.Make( ThrottleType::Voltage,
                                            Convert::IntegerTo<Voltage>( 0 ),
                                            Convert::IntegerTo<Voltage>( 5 ),
                                            CurrentUltraLow::NotFitted,
                                            CurrentUltraLow::NotFitted,
                                            PercentageUnipolar::NotFitted,
                                            PercentageUnipolar::NotFitted,
                                            Frequency::NotFitted,
                                            Frequency::NotFitted,
                                            ResistanceVeryLow::NotFitted );

    ASSERT_NE( pgood, nullptr );
    EXPECT_EQ( pgood->Throttle(), PercentageUnipolar::Error );
    EXPECT_EQ( pgood->TypeOfThrottle(), ThrottleType::Voltage );
}


TEST_F( TestThrottleActuatorBuilder, TestCurrent )
{
    ThrottleActuatorBuilder builder( MockThrottleOutputHardware,
                                     MockThrottleMonitorHardware );

    ThrottleActuator* pgood = builder.Make( ThrottleType::Current,
                                            Voltage::NotFitted,
                                            Voltage::NotFitted,
                                            Convert::IntegerTo<CurrentUltraLow>( 0 ),
                                            Convert::IntegerTo<CurrentUltraLow>( 20 ),
                                            PercentageUnipolar::NotFitted,
                                            PercentageUnipolar::NotFitted,
                                            Frequency::NotFitted,
                                            Frequency::NotFitted,
                                            ResistanceVeryLow::NotFitted );

    ASSERT_NE( pgood, nullptr );
    EXPECT_EQ( pgood->Throttle(), PercentageUnipolar::Error );
    EXPECT_EQ( pgood->TypeOfThrottle(), ThrottleType::Current );
}

TEST_F( TestThrottleActuatorBuilder, TestPWM )
{
    ThrottleActuatorBuilder builder( MockThrottleOutputHardware,
                                     MockThrottleMonitorHardware );

    ThrottleActuator* pgood = builder.Make( ThrottleType::PWM,
                                            Voltage::NotFitted,
                                            Convert::IntegerTo<Voltage>( 5 ),
                                            CurrentUltraLow::NotFitted,
                                            CurrentUltraLow::NotFitted,
                                            Convert::IntegerTo<PercentageUnipolar>( 5 ),
                                            Convert::IntegerTo<PercentageUnipolar>( 95 ),
                                            Frequency::NotFitted,
                                            Convert::IntegerTo<Frequency>( 500 ),
                                            ResistanceVeryLow::NotFitted );

    ASSERT_NE( pgood, nullptr );
    EXPECT_EQ( pgood->Throttle(), PercentageUnipolar::Error );
    EXPECT_EQ( pgood->TypeOfThrottle(), ThrottleType::PWM );
}

TEST_F( TestThrottleActuatorBuilder, TestFrequency )
{
    ThrottleActuatorBuilder builder( MockThrottleOutputHardware,
                                     MockThrottleMonitorHardware );

    ThrottleActuator* pgood = builder.Make( ThrottleType::Frequency,
                                            Voltage::NotFitted,
                                            Convert::IntegerTo<Voltage>( 5 ),
                                            CurrentUltraLow::NotFitted,
                                            CurrentUltraLow::NotFitted,
                                            PercentageUnipolar::NotFitted,
                                            PercentageUnipolar::NotFitted,
                                            Convert::IntegerTo<Frequency>( 0 ),
                                            Convert::IntegerTo<Frequency>( 1000 ),
                                            ResistanceVeryLow::NotFitted  );


    ASSERT_NE( pgood, nullptr );
    EXPECT_EQ( pgood->Throttle(), PercentageUnipolar::Error );
    EXPECT_EQ( pgood->TypeOfThrottle(), ThrottleType::Frequency );
}