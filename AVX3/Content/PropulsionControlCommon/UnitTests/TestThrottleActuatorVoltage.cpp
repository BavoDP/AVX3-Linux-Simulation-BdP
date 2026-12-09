/// Test the Voltage Throttle Actuator
///
/// @file   TestThrottleActuatorVoltage.cpp
/// @date   27/06/2016
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"
#include "Dummies/MockHWMap.h"
#include "HJHAL/HAL.h"

#include "HJHAL/Dummies/MockHAL.mock.h"
#include "ThrottleActuatorVoltage.h"
#include "HamRTime/Math/Math.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::RTE::Math;
using namespace AVX3;

class TestThrottleActuatorVoltage : public testing::Test
{
public:
    static const ThrottleOutputHardware MockThrottleOutputHardware;
    static const ThrottleMonitorHardware MockThrottleMonitorHardware;

    // Mock the actuator ADC channel
    static const HamJet::Drivers::HWMap::ADCChannel _mockedActuatorADCChannel = HamJet::Drivers::HWMap::ADCChannel( 0 );

protected:

    static void ResetTest()
    {
        MockHAL::ResetDAC();
        MockHAL::ResetAAC();
        MockHAL::ADCChannelReadings[0] = 0xFFFF;
        MockHAL::ADCChannelFullScaleVoltages[0] = VoltageBipolarLong::FromConstant( 10 );
        // Mock to match AD7327
        MockHAL::ADCDriverIsBipolar = true;
        MockHAL::ADCDriverFSD = 0x0FFF;
    }

    static void SetADCReading( Voltage voltage )
    {
        MockHAL::ADCChannelReadings[0] = HamJet::RTE::Math::RoundToInt32( Convert::ToFloat( voltage ) * 0.6f * ADCDriver::BaseFSD / 20.0f );
    }
};

const ThrottleOutputHardware TestThrottleActuatorVoltage::MockThrottleOutputHardware(
    HWMap::DACChannel::DACT_P_DAC1,
    HWMap::DACChannel::DACT_P_DAC2,
    HWMap::AACChannel::AACT_P_xOUT_DRIVE,
    (HWMap::PWMChannel)0,
    (HWMap::PWMChannel)1
);

const ThrottleMonitorHardware TestThrottleActuatorVoltage::MockThrottleMonitorHardware(
    _mockedActuatorADCChannel,
    HamJet::Drivers::HWMap::ADCChannel( 1 ),
    Convert::ConstantTo<ResistanceHigh>( 10000 ),
    Convert::ConstantTo<ResistanceHigh>( 15000 ),
    ResistanceHigh::Minimum,
    ResistanceHigh::Maximum,
    HWMap::PulseInChannel::PulseInT_P_MON_FREQ
);

HJ_CONTAINS_DEATH( TestThrottleActuatorVoltage );

TEST_F( TestThrottleActuatorVoltage, TestGoodInstantiation )
{
    ResetTest();

    ThrottleActuatorVoltage good( MockThrottleOutputHardware,
                                  MockThrottleMonitorHardware,
                                  Convert::ConstantTo<Voltage>( 0.5 ),
                                  Convert::ConstantTo<Voltage>( 4.5 ) );


    EXPECT_EQ(good.TypeOfThrottle(), ThrottleType::Voltage);
    EXPECT_EQ(MockHAL::DACSet, false);
    EXPECT_EQ( MockHAL::AACEnabled, false );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::ZeroToFiveVolts );
    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Error );

    ResetTest();

    good.SetThrottle( PercentageUnipolar::Minimum );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 6554 );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::ZeroToFiveVolts );
    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Minimum );
}

TEST_F( TestThrottleActuatorVoltage, TestMinimumVoltageParameterOutOfRange )
{
    ResetTest();

    ThrottleActuatorVoltage bad( MockThrottleOutputHardware,
                                 MockThrottleMonitorHardware,
                                 Voltage::Maximum + 1,
                                 Convert::ConstantTo<Voltage>( 5 ) );

    EXPECT_EQ(MockHAL::DACSet, false);
    EXPECT_EQ( MockHAL::AACEnabled, false );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::Unconfigured );

    ResetTest();

    bad.SetThrottle(PercentageUnipolar::Minimum);
    EXPECT_EQ(MockHAL::DACSet, true);
    EXPECT_EQ( MockHAL::DACValue, 0 );
    EXPECT_EQ( MockHAL::AACEnabled, false );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::Unconfigured );
    EXPECT_EQ( bad.Throttle(), PercentageUnipolar::Error );

}

