/// Test the Autopilot Transducer (Sensor & Actuator) Builder
///
/// @file   TestAutopilotTransducerBuilder.cpp
/// @date   06/03/2019
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"
#include "Generated/HWMap.h"

#include "AutopilotTransducerBuilder.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace AVX3;


class TestAutopilotTransducerBuilder : public testing::Test
{
protected:
    static const AutopilotFeedbackOutputHardware MockOutputHardware;
    static const HWMap::ADCChannel MockOutputMonitor = HWMap::ADCChannel::ADCRUDDER_OUT;
    static const AutopilotInputSensorHardware MockInputHardware;
};

const AutopilotFeedbackOutputHardware TestAutopilotTransducerBuilder::MockOutputHardware
(
    HWMap::DACChannel::DACAPI_DAC1,
    HWMap::DACChannel::DACAPI_DAC2,
    HWMap::AACChannel::AACAPI_OUT,
    HWMap::PWMChannel::PWMAPI_DAC_SW,
    HWMap::PWMChannel::PWMAPI_OPEN_D
);

const AutopilotInputSensorHardware TestAutopilotTransducerBuilder::MockInputHardware
(
    HWMap::InputAP_STEER_PORT,
    HWMap::InputAP_STEER_STBD,
    HWMap::ADCChannel::ADCRUDDER_IN
);


TEST_F( TestAutopilotTransducerBuilder, TestBangBangSensor )
{
    AutopilotTransducerBuilder builder( MockOutputHardware, MockOutputMonitor, MockInputHardware );

    auto pgood = builder.Make( AutopilotInputType::BangBang,
                                Convert::ConstantTo<TimeIntervalShort>( 2.0 ),
                                Convert::ConstantTo<TimeInterval>( 0.01 ),
                                Convert::ConstantTo<VoltageBipolar>( 0.5 ),
                                Convert::ConstantTo<VoltageBipolar>( 3.0 ),
                                Convert::ConstantTo<VoltageBipolar>( 4.5 ) );

    ASSERT_NE( pgood, nullptr );
    EXPECT_EQ( pgood->TypeOfAutopilotInput(), AutopilotInputType::BangBang );
    // This one defaults to '0' until we have read the Pins
    EXPECT_EQ( pgood->Input(), 0 );
}

TEST_F( TestAutopilotTransducerBuilder, TestAnalogSensor )
{
    AutopilotTransducerBuilder builder( MockOutputHardware, MockOutputMonitor, MockInputHardware );

    auto pgood = builder.Make( AutopilotInputType::Analog,
                                Convert::ConstantTo<TimeIntervalShort>( 2.0 ),
                                Convert::ConstantTo<TimeInterval>( 0.01 ),
                                Convert::ConstantTo<VoltageBipolar>( 0.5 ),
                                Convert::ConstantTo<VoltageBipolar>( 3.0 ),
                                Convert::ConstantTo<VoltageBipolar>( 4.5 ) );

    ASSERT_NE( pgood, nullptr );
    EXPECT_EQ( pgood->TypeOfAutopilotInput(), AutopilotInputType::Analog );
    EXPECT_EQ( pgood->Input(), SignalBipolar::Error );
}

TEST_F( TestAutopilotTransducerBuilder, TestSensorReplacement )
{
    AutopilotTransducerBuilder builder( MockOutputHardware, MockOutputMonitor, MockInputHardware );

    auto pgood = builder.Make( AutopilotInputType::BangBang,
                                Convert::ConstantTo<TimeIntervalShort>( 2.0 ),
                                Convert::ConstantTo<TimeInterval>( 0.01 ),
                                Convert::ConstantTo<VoltageBipolar>( 0.5 ),
                                Convert::ConstantTo<VoltageBipolar>( 3.0 ),
                                Convert::ConstantTo<VoltageBipolar>( 4.5 ) );

    ASSERT_NE( pgood, nullptr );
    EXPECT_EQ( pgood->TypeOfAutopilotInput(), AutopilotInputType::BangBang );

    pgood = builder.Make( AutopilotInputType::Analog,
                                Convert::ConstantTo<TimeIntervalShort>( 2.0 ),
                                Convert::ConstantTo<TimeInterval>( 0.01 ),
                                Convert::ConstantTo<VoltageBipolar>( 0.5 ),
                                Convert::ConstantTo<VoltageBipolar>( 3.0 ),
                                Convert::ConstantTo<VoltageBipolar>( 4.5 ) );

    ASSERT_NE( pgood, nullptr );
    EXPECT_EQ( pgood->TypeOfAutopilotInput(), AutopilotInputType::Analog );

    pgood = builder.Make( AutopilotInputType::NotFitted,
                                Convert::ConstantTo<TimeIntervalShort>( 2.0 ),
                                Convert::ConstantTo<TimeInterval>( 0.01 ),
                                Convert::ConstantTo<VoltageBipolar>( 0.5 ),
                                Convert::ConstantTo<VoltageBipolar>( 3.0 ),
                                Convert::ConstantTo<VoltageBipolar>( 4.5 ) );

    ASSERT_EQ( pgood, nullptr );
}


TEST_F( TestAutopilotTransducerBuilder, TestVoltageActuator )
{
    AutopilotTransducerBuilder builder( MockOutputHardware, MockOutputMonitor, MockInputHardware );

    auto pgood = builder.Make( AutopilotFeedbackType::Voltage,
        {
            Convert::ConstantTo<VoltageBipolar>( 0.5 ),
            Convert::ConstantTo<VoltageBipolar>( 3.0 ),
            Convert::ConstantTo<VoltageBipolar>( 4.5 ),
        },
        {
            Convert::ConstantTo<Frequency>( 1000 ),
            Convert::ConstantTo<Frequency>( 3000 ),
            Convert::ConstantTo<Frequency>( 5000 ),
        },
        {
            Convert::ConstantTo<PercentageUnipolar>( 10 ),
            Convert::ConstantTo<PercentageUnipolar>( 50 ),
            Convert::ConstantTo<PercentageUnipolar>( 90 )
        },
        {
            Convert::ConstantTo<CurrentUltraLow>( 0.004 ),
            Convert::ConstantTo<CurrentUltraLow>( 0.012 ),
            Convert::ConstantTo<CurrentUltraLow>( 0.020 )
        } );

    ASSERT_NE( pgood, nullptr );
    EXPECT_EQ( pgood->TypeOfAutopilotFeedback(), AutopilotFeedbackType::Voltage );
    EXPECT_EQ( pgood->Output(), PercentageBipolar::Error );
}

TEST_F( TestAutopilotTransducerBuilder, TestFrequencyActuator )
{
    AutopilotTransducerBuilder builder( MockOutputHardware, MockOutputMonitor, MockInputHardware );

    auto pgood = builder.Make( AutopilotFeedbackType::Frequency,
        {
            Convert::ConstantTo<VoltageBipolar>( 0.5 ),
            Convert::ConstantTo<VoltageBipolar>( 3.0 ),
            Convert::ConstantTo<VoltageBipolar>( 4.5 ),
        },
        {
            Convert::ConstantTo<Frequency>( 1000 ),
            Convert::ConstantTo<Frequency>( 3000 ),
            Convert::ConstantTo<Frequency>( 5000 ),
        },
        {
            Convert::ConstantTo<PercentageUnipolar>( 10 ),
            Convert::ConstantTo<PercentageUnipolar>( 50 ),
            Convert::ConstantTo<PercentageUnipolar>( 90 )
        },
        {
            Convert::ConstantTo<CurrentUltraLow>( 0.004 ),
            Convert::ConstantTo<CurrentUltraLow>( 0.012 ),
            Convert::ConstantTo<CurrentUltraLow>( 0.020 )
        } );

    ASSERT_NE( pgood, nullptr );
    EXPECT_EQ( pgood->TypeOfAutopilotFeedback(), AutopilotFeedbackType::Frequency );
    EXPECT_EQ( pgood->Output(), PercentageBipolar::Error );
}

TEST_F( TestAutopilotTransducerBuilder, TestPWMActuator )
{
    AutopilotTransducerBuilder builder( MockOutputHardware, MockOutputMonitor, MockInputHardware );

    auto pgood = builder.Make( AutopilotFeedbackType::PWM,
        {
            Convert::ConstantTo<VoltageBipolar>( 0.5 ),
            Convert::ConstantTo<VoltageBipolar>( 3.0 ),
            Convert::ConstantTo<VoltageBipolar>( 4.5 ),
        },
        {
            Convert::ConstantTo<Frequency>( 1000 ),
            Convert::ConstantTo<Frequency>( 3000 ),
            Convert::ConstantTo<Frequency>( 5000 ),
        },
        {
            Convert::ConstantTo<PercentageUnipolar>( 10 ),
            Convert::ConstantTo<PercentageUnipolar>( 50 ),
            Convert::ConstantTo<PercentageUnipolar>( 90 )
        },
        {
            Convert::ConstantTo<CurrentUltraLow>( 0.004 ),
            Convert::ConstantTo<CurrentUltraLow>( 0.012 ),
            Convert::ConstantTo<CurrentUltraLow>( 0.020 )
        } );

    ASSERT_NE( pgood, nullptr );
    EXPECT_EQ( pgood->TypeOfAutopilotFeedback(), AutopilotFeedbackType::PWM );
    EXPECT_EQ( pgood->Output(), PercentageBipolar::Error );
}

TEST_F( TestAutopilotTransducerBuilder, TestCurrentActuator )
{
    AutopilotTransducerBuilder builder( MockOutputHardware, MockOutputMonitor, MockInputHardware );

    auto pgood = builder.Make( AutopilotFeedbackType::Current,
        {
            Convert::ConstantTo<VoltageBipolar>( 0.5 ),
            Convert::ConstantTo<VoltageBipolar>( 3.0 ),
            Convert::ConstantTo<VoltageBipolar>( 4.5 ),
        },
        {
            Convert::ConstantTo<Frequency>( 1000 ),
            Convert::ConstantTo<Frequency>( 3000 ),
            Convert::ConstantTo<Frequency>( 5000 ),
        },
        {
            Convert::ConstantTo<PercentageUnipolar>( 10 ),
            Convert::ConstantTo<PercentageUnipolar>( 50 ),
            Convert::ConstantTo<PercentageUnipolar>( 90 )
        },
        {
            Convert::ConstantTo<CurrentUltraLow>( 0.004 ),
            Convert::ConstantTo<CurrentUltraLow>( 0.012 ),
            Convert::ConstantTo<CurrentUltraLow>( 0.020 )
        } );

    ASSERT_NE( pgood, nullptr );
    EXPECT_EQ( pgood->TypeOfAutopilotFeedback(), AutopilotFeedbackType::Current );
    EXPECT_EQ( pgood->Output(), PercentageBipolar::Error );
}

TEST_F( TestAutopilotTransducerBuilder, TestActuatorReplacement )
{
    AutopilotTransducerBuilder builder( MockOutputHardware, MockOutputMonitor, MockInputHardware );

    auto pgood = builder.Make( AutopilotFeedbackType::Voltage,
        {
            Convert::ConstantTo<VoltageBipolar>( 0.5 ),
            Convert::ConstantTo<VoltageBipolar>( 3.0 ),
            Convert::ConstantTo<VoltageBipolar>( 4.5 ),
        },
        {
            Convert::ConstantTo<Frequency>( 1000 ),
            Convert::ConstantTo<Frequency>( 3000 ),
            Convert::ConstantTo<Frequency>( 5000 ),
        },
        {
            Convert::ConstantTo<PercentageUnipolar>( 10 ),
            Convert::ConstantTo<PercentageUnipolar>( 50 ),
            Convert::ConstantTo<PercentageUnipolar>( 90 )
        },
        {
            Convert::ConstantTo<CurrentUltraLow>( 0.004 ),
            Convert::ConstantTo<CurrentUltraLow>( 0.012 ),
            Convert::ConstantTo<CurrentUltraLow>( 0.020 )
        } );

    ASSERT_NE( pgood, nullptr );
    EXPECT_EQ( pgood->TypeOfAutopilotFeedback(), AutopilotFeedbackType::Voltage );

    pgood = builder.Make( AutopilotFeedbackType::Frequency,
        {
            Convert::ConstantTo<VoltageBipolar>( 0.5 ),
            Convert::ConstantTo<VoltageBipolar>( 3.0 ),
            Convert::ConstantTo<VoltageBipolar>( 4.5 ),
        },
        {
            Convert::ConstantTo<Frequency>( 1000 ),
            Convert::ConstantTo<Frequency>( 3000 ),
            Convert::ConstantTo<Frequency>( 5000 ),
        },
        {
            Convert::ConstantTo<PercentageUnipolar>( 10 ),
            Convert::ConstantTo<PercentageUnipolar>( 50 ),
            Convert::ConstantTo<PercentageUnipolar>( 90 )
        },
        {
            Convert::ConstantTo<CurrentUltraLow>( 0.004 ),
            Convert::ConstantTo<CurrentUltraLow>( 0.012 ),
            Convert::ConstantTo<CurrentUltraLow>( 0.020 )
        } );

    ASSERT_NE( pgood, nullptr );
    EXPECT_EQ( pgood->TypeOfAutopilotFeedback(), AutopilotFeedbackType::Frequency );

    pgood = builder.Make( AutopilotFeedbackType::Current,
        {
            Convert::ConstantTo<VoltageBipolar>( 0.5 ),
            Convert::ConstantTo<VoltageBipolar>( 3.0 ),
            Convert::ConstantTo<VoltageBipolar>( 4.5 ),
        },
        {
            Convert::ConstantTo<Frequency>( 1000 ),
            Convert::ConstantTo<Frequency>( 3000 ),
            Convert::ConstantTo<Frequency>( 5000 ),
        },
        {
            Convert::ConstantTo<PercentageUnipolar>( 10 ),
            Convert::ConstantTo<PercentageUnipolar>( 50 ),
            Convert::ConstantTo<PercentageUnipolar>( 90 )
        },
        {
            Convert::ConstantTo<CurrentUltraLow>( 0.004 ),
            Convert::ConstantTo<CurrentUltraLow>( 0.012 ),
            Convert::ConstantTo<CurrentUltraLow>( 0.020 )
        } );

    ASSERT_NE( pgood, nullptr );
    EXPECT_EQ( pgood->TypeOfAutopilotFeedback(), AutopilotFeedbackType::Current );

    pgood = builder.Make( AutopilotFeedbackType::Invalid,
        {
            Convert::ConstantTo<VoltageBipolar>( 0.5 ),
            Convert::ConstantTo<VoltageBipolar>( 3.0 ),
            Convert::ConstantTo<VoltageBipolar>( 4.5 ),
        },
        {
            Convert::ConstantTo<Frequency>( 1000 ),
            Convert::ConstantTo<Frequency>( 3000 ),
            Convert::ConstantTo<Frequency>( 5000 ),
        },
        {
            Convert::ConstantTo<PercentageUnipolar>( 10 ),
            Convert::ConstantTo<PercentageUnipolar>( 50 ),
            Convert::ConstantTo<PercentageUnipolar>( 90 )
        },
        {
            Convert::ConstantTo<CurrentUltraLow>( 0.004 ),
            Convert::ConstantTo<CurrentUltraLow>( 0.012 ),
            Convert::ConstantTo<CurrentUltraLow>( 0.020 )
        } );

    ASSERT_EQ( pgood, nullptr );
}

