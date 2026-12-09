/// Test the Gearbox Manager
///

// Includes
#include "gtest/gtest.h"

#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "AVX3SystemModel/Layout/PropulsionLine/JetSteering.h"
#include "AVX3SystemModel/Layout/PropulsionLine/ElectricMachineInterface.h"
#include "AVX3SystemModel/Layout/Source/Source.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/Convert.h"
#include "HJTypes/Types.h"

#include "Dummies/MockPropulsionControlParameters.h"
#include "Dummies/MockHybridOutputController.h"
#include "HydraulicPowerManager.h"
#include "PropulsionControlParameters.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::RTE::Timing;
using namespace HamJet::RTE::Math;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace AVX3;


class TestHydraulicPowerManager : public testing::Test
{
public:
    TestHydraulicPowerManager()
    {
        _psourceHeap = new HamJet::RTE::Memory::Heap( _sourceMemory, _RequiredSizeOfSourceHeap );
        JetSteering.AddLinearJetFeedbackSources( *_psourceHeap );
    }

    JetSteering JetSteering;

    static const uint32_t _RequiredSizeOfSourceHeap = JetSteering::SizeOfAllOptionalSources;
    uint8_t _sourceMemory[_RequiredSizeOfSourceHeap];
    HamJet::RTE::Memory::Heap* _psourceHeap;

};

// PENDING - Test methods other than Jet Shaft RPM Input!


/// Tests HydraulicPowerIsPresent behaviour using the JetShaftSpeed method
TEST_F( TestHydraulicPowerManager, TestJetShaftRPMInputMethod )
{
    HamJet::Models::SystemModels::AVX3::SourceEvents latchedSourceUpdatedEvent{ true, false, false, false, false, false };

    MockParameters::HydraulicPowerDetectionMethodParam = HydraulicPowerDetectionMethod::JetShaftRPMInput;
    MockParameters::JetShaftSpeedThresholdParam = Convert::ConstantTo<RPM>( 300 );
    MockParameters::HydraulicPowerTimeThresholdParam = Convert::ConstantTo<TimeInterval>( 0.2 );
    static_assert( HydraulicPowerManager::HydraulicPowerPollTime == Convert::ConstantTo<TimeInterval>( 0.1 ), "Test assumes poll time of 100ms" );
    MockHybridOutputController::ExpectedJetShaftRotation = MockHybridOutputController::ExpectedRotation::None;

    // *** Startup in Neutral, keep the shaft RPM below threshold ***
    static_cast<AutoSource<RPM>&>( JetSteering.ShaftSpeed() ).Update( MockParameters::JetShaftSpeedThresholdParam-1, 1, latchedSourceUpdatedEvent );
    HydraulicPowerManager::HandleJetControlSteeringFeedbackUpdated( JetSteering, latchedSourceUpdatedEvent );
    HydraulicPowerManager::Tick();
    // In Neutral - no hydraulic power
    EXPECT_EQ( HydraulicPowerManager::HydraulicPowerIsPresent(), false );


    // *** Trigger a N->D, but keep the shaft RPM below threshold ***
    MockHybridOutputController::ExpectedJetShaftRotation = MockHybridOutputController::ExpectedRotation::Forward;
    static_cast<AutoSource<RPM>&>( JetSteering.ShaftSpeed() ).Update( MockParameters::JetShaftSpeedThresholdParam-1, 1, latchedSourceUpdatedEvent );
    HydraulicPowerManager::HandleJetControlSteeringFeedbackUpdated( JetSteering, latchedSourceUpdatedEvent );

    // No power as below shaft speed threshold
    HydraulicPowerManager::Tick();
    EXPECT_EQ( HydraulicPowerManager::HydraulicPowerIsPresent(), false );
    HydraulicPowerManager::Tick();
    EXPECT_EQ( HydraulicPowerManager::HydraulicPowerIsPresent(), false );
    HydraulicPowerManager::Tick();
    EXPECT_EQ( HydraulicPowerManager::HydraulicPowerIsPresent(), false );


    // *** Bring the shaft RPM above threshold ***
    static_cast<AutoSource<RPM>&>( JetSteering.ShaftSpeed() ).Update( MockParameters::JetShaftSpeedThresholdParam+1, 1, latchedSourceUpdatedEvent );
    HydraulicPowerManager::HandleJetControlSteeringFeedbackUpdated( JetSteering, latchedSourceUpdatedEvent );
    // Expect Power now as above threshold - after the time interval has expired
    HydraulicPowerManager::Tick();
    EXPECT_EQ( HydraulicPowerManager::HydraulicPowerIsPresent(), false );
    HydraulicPowerManager::Tick();
    EXPECT_EQ( HydraulicPowerManager::HydraulicPowerIsPresent(), false );
    HydraulicPowerManager::Tick();
    EXPECT_EQ( HydraulicPowerManager::HydraulicPowerIsPresent(), true );


    // *** Take it down again  ***
    static_cast<AutoSource<RPM>&>( JetSteering.ShaftSpeed() ).Update( MockParameters::JetShaftSpeedThresholdParam-1, 1, latchedSourceUpdatedEvent );
    HydraulicPowerManager::HandleJetControlSteeringFeedbackUpdated( JetSteering, latchedSourceUpdatedEvent );
    HydraulicPowerManager::Tick();
    EXPECT_EQ( HydraulicPowerManager::HydraulicPowerIsPresent(), true );
    HydraulicPowerManager::Tick();
    EXPECT_EQ( HydraulicPowerManager::HydraulicPowerIsPresent(), true );
    HydraulicPowerManager::Tick();
    EXPECT_EQ( HydraulicPowerManager::HydraulicPowerIsPresent(), false );


    // *** Bring the shaft RPM above threshold again ***
    static_cast<AutoSource<RPM>&>( JetSteering.ShaftSpeed() ).Update( MockParameters::JetShaftSpeedThresholdParam+1, 1, latchedSourceUpdatedEvent );
    HydraulicPowerManager::HandleJetControlSteeringFeedbackUpdated( JetSteering, latchedSourceUpdatedEvent );
    // Expect Power now as above threshold - after the time interval has expired
    HydraulicPowerManager::Tick();
    EXPECT_EQ( HydraulicPowerManager::HydraulicPowerIsPresent(), false );
    HydraulicPowerManager::Tick();
    EXPECT_EQ( HydraulicPowerManager::HydraulicPowerIsPresent(), false );
    HydraulicPowerManager::Tick();
    EXPECT_EQ( HydraulicPowerManager::HydraulicPowerIsPresent(), true );


    // *** Trigger a D->N, leave shaft RPM above threshold ***
    MockHybridOutputController::ExpectedJetShaftRotation = MockHybridOutputController::ExpectedRotation::None;
    static_cast<AutoSource<RPM>&>( JetSteering.ShaftSpeed() ).Update( MockParameters::JetShaftSpeedThresholdParam+1, 1, latchedSourceUpdatedEvent );
    HydraulicPowerManager::HandleJetControlSteeringFeedbackUpdated( JetSteering, latchedSourceUpdatedEvent );

    HydraulicPowerManager::Tick();
    EXPECT_EQ( HydraulicPowerManager::HydraulicPowerIsPresent(), true );
    HydraulicPowerManager::Tick();
    EXPECT_EQ( HydraulicPowerManager::HydraulicPowerIsPresent(), true );
    HydraulicPowerManager::Tick();
    // No pressure as in neutral
    EXPECT_EQ( HydraulicPowerManager::HydraulicPowerIsPresent(), false );


    // *** Trigger an N->B, leave shaft RPM above threshold ***
    MockHybridOutputController::ExpectedJetShaftRotation = MockHybridOutputController::ExpectedRotation::Reverse;
    static_cast<AutoSource<RPM>&>( JetSteering.ShaftSpeed() ).Update( MockParameters::JetShaftSpeedThresholdParam+1, 1, latchedSourceUpdatedEvent );
    HydraulicPowerManager::HandleJetControlSteeringFeedbackUpdated( JetSteering, latchedSourceUpdatedEvent );

    // No pressure as in backflush, but have to tick three times for debouncing
    HydraulicPowerManager::Tick();
    EXPECT_EQ( HydraulicPowerManager::HydraulicPowerIsPresent(), false );
    HydraulicPowerManager::Tick();
    EXPECT_EQ( HydraulicPowerManager::HydraulicPowerIsPresent(), false );
    HydraulicPowerManager::Tick();
    EXPECT_EQ( HydraulicPowerManager::HydraulicPowerIsPresent(), false );
}


/// Tests HydraulicPowerIsPresent behaviour using the JetShaftSpeed method in Electric mode
TEST_F( TestHydraulicPowerManager, TestJetShaftRPMInputMethodElectric )
{
    HamJet::Models::SystemModels::AVX3::SourceEvents latchedSourceUpdatedEvent{ true, false, false, false, false, false };

    MockParameters::HydraulicPowerDetectionMethodParam = HydraulicPowerDetectionMethod::JetShaftRPMInput;
    MockParameters::JetShaftSpeedThresholdParam = Convert::ConstantTo<RPM>( 300 );
    MockParameters::HydraulicPowerTimeThresholdParam = Convert::ConstantTo<TimeInterval>( 0.2 );
    static_assert( HydraulicPowerManager::HydraulicPowerPollTime == Convert::ConstantTo<TimeInterval>( 0.1 ), "Test assumes poll time of 100ms" );
    MockHybridOutputController::ExpectedJetShaftRotation = MockHybridOutputController::ExpectedRotation::None;

    // *** Startup in Neutral, with shaft RPM above threshold ***
    static_cast<AutoSource<RPM>&>( JetSteering.ShaftSpeed() ).Update( MockParameters::JetShaftSpeedThresholdParam+1, 1, latchedSourceUpdatedEvent );
    HydraulicPowerManager::HandleJetControlSteeringFeedbackUpdated( JetSteering, latchedSourceUpdatedEvent );
    HydraulicPowerManager::Tick();
    // In Neutral - no hydraulic power
    EXPECT_EQ( HydraulicPowerManager::HydraulicPowerIsPresent(), false );
    HydraulicPowerManager::Tick();

    // *** Set the throttle to be under electric control, shaft engagement Drive  ***
    MockHybridOutputController::ThrottleIsUnderElectricControl = true;
    MockHybridOutputController::ShaftEngagementFeedback = GearboxState::Drive;
    MockHybridOutputController::ExpectedJetShaftRotation = MockHybridOutputController::ExpectedRotation::Forward;
    HydraulicPowerManager::Tick();
    EXPECT_EQ( HydraulicPowerManager::HydraulicPowerIsPresent(), false );
    HydraulicPowerManager::Tick();
    EXPECT_EQ( HydraulicPowerManager::HydraulicPowerIsPresent(), false );
    HydraulicPowerManager::Tick();
    // Expect hydraulic power
    EXPECT_EQ( HydraulicPowerManager::HydraulicPowerIsPresent(), true );


    // *** Take the RPM below threshold  ***
    static_cast<AutoSource<RPM>&>( JetSteering.ShaftSpeed() ).Update( MockParameters::JetShaftSpeedThresholdParam-1, 1, latchedSourceUpdatedEvent );
    HydraulicPowerManager::HandleJetControlSteeringFeedbackUpdated( JetSteering, latchedSourceUpdatedEvent );
    HydraulicPowerManager::Tick();
    EXPECT_EQ( HydraulicPowerManager::HydraulicPowerIsPresent(), true );
    HydraulicPowerManager::Tick();
    EXPECT_EQ( HydraulicPowerManager::HydraulicPowerIsPresent(), true );
    HydraulicPowerManager::Tick();
    EXPECT_EQ( HydraulicPowerManager::HydraulicPowerIsPresent(), false );


    // *** Bring the shaft RPM above threshold again ***
    static_cast<AutoSource<RPM>&>( JetSteering.ShaftSpeed() ).Update( MockParameters::JetShaftSpeedThresholdParam+1, 1, latchedSourceUpdatedEvent );
    HydraulicPowerManager::HandleJetControlSteeringFeedbackUpdated( JetSteering, latchedSourceUpdatedEvent );
    // Expect Power now as above threshold - after the time interval has expired
    HydraulicPowerManager::Tick();
    EXPECT_EQ( HydraulicPowerManager::HydraulicPowerIsPresent(), false );
    HydraulicPowerManager::Tick();
    EXPECT_EQ( HydraulicPowerManager::HydraulicPowerIsPresent(), false );
    HydraulicPowerManager::Tick();
    EXPECT_EQ( HydraulicPowerManager::HydraulicPowerIsPresent(), true );


    // *** Set shaft engagement Neutral - no pressure even though the shaft speed is above threshold  ***
    MockHybridOutputController::ThrottleIsUnderElectricControl = true;
    MockHybridOutputController::ShaftEngagementFeedback = GearboxState::Neutral;
    MockHybridOutputController::ExpectedJetShaftRotation = MockHybridOutputController::ExpectedRotation::None;
    HydraulicPowerManager::Tick();
    EXPECT_EQ( HydraulicPowerManager::HydraulicPowerIsPresent(), true );
    HydraulicPowerManager::Tick();
    EXPECT_EQ( HydraulicPowerManager::HydraulicPowerIsPresent(), true );
    HydraulicPowerManager::Tick();
    EXPECT_EQ( HydraulicPowerManager::HydraulicPowerIsPresent(), false );


    // *** Set shaft engagement Backflush - no pressure even though the shaft speed is above  threshold  ***
    MockHybridOutputController::ThrottleIsUnderElectricControl = true;
    MockHybridOutputController::ShaftEngagementFeedback = GearboxState::Backflush;
    MockHybridOutputController::ExpectedJetShaftRotation = MockHybridOutputController::ExpectedRotation::Reverse;
    HydraulicPowerManager::Tick();
    EXPECT_EQ( HydraulicPowerManager::HydraulicPowerIsPresent(), false );
    HydraulicPowerManager::Tick();
    EXPECT_EQ( HydraulicPowerManager::HydraulicPowerIsPresent(), false );
    HydraulicPowerManager::Tick();
    EXPECT_EQ( HydraulicPowerManager::HydraulicPowerIsPresent(), false );

    MockHybridOutputController::ThrottleIsUnderElectricControl = false;
}