TEST_F( TestThrottleActuatorVoltage, TestMinimumVoltageParameterSameAsMaximumVoltageParameter )
{
    ResetTest();

    ThrottleActuatorVoltage bad( MockThrottleOutputHardware,
                                 MockThrottleMonitorHardware,
                                 Convert::ConstantTo<Voltage>( 5 ),
                                 Convert::ConstantTo<Voltage>( 5 ) );

    EXPECT_EQ(MockHAL::DACSet, false);

    ResetTest();

    bad.SetThrottle(PercentageUnipolar::Minimum);
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0 );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::ZeroToFiveVolts );
    EXPECT_EQ( bad.Throttle(), PercentageUnipolar::Error );
}

TEST_F( TestThrottleActuatorVoltage, TestMaximumVoltageParameterOutOfRange )
{
    ResetTest();

    ThrottleActuatorVoltage bad( MockThrottleOutputHardware,
                                 MockThrottleMonitorHardware,
                                 Convert::ConstantTo<Voltage>( 0 ),
                                 Voltage::Maximum + 1 );

    EXPECT_EQ(MockHAL::DACSet, false);
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::Unconfigured );

    ResetTest();

    bad.SetThrottle(PercentageUnipolar::Minimum);

    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0 );
    EXPECT_EQ( MockHAL::AACEnabled, false );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::Unconfigured );
    EXPECT_EQ( bad.Throttle(), PercentageUnipolar::Error );
    EXPECT_EQ( true, bad.HasFault() );

    // In this case, throttle feedback should be 'Error' (there is a fault due to bad config)
    SetADCReading( Convert::ConstantTo<Voltage>( 0 ) );
    bad.UpdateFeedback( false, true );
    EXPECT_EQ( true, bad.HasFault() );
    EXPECT_EQ( Signal::Error, bad.Feedback() );
}

TEST_F( TestThrottleActuatorVoltage, TestTooHighMaximumVoltage )
{
    ResetTest();

    ThrottleActuatorVoltage bad( MockThrottleOutputHardware,
                                 MockThrottleMonitorHardware,
                                 Convert::ConstantTo<Voltage>( 0 ),
                                 Convert::ConstantTo<Voltage>( 10 ) + 1 );

    EXPECT_EQ(MockHAL::DACSet, false);
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::Unconfigured );

    ResetTest();

    bad.SetThrottle(PercentageUnipolar::Minimum);

    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0 );
    EXPECT_EQ( MockHAL::AACEnabled, false );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::Unconfigured );
    EXPECT_EQ( bad.Throttle(), PercentageUnipolar::Error );

    ResetTest();

    bad.SetThrottle( PercentageUnipolar::Maximum );

    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0 );
    EXPECT_EQ( MockHAL::AACEnabled, false );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::Unconfigured );
    EXPECT_EQ( bad.Throttle(), PercentageUnipolar::Error );

    ResetTest();

    bad.SetThrottle( Convert::ConstantTo<PercentageUnipolar>( 50 ) );

    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0 );
    EXPECT_EQ( MockHAL::AACEnabled, false );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::Unconfigured );
    EXPECT_EQ( bad.Throttle(), PercentageUnipolar::Error );
}

HJ_DEATH_TEST_F( TestThrottleActuatorVoltage, TestNoPrimaryThrottleDAC )
{
    ResetTest();
    ThrottleOutputHardware badHardware(
        HWMap::DACChannel::DACNone,
        HWMap::DACChannel::DACT_P_DAC2,
        HWMap::AACChannel::AACT_P_xOUT_DRIVE,
        (HWMap::PWMChannel)0,
        (HWMap::PWMChannel)1 );

    EXPECT_EQ( false, badHardware.IsValid() );

    ASSERT_HJ_DEBUG_ASSERTS(
    {
        ThrottleActuatorVoltage bad( badHardware,
                                     MockThrottleMonitorHardware,
                                     Convert::ConstantTo<Voltage>( 0 ),
                                     Convert::ConstantTo<Voltage>( 5 ) );

        EXPECT_EQ(MockHAL::DACSet, false);

        ResetTest();

        bad.SetThrottle(PercentageUnipolar::Minimum);

        EXPECT_EQ(MockHAL::DACSet, false);
    } );
}

TEST_F( TestThrottleActuatorVoltage, TestParametersIdenticalToAACPassthroughConfiguration )
{
    ResetTest();

    // Test setting of throttle is correct without any scaling (0-5V)
    ThrottleActuatorVoltage good( MockThrottleOutputHardware,
                                  MockThrottleMonitorHardware,
                                  Convert::ConstantTo<Voltage>( 0 ),
                                  Convert::ConstantTo<Voltage>( 5 ) );

    EXPECT_EQ(good.Throttle(), PercentageUnipolar::Error);

    good.SetThrottle(PercentageUnipolar::Minimum);
    EXPECT_EQ(good.Throttle(), PercentageUnipolar::Minimum);
    EXPECT_EQ(MockHAL::DACSet, true);
    EXPECT_EQ(MockHAL::DACValue, 0);
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::ZeroToFiveVolts );

    ResetTest();

    good.SetThrottle(PercentageUnipolar::Maximum);
    EXPECT_EQ(good.Throttle(), PercentageUnipolar::Maximum);
    EXPECT_EQ(MockHAL::DACSet, true);
    EXPECT_EQ(MockHAL::DACValue, 0xFFFF);
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::ZeroToFiveVolts );

    ResetTest();

    good.SetThrottle( Convert::ConstantTo<PercentageUnipolar>( 50 ) );
    EXPECT_EQ(good.Throttle(), Convert::ConstantTo<PercentageUnipolar>( 50 ) );
    EXPECT_EQ(MockHAL::DACSet, true);
    EXPECT_EQ(MockHAL::DACValue, Divide( 0xFFFF, 2 ) );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::ZeroToFiveVolts );
}

TEST_F( TestThrottleActuatorVoltage, TestParametersIdenticalToAACBoostConfiguration )
{
    ResetTest();

    // Test setting of throttle is correct without any scaling(0-10V)
    ThrottleActuatorVoltage good( MockThrottleOutputHardware,
                                  MockThrottleMonitorHardware,
                                  Convert::ConstantTo<Voltage>( 0 ),
                                  Convert::ConstantTo<Voltage>( 10 ) );

    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Error );

    good.SetThrottle( PercentageUnipolar::Minimum );
    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Minimum );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0 );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::ZeroToTenVolts );

    ResetTest();

    good.SetThrottle( PercentageUnipolar::Maximum );
    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Maximum );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0xFFFF );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::ZeroToTenVolts );

    ResetTest();

    good.SetThrottle( Convert::ConstantTo<PercentageUnipolar>( 50 ) );
    EXPECT_EQ( good.Throttle(), Convert::ConstantTo<PercentageUnipolar>( 50 ) );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, Divide( 0xFFFF, 2 ) );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::ZeroToTenVolts );
}

TEST_F( TestThrottleActuatorVoltage, TestParametersAtLimits )
{
    ResetTest();

    ThrottleActuatorVoltage bad( MockThrottleOutputHardware,
                                  MockThrottleMonitorHardware,
                                  Voltage::Minimum,
                                  Voltage::Maximum );

    EXPECT_EQ( bad.Throttle(), PercentageUnipolar::Error );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::Unconfigured );

    bad.SetThrottle(PercentageUnipolar::Minimum);
    EXPECT_EQ( bad.Throttle(), PercentageUnipolar::Error );
    EXPECT_EQ(MockHAL::DACSet, true);
    EXPECT_EQ(MockHAL::DACValue, 0);
    EXPECT_EQ( MockHAL::AACEnabled, false );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::Unconfigured );

    ResetTest();

    bad.SetThrottle(PercentageUnipolar::Maximum);
    EXPECT_EQ( bad.Throttle(), PercentageUnipolar::Error );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0 );
    EXPECT_EQ( MockHAL::AACEnabled, false );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::Unconfigured );

    ResetTest();

    bad.SetThrottle( Convert::ConstantTo<PercentageUnipolar>( 50 ) );
    EXPECT_EQ( bad.Throttle(), PercentageUnipolar::Error );
    EXPECT_EQ(MockHAL::DACSet, true);
    EXPECT_EQ( MockHAL::DACValue, 0 );
    EXPECT_EQ( MockHAL::AACEnabled, false );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::Unconfigured );
}

TEST_F( TestThrottleActuatorVoltage, TestSetThrottleToError )
{
    ResetTest();

    // Test setting of throttle is correct without any scaling
    ThrottleActuatorVoltage good( MockThrottleOutputHardware,
                                  MockThrottleMonitorHardware,
                                  Convert::ConstantTo<Voltage>( 0 ),
                                  Convert::ConstantTo<Voltage>( 5 ) );

    EXPECT_EQ(good.Throttle(), PercentageUnipolar::Error);

    good.SetThrottle(PercentageUnipolar::Error);
    EXPECT_EQ(good.Throttle(), PercentageUnipolar::Error);
    EXPECT_EQ(MockHAL::DACSet, true);
    EXPECT_EQ(MockHAL::DACValue, 0);
}

TEST_F( TestThrottleActuatorVoltage, TestParametersInsideDACConfiguration )
{
    ResetTest();

    // Test setting of throttle is correct with scaling
    // Set a 1-4V range in the normal 0-5V DAC
    ThrottleActuatorVoltage good( MockThrottleOutputHardware,
                                  MockThrottleMonitorHardware,
                                  Convert::ConstantTo<Voltage>( 1 ),
                                  Convert::ConstantTo<Voltage>( 4 ) );

    EXPECT_EQ(good.Throttle(), PercentageUnipolar::Error);

    good.SetThrottle(PercentageUnipolar::Minimum);
    EXPECT_EQ(good.Throttle(), PercentageUnipolar::Minimum);
    EXPECT_EQ(MockHAL::DACSet, true);
    EXPECT_EQ(MockHAL::DACValue, 0xFFFF / 5);

    ResetTest();

    good.SetThrottle(PercentageUnipolar::Maximum);
    EXPECT_EQ(good.Throttle(), PercentageUnipolar::Maximum);
    EXPECT_EQ(MockHAL::DACSet, true);
    EXPECT_EQ(MockHAL::DACValue, 0xFFFF * 4 / 5);

    ResetTest();

    good.SetThrottle( Convert::ConstantTo<PercentageUnipolar>( 50 ) );
    EXPECT_EQ(good.Throttle(), Convert::ConstantTo<PercentageUnipolar>( 50 ) );
    EXPECT_EQ(MockHAL::DACSet, true);
    EXPECT_EQ(MockHAL::DACValue, Divide( 0xFFFF, 2 ) );
}

TEST_F( TestThrottleActuatorVoltage, TestRecoversFromError )
{
    ResetTest();

    // Test setting of throttle recovers after an error
    ThrottleActuatorVoltage good( MockThrottleOutputHardware,
                                  MockThrottleMonitorHardware,
                                  Convert::ConstantTo<Voltage>( 0 ),
                                  Convert::ConstantTo<Voltage>( 5 ) );

    EXPECT_EQ(good.Throttle(), PercentageUnipolar::Error);

    good.SetThrottle(PercentageUnipolar::Minimum);
    EXPECT_EQ(good.Throttle(), PercentageUnipolar::Minimum);
    EXPECT_EQ(MockHAL::DACSet, true);
    EXPECT_EQ(MockHAL::DACValue, 0);

    ResetTest();

    good.SetThrottle(PercentageUnipolar::Error);
    EXPECT_EQ(good.Throttle(), PercentageUnipolar::Error);
    EXPECT_EQ(MockHAL::DACSet, true);
    EXPECT_EQ(MockHAL::DACValue, 0);

    ResetTest();

    good.SetThrottle(PercentageUnipolar::Maximum);
    EXPECT_EQ(good.Throttle(), PercentageUnipolar::Maximum);
    EXPECT_EQ(MockHAL::DACSet, true);
    EXPECT_EQ(MockHAL::DACValue, 0xFFFF);
}

