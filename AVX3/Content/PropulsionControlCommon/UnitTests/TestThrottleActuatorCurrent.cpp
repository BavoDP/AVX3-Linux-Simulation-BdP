/// Test the Current Throttle Actuator
///
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"
#include "Dummies/MockHWMap.h"
#include "HJHAL/HAL.h"
#include "Dummies/MockPropulsionControlPopulation.h"

#include "HJHAL/Dummies/MockHAL.mock.h"
#include "ThrottleActuatorCurrent.h"
#include "HamRTime/Math/Math.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::RTE::Math;
using namespace AVX3;

class TestThrottleActuatorCurrent : public testing::Test
{
public:
    void SetUp() override
    {
        ResetTest();
    }

    static const ThrottleOutputHardware MockThrottleOutputHardware;
    static const ThrottleMonitorHardware MockThrottleMonitorHardware;

    // Mock the ADC channels
    static const HamJet::Drivers::HWMap::ADCChannel _mockedOutputADCChannel = HamJet::Drivers::HWMap::ADCChannel( 0 );
    static const HamJet::Drivers::HWMap::ADCChannel _mockedReferenceADCChannel = HamJet::Drivers::HWMap::ADCChannel( 1 );

protected:

    static void ResetTest()
    {
        MockHAL::ResetDAC();
        MockHAL::ResetAAC();
        MockHAL::ResetADC();
        MockHAL::ADCChannelFullScaleVoltages[_mockedOutputADCChannel] = VoltageBipolarLong::FromConstant( 10 );
        MockHAL::ADCChannelFullScaleVoltages[_mockedReferenceADCChannel] = VoltageBipolarLong::FromConstant( 10 );
        // Mock to match AD7327
        MockHAL::ADCDriverIsBipolar = true;
        MockHAL::ADCDriverFSD = 0x0FFF;
    }
};

const ThrottleOutputHardware TestThrottleActuatorCurrent::MockThrottleOutputHardware(
    HWMap::DACChannel::DACT_P_DAC1,
    HWMap::DACChannel::DACT_P_DAC2,
    HWMap::AACChannel::AACT_P_xOUT_DRIVE,
    (HWMap::PWMChannel)0,
    (HWMap::PWMChannel)1
);

const ThrottleMonitorHardware TestThrottleActuatorCurrent::MockThrottleMonitorHardware(
    _mockedOutputADCChannel,
    _mockedReferenceADCChannel,
    ResistanceHigh::Minimum,
    ResistanceHigh::Maximum,
    ResistanceHigh::Minimum,
    ResistanceHigh::Maximum,
    HWMap::PulseInChannel::PulseInT_P_MON_FREQ
);

// Mock for unit test.
HamJet::RTE::Patterns::SmartType<Resistance::BaseT, 10000> HamJet::Characteristics::Population::PCUmainV2Population::ThrottleMonitorRShunt;

HJ_CONTAINS_DEATH( TestThrottleActuatorCurrent );

TEST_F( TestThrottleActuatorCurrent, TestGoodInstantiation )
{
    ThrottleActuatorCurrent good( MockThrottleOutputHardware,
                                  MockThrottleMonitorHardware,
                                  Convert::ConstantTo<CurrentUltraLow>( 0.004 ),
                                  Convert::ConstantTo<CurrentUltraLow>( 0.020 ),
                                  (ResistanceVeryLow)HamJet::Characteristics::Population::PCUmainV2Population::ThrottleMonitorRShunt );


    EXPECT_EQ( good.TypeOfThrottle(), ThrottleType::Current);
    EXPECT_EQ( MockHAL::DACSet, false );
    EXPECT_EQ( MockHAL::AACEnabled, false );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::FourToTwentyMilliAmps );
    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Error );

    ResetTest();

    good.SetThrottle( PercentageUnipolar::Minimum );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0 );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::FourToTwentyMilliAmps );
    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Minimum );
}

