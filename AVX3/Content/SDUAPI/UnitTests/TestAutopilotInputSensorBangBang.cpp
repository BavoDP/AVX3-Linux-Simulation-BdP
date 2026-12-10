/// Test the Bang-Bang Autopilot Input Sensor
///
/// @file   TestAutopilotInputSensorBangBang.cpp
/// @date   29/01/2019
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

#include "AutopilotInputSensorBangBang.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::RTE::Math;
using namespace AVX3;

class TestAutopilotInputSensorBangBang : public testing::Test
{
public:
    // Mock the Bang-Bang Inputs
    static const HamJet::Drivers::HWMap::InputPin MockedSTEER_PORT = HamJet::Drivers::HWMap::InputPin( 0 );
    static const HamJet::Drivers::HWMap::InputPin MockedSTEER_STBD = HamJet::Drivers::HWMap::InputPin( 1 );

protected:

    static void ResetTest()
    {
        MockHAL::InputPins[MockedSTEER_PORT] = false;
        MockHAL::InputPins[MockedSTEER_STBD] = false;
    }
};


//WLF:-Not yet, but probably... HJ_CONTAINS_DEATH( TestAutopilotInputSensorBangBang );

TEST_F( TestAutopilotInputSensorBangBang, TestInstantiation )
{
    AutopilotInputSensorBangBang good( MockedSTEER_PORT, MockedSTEER_STBD,
                                        Convert::ConstantTo<TimeIntervalShort>( 1 ),
                                        Convert::FractionTo<TimeInterval>( 10, 1000 ) );

    EXPECT_EQ( good.TypeOfAutopilotInput(), AutopilotInputType::BangBang );
    EXPECT_EQ( good.Input(), SignalBipolar( 0 ) );
    EXPECT_EQ( good.InputVoltage(), VoltageBipolar::NotFitted );
}

TEST_F( TestAutopilotInputSensorBangBang, TestBasic )
{
    ResetTest();

    AutopilotInputSensorBangBang good( MockedSTEER_PORT, MockedSTEER_STBD,
        Convert::ConstantTo<TimeIntervalShort>( 1 ),
        Convert::FractionTo<TimeInterval>( 100, 1000 ) );

    // With no Input, and NOT Activated - Signal stays at '0'
    good.UpdateInput( false );
    EXPECT_EQ( good.Input(), SignalBipolar( 0 ) );
    good.UpdateInput( false );
    EXPECT_EQ( good.Input(), SignalBipolar( 0 ) );

    // With no Input, and Activated - Signal stays at '0'
    good.UpdateInput( true );
    EXPECT_EQ( good.Input(), SignalBipolar( 0 ) );
    good.UpdateInput( true );
    EXPECT_EQ( good.Input(), SignalBipolar( 0 ) );

    // With PORT Input, and NOT Activated - Signal stays at '0'
    MockHAL::InputPins[MockedSTEER_PORT] = true;
    good.UpdateInput( false );
    EXPECT_EQ( good.Input(), SignalBipolar( 0 ) );
    good.UpdateInput( false );
    EXPECT_EQ( good.Input(), SignalBipolar( 0 ) );
    // With PORT Input, and Activated - Signal creeps -ve at the correct rate, and stops at 'NominalMinimum'
    good.UpdateInput( true );
    EXPECT_EQ( good.Input(), Convert::ConstantTo<SignalBipolar>( -20 ) );
    good.UpdateInput( true );
    EXPECT_EQ( good.Input(), Convert::ConstantTo<SignalBipolar>( -40 ) );
    good.UpdateInput( true );
    EXPECT_EQ( good.Input(), Convert::ConstantTo<SignalBipolar>( -60 ) );
    good.UpdateInput( true );
    EXPECT_EQ( good.Input(), Convert::ConstantTo<SignalBipolar>( -80 ) );
    good.UpdateInput( true );
    EXPECT_EQ( good.Input(), Convert::ConstantTo<SignalBipolar>( -100 ) );
    good.UpdateInput( true );
    EXPECT_EQ( good.Input(), Convert::ConstantTo<SignalBipolar>( -100 ) );
    good.UpdateInput( true );
    EXPECT_EQ( good.Input(), Convert::ConstantTo<SignalBipolar>( -100 ) );

    // With no Input, and STILL Activated - Signal stays where it was
    ResetTest();
    good.UpdateInput( true );
    EXPECT_EQ( good.Input(), Convert::ConstantTo<SignalBipolar>( -100 ) );
    good.UpdateInput( true );
    EXPECT_EQ( good.Input(), Convert::ConstantTo<SignalBipolar>( -100 ) );
    good.UpdateInput( true );
    EXPECT_EQ( good.Input(), Convert::ConstantTo<SignalBipolar>( -100 ) );

    // With STBD Input, and STILL Activated - Signal creeps +ve at the correct rate
    MockHAL::InputPins[MockedSTEER_STBD] = true;
    good.UpdateInput( true );
    EXPECT_EQ( good.Input(), Convert::ConstantTo<SignalBipolar>( -80 ) );
    good.UpdateInput( true );
    EXPECT_EQ( good.Input(), Convert::ConstantTo<SignalBipolar>( -60 ) );
    // With STBD Input, and NOT Activated - Signal reverts at '0'
    good.UpdateInput( false );
    EXPECT_EQ( good.Input(), SignalBipolar( 0 ) );
    good.UpdateInput( false );
    EXPECT_EQ( good.Input(), SignalBipolar( 0 ) );
}