TEST_F( TestThrottleActuatorVoltage, TestGoodFeedback )
{
    ResetTest();

    ThrottleActuatorVoltage good( MockThrottleOutputHardware,
                                  MockThrottleMonitorHardware,
                                  Convert::ConstantTo<Voltage>( 0 ),
                                  Convert::ConstantTo<Voltage>( 5 ) );

    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Error );
    EXPECT_EQ( good.TypeOfThrottle(), ThrottleType::Voltage );
    EXPECT_EQ( MockHAL::DACSet, false );

    ResetTest();

    good.SetThrottle( PercentageUnipolar::Minimum );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0 );
    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Minimum );

    SetADCReading( Convert::ConstantTo<Voltage>( 0 ) );

    good.UpdateFeedback( false, true );
    EXPECT_EQ( false, good.HasFault() );
    EXPECT_EQ( Signal::NominalMinimum, good.Feedback() );

    good.SetThrottle( PercentageUnipolar::Maximum );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0xFFFF );
    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Maximum );

    SetADCReading( Convert::ConstantTo<Voltage>( 5 ) );

    good.UpdateFeedback( false, true );
    EXPECT_EQ( false, good.HasFault() );
    EXPECT_EQ( Signal::NominalMaximum, good.Feedback() );
}

TEST_F( TestThrottleActuatorVoltage, TestGoodFeedbackSmallerRange )
{
    ResetTest();

    ThrottleActuatorVoltage good( MockThrottleOutputHardware,
                                  MockThrottleMonitorHardware,
                                  Convert::ConstantTo<Voltage>( 0.5 ),
                                  Convert::ConstantTo<Voltage>( 4.5 ) );

    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Error );
    EXPECT_EQ( good.TypeOfThrottle(), ThrottleType::Voltage );
    EXPECT_EQ( MockHAL::DACSet, false );

    ResetTest();

    good.SetThrottle( PercentageUnipolar::Minimum );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0x199A );
    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Minimum );

    SetADCReading( Convert::ConstantTo<Voltage>( 0.5 ) );

    good.UpdateFeedback( false, true );
    EXPECT_EQ( false, good.HasFault() );
    EXPECT_EQ( Signal::NominalMinimum, good.Feedback() );

    good.SetThrottle( PercentageUnipolar::Maximum );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0xE666 );
    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Maximum );

    SetADCReading( Convert::ConstantTo<Voltage>( 4.5 ) );

    good.UpdateFeedback( false, true );
    EXPECT_EQ( false, good.HasFault() );
    EXPECT_EQ( Signal::NominalMaximum, good.Feedback() );
}

TEST_F( TestThrottleActuatorVoltage, TestGoodFeedbackBoostedRange )
{
    ResetTest();

    ThrottleActuatorVoltage good( MockThrottleOutputHardware,
                                  MockThrottleMonitorHardware,
                                  Convert::ConstantTo<Voltage>( 1 ),
                                  Convert::ConstantTo<Voltage>( 9 ) );

    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Error );
    EXPECT_EQ( good.TypeOfThrottle(), ThrottleType::Voltage );
    EXPECT_EQ( MockHAL::DACSet, false );

    ResetTest();

    good.SetThrottle( PercentageUnipolar::Minimum );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0x199A );
    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Minimum );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::ZeroToTenVolts );

    SetADCReading( Convert::ConstantTo<Voltage>( 1 ) );

    good.UpdateFeedback( false, true );
    EXPECT_EQ( false, good.HasFault() );
    EXPECT_EQ( Signal::NominalMinimum, good.Feedback() );

    good.SetThrottle( PercentageUnipolar::Maximum );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0xE666 );
    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Maximum );

    SetADCReading( Convert::ConstantTo<Voltage>( 9 ) );

    good.UpdateFeedback( false, true );
    EXPECT_EQ( false, good.HasFault() );
    EXPECT_EQ( Signal::NominalMaximum, good.Feedback() );

    good.SetThrottle( Convert::ConstantTo<PercentageUnipolar>( 50 ) );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0x8000 );
    EXPECT_EQ( good.Throttle(), Convert::ConstantTo<PercentageUnipolar>( 50 ) );

    SetADCReading( Convert::ConstantTo<Voltage>( 5 ) );

    good.UpdateFeedback( false, true );
    EXPECT_EQ( false, good.HasFault() );
    EXPECT_EQ( Convert::ConstantTo<Signal>( 50 ), good.Feedback() );
}

TEST_F( TestThrottleActuatorVoltage, TestBadFeedbackLowEnd )
{
    ResetTest();

    ThrottleActuatorVoltage good( MockThrottleOutputHardware,
                                  MockThrottleMonitorHardware,
                                  Convert::ConstantTo<Voltage>( 0 ),
                                  Convert::ConstantTo<Voltage>( 5 ) );

    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Error );
    EXPECT_EQ( good.TypeOfThrottle(), ThrottleType::Voltage );
    EXPECT_EQ( MockHAL::DACSet, false );

    ResetTest();

    good.SetThrottle( PercentageUnipolar::Minimum );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0 );
    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Minimum );

    // Needs to be more than 5% out for 10 checks:
    SetADCReading( Convert::ConstantTo<Voltage>( 0.26 ) );

    good.UpdateFeedback( false, true );
    for ( uint8_t i = 0; i < 9; i++ )
    {
        EXPECT_EQ( false, good.HasFault() );
        EXPECT_EQ( Convert::ConstantTo<Signal>( 5.2 ), good.Feedback() );
        good.UpdateFeedback( false, true );
    }
    EXPECT_EQ( true, good.HasFault() );
    EXPECT_EQ( Convert::ConstantTo<Signal>( 5.2 ), good.Feedback() );
}

TEST_F( TestThrottleActuatorVoltage, TestBadFeedbackHighEnd )
{
    ResetTest();

    ThrottleActuatorVoltage good( MockThrottleOutputHardware,
                                  MockThrottleMonitorHardware,
                                  Convert::ConstantTo<Voltage>( 0 ),
                                  Convert::ConstantTo<Voltage>( 5 ) );

    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Error );
    EXPECT_EQ( good.TypeOfThrottle(), ThrottleType::Voltage );
    EXPECT_EQ( MockHAL::DACSet, false );

    ResetTest();

    good.SetThrottle( PercentageUnipolar::Maximum );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0xFFFF );
    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Maximum );

    // Needs to be more than 5% out for 10 checks:
    SetADCReading( Convert::ConstantTo<Voltage>( 4.74 ) );

    good.UpdateFeedback( false, true );
    for ( uint8_t i = 0; i < 9; i++ )
    {
        EXPECT_EQ( false, good.HasFault() );
        EXPECT_EQ( Convert::ConstantTo<Signal>( 94.8 ), good.Feedback() );
        good.UpdateFeedback( false, true );
    }
    EXPECT_EQ( true, good.HasFault() );
    EXPECT_EQ( Convert::ConstantTo<Signal>( 94.8 ), good.Feedback() );
}

TEST_F( TestThrottleActuatorVoltage, TestHealing)
{
    ResetTest();

    ThrottleActuatorVoltage good( MockThrottleOutputHardware,
                                  MockThrottleMonitorHardware,
                                  Convert::ConstantTo<Voltage>( 0 ),
                                  Convert::ConstantTo<Voltage>( 5 ) );

    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Error );
    EXPECT_EQ( good.TypeOfThrottle(), ThrottleType::Voltage );
    EXPECT_EQ( MockHAL::DACSet, false );

    ResetTest();

    good.SetThrottle( PercentageUnipolar::Maximum );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0xFFFF );
    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Maximum );

    // Needs to be more than 5% out for 10 checks:
    SetADCReading( Convert::ConstantTo<Voltage>( 4.74 ) );

    good.UpdateFeedback( false, true );
    for ( uint8_t i = 0; i < 9; i++ )
    {
        EXPECT_EQ( false, good.HasFault() );
        EXPECT_EQ( Convert::ConstantTo<Signal>( 94.8 ), good.Feedback() );
        good.UpdateFeedback( false, true );
    }
    EXPECT_EQ( true, good.HasFault() );
    EXPECT_EQ( Convert::ConstantTo<Signal>( 94.8 ), good.Feedback() );

    // Needs to be less than 5% out for 5 checks:
    SetADCReading( Convert::ConstantTo<Voltage>( 4.8 ) );

    good.UpdateFeedback( false, true );
    for ( uint8_t i = 0; i < 4; i++ )
    {
        EXPECT_EQ( true, good.HasFault() );
        EXPECT_EQ( Convert::ConstantTo<Signal>( 96 ), good.Feedback() );
        good.UpdateFeedback( false, true );
    }
    EXPECT_EQ( false, good.HasFault() );
    EXPECT_EQ( Convert::ConstantTo<Signal>( 96 ), good.Feedback() );
}

TEST_F( TestThrottleActuatorVoltage, TestLatching )
{
    ResetTest();

    ThrottleActuatorVoltage good( MockThrottleOutputHardware,
                                  MockThrottleMonitorHardware,
                                  Convert::ConstantTo<Voltage>( 0 ),
                                  Convert::ConstantTo<Voltage>( 5 ) );

    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Error );
    EXPECT_EQ( good.TypeOfThrottle(), ThrottleType::Voltage );
    EXPECT_EQ( MockHAL::DACSet, false );

    ResetTest();

    good.SetThrottle( PercentageUnipolar::Maximum );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0xFFFF );
    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Maximum );

    // Needs to be more than 5% out for 10 checks:
    SetADCReading( Convert::ConstantTo<Voltage>( 4.74 ) );

    good.UpdateFeedback( true, true );
    for ( uint8_t i = 0; i < 9; i++ )
    {
        EXPECT_EQ( false, good.HasFault() );
        EXPECT_EQ( false, good.HasFaultNow() );
        EXPECT_EQ( Convert::ConstantTo<Signal>( 94.8 ), good.Feedback() );
        good.UpdateFeedback( true, true );
    }
    EXPECT_EQ( true, good.HasFault() );
    EXPECT_EQ( true, good.HasFaultNow() );
    EXPECT_EQ( Convert::ConstantTo<Signal>( 94.8 ), good.Feedback() );

    // Fault is now latched.
    // Normally it would need to be less than 5% out for 5 checks:
    SetADCReading( Convert::ConstantTo<Voltage>( 4.8 ) );
    // Even if we switch to the other Throttle, it's still latched:
    good.UpdateFeedback( false, false );
    for ( uint8_t i = 0; i < 4; i++ )
    {
        EXPECT_EQ( true, good.HasFault() );
        EXPECT_EQ( true, good.HasFaultNow() );
        EXPECT_EQ( Convert::ConstantTo<Signal>( 96 ), good.Feedback() );
        good.UpdateFeedback( false, false );
    }
    // But even then, it's still not OK.
    EXPECT_EQ( true, good.HasFault() );
    EXPECT_EQ( true, good.HasFaultNow() );
    EXPECT_EQ( Convert::ConstantTo<Signal>( 96 ), good.Feedback() );

    // Even if latchFaultIfPresent is now set to false, it's still latched:
    good.UpdateFeedback( false, true );
    for ( uint8_t i = 0; i < 4; i++ )
    {
        EXPECT_EQ( true, good.HasFault() );
        EXPECT_EQ( true, good.HasFaultNow() );
        EXPECT_EQ( Convert::ConstantTo<Signal>( 96 ), good.Feedback() );
        good.UpdateFeedback( false, true );
    }
    // The 'Now' Fault clears - But even then, it's still not OK.
    EXPECT_EQ( true, good.HasFault() );
    EXPECT_EQ( false, good.HasFaultNow() );
    EXPECT_EQ( Convert::ConstantTo<Signal>( 96 ), good.Feedback() );
}