TEST_F( TestThrottleActuatorCurrent, TestMinimumCurrentUltraLowParameterOutOfRange )
{
    ThrottleActuatorCurrent bad( MockThrottleOutputHardware,
                                 MockThrottleMonitorHardware,
                                 CurrentUltraLow::Maximum + 1,
                                 Convert::ConstantTo<CurrentUltraLow>( 0.020 ),
                                 (ResistanceVeryLow)HamJet::Characteristics::Population::PCUmainV2Population::ThrottleMonitorRShunt );

    EXPECT_EQ( MockHAL::DACSet, false );
    EXPECT_EQ( MockHAL::AACEnabled, false );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::Unconfigured );

    ResetTest();

    bad.SetThrottle( PercentageUnipolar::Minimum );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0 );
    EXPECT_EQ( MockHAL::AACEnabled, false );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::Unconfigured );
    EXPECT_EQ( bad.Throttle(), PercentageUnipolar::Error );

}

TEST_F( TestThrottleActuatorCurrent, TestMinimumCurrentUltraLowParameterSameAsMaximumCurrentUltraLowParameter )
{
    ThrottleActuatorCurrent bad( MockThrottleOutputHardware,
                                 MockThrottleMonitorHardware,
                                 Convert::ConstantTo<CurrentUltraLow>( 0.010 ),
                                 Convert::ConstantTo<CurrentUltraLow>( 0.010 ),
                                 (ResistanceVeryLow)HamJet::Characteristics::Population::PCUmainV2Population::ThrottleMonitorRShunt );

    EXPECT_EQ( MockHAL::DACSet, false );

    ResetTest();

    bad.SetThrottle( PercentageUnipolar::Minimum );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0 );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::FourToTwentyMilliAmps );
    EXPECT_EQ( bad.Throttle(), PercentageUnipolar::Error );
}

TEST_F( TestThrottleActuatorCurrent, TestMaximumCurrentUltraLowParameterOutOfRange )
{
    ThrottleActuatorCurrent bad( MockThrottleOutputHardware,
                                 MockThrottleMonitorHardware,
                                 Convert::ConstantTo<CurrentUltraLow>( 0.004 ),
                                 CurrentUltraLow::Maximum + 1,
                                 (ResistanceVeryLow)HamJet::Characteristics::Population::PCUmainV2Population::ThrottleMonitorRShunt );

    EXPECT_EQ( MockHAL::DACSet, false );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::Unconfigured );

    ResetTest();

    bad.SetThrottle( PercentageUnipolar::Minimum );

    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0 );
    EXPECT_EQ( MockHAL::AACEnabled, false );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::Unconfigured );
    EXPECT_EQ( bad.Throttle(), PercentageUnipolar::Error );
    EXPECT_EQ( true, bad.HasFault() );
}

TEST_F( TestThrottleActuatorCurrent, TestTooHighMaximumCurrentUltraLow )
{
    ThrottleActuatorCurrent bad( MockThrottleOutputHardware,
                                 MockThrottleMonitorHardware,
                                 Convert::ConstantTo<CurrentUltraLow>( 0.004 ),
                                 Convert::ConstantTo<CurrentUltraLow>( 0.021 ),
                                 (ResistanceVeryLow)HamJet::Characteristics::Population::PCUmainV2Population::ThrottleMonitorRShunt );

    EXPECT_EQ( MockHAL::DACSet, false );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::Unconfigured );

    ResetTest();

    bad.SetThrottle( PercentageUnipolar::Minimum );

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

HJ_DEATH_TEST_F( TestThrottleActuatorCurrent, TestNoPrimaryThrottleDAC )
{
    ThrottleOutputHardware badHardware(
        HWMap::DACChannel::DACNone,
        HWMap::DACChannel::DACT_P_DAC2,
        HWMap::AACChannel::AACT_P_xOUT_DRIVE,
        (HWMap::PWMChannel)0,
        (HWMap::PWMChannel)1 );

    EXPECT_EQ( false, badHardware.IsValid() );

    ASSERT_HJ_DEBUG_ASSERTS(
    {
        ThrottleActuatorCurrent bad( badHardware,
                                     MockThrottleMonitorHardware,
                                     Convert::ConstantTo<CurrentUltraLow>( 0 ),
                                     Convert::ConstantTo<CurrentUltraLow>( 5 ),
                                     (ResistanceVeryLow)HamJet::Characteristics::Population::PCUmainV2Population::ThrottleMonitorRShunt );

        EXPECT_EQ( MockHAL::DACSet, false );

        ResetTest();

        bad.SetThrottle( PercentageUnipolar::Minimum );

        EXPECT_EQ( MockHAL::DACSet, false );
    } );
}

TEST_F( TestThrottleActuatorCurrent, TestParametersIdenticalToAACConfiguration )
{
    // Test setting of throttle is correct without any scaling (4-20mA)
    ThrottleActuatorCurrent good( MockThrottleOutputHardware,
                                  MockThrottleMonitorHardware,
                                  Convert::ConstantTo<CurrentUltraLow>( 0.004 ),
                                  Convert::ConstantTo<CurrentUltraLow>( 0.020 ),
                                  (ResistanceVeryLow)HamJet::Characteristics::Population::PCUmainV2Population::ThrottleMonitorRShunt );

    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Error );

    good.SetThrottle( PercentageUnipolar::Minimum );
    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Minimum );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0 );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::FourToTwentyMilliAmps );

    ResetTest();

    good.SetThrottle( PercentageUnipolar::Maximum );
    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Maximum );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0xFFFF );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::FourToTwentyMilliAmps );

    ResetTest();

    good.SetThrottle( Convert::ConstantTo<PercentageUnipolar>( 50 ) );
    EXPECT_EQ( good.Throttle(), Convert::ConstantTo<PercentageUnipolar>( 50 ) );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, Divide( 0xFFFF, 2 ) );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::FourToTwentyMilliAmps );
}

TEST_F( TestThrottleActuatorCurrent, TestParametersAtLimits )
{
    ThrottleActuatorCurrent bad( MockThrottleOutputHardware,
                                 MockThrottleMonitorHardware,
                                 CurrentUltraLow::Minimum,
                                 CurrentUltraLow::Maximum,
                                 (ResistanceVeryLow)HamJet::Characteristics::Population::PCUmainV2Population::ThrottleMonitorRShunt );

    EXPECT_EQ( bad.Throttle(), PercentageUnipolar::Error );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::Unconfigured );

    bad.SetThrottle( PercentageUnipolar::Minimum );
    EXPECT_EQ( bad.Throttle(), PercentageUnipolar::Error );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0 );
    EXPECT_EQ( MockHAL::AACEnabled, false );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::Unconfigured );

    ResetTest();

    bad.SetThrottle( PercentageUnipolar::Maximum );
    EXPECT_EQ( bad.Throttle(), PercentageUnipolar::Error );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0 );
    EXPECT_EQ( MockHAL::AACEnabled, false );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::Unconfigured );

    ResetTest();

    bad.SetThrottle( Convert::ConstantTo<PercentageUnipolar>( 50 ) );
    EXPECT_EQ( bad.Throttle(), PercentageUnipolar::Error );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0 );
    EXPECT_EQ( MockHAL::AACEnabled, false );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::Unconfigured );
}

TEST_F( TestThrottleActuatorCurrent, TestSetThrottleToError )
{
    // Test setting of throttle is correct without any scaling
    ThrottleActuatorCurrent good( MockThrottleOutputHardware,
                                  MockThrottleMonitorHardware,
                                  Convert::ConstantTo<CurrentUltraLow>( 0.004 ),
                                  Convert::ConstantTo<CurrentUltraLow>( 0.020 ),
                                  (ResistanceVeryLow)HamJet::Characteristics::Population::PCUmainV2Population::ThrottleMonitorRShunt );

    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Error );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::FourToTwentyMilliAmps );

    good.SetThrottle( PercentageUnipolar::Error );
    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Error );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0 );
}

TEST_F( TestThrottleActuatorCurrent, TestParametersInsideAACConfiguration )
{
    // Test setting of throttle is correct with scaling
    // Set a 10-15mA range in the normal 4-20mA AAC
    ThrottleActuatorCurrent good( MockThrottleOutputHardware,
                                  MockThrottleMonitorHardware,
                                  Convert::ConstantTo<CurrentUltraLow>( 0.010 ),
                                  Convert::ConstantTo<CurrentUltraLow>( 0.015 ),
                                  (ResistanceVeryLow)HamJet::Characteristics::Population::PCUmainV2Population::ThrottleMonitorRShunt );

    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Error );

    good.SetThrottle( PercentageUnipolar::Minimum );
    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Minimum );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0x6000 );

    ResetTest();

    good.SetThrottle( PercentageUnipolar::Maximum );
    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Maximum );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0xAFFF );

    ResetTest();

    good.SetThrottle( Convert::ConstantTo<PercentageUnipolar>( 50 ) );
    EXPECT_EQ( good.Throttle(), Convert::ConstantTo<PercentageUnipolar>( 50 ) );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0x87FF );
}

TEST_F( TestThrottleActuatorCurrent, TestRecoversFromError )
{
    // Test setting of throttle recovers after an error
    ThrottleActuatorCurrent good( MockThrottleOutputHardware,
                                  MockThrottleMonitorHardware,
                                  Convert::ConstantTo<CurrentUltraLow>( 0.004 ),
                                  Convert::ConstantTo<CurrentUltraLow>( 0.020 ),
                                  (ResistanceVeryLow)HamJet::Characteristics::Population::PCUmainV2Population::ThrottleMonitorRShunt );

    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Error );

    good.SetThrottle( PercentageUnipolar::Minimum );
    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Minimum );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0 );

    ResetTest();

    good.SetThrottle( PercentageUnipolar::Error );
    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Error );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0 );

    ResetTest();

    good.SetThrottle( PercentageUnipolar::Maximum );
    EXPECT_EQ( good.Throttle(), PercentageUnipolar::Maximum );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0xFFFF );
}

TEST_F( TestThrottleActuatorCurrent, TestMonitoring )
{
    const float outputVoltageAtMinimumCurrent = 4.5f;
    const float minimumCurrent = 0.004f;

    ThrottleActuatorCurrent currentThrottle( MockThrottleOutputHardware,
                                             MockThrottleMonitorHardware,
                                             Convert::ConstantTo<CurrentUltraLow>( minimumCurrent ),
                                             Convert::ConstantTo<CurrentUltraLow>( 0.020 ),
                                             (ResistanceVeryLow)HamJet::Characteristics::Population::PCUmainV2Population::ThrottleMonitorRShunt );

    currentThrottle.SetThrottle( PercentageUnipolar::Minimum );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0 );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::FourToTwentyMilliAmps );
    EXPECT_EQ( currentThrottle.Throttle(), PercentageUnipolar::Minimum );

    // Mock the voltage readings.
    // Wrong reading, but told to not ignore on startup
    currentThrottle.StopIgnoringStartupFaults();
    MockHAL::ADCChannelReadings[0] = HamJet::RTE::Math::RoundToInt32( outputVoltageAtMinimumCurrent * ADCDriver::BaseFSD / 20.0f );
    MockHAL::ADCChannelReadings[1] = HamJet::RTE::Math::RoundToInt32( 9.0f * ADCDriver::BaseFSD / 20.0f );
    // Fill the Fault Leaky Bucket
    for ( uint32_t i = 0; i < 10; i++ )
    {
        currentThrottle.UpdateFeedback( true, true );
        ASSERT_EQ( currentThrottle.Feedback(), PercentageUnipolar::Minimum );
        ASSERT_EQ( currentThrottle.HasFault(), (i >= 9) );
    }

    // The reported feedback always follows the output.
    // The fault will be triggered if the feedback reading goes out of the fault tolerance range.
    EXPECT_EQ( currentThrottle.Feedback(), PercentageUnipolar::Minimum );
    EXPECT_EQ( currentThrottle.HasFault(), true );
}