TEST_F( TestAutopilotTransducerBuilder, TestDestruction )
{
    {
        AutopilotTransducerBuilder builder( MockOutputHardware, MockOutputMonitor, MockInputHardware );

        auto pactuator = builder.Make( AutopilotFeedbackType::Voltage,
            {
                Convert::ConstantTo<VoltageBipolar>( 0.5 ),
                Convert::ConstantTo<VoltageBipolar>( 3.0 ),
                Convert::ConstantTo<VoltageBipolar>( 4.5 ),
            },
            {
                Convert::ConstantTo<Frequency>( 1000 ),
                Convert::ConstantTo<Frequency>( 3000 ),
                Convert::ConstantTo<Frequency>( 5000 ),
            },
            {
                Convert::ConstantTo<PercentageUnipolar>( 10 ),
                Convert::ConstantTo<PercentageUnipolar>( 50 ),
                Convert::ConstantTo<PercentageUnipolar>( 90 )
            },
            {
                Convert::ConstantTo<CurrentUltraLow>( 0.004 ),
                Convert::ConstantTo<CurrentUltraLow>( 0.012 ),
                Convert::ConstantTo<CurrentUltraLow>( 0.020 )
            } );
        auto psensor = builder.Make( AutopilotInputType::Analog,
                                     Convert::ConstantTo<TimeIntervalShort>( 2.0 ),
                                     Convert::ConstantTo<TimeInterval>( 0.01 ),
                                     Convert::ConstantTo<VoltageBipolar>( 0.5 ),
                                     Convert::ConstantTo<VoltageBipolar>( 3.0 ),
                                     Convert::ConstantTo<VoltageBipolar>( 4.5 ) );

        ASSERT_NE( psensor, nullptr );
        EXPECT_EQ( psensor, builder.ActiveSensor() );

        ASSERT_NE( pactuator, nullptr );
        EXPECT_EQ( pactuator, builder.ActiveActuator() );

        builder.Clear();
        EXPECT_EQ( builder.ActiveActuator(), nullptr );
        EXPECT_EQ( builder.ActiveSensor(), nullptr );
        // Should have no effect
        builder.Clear();
        EXPECT_EQ( builder.ActiveActuator(), nullptr );
        EXPECT_EQ( builder.ActiveSensor(), nullptr );
    }
}
