/// Test the Throttle Bias Manager
///
/// @file   TestThrottleBiasManager.cpp
/// @date   23/01/2019
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"
#include "HJHAL/Dummies/MockHAL.mock.h"
#include "ThrottleBiasActuator.h"


using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;

using namespace MockHAL;

namespace
{
    enum PotentiometerChannel
    {
        Primary = 0,
        Secondary
    };

    static const Voltage _BiasVREF = Convert::ConstantTo<Voltage>( 3.4 );
    static const Voltage _BiasDiodeV = Convert::ConstantTo<Voltage>( 0.3 );
    static const Resistance _BiasWiperR = Convert::ConstantTo<Resistance>( 1055 );

    static const Voltage _HighestVoltage = Convert::ConstantTo<Voltage>( 3.1 );
    static const Voltage _MiddlingVoltage = Convert::ConstantTo<Voltage>( 1.8 );
    static const Voltage _LowestVoltage = Convert::ConstantTo<Voltage>( 0.1 );
    static const Voltage _OverVoltage = Convert::ConstantTo<Voltage>( 5.0 );
    // 'Infinite' Resistance
    static const ResistanceHigh _InfiniteInputImpedance = ResistanceHigh::Maximum;
    static const ResistanceHigh _100KInputImpedance = Convert::ConstantTo<ResistanceHigh>( 100000 );

    // The "Expected" values were calculated using:
    // RefV   DiodeDropV   InputZ    FSD    BaseFSD
    // 3.4       0.3      Infinite  65535    65535
    static const uint32_t _ExpectedBiasForLowestVoltage = 2114;
    static const uint32_t _ExpectedBiasForMiddlingVoltage = 38052;
    static const uint32_t _ExpectedBiasForHighestVoltage = 65535;
    static const uint32_t _ExpectedSettingForOverVoltage = 65535;

    // RefV   DiodeDropV   InputZ    FSD    BaseFSD
    // 3.4       0.3       100000   65535    65535
    static const uint32_t _ExpectedBiasForLowestWith100KInputZ = 7729;
    static const uint32_t _ExpectedBiasForMiddlingWith100KInputZ = 40824;
    static const uint32_t _ExpectedBiasForHighestWith100KInputZ = 65535;
}

class TestThrottleBiasActuator : public testing::Test
{
public:
    ThrottleBiasActuator MockPrimaryThrottleBiasActuator =
        ThrottleBiasActuator( (HWMap::PotentiometerChannel)(PotentiometerChannel::Primary), _BiasVREF, _BiasDiodeV, _BiasWiperR, Discrete::Off );
    ThrottleBiasActuator MockSecondaryThrottleBiasActuator =
        ThrottleBiasActuator( (HWMap::PotentiometerChannel)(PotentiometerChannel::Secondary), _BiasVREF, _BiasDiodeV, _BiasWiperR, Discrete::Off );

    ThrottleBiasActuator MockInvertedPrimaryThrottleBiasActuator =
        ThrottleBiasActuator( (HWMap::PotentiometerChannel)(PotentiometerChannel::Primary), _BiasVREF, _BiasDiodeV, _BiasWiperR, Discrete::On );
    ThrottleBiasActuator MockInvertedSecondaryThrottleBiasActuator =
        ThrottleBiasActuator( (HWMap::PotentiometerChannel)(PotentiometerChannel::Secondary), _BiasVREF, _BiasDiodeV, _BiasWiperR, Discrete::On );

    void SetUp() override
    {
        MockHAL::ResetPotentiometer();
    }

protected:
    const uint16_t& _PrimaryRDAC = MockHAL::PotentiometerRDACValue[PotentiometerChannel::Primary];
    const uint16_t& _PrimaryEEPROM = MockHAL::PotentiometerEEPROMValue[PotentiometerChannel::Primary];
    const uint16_t& _SecondaryRDAC = MockHAL::PotentiometerRDACValue[PotentiometerChannel::Secondary];
    const uint16_t& _SecondaryEEPROM = MockHAL::PotentiometerEEPROMValue[PotentiometerChannel::Secondary];

private:

};

TEST_F( TestThrottleBiasActuator, TestBasicMidRange )
{
    MockPrimaryThrottleBiasActuator.SetThrottleBias( _MiddlingVoltage, _InfiniteInputImpedance );
    ASSERT_EQ( _ExpectedBiasForMiddlingVoltage, _PrimaryRDAC );
    ASSERT_EQ( _ExpectedBiasForMiddlingVoltage, _PrimaryEEPROM );

    MockSecondaryThrottleBiasActuator.SetThrottleBias( _MiddlingVoltage, _InfiniteInputImpedance );
    ASSERT_EQ( _ExpectedBiasForMiddlingVoltage, _SecondaryRDAC );
    ASSERT_EQ( _ExpectedBiasForMiddlingVoltage, _SecondaryEEPROM );

    MockInvertedPrimaryThrottleBiasActuator.SetThrottleBias( _MiddlingVoltage, _InfiniteInputImpedance );
    ASSERT_EQ( PotentiometerDriver::BaseFSD - _ExpectedBiasForMiddlingVoltage, _PrimaryRDAC );
    ASSERT_EQ( PotentiometerDriver::BaseFSD - _ExpectedBiasForMiddlingVoltage, _PrimaryEEPROM );

    MockInvertedSecondaryThrottleBiasActuator.SetThrottleBias( _MiddlingVoltage, _InfiniteInputImpedance );
    ASSERT_EQ( PotentiometerDriver::BaseFSD - _ExpectedBiasForMiddlingVoltage, _SecondaryRDAC );
    ASSERT_EQ( PotentiometerDriver::BaseFSD - _ExpectedBiasForMiddlingVoltage, _SecondaryEEPROM );
}

TEST_F( TestThrottleBiasActuator, TestVoltageRange )
{
    MockPrimaryThrottleBiasActuator.SetThrottleBias( _MiddlingVoltage, _InfiniteInputImpedance );
    ASSERT_EQ( _ExpectedBiasForMiddlingVoltage, _PrimaryEEPROM );

    MockInvertedSecondaryThrottleBiasActuator.SetThrottleBias( _MiddlingVoltage, _InfiniteInputImpedance );
    ASSERT_EQ( PotentiometerDriver::BaseFSD - _ExpectedBiasForMiddlingVoltage, _SecondaryRDAC );

    MockPrimaryThrottleBiasActuator.SetThrottleBias( _LowestVoltage, _InfiniteInputImpedance );
    ASSERT_EQ( _ExpectedBiasForLowestVoltage, _PrimaryEEPROM );

    MockInvertedSecondaryThrottleBiasActuator.SetThrottleBias( _LowestVoltage, _InfiniteInputImpedance );
    ASSERT_EQ( PotentiometerDriver::BaseFSD - _ExpectedBiasForLowestVoltage, _SecondaryRDAC );

    MockPrimaryThrottleBiasActuator.SetThrottleBias( _HighestVoltage, _InfiniteInputImpedance );
    ASSERT_EQ( _ExpectedBiasForHighestVoltage, _PrimaryEEPROM );

    MockInvertedSecondaryThrottleBiasActuator.SetThrottleBias( _HighestVoltage, _InfiniteInputImpedance );
    ASSERT_EQ( PotentiometerDriver::BaseFSD - _ExpectedBiasForHighestVoltage, _SecondaryRDAC );
}

TEST_F( TestThrottleBiasActuator, TestOverVoltage )
{
    MockPrimaryThrottleBiasActuator.SetThrottleBias( _OverVoltage, _InfiniteInputImpedance );
    ASSERT_EQ( _ExpectedSettingForOverVoltage, _PrimaryRDAC );

    MockInvertedSecondaryThrottleBiasActuator.SetThrottleBias( _OverVoltage, _InfiniteInputImpedance );
    ASSERT_EQ( 0, _SecondaryEEPROM );
}


TEST_F( TestThrottleBiasActuator, TestVoltageMinimum )
{
    MockPrimaryThrottleBiasActuator.SetThrottleBias( _MiddlingVoltage, _InfiniteInputImpedance );
    MockPrimaryThrottleBiasActuator.SetThrottleBias( Voltage::Minimum, _InfiniteInputImpedance );
    ASSERT_EQ( 0, _PrimaryRDAC );
    ASSERT_EQ( 0, _PrimaryEEPROM );

    MockInvertedPrimaryThrottleBiasActuator.SetThrottleBias( _MiddlingVoltage, _InfiniteInputImpedance );
    MockInvertedPrimaryThrottleBiasActuator.SetThrottleBias( Voltage::Minimum, _InfiniteInputImpedance );
    ASSERT_EQ( PotentiometerDriver::BaseFSD, _PrimaryRDAC );
    ASSERT_EQ( PotentiometerDriver::BaseFSD, _PrimaryEEPROM );
}


TEST_F( TestThrottleBiasActuator, TestWithInputZ )
{
    MockPrimaryThrottleBiasActuator.SetThrottleBias( _MiddlingVoltage, _InfiniteInputImpedance );
    MockPrimaryThrottleBiasActuator.SetThrottleBias( _MiddlingVoltage, ResistanceHigh::Error );
    ASSERT_EQ( 0, _PrimaryRDAC );
    MockPrimaryThrottleBiasActuator.SetThrottleBias( _MiddlingVoltage, ResistanceHigh::NotFitted );
    ASSERT_EQ( _ExpectedBiasForMiddlingVoltage, _PrimaryEEPROM );

    MockPrimaryThrottleBiasActuator.SetThrottleBias( _MiddlingVoltage, _100KInputImpedance );
    ASSERT_EQ( _ExpectedBiasForMiddlingWith100KInputZ, _PrimaryEEPROM );

    MockInvertedSecondaryThrottleBiasActuator.SetThrottleBias( _MiddlingVoltage, _100KInputImpedance );
    ASSERT_EQ( PotentiometerDriver::BaseFSD - _ExpectedBiasForMiddlingWith100KInputZ, _SecondaryRDAC );

    MockPrimaryThrottleBiasActuator.SetThrottleBias( _LowestVoltage, _100KInputImpedance );
    ASSERT_EQ( _ExpectedBiasForLowestWith100KInputZ, _PrimaryEEPROM );

    MockInvertedSecondaryThrottleBiasActuator.SetThrottleBias( _LowestVoltage, _100KInputImpedance );
    ASSERT_EQ( PotentiometerDriver::BaseFSD - _ExpectedBiasForLowestWith100KInputZ, _SecondaryRDAC );

    MockPrimaryThrottleBiasActuator.SetThrottleBias( _HighestVoltage, _100KInputImpedance );
    ASSERT_EQ( _ExpectedBiasForHighestWith100KInputZ, _PrimaryEEPROM );

    MockInvertedSecondaryThrottleBiasActuator.SetThrottleBias( _HighestVoltage, _100KInputImpedance );
    ASSERT_EQ( PotentiometerDriver::BaseFSD - _ExpectedBiasForHighestWith100KInputZ, _SecondaryRDAC );
}


TEST_F( TestThrottleBiasActuator, TestSetMidRangePot )
{
    MockPrimaryThrottleBiasActuator.SetThrottleBias( Voltage::MidRange, ResistanceHigh::NotFitted );
    ASSERT_EQ( 0, _PrimaryRDAC );
    ASSERT_EQ( 0, _PrimaryEEPROM );

    MockInvertedSecondaryThrottleBiasActuator.SetThrottleBias( Voltage::MidRange, ResistanceHigh::Error );
    ASSERT_EQ( PotentiometerDriver::BaseFSD, _SecondaryRDAC );
    ASSERT_EQ( PotentiometerDriver::BaseFSD, _SecondaryEEPROM );

    MockPrimaryThrottleBiasActuator.SetThrottleBias( Voltage::MidRange, _InfiniteInputImpedance );
    ASSERT_EQ( 0, _PrimaryEEPROM );

    MockInvertedSecondaryThrottleBiasActuator.SetThrottleBias( Voltage::MidRange, _100KInputImpedance );
    ASSERT_EQ( PotentiometerDriver::BaseFSD, _SecondaryRDAC );
}


TEST_F( TestThrottleBiasActuator, TestNotInRangeVoltage )
{
    MockPrimaryThrottleBiasActuator.SetThrottleBias( Voltage::MidRange, _InfiniteInputImpedance );
    MockPrimaryThrottleBiasActuator.SetThrottleBias( Voltage::NotFitted, _InfiniteInputImpedance );
    ASSERT_EQ( 0, _PrimaryRDAC );

    MockInvertedSecondaryThrottleBiasActuator.SetThrottleBias( Voltage::Error, _InfiniteInputImpedance );
    ASSERT_EQ( PotentiometerDriver::BaseFSD, _SecondaryEEPROM );

    MockPrimaryThrottleBiasActuator.SetThrottleBias( Voltage::MidRange, _InfiniteInputImpedance );
    MockPrimaryThrottleBiasActuator.SetThrottleBias( Voltage::Floating, _InfiniteInputImpedance );
    ASSERT_EQ( 0, _PrimaryRDAC );
}


TEST_F( TestThrottleBiasActuator, TestBadlyMadeThrottleBiasActuator )
{
    ThrottleBiasActuator badInversionActuator( (HWMap::PotentiometerChannel)(PotentiometerChannel::Primary),
                                                _BiasVREF, _BiasDiodeV, _BiasWiperR, Discrete::NotFitted );

    // Set a known Output
    MockPrimaryThrottleBiasActuator.SetThrottleBias( _MiddlingVoltage, ResistanceHigh::NotFitted );
    ASSERT_EQ( _ExpectedBiasForMiddlingVoltage, _PrimaryRDAC );
    // Set a different level
    badInversionActuator.SetThrottleBias( Voltage::Minimum, ResistanceHigh::NotFitted );
    // Check Output has not changed
    ASSERT_EQ( _ExpectedBiasForMiddlingVoltage, _PrimaryRDAC );
}



TEST_F( TestThrottleBiasActuator, TestInvalidThrottleBiasActuatorHardware )
{
    // Create a throttle Bias with unsupported hardware
    ThrottleBiasActuator invalidHardwareActuator( (HWMap::PotentiometerChannel)HWMap::ChannelNone,
                                                   _BiasVREF, _BiasDiodeV, _BiasWiperR, Discrete::Off );

    ASSERT_FALSE( invalidHardwareActuator.SetThrottleBias( _MiddlingVoltage, ResistanceHigh::NotFitted ) );
    ASSERT_FALSE( invalidHardwareActuator.SetThrottleBias( Voltage::NotFitted, ResistanceHigh::NominalMinimum ) );
    ASSERT_TRUE( invalidHardwareActuator.SetThrottleBias( Voltage::NotFitted, ResistanceHigh::NotFitted ) );


    ASSERT_FALSE( invalidHardwareActuator.SetThrottleBias( CurrentUltraLow::NominalMinimum ) );
    ASSERT_TRUE( invalidHardwareActuator.SetThrottleBias( CurrentUltraLow::NotFitted ) );
}