TEST_F( TestThrottleActuatorCurrent, TestIgnoreMonitoringOnStartupUntilGoodReading )
{
    const float outputVoltageAtMinimumCurrent = 4.5f;
    const float minimumCurrent = 0.004f;

    ThrottleActuatorCurrent currentThrottle( MockThrottleOutputHardware,
                                             MockThrottleMonitorHardware,
                                             Convert::ConstantTo<CurrentUltraLow>( minimumCurrent ),
                                             Convert::ConstantTo<CurrentUltraLow>( 0.020 ),
                                             ( ResistanceVeryLow )HamJet::Characteristics::Population::PCUmainV2Population::ThrottleMonitorRShunt );

    currentThrottle.SetThrottle( PercentageUnipolar::Minimum );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0 );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::FourToTwentyMilliAmps );
    EXPECT_EQ( currentThrottle.Throttle(), PercentageUnipolar::Minimum );

    // Mock the voltage readings.
    MockHAL::ADCChannelReadings[0] = HamJet::RTE::Math::RoundToInt32( outputVoltageAtMinimumCurrent * ADCDriver::BaseFSD / 20.0f );
    ResistanceVeryLow shuntResistorValue = (ResistanceVeryLow) HamJet::Characteristics::Population::PCUmainV2Population::ThrottleMonitorRShunt;
    float totalResistance = Convert::ToFloat( shuntResistorValue ) + 10.0f;

    // Wrong reading on start-up
    MockHAL::ADCChannelReadings[1] = HamJet::RTE::Math::RoundToInt32( 9.0f * ADCDriver::BaseFSD / 20.0f );
    // Try to fill the Fault Leaky Bucket
    for ( uint32_t i = 0; i < 10; i++ )
    {
        currentThrottle.UpdateFeedback( true, true );
        ASSERT_EQ( currentThrottle.Feedback(), PercentageUnipolar::Minimum );
        ASSERT_EQ( currentThrottle.HasFault(), false );
    }

    // One good reading
    MockHAL::ADCChannelReadings[1] = HamJet::RTE::Math::RoundToInt32( ( minimumCurrent * totalResistance + outputVoltageAtMinimumCurrent ) * ADCDriver::BaseFSD / 20.0f );
    currentThrottle.UpdateFeedback( true, true );
    EXPECT_EQ( currentThrottle.Feedback(), PercentageUnipolar::Minimum );
    EXPECT_EQ( currentThrottle.HasFault(), false );

    // Try to fill the Fault Leaky Bucket again
    MockHAL::ADCChannelReadings[1] = HamJet::RTE::Math::RoundToInt32( 9.0f * ADCDriver::BaseFSD / 20.0f );
    for ( uint32_t i = 0; i < 10; i++ )
    {
        currentThrottle.UpdateFeedback( true, true );
        ASSERT_EQ( currentThrottle.Feedback(), PercentageUnipolar::Minimum );
        ASSERT_EQ( currentThrottle.HasFault(), ( i >= 9 ) );
    }

    // The reported feedback always follows the output.
    // The fault will be triggered if the feedback reading goes out of the fault tolerance range.
    EXPECT_EQ( currentThrottle.Feedback(), PercentageUnipolar::Minimum );
    EXPECT_EQ( currentThrottle.HasFault(), true );
}

TEST_F( TestThrottleActuatorCurrent, TestIgnoreMonitoringOnStartupWithSetToError )
{
    const float outputVoltageAtMinimumCurrent = 4.5f;
    const float minimumCurrent = 0.004f;

    ThrottleActuatorCurrent currentThrottle( MockThrottleOutputHardware,
                                             MockThrottleMonitorHardware,
                                             Convert::ConstantTo<CurrentUltraLow>( minimumCurrent ),
                                             Convert::ConstantTo<CurrentUltraLow>( 0.020 ),
                                             ( ResistanceVeryLow )HamJet::Characteristics::Population::PCUmainV2Population::ThrottleMonitorRShunt );

    // Set to Error, this forces different handling as it is never a fault with the Actuator if what it's set to is invalid.
    // But we can't treat this as a "good reading" because then we'll always cancel the fault mask on startup!
    currentThrottle.SetThrottle( PercentageUnipolar::Error );

    EXPECT_EQ( currentThrottle.Throttle(), PercentageUnipolar::Error );

    // Mock the voltage readings.
    MockHAL::ADCChannelReadings[0] = HamJet::RTE::Math::RoundToInt32( outputVoltageAtMinimumCurrent * ADCDriver::BaseFSD / 20.0f );
    ResistanceVeryLow shuntResistorValue = (ResistanceVeryLow) HamJet::Characteristics::Population::PCUmainV2Population::ThrottleMonitorRShunt;
    float totalResistance = Convert::ToFloat( shuntResistorValue ) + 10.0f;

    // Wrong reading on start-up
    MockHAL::ADCChannelReadings[1] = HamJet::RTE::Math::RoundToInt32( 9.0f * ADCDriver::BaseFSD / 20.0f );
    // Try to fill the Fault Leaky Bucket
    for ( uint32_t i = 0; i < 10; i++ )
    {
        currentThrottle.UpdateFeedback( true, true );
        ASSERT_EQ( currentThrottle.Feedback(), PercentageUnipolar::Error );
        ASSERT_EQ( currentThrottle.HasFault(), false );
    }

    // Now set the throttle to a good value, but leave the actual feedback
    currentThrottle.SetThrottle( PercentageUnipolar::Minimum );
    // Try to fill the Fault Leaky Bucket, should be ignored still as we've never seen good feedback
    for ( uint32_t i = 0; i < 10; i++ )
    {
        currentThrottle.UpdateFeedback( true, true );
        ASSERT_EQ( currentThrottle.Feedback(), PercentageUnipolar::Minimum );
        ASSERT_EQ( currentThrottle.HasFault(), false );
    }
}

TEST_F( TestThrottleActuatorCurrent, TestIgnoreMonitoringOnStartupUntilToldToStop )
{
    const float outputVoltageAtMinimumCurrent = 4.5f;
    const float minimumCurrent = 0.004f;

    ThrottleActuatorCurrent currentThrottle( MockThrottleOutputHardware,
                                             MockThrottleMonitorHardware,
                                             Convert::ConstantTo<CurrentUltraLow>( minimumCurrent ),
                                             Convert::ConstantTo<CurrentUltraLow>( 0.020 ),
                                             ( ResistanceVeryLow )HamJet::Characteristics::Population::PCUmainV2Population::ThrottleMonitorRShunt );

    currentThrottle.SetThrottle( PercentageUnipolar::Minimum );
    EXPECT_EQ( MockHAL::DACSet, true );
    EXPECT_EQ( MockHAL::DACValue, 0 );
    EXPECT_EQ( MockHAL::AACEnabled, true );
    EXPECT_EQ( MockHAL::AACConfiguration, MockHAL::AACConfiguration::FourToTwentyMilliAmps );
    EXPECT_EQ( currentThrottle.Throttle(), PercentageUnipolar::Minimum );

    // Mock the voltage readings.
    MockHAL::ADCChannelReadings[0] = HamJet::RTE::Math::RoundToInt32( outputVoltageAtMinimumCurrent * ADCDriver::BaseFSD / 20.0f );
    ResistanceVeryLow shuntResistorValue = (ResistanceVeryLow) HamJet::Characteristics::Population::PCUmainV2Population::ThrottleMonitorRShunt;
    float totalResistance = Convert::ToFloat( shuntResistorValue ) + 10.0f;

    // Wrong reading on start-up
    MockHAL::ADCChannelReadings[1] = HamJet::RTE::Math::RoundToInt32( 9.0f * ADCDriver::BaseFSD / 20.0f );
    // Try to fill the Fault Leaky Bucket
    for ( uint32_t i = 0; i < 10; i++ )
    {
        currentThrottle.UpdateFeedback( true, true );
        ASSERT_EQ( currentThrottle.Feedback(), PercentageUnipolar::Minimum );
        ASSERT_EQ( currentThrottle.HasFault(), false );
    }

    // Now stop, it should take 10 more error readings to fill the bucket
    currentThrottle.StopIgnoringStartupFaults();

    // Try to fill the Fault Leaky Bucket again
    MockHAL::ADCChannelReadings[1] = HamJet::RTE::Math::RoundToInt32( 9.0f * ADCDriver::BaseFSD / 20.0f );
    for ( uint32_t i = 0; i < 10; i++ )
    {
        currentThrottle.UpdateFeedback( true, true );
        ASSERT_EQ( currentThrottle.Feedback(), PercentageUnipolar::Minimum );
        ASSERT_EQ( currentThrottle.HasFault(), ( i >= 9 ) );
    }

    // The reported feedback always follows the output.
    // The fault will be triggered if the feedback reading goes out of the fault tolerance range.
    EXPECT_EQ( currentThrottle.Feedback(), PercentageUnipolar::Minimum );
    EXPECT_EQ( currentThrottle.HasFault(), true );
}