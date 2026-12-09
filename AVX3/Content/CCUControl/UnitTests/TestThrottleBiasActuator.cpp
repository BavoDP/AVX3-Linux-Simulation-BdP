/// Test the Throttle Bias Manager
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
        PrimaryMode,
        Secondary,
        SecondaryMode
    };

    static constexpr Voltage _BiasVREF = Convert::ConstantTo<Voltage>( 4.56 );
    static constexpr Voltage _ActuatorVREF = Convert::ConstantTo<Voltage>( 4.096 );
    static constexpr ResistanceHigh _BiasRHighREF = Convert::ConstantTo<ResistanceHigh>( 12000 );
    static constexpr ResistanceHigh _BiasPotR = Convert::ConstantTo<ResistanceHigh>( 10000 );
    static constexpr uint32_t _VoltageModePotValue = 0;
    static constexpr uint32_t _CurrentModePotValue = 65535;
    static constexpr Voltage _VoltageModeMax = Convert::ConstantTo<Voltage>( 10 );
    static constexpr CurrentUltraLow _CurrentModeMin = Convert::ConstantTo<CurrentUltraLow>( 0 );
    static constexpr CurrentUltraLow _CurrentModeMax = Convert::ConstantTo<CurrentUltraLow>( 0.024 );

    static const Voltage _PotentiometerMaxOutputVoltage = ( _BiasVREF * _BiasPotR ) / ( _BiasRHighREF + _BiasPotR );
    static const CurrentUltraLow _CurrentRange = _CurrentModeMax - _CurrentModeMin;
    static const CurrentUltraLow _CurrentModeSettableMax = ( _PotentiometerMaxOutputVoltage * _CurrentRange ) / _ActuatorVREF;
    static const Voltage _VoltageModeSettableMax = ( _PotentiometerMaxOutputVoltage * _VoltageModeMax ) / _ActuatorVREF;

    static constexpr Voltage _HighestVoltage = Convert::ConstantTo<Voltage>( 5.06 );
    static constexpr Voltage _MiddlingVoltage = Convert::ConstantTo<Voltage>( 2.53 );
    static constexpr Voltage _LowVoltage = Convert::ConstantTo<Voltage>( 1 );
    static constexpr Voltage _LowestVoltage = Convert::ConstantTo<Voltage>( 0 );
    static constexpr Voltage _OverVoltage = Convert::ConstantTo<Voltage>( 6.0 );

    static constexpr CurrentUltraLow _HighestCurrent = Convert::ConstantTo<CurrentUltraLow>( 0.0121 );
    static constexpr CurrentUltraLow _MiddlingCurrent = Convert::ConstantTo<CurrentUltraLow>( 0.006 );
    static constexpr CurrentUltraLow _LowCurrent = Convert::ConstantTo<CurrentUltraLow>( 0.0025 );
    static constexpr CurrentUltraLow _LowestCurrent = Convert::ConstantTo<CurrentUltraLow>( 0 );
    static constexpr CurrentUltraLow _OverCurrent = Convert::ConstantTo<CurrentUltraLow>( 0.013 );
    // 'Infinite' Resistance
    static const ResistanceHigh _InfiniteInputImpedance = ResistanceHigh::Maximum;

    // The "Expected" values were calculated using:
    // RefV   ActuatorVREF   RHighRE  WiperR   VoltageMax  FSD    BaseFSD
    // 3.4       0.3          12000    1000        10.0   65535    65535
    static const uint32_t _ExpectedBiasForLowestVoltage = 0;
    static const uint32_t _ExpectedBiasForLowVoltage = 12956;
    static const uint32_t _ExpectedBiasForMiddlingVoltage = 32780;
    static const uint32_t _ExpectedBiasForHighestVoltage = 65535;
    static const uint32_t _ExpectedSettingForOverVoltage = 65535;

    // The "Expected" values were calculated using:
    // RefV   ActuatorVREF   RHighRE  WiperR  CurrentMin  CurrentMax  FSD    BaseFSD
    // 3.4        0.3          12000    1000      0         0.024    65535    65535
    static const uint32_t _ExpectedBiasForLowestCurrent = 0;
    static const uint32_t _ExpectedBiasForLowCurrent = 13652;
    static const uint32_t _ExpectedBiasForMiddlingCurrent = 32766;
    static const uint32_t _ExpectedBiasForHighestCurrent = 65535;
    static const uint32_t _ExpectedSettingForOverCurrent = 65535;
}

class TestThrottleBiasActuator : public testing::Test
{
public:
    ThrottleBiasActuator MockPrimaryThrottleBiasActuator =
        ThrottleBiasActuator( (HWMap::PotentiometerChannel)(PotentiometerChannel::Primary), (HWMap::PotentiometerChannel)( PotentiometerChannel::PrimaryMode ),
                               Discrete::Off, _VoltageModeSettableMax, _CurrentModeSettableMax, _VoltageModePotValue, _CurrentModePotValue, _CurrentModeMin );
    ThrottleBiasActuator MockSecondaryThrottleBiasActuator =
        ThrottleBiasActuator( (HWMap::PotentiometerChannel)(PotentiometerChannel::Secondary), (HWMap::PotentiometerChannel)( PotentiometerChannel::PrimaryMode ),
                              Discrete::Off, _VoltageModeSettableMax, _CurrentModeSettableMax, _VoltageModePotValue, _CurrentModePotValue, _CurrentModeMin );

    ThrottleBiasActuator MockInvertedPrimaryThrottleBiasActuator =
        ThrottleBiasActuator( (HWMap::PotentiometerChannel)(PotentiometerChannel::Primary), (HWMap::PotentiometerChannel)( PotentiometerChannel::SecondaryMode ),
                              Discrete::On, _VoltageModeSettableMax, _CurrentModeSettableMax, _VoltageModePotValue, _CurrentModePotValue, _CurrentModeMin );

    ThrottleBiasActuator MockInvertedSecondaryThrottleBiasActuator =
        ThrottleBiasActuator( (HWMap::PotentiometerChannel)(PotentiometerChannel::Secondary), (HWMap::PotentiometerChannel)( PotentiometerChannel::SecondaryMode ),
                              Discrete::On, _VoltageModeSettableMax, _CurrentModeSettableMax, _VoltageModePotValue, _CurrentModePotValue, _CurrentModeMin );

    void SetUp() override
    {
        MockHAL::ResetPotentiometer();
    }

protected:
    const uint16_t& _PrimaryRDAC = MockHAL::PotentiometerRDACValue[PotentiometerChannel::Primary];
    const uint16_t& _PrimaryEEPROM = MockHAL::PotentiometerEEPROMValue[PotentiometerChannel::Primary];
    const uint16_t& _SecondaryRDAC = MockHAL::PotentiometerRDACValue[PotentiometerChannel::Secondary];
    const uint16_t& _SecondaryEEPROM = MockHAL::PotentiometerEEPROMValue[PotentiometerChannel::Secondary];
    const uint16_t& _PrimaryModeRDAC = MockHAL::PotentiometerRDACValue[PotentiometerChannel::PrimaryMode];
    const uint16_t& _PrimaryModeEEPROM = MockHAL::PotentiometerEEPROMValue[PotentiometerChannel::PrimaryMode];
    const uint16_t& _SecondaryModeRDAC = MockHAL::PotentiometerRDACValue[PotentiometerChannel::SecondaryMode];
    const uint16_t& _SecondaryModeEEPROM = MockHAL::PotentiometerEEPROMValue[PotentiometerChannel::SecondaryMode];

private:

};

TEST_F( TestThrottleBiasActuator, TestBasicVoltageMidRange )
{
    ASSERT_TRUE( MockPrimaryThrottleBiasActuator.SetThrottleBias( _MiddlingVoltage, _InfiniteInputImpedance ) );
    ASSERT_EQ( _ExpectedBiasForMiddlingVoltage, _PrimaryRDAC );
    ASSERT_EQ( _ExpectedBiasForMiddlingVoltage, _PrimaryEEPROM );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeEEPROM );

    ASSERT_TRUE( MockSecondaryThrottleBiasActuator.SetThrottleBias( _MiddlingVoltage, _InfiniteInputImpedance ) );
    ASSERT_EQ( _ExpectedBiasForMiddlingVoltage, _SecondaryRDAC );
    ASSERT_EQ( _ExpectedBiasForMiddlingVoltage, _SecondaryEEPROM );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeEEPROM );

    ASSERT_TRUE( MockInvertedPrimaryThrottleBiasActuator.SetThrottleBias( _MiddlingVoltage, _InfiniteInputImpedance ) );
    ASSERT_EQ( PotentiometerDriver::BaseFSD - _ExpectedBiasForMiddlingVoltage, _PrimaryRDAC );
    ASSERT_EQ( PotentiometerDriver::BaseFSD - _ExpectedBiasForMiddlingVoltage, _PrimaryEEPROM );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeEEPROM );

    ASSERT_TRUE( MockInvertedSecondaryThrottleBiasActuator.SetThrottleBias( _MiddlingVoltage, _InfiniteInputImpedance ) );
    ASSERT_EQ( PotentiometerDriver::BaseFSD - _ExpectedBiasForMiddlingVoltage, _SecondaryRDAC );
    ASSERT_EQ( PotentiometerDriver::BaseFSD - _ExpectedBiasForMiddlingVoltage, _SecondaryEEPROM );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeEEPROM );
}

TEST_F( TestThrottleBiasActuator, TestVoltageRange )
{
    MockPrimaryThrottleBiasActuator.SetThrottleBias( _MiddlingVoltage, _InfiniteInputImpedance );
    ASSERT_EQ( _ExpectedBiasForMiddlingVoltage, _PrimaryEEPROM );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeEEPROM );

    MockInvertedSecondaryThrottleBiasActuator.SetThrottleBias( _MiddlingVoltage, _InfiniteInputImpedance );
    ASSERT_EQ( PotentiometerDriver::BaseFSD - _ExpectedBiasForMiddlingVoltage, _SecondaryRDAC );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeEEPROM );

    MockPrimaryThrottleBiasActuator.SetThrottleBias( _LowestVoltage, _InfiniteInputImpedance );
    ASSERT_EQ( _ExpectedBiasForLowestVoltage, _PrimaryEEPROM );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeEEPROM );

    MockInvertedSecondaryThrottleBiasActuator.SetThrottleBias( _LowestVoltage, _InfiniteInputImpedance );
    ASSERT_EQ( PotentiometerDriver::BaseFSD - _ExpectedBiasForLowestVoltage, _SecondaryRDAC );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeEEPROM );

    MockPrimaryThrottleBiasActuator.SetThrottleBias( _LowVoltage, _InfiniteInputImpedance );
    ASSERT_EQ( _ExpectedBiasForLowVoltage, _PrimaryEEPROM );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeEEPROM );

    MockInvertedSecondaryThrottleBiasActuator.SetThrottleBias( _LowVoltage, _InfiniteInputImpedance );
    ASSERT_EQ( PotentiometerDriver::BaseFSD - _ExpectedBiasForLowVoltage, _SecondaryRDAC );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeEEPROM );

    MockPrimaryThrottleBiasActuator.SetThrottleBias( _HighestVoltage, _InfiniteInputImpedance );
    ASSERT_EQ( _ExpectedBiasForHighestVoltage, _PrimaryEEPROM );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeEEPROM );

    MockInvertedSecondaryThrottleBiasActuator.SetThrottleBias( _HighestVoltage, _InfiniteInputImpedance );
    ASSERT_EQ( PotentiometerDriver::BaseFSD - _ExpectedBiasForHighestVoltage, _SecondaryRDAC );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeEEPROM );
}

TEST_F( TestThrottleBiasActuator, TestOverVoltage )
{
    MockPrimaryThrottleBiasActuator.SetThrottleBias( _OverVoltage, _InfiniteInputImpedance );
    ASSERT_EQ( _ExpectedSettingForOverVoltage, _PrimaryRDAC );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeEEPROM );

    MockInvertedSecondaryThrottleBiasActuator.SetThrottleBias( _OverVoltage, _InfiniteInputImpedance );
    ASSERT_EQ( 0, _SecondaryEEPROM );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeEEPROM );
}


TEST_F( TestThrottleBiasActuator, TestVoltageMinimum )
{
    MockPrimaryThrottleBiasActuator.SetThrottleBias( _MiddlingVoltage, _InfiniteInputImpedance );
    MockPrimaryThrottleBiasActuator.SetThrottleBias( Voltage::Minimum, _InfiniteInputImpedance );
    ASSERT_EQ( 0, _PrimaryRDAC );
    ASSERT_EQ( 0, _PrimaryEEPROM );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeEEPROM );

    MockInvertedPrimaryThrottleBiasActuator.SetThrottleBias( _MiddlingVoltage, _InfiniteInputImpedance );
    MockInvertedPrimaryThrottleBiasActuator.SetThrottleBias( Voltage::Minimum, _InfiniteInputImpedance );
    ASSERT_EQ( PotentiometerDriver::BaseFSD, _PrimaryRDAC );
    ASSERT_EQ( PotentiometerDriver::BaseFSD, _PrimaryEEPROM );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeEEPROM );
}


TEST_F( TestThrottleBiasActuator, TestSetVoltageMidRangePot )
{
    MockPrimaryThrottleBiasActuator.SetThrottleBias( Voltage::MidRange, ResistanceHigh::NotFitted );
    ASSERT_EQ( 0, _PrimaryRDAC );
    ASSERT_EQ( 0, _PrimaryEEPROM );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeEEPROM );

    MockInvertedSecondaryThrottleBiasActuator.SetThrottleBias( Voltage::MidRange, ResistanceHigh::Error );
    ASSERT_EQ( PotentiometerDriver::BaseFSD, _SecondaryRDAC );
    ASSERT_EQ( PotentiometerDriver::BaseFSD, _SecondaryEEPROM );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeEEPROM );

    MockPrimaryThrottleBiasActuator.SetThrottleBias( Voltage::MidRange, _InfiniteInputImpedance );
    ASSERT_EQ( 0, _PrimaryEEPROM );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeEEPROM );

    MockInvertedSecondaryThrottleBiasActuator.SetThrottleBias( Voltage::MidRange, _InfiniteInputImpedance );
    ASSERT_EQ( PotentiometerDriver::BaseFSD, _SecondaryRDAC );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeEEPROM );
}


TEST_F( TestThrottleBiasActuator, TestNotInRangeVoltage )
{
    MockPrimaryThrottleBiasActuator.SetThrottleBias( Voltage::MidRange, _InfiniteInputImpedance );
    MockPrimaryThrottleBiasActuator.SetThrottleBias( Voltage::NotFitted, _InfiniteInputImpedance );
    ASSERT_EQ( 0, _PrimaryRDAC );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeEEPROM );

    MockInvertedSecondaryThrottleBiasActuator.SetThrottleBias( Voltage::Error, _InfiniteInputImpedance );
    ASSERT_EQ( PotentiometerDriver::BaseFSD, _SecondaryEEPROM );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeEEPROM );

    MockPrimaryThrottleBiasActuator.SetThrottleBias( Voltage::MidRange, _InfiniteInputImpedance );
    MockPrimaryThrottleBiasActuator.SetThrottleBias( Voltage::Floating, _InfiniteInputImpedance );
    ASSERT_EQ( 0, _PrimaryRDAC );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _VoltageModePotValue, _PrimaryModeEEPROM );
}


TEST_F( TestThrottleBiasActuator, TestBasicCurrentMidRange )
{
    MockPrimaryThrottleBiasActuator.SetThrottleBias( _MiddlingCurrent );
    ASSERT_EQ( _ExpectedBiasForMiddlingCurrent, _PrimaryRDAC );
    ASSERT_EQ( _ExpectedBiasForMiddlingCurrent, _PrimaryEEPROM );
    ASSERT_EQ( _CurrentModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _CurrentModePotValue, _PrimaryModeEEPROM );

    MockSecondaryThrottleBiasActuator.SetThrottleBias( _MiddlingCurrent );
    ASSERT_EQ( _ExpectedBiasForMiddlingCurrent, _SecondaryRDAC );
    ASSERT_EQ( _ExpectedBiasForMiddlingCurrent, _SecondaryEEPROM );
    ASSERT_EQ( _CurrentModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _CurrentModePotValue, _PrimaryModeEEPROM );

    MockInvertedPrimaryThrottleBiasActuator.SetThrottleBias( _MiddlingCurrent );
    ASSERT_EQ( PotentiometerDriver::BaseFSD - _ExpectedBiasForMiddlingCurrent, _PrimaryRDAC );
    ASSERT_EQ( PotentiometerDriver::BaseFSD - _ExpectedBiasForMiddlingCurrent, _PrimaryEEPROM );
    ASSERT_EQ( _CurrentModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _CurrentModePotValue, _PrimaryModeEEPROM );

    MockInvertedSecondaryThrottleBiasActuator.SetThrottleBias( _MiddlingCurrent );
    ASSERT_EQ( PotentiometerDriver::BaseFSD - _ExpectedBiasForMiddlingCurrent, _SecondaryRDAC );
    ASSERT_EQ( PotentiometerDriver::BaseFSD - _ExpectedBiasForMiddlingCurrent, _SecondaryEEPROM );
    ASSERT_EQ( _CurrentModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _CurrentModePotValue, _PrimaryModeEEPROM );
}

TEST_F( TestThrottleBiasActuator, TestCurrentRange )
{
    MockPrimaryThrottleBiasActuator.SetThrottleBias( _MiddlingCurrent );
    ASSERT_EQ( _ExpectedBiasForMiddlingCurrent, _PrimaryEEPROM );
    ASSERT_EQ( _CurrentModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _CurrentModePotValue, _PrimaryModeEEPROM );

    MockInvertedSecondaryThrottleBiasActuator.SetThrottleBias( _MiddlingCurrent );
    ASSERT_EQ( PotentiometerDriver::BaseFSD - _ExpectedBiasForMiddlingCurrent, _SecondaryRDAC );
    ASSERT_EQ( _CurrentModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _CurrentModePotValue, _PrimaryModeEEPROM );

    MockPrimaryThrottleBiasActuator.SetThrottleBias( _LowestCurrent );
    ASSERT_EQ( _ExpectedBiasForLowestCurrent, _PrimaryEEPROM );
    ASSERT_EQ( _CurrentModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _CurrentModePotValue, _PrimaryModeEEPROM );

    MockInvertedSecondaryThrottleBiasActuator.SetThrottleBias( _LowestCurrent );
    ASSERT_EQ( PotentiometerDriver::BaseFSD - _ExpectedBiasForLowestCurrent, _SecondaryRDAC );
    ASSERT_EQ( _CurrentModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _CurrentModePotValue, _PrimaryModeEEPROM );

    MockPrimaryThrottleBiasActuator.SetThrottleBias( _LowCurrent );
    ASSERT_EQ( _ExpectedBiasForLowCurrent, _PrimaryEEPROM );
    ASSERT_EQ( _CurrentModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _CurrentModePotValue, _PrimaryModeEEPROM );

    MockInvertedSecondaryThrottleBiasActuator.SetThrottleBias( _LowCurrent );
    ASSERT_EQ( PotentiometerDriver::BaseFSD - _ExpectedBiasForLowCurrent, _SecondaryRDAC );
    ASSERT_EQ( _CurrentModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _CurrentModePotValue, _PrimaryModeEEPROM );

    MockPrimaryThrottleBiasActuator.SetThrottleBias( _HighestCurrent );
    ASSERT_EQ( _ExpectedBiasForHighestCurrent, _PrimaryEEPROM );
    ASSERT_EQ( _CurrentModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _CurrentModePotValue, _PrimaryModeEEPROM );

    MockInvertedSecondaryThrottleBiasActuator.SetThrottleBias( _HighestCurrent );
    ASSERT_EQ( PotentiometerDriver::BaseFSD - _ExpectedBiasForHighestCurrent, _SecondaryRDAC );
    ASSERT_EQ( _CurrentModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _CurrentModePotValue, _PrimaryModeEEPROM );
}

TEST_F( TestThrottleBiasActuator, TestOverCurrent )
{
    MockPrimaryThrottleBiasActuator.SetThrottleBias( _OverCurrent );
    ASSERT_EQ( _ExpectedSettingForOverCurrent, _PrimaryRDAC );
    ASSERT_EQ( _CurrentModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _CurrentModePotValue, _PrimaryModeEEPROM );

    MockInvertedSecondaryThrottleBiasActuator.SetThrottleBias( _OverCurrent );
    ASSERT_EQ( 0, _SecondaryEEPROM );
    ASSERT_EQ( _CurrentModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _CurrentModePotValue, _PrimaryModeEEPROM );
}


TEST_F( TestThrottleBiasActuator, TestCurrentMinimum )
{
    MockPrimaryThrottleBiasActuator.SetThrottleBias( _MiddlingCurrent );
    MockPrimaryThrottleBiasActuator.SetThrottleBias( Current::Minimum );
    ASSERT_EQ( 0, _PrimaryRDAC );
    ASSERT_EQ( 0, _PrimaryEEPROM );
    ASSERT_EQ( _CurrentModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _CurrentModePotValue, _PrimaryModeEEPROM );

    MockInvertedPrimaryThrottleBiasActuator.SetThrottleBias( _MiddlingCurrent );
    MockInvertedPrimaryThrottleBiasActuator.SetThrottleBias( Current::Minimum );
    ASSERT_EQ( PotentiometerDriver::BaseFSD, _PrimaryRDAC );
    ASSERT_EQ( PotentiometerDriver::BaseFSD, _PrimaryEEPROM );
    ASSERT_EQ( _CurrentModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _CurrentModePotValue, _PrimaryModeEEPROM );
}

TEST_F( TestThrottleBiasActuator, TestNotInRangeCurrent )
{
    MockPrimaryThrottleBiasActuator.SetThrottleBias( Current::NotFitted );
    ASSERT_EQ( 0, _PrimaryRDAC );
    ASSERT_EQ( _CurrentModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _CurrentModePotValue, _PrimaryModeEEPROM );

    MockInvertedSecondaryThrottleBiasActuator.SetThrottleBias( Current::Error );
    ASSERT_EQ( PotentiometerDriver::BaseFSD, _SecondaryEEPROM );
    ASSERT_EQ( _CurrentModePotValue, _PrimaryModeRDAC );
    ASSERT_EQ( _CurrentModePotValue, _PrimaryModeEEPROM );
}

TEST_F( TestThrottleBiasActuator, TestBadlyMadeThrottleBiasActuator )
{
    ThrottleBiasActuator badInversionActuator( (HWMap::PotentiometerChannel)( PotentiometerChannel::Secondary ), (HWMap::PotentiometerChannel)( PotentiometerChannel::PrimaryMode ),
                                                Discrete::NotFitted, _VoltageModeSettableMax, _CurrentModeSettableMax, _VoltageModePotValue, _CurrentModePotValue, _CurrentModeMin );

    // Set a known Output
    MockPrimaryThrottleBiasActuator.SetThrottleBias( _MiddlingVoltage, ResistanceHigh::NotFitted );
    ASSERT_EQ( _ExpectedBiasForMiddlingVoltage, _PrimaryRDAC );
    // Set a different level
    badInversionActuator.SetThrottleBias( Voltage::Minimum, ResistanceHigh::NotFitted );
    // Check Output has not changed
    ASSERT_EQ( _ExpectedBiasForMiddlingVoltage, _PrimaryRDAC );

    // Set a known Output
    MockPrimaryThrottleBiasActuator.SetThrottleBias( _MiddlingCurrent );
    ASSERT_EQ( _ExpectedBiasForMiddlingCurrent, _PrimaryRDAC );
    // Set a different level
    badInversionActuator.SetThrottleBias( Current::Minimum );
    // Check Output has not changed
    ASSERT_EQ( _ExpectedBiasForMiddlingCurrent, _PrimaryRDAC );
}

TEST_F( TestThrottleBiasActuator, TestInvalidThrottleBiasActuatorHardware )
{
    // Create a throttle Bias with unsupported hardware
    ThrottleBiasActuator invalidHardwareActuator( (HWMap::PotentiometerChannel)HWMap::ChannelNone, (HWMap::PotentiometerChannel)( PotentiometerChannel::PrimaryMode ),
                                                Discrete::Off, _VoltageModeSettableMax, _CurrentModeSettableMax, _VoltageModePotValue, _CurrentModePotValue, _CurrentModeMin );

    ASSERT_FALSE( invalidHardwareActuator.SetThrottleBias( _MiddlingVoltage, ResistanceHigh::NotFitted ) );
    ASSERT_FALSE( invalidHardwareActuator.SetThrottleBias( Voltage::NotFitted, ResistanceHigh::NominalMinimum ) );
    ASSERT_TRUE( invalidHardwareActuator.SetThrottleBias( Voltage::NotFitted, ResistanceHigh::NotFitted ) );


    ASSERT_FALSE( invalidHardwareActuator.SetThrottleBias( _MiddlingCurrent ) );
    ASSERT_TRUE( invalidHardwareActuator.SetThrottleBias( CurrentUltraLow::NotFitted ) );
}
