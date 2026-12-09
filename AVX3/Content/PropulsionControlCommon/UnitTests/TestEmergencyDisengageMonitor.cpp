/// Test the Emergency Disengage Monitor
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJTypes/Types.h"
#include "HJHAL/HAL.h"

#include "Dummies/MockPropulsionControlParameters.h"
#include "HJHAL/Dummies/MockHAL.mock.h"
#include "HamRTime/Dummies/Timing/MockSystemTick.h"

#include "EmergencyDisengageMonitor.h"
#include "PropulsionControlParameters.h"
#include "InterlockOverrideMonitor.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE::Timing;
using namespace AVX3;


class TestEmergencyDisengageMonitor : public testing::Test
{
public:

    void SetUp() override
    {
        EmergencyDisengageMonitor::Init( _mockedRolloverInput, _mockedEngineDisengageInput );
        InterlockOverrideMonitor::Init( _mockedInterlocksOverrideInput );
    }

    void TearDown() override
    {
        // Put it back to the initial state
        SetTestConfiguration( false, false, false, true, true );
        EmergencyDisengageMonitor::Poll();
    }

    void SetTestConfiguration( bool rollOverInput,
                               bool engDisengageInput,
                               bool interlocksOverrideInput,
                               bool rolloverStateInputIsFitted,
                               bool engineDisengageInputIsFitted,
                               TriggeringType rolloverStateInputSignalType = TriggeringType::EdgeTriggered,
                               TriggeringType engineDisengageInputSignalType = TriggeringType::EdgeTriggered )
    {
        MockHAL::InputPins[_RolloverInputPin] = rollOverInput;
        MockHAL::InputPins[_EngDisengageInputPin] = engDisengageInput;
        MockHAL::InputPins[_InterlocksOverrideInputPin] = interlocksOverrideInput;
        MockParameters::RolloverStateInputIsFittedParam = rolloverStateInputIsFitted;
        MockParameters::EngineDisengageInputIsFittedParam = engineDisengageInputIsFitted;
        MockParameters::RolloverStateInputSignalTypeParam = rolloverStateInputSignalType;
        MockParameters::EngineDisengageInputSignalTypeParam = engineDisengageInputSignalType;
    }

protected:

    bool _interlocksOverriddenState = false;

    //// mock the GPIO Pins
    const int _RolloverInputPin = 0;
    const int _EngDisengageInputPin = 1;
    const int _InterlocksOverrideInputPin = 2;
    HamJet::Drivers::HWMap::InputPin _mockedRolloverInput = HamJet::Drivers::HWMap::InputPin( _RolloverInputPin );
    HamJet::Drivers::HWMap::InputPin _mockedEngineDisengageInput = HamJet::Drivers::HWMap::InputPin( _EngDisengageInputPin );
    HamJet::Drivers::HWMap::InputPin _mockedInterlocksOverrideInput = HamJet::Drivers::HWMap::InputPin( _InterlocksOverrideInputPin );

};

TEST_F( TestEmergencyDisengageMonitor, TestInitialState )
{
    EmergencyDisengageMonitor::Poll();
    EXPECT_FALSE( EmergencyDisengageMonitor::IsEmergencyDisengageActive() );
}

TEST_F( TestEmergencyDisengageMonitor, TestEmegergencyDisengageActive )
{
    EmergencyDisengageMonitor::Poll();
    EXPECT_FALSE( EmergencyDisengageMonitor::IsEmergencyDisengageActive() );

    // Roll Over
    SetTestConfiguration( true, false, false, true, true );
    EmergencyDisengageMonitor::Poll();
    EXPECT_TRUE( EmergencyDisengageMonitor::IsEmergencyDisengageActive() );
    EXPECT_TRUE( EmergencyDisengageMonitor::EmergencyDisengageIsInProgress() );

    // Fast forward to just before the duration ends
    MockSystemTick::Spin( EmergencyDisengageMonitor::EmergencyInProgressDuration - 1 );
    EmergencyDisengageMonitor::Poll();
    EXPECT_TRUE( EmergencyDisengageMonitor::IsEmergencyDisengageActive() );
    EXPECT_TRUE( EmergencyDisengageMonitor::EmergencyDisengageIsInProgress() );

    // Tick over
    MockSystemTick::Tick();
    EmergencyDisengageMonitor::Poll();
    EXPECT_TRUE( EmergencyDisengageMonitor::IsEmergencyDisengageActive() );
    EXPECT_FALSE( EmergencyDisengageMonitor::EmergencyDisengageIsInProgress() );

    // Engine Disengage on
    SetTestConfiguration( false, true, false, true, true );
    EmergencyDisengageMonitor::Poll();
    EXPECT_TRUE( EmergencyDisengageMonitor::IsEmergencyDisengageActive() );
    EXPECT_TRUE( EmergencyDisengageMonitor::EmergencyDisengageIsInProgress() );

    // Roll Over with Engine Disengage on
    SetTestConfiguration( true, true, false, true, true );
    // Tick one to separate the two input rising edge
    MockSystemTick::Tick();
    EmergencyDisengageMonitor::Poll();
    EXPECT_TRUE( EmergencyDisengageMonitor::IsEmergencyDisengageActive() );
    EXPECT_TRUE( EmergencyDisengageMonitor::EmergencyDisengageIsInProgress() );

    // Fast forward to just before the duration ends (minus 2 because it has been ticked once)
    // Disengaging duration does NOT restart once it has been triggered
    MockSystemTick::Spin( EmergencyDisengageMonitor::EmergencyInProgressDuration - 2 );
    EXPECT_TRUE( EmergencyDisengageMonitor::IsEmergencyDisengageActive() );
    EXPECT_TRUE( EmergencyDisengageMonitor::EmergencyDisengageIsInProgress() );

    // Tick over
    MockSystemTick::Tick();
    EmergencyDisengageMonitor::Poll();
    EXPECT_TRUE( EmergencyDisengageMonitor::IsEmergencyDisengageActive() );
    EXPECT_FALSE( EmergencyDisengageMonitor::EmergencyDisengageIsInProgress() );
}

TEST_F( TestEmergencyDisengageMonitor, TestEmegergencyDisengageInterlockOverride )
{
    // Roll Over
    SetTestConfiguration( true, false, false, true, true );
    EmergencyDisengageMonitor::Poll();
    EXPECT_TRUE( EmergencyDisengageMonitor::IsEmergencyDisengageActive() );
    EXPECT_TRUE( EmergencyDisengageMonitor::EmergencyDisengageIsInProgress() );

    // Interlocks Override on
    SetTestConfiguration( true, false, true, true, true );
    EmergencyDisengageMonitor::Poll();
    // Should be inactive as should be overridden
    EXPECT_FALSE( EmergencyDisengageMonitor::IsEmergencyDisengageActive() );
    EXPECT_FALSE( EmergencyDisengageMonitor::EmergencyDisengageIsInProgress() );

    // Engine Disengage on (with Interlocks Override on)
    SetTestConfiguration( false, true, true, true, true );
    EmergencyDisengageMonitor::Poll();
    // Should be inactive as should be overridden
    EXPECT_FALSE( EmergencyDisengageMonitor::IsEmergencyDisengageActive() );
    EXPECT_FALSE( EmergencyDisengageMonitor::EmergencyDisengageIsInProgress() );

    // Interlocks Override off - Roll Over and Engine Disengage OFF
    SetTestConfiguration( false, false, false, true, true );
    EmergencyDisengageMonitor::Poll();
    // Inactive
    EXPECT_FALSE( EmergencyDisengageMonitor::IsEmergencyDisengageActive() );
    EXPECT_FALSE( EmergencyDisengageMonitor::EmergencyDisengageIsInProgress() );
}

TEST_F( TestEmergencyDisengageMonitor, TestEmegergencyDisengageParameters )
{
    // Rollover with Rollover Input not fitted
    SetTestConfiguration( true, false, false, false, true );
    EmergencyDisengageMonitor::Poll();
    // Should be inactive
    EXPECT_FALSE( EmergencyDisengageMonitor::IsEmergencyDisengageActive() );

    // Disengage Engine with Disengage Engine Input not fitted
    SetTestConfiguration( false, true, false, true, false );
    EmergencyDisengageMonitor::Poll();
    // Should be inactive
    EXPECT_FALSE( EmergencyDisengageMonitor::IsEmergencyDisengageActive() );

    // RollOver and Disengage Engine with Rollover Input and Disengage Engine Input not fitted
    SetTestConfiguration( false, false, false, false, false );
    EmergencyDisengageMonitor::Poll();
    // Should be inactive
    EXPECT_FALSE( EmergencyDisengageMonitor::IsEmergencyDisengageActive() );

    // Rollover with Rollover Input fitted and Disengage Engine Input not fitted
    SetTestConfiguration( true, false, false, true, false );
    EmergencyDisengageMonitor::Poll();
    // Should be active
    EXPECT_TRUE( EmergencyDisengageMonitor::IsEmergencyDisengageActive() );

    // Disengage Engine with Disengage Engine Input fitted and Rollover Input not fitted
    SetTestConfiguration( false, true, false, false, true );
    EmergencyDisengageMonitor::Poll();
    // Should be active
    EXPECT_TRUE( EmergencyDisengageMonitor::IsEmergencyDisengageActive() );

    // Test with Interlocks Overridden

    // Rollover with Interlocks Overridden, Rollover Input fitted and Disengage Engine Input not fitted
    SetTestConfiguration( true, false, true, true, false );
    EmergencyDisengageMonitor::Poll();
    // Should be inactive
    EXPECT_FALSE( EmergencyDisengageMonitor::IsEmergencyDisengageActive() );

    // Disengage Engine with Interlocks Overridden, Disengage Engine Input fitted and Rollover Input not fitted
    SetTestConfiguration( false, true, true, false, true );
    EmergencyDisengageMonitor::Poll();
    // Should be inactive
    EXPECT_FALSE( EmergencyDisengageMonitor::IsEmergencyDisengageActive() );
}

TEST_F( TestEmergencyDisengageMonitor, TestEmegergencyDisengageLevelTrigger )
{
    // Rollover Input - EdgeTriggered - Inactive
    // Engine Disengage Input - LevelTriggered - Inactive
    SetTestConfiguration( false, false, false, true, true, TriggeringType::EdgeTriggered, TriggeringType::LevelTriggered );
    EmergencyDisengageMonitor::Poll();

    EXPECT_FALSE( EmergencyDisengageMonitor::IsEmergencyDisengageActive() );
    EXPECT_FALSE( EmergencyDisengageMonitor::IsDisengageContinuous() );

    // Rollover Input - EdgeTriggered - Active
    // Engine Disengage Input - LevelTriggered - Inactive
    SetTestConfiguration( true, false, false, true, true, TriggeringType::EdgeTriggered, TriggeringType::LevelTriggered );
    EmergencyDisengageMonitor::Poll();

    EXPECT_TRUE( EmergencyDisengageMonitor::IsEmergencyDisengageActive() );
    EXPECT_FALSE( EmergencyDisengageMonitor::IsDisengageContinuous() );

    // Rollover Input - EdgeTriggered - Active
    // Engine Disengage Input - LevelTriggered - Active
    SetTestConfiguration( true, true, false, true, true, TriggeringType::EdgeTriggered, TriggeringType::LevelTriggered );

    EmergencyDisengageMonitor::Poll();

    EXPECT_TRUE( EmergencyDisengageMonitor::IsEmergencyDisengageActive() );
    EXPECT_TRUE( EmergencyDisengageMonitor::IsDisengageContinuous() );

    // Rollover Input - EdgeTriggered - Active but overridden
    // Engine Disengage Input - LevelTriggered - Active but overridden
    SetTestConfiguration( true, true, true, true, true, TriggeringType::EdgeTriggered, TriggeringType::LevelTriggered );

    EmergencyDisengageMonitor::Poll();

    EXPECT_FALSE( EmergencyDisengageMonitor::IsEmergencyDisengageActive() );
    EXPECT_FALSE( EmergencyDisengageMonitor::IsDisengageContinuous() );

    // Rollover Input - EdgeTriggered - Inactive
    // Engine Disengage Input - LevelTriggered - Active
    SetTestConfiguration( false, true, false, true, true, TriggeringType::EdgeTriggered, TriggeringType::LevelTriggered );

    EmergencyDisengageMonitor::Poll();

    EXPECT_TRUE( EmergencyDisengageMonitor::IsEmergencyDisengageActive() );
    EXPECT_TRUE( EmergencyDisengageMonitor::IsDisengageContinuous() );

    // Rollover Input - EdgeTriggered - Inactive
    // Engine Disengage Input - LevelTriggered - Inactive
    SetTestConfiguration( false, false, false, true, true, TriggeringType::EdgeTriggered, TriggeringType::LevelTriggered );

    EmergencyDisengageMonitor::Poll();

    EXPECT_FALSE( EmergencyDisengageMonitor::IsEmergencyDisengageActive() );
    EXPECT_FALSE( EmergencyDisengageMonitor::IsDisengageContinuous() );
}