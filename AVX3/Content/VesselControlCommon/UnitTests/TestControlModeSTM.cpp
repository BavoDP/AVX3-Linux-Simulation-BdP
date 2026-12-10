/// Test the ControlModeSTM
///

// Includes
#include "gtest/gtest.h"

#include "ControlModeSTM.h"
#include "ControlModeManager.h"
#include "RemoteBackupController.h"
#include "HJTypes/Types.h"
#include "VesselControlParameters.h"
#include "HamRTime/Dummies/Timing/MockSystemTick.h"

using namespace HamJet::Types::HJTypes;
using namespace AVX3;

namespace ControlModeSTMMocks
{
}

// Mock the Parameters for this test
HamJet::Types::HJTypes::TimeInterval DEPRECATEDVesselControlParameters::SettleTimeout() { return 5 * HamJet::Types::HJTypes::TimeInterval::Scale; }
HamJet::Models::System::PropulsionLineSpecific<bool> RemoteBackupController::_isActive(false);

class TestControlModeSTM : public testing::Test
{
protected:

    void SetUp() override
    {
    }


    void UpdateControlModeActionMethod( ControlModeSTM& controlModeStateMachine )
    {
        ControlModeManager::HandleControlModeSTMStateChanged( ControlModeSTM::State::Invalid, controlModeStateMachine._state );
    }

    void StartUpInState( ControlModeSTM& controlModeStateMachine, ControlModeSTM::State state )
    {
        controlModeStateMachine._state = state;
        UpdateControlModeActionMethod( controlModeStateMachine );
    }

    // Check the timer
    void Age( ControlModeSTM& controlModeStateMachine, int ms )
    {
        HamJet::RTE::Timing::MockSystemTick::Wait( ms );
        if (controlModeStateMachine._advancedControlSettleTimer.IsExpired())
        {
            controlModeStateMachine.Timeout();
        }
    }
};

TEST_F( TestControlModeSTM, TestInitialStateInThreeAxisControlType )
{
    // Standard Control Set is in control. Current mode is Thrust mode.
    // Control Transferred to Three Axis Control Set. Current mode is Thrust mode.
    using namespace ControlModeSTMMocks;

    ControlModeSTM controlModeStateMachine;
    controlModeStateMachine.StandardControlSetInControl();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    controlModeStateMachine.ThreeAxisControlSetInControl();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );
}

TEST_F( TestControlModeSTM, TestThrustHoldEntryIsBlocked )
{
    // Three Axis Control Set is in control. Current mode is Thrust mode.
    // Propulsion Line Criteria is NOT met for whatever reason and Hold button is pressed. Current mode is still Thrust mode.
    using namespace ControlModeSTMMocks;

    ControlModeSTM controlModeStateMachine;
    controlModeStateMachine.ThreeAxisControlSetInControl();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    controlModeStateMachine.SetPropulsionLineCriteriaIsMet( false );
    controlModeStateMachine.HoldButtonPress();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );
}

TEST_F( TestControlModeSTM, TestReleaseHandleInWaitingForHandleRelease)
{
    // Three Axis Control Set is in control with non zero demand. Current mode is Thrust Hold mode (Waiting for Handle Release state).
    // Controller now has no demand. State changed to Holding Thrust.
    using namespace ControlModeSTMMocks;

    ControlModeSTM controlModeStateMachine;
    controlModeStateMachine.InputMovedToNonZero();
    controlModeStateMachine.SetPropulsionLineCriteriaIsMet( true );
    StartUpInState( controlModeStateMachine, ControlModeSTM::State::ThreeAxisThrustHoldingWaitingForZeroInput );
    EXPECT_EQ( controlModeStateMachine.GetState(), ControlModeSTM::State::ThreeAxisThrustHoldingWaitingForZeroInput );

    controlModeStateMachine.InputReturnedToZero();
    EXPECT_EQ( controlModeStateMachine.GetState(), ControlModeSTM::State::ThreeAxisThrustHoldingWithZeroInput );
}

TEST_F( TestControlModeSTM, TestExitThrustHoldWhenDemandIsNotZeroWhileHoldingThrust )
{
    // Three Axis Control Set is in control with zero demand. Current mode is Thrust Hold mode.
    // Controller now has demand. Control mode changed to Thrust mode.
    using namespace ControlModeSTMMocks;

    ControlModeSTM controlModeStateMachine;
    controlModeStateMachine.InputReturnedToZero();
    controlModeStateMachine.SetPropulsionLineCriteriaIsMet( true );
    StartUpInState( controlModeStateMachine, ControlModeSTM::State::ThreeAxisThrustHoldingWithZeroInput );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Holding );

    controlModeStateMachine.InputMovedToNonZero();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );
}

TEST_F( TestControlModeSTM, TestExitThrustHoldWhenHoldButtonIsPressed )
{
    // Three Axis Control Set is in control with non zero demand. Current mode is Thrust Hold mode (Waiting for Handle Release State).
    // Hold button is pressed. Control mode changed to Thrust mode.
    // Repeat with zero demand and state is Holding Thrust.
    using namespace ControlModeSTMMocks;

    ControlModeSTM controlModeStateMachine;
    controlModeStateMachine.InputMovedToNonZero();
    controlModeStateMachine.SetPropulsionLineCriteriaIsMet( true );
    StartUpInState( controlModeStateMachine, ControlModeSTM::State::ThreeAxisThrustHoldingWaitingForZeroInput );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Holding );

    controlModeStateMachine.HoldButtonPress();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    // Repeat with zero demand and state is Holding Thrust.
    controlModeStateMachine.InputReturnedToZero();
    StartUpInState( controlModeStateMachine, ControlModeSTM::State::ThreeAxisThrustHoldingWithZeroInput );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Holding );

    controlModeStateMachine.HoldButtonPress();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );
}

TEST_F( TestControlModeSTM, TestExitThrustHoldWhenInControlTakeControlButtonIsPressed )
{
    // Three Axis Control Set is in control with non zero demand. Current mode is Thrust Hold mode (Waiting for Handle Release State).
    // In control Take Control button is pressed. Control mode changed to Thrust mode.
    // Repeat with zero demand and state is Holding Thrust.
    using namespace ControlModeSTMMocks;

    ControlModeSTM controlModeStateMachine;
    controlModeStateMachine.InputMovedToNonZero();
    controlModeStateMachine.SetPropulsionLineCriteriaIsMet( true );
    StartUpInState( controlModeStateMachine, ControlModeSTM::State::ThreeAxisThrustHoldingWaitingForZeroInput );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Holding );

    controlModeStateMachine.InControlSetTakeControlButtonPress();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    // Repeat with zero demand and state is Holding Thrust.
    controlModeStateMachine.InputReturnedToZero();
    StartUpInState( controlModeStateMachine, ControlModeSTM::State::ThreeAxisThrustHoldingWithZeroInput );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Holding );

    controlModeStateMachine.InControlSetTakeControlButtonPress();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );
}

TEST_F( TestControlModeSTM, TestExitThrustHoldWhenStandardControlCriteriaIsNoLongerMet )
{
    // Three Axis Control Set is in control with non zero demand. Current mode is Thrust Hold mode (Waiting for Handle Release State).
    // Propulsion Line Criteria is no longer met (for whatever reason). Control mode changed to Thrust mode.
    // Repeat with zero demand and state is Holding Thrust.
    using namespace ControlModeSTMMocks;

    ControlModeSTM controlModeStateMachine;
    controlModeStateMachine.InputMovedToNonZero();
    controlModeStateMachine.SetPropulsionLineCriteriaIsMet( true );
    StartUpInState( controlModeStateMachine, ControlModeSTM::State::ThreeAxisThrustHoldingWaitingForZeroInput );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Holding );

    controlModeStateMachine.StandardControlCriteriaIsNoLongerMet();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    // Repeat with zero demand and state is Holding Thrust.
    controlModeStateMachine.InputReturnedToZero();
    StartUpInState( controlModeStateMachine, ControlModeSTM::State::ThreeAxisThrustHoldingWithZeroInput );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Holding );

    controlModeStateMachine.StandardControlCriteriaIsNoLongerMet();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );
}

TEST_F( TestControlModeSTM, TestEntryToVirtualAnchor )
{
    // Three Axis Control Set is in control. Current mode is Thrust mode.
    // Virtual Anchor entry is blocked (for whatever reason). Virtual Anchor button is pressed.
    // Repeat with Virtual Anchor entry is not blocked. Control Mode changes to Virtual Anchor. Control Action Changes to Manoeuvring.
    using namespace ControlModeSTMMocks;

    ControlModeSTM controlModeStateMachine;
    StartUpInState( controlModeStateMachine, ControlModeSTM::State::ThreeAxisThrustManoeuvringWithNonZeroInput );
    controlModeStateMachine.InputReturnedToZero();
    controlModeStateMachine.SetControlInputCriteriaIsMet( true );
    controlModeStateMachine.SetPropulsionLineCriteriaIsMet( true );
    controlModeStateMachine.SetAdvancedControllerCriteriaIsMet( false );
    controlModeStateMachine.VirtualAnchorButtonPress();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    StartUpInState( controlModeStateMachine, ControlModeSTM::State::ThreeAxisThrustManoeuvringWithNonZeroInput );
    controlModeStateMachine.InputReturnedToZero();
    controlModeStateMachine.SetControlInputCriteriaIsMet( true );
    controlModeStateMachine.SetPropulsionLineCriteriaIsMet( true );
    controlModeStateMachine.SetAdvancedControllerCriteriaIsMet( true );
    controlModeStateMachine.VirtualAnchorButtonPress();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::VirtualAnchor );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );
}

TEST_F( TestControlModeSTM, TestEntryToStationKeeping )
{
    // Three Axis Control Set is in control. Current mode is Thrust mode.
    // Station Keeping entry is blocked (for whatever reason). Station Keeping button is pressed.
    // Repeat with Station Keeping entry is not blocked. Control Mode changes to Station Keeping. Control Action Changes to Manoeuvring.
    using namespace ControlModeSTMMocks;

    ControlModeSTM controlModeStateMachine;
    StartUpInState( controlModeStateMachine, ControlModeSTM::State::ThreeAxisThrustManoeuvringWithNonZeroInput );
    controlModeStateMachine.InputReturnedToZero();
    controlModeStateMachine.SetControlInputCriteriaIsMet( true );
    controlModeStateMachine.SetPropulsionLineCriteriaIsMet( true );
    controlModeStateMachine.SetAdvancedControllerCriteriaIsMet( false );
    controlModeStateMachine.StationKeepingButtonPress();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    StartUpInState( controlModeStateMachine, ControlModeSTM::State::ThreeAxisThrustManoeuvringWithNonZeroInput );
    controlModeStateMachine.InputReturnedToZero();
    controlModeStateMachine.SetControlInputCriteriaIsMet( true );
    controlModeStateMachine.SetPropulsionLineCriteriaIsMet( true );
    controlModeStateMachine.SetAdvancedControllerCriteriaIsMet( true );
    controlModeStateMachine.StationKeepingButtonPress();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::StationKeeping );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );
}

TEST_F( TestControlModeSTM, TestVirtualAnchorPositionHold )
{
    // Three Axis Control Set is in control. Current control mode is Virtual Anchor, control sub mode is Manoeuvring.
    // Demand is not zero.
    // 6 seconds has passed. Control Action is still Manoeuvring.
    // Demand returns to zero.
    // 4.9 seconds has passed since demand is zero. Control Action is still Manoeuvring.
    // 5 seconds has passed since demand is zero. Control Action is Holding.
    // Demand is not zero. Control Action changes to Manoeuvring.
    using namespace ControlModeSTMMocks;

    ControlModeSTM controlModeStateMachine;
    StartUpInState( controlModeStateMachine, ControlModeSTM::State::VirtualAnchorWithNonZeroInput );  // See ControlModeSTM state machine.
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::VirtualAnchor );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    controlModeStateMachine.InputMovedToNonZero();
    Age( controlModeStateMachine, 6000 );
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::VirtualAnchor );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    controlModeStateMachine.InputReturnedToZero();
    Age( controlModeStateMachine, 4900 );
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::VirtualAnchor );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    Age( controlModeStateMachine, 100 );
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::VirtualAnchor );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Holding );

    controlModeStateMachine.InputMovedToNonZero();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::VirtualAnchor );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );
}

TEST_F( TestControlModeSTM, TestStationKeepingPositionHold )
{
    // Repeat TestVirtualAnchorPositionHold but in Station Keeping Control Mode.
    using namespace ControlModeSTMMocks;

    ControlModeSTM controlModeStateMachine;
    StartUpInState( controlModeStateMachine, ControlModeSTM::State::StationKeepingWithNonZeroInput );  // See ControlModeSTM state machine.
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::StationKeeping );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    controlModeStateMachine.InputMovedToNonZero();
    Age( controlModeStateMachine, 6000 );
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::StationKeeping );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    controlModeStateMachine.InputReturnedToZero();
    Age( controlModeStateMachine, 4900 );
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::StationKeeping );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    Age( controlModeStateMachine, 100 );
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::StationKeeping );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Holding );

    controlModeStateMachine.InputMovedToNonZero();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::StationKeeping );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );
}

TEST_F( TestControlModeSTM, TestChangeBetweenVirtualAnchorAndStationKeeping )
{
    // Three Axis Control Set is in control. Demand is not zero. Current state is VA Demand Not Zero.
    // Station Keeping button is pressed. Demand is not zero. State changes to SK Demand Not Zero.
    // Demand returns to zero. State changes to SK Demand Zero.
    // Virtual Anchor button is pressed. State changes to VA Demand Zero.
    // 5 seconds has passed. State changes to Virtual Anchor Holding Position.
    // Station Keeping button is pressed. State changes to Station Keeping Holding Position.

    using namespace ControlModeSTMMocks;

    ControlModeSTM controlModeStateMachine;
    controlModeStateMachine.InputMovedToNonZero();
    StartUpInState( controlModeStateMachine, ControlModeSTM::State::VirtualAnchorWithNonZeroInput );  // See ControlModeSTM state machine.
    EXPECT_EQ( controlModeStateMachine.GetState(), ControlModeSTM::State::VirtualAnchorWithNonZeroInput );

    controlModeStateMachine.StationKeepingButtonPress();
    EXPECT_EQ( controlModeStateMachine.GetState(), ControlModeSTM::State::StationKeepingWithNonZeroInput );

    controlModeStateMachine.InputReturnedToZero();
    EXPECT_EQ( controlModeStateMachine.GetState(), ControlModeSTM::State::StationKeepingWithZeroInput );

    controlModeStateMachine.VirtualAnchorButtonPress();
    EXPECT_EQ( controlModeStateMachine.GetState(), ControlModeSTM::State::VirtualAnchorWithZeroInput );

    Age( controlModeStateMachine, 5000 );
    EXPECT_EQ( controlModeStateMachine.GetState(), ControlModeSTM::State::VirtualAnchorHolding );

    controlModeStateMachine.StationKeepingButtonPress();
    EXPECT_EQ( controlModeStateMachine.GetState(), ControlModeSTM::State::StationKeepingHolding );
}

TEST_F( TestControlModeSTM, TestEntryToVelocityHold )
{
    // Three Axis Control Set is in control. Current mode is Virtual Anchor, control sub mode is Manoeuvring.
    // Demand is not zero. Hold button is pressed.
    // Control mode changes to Velocity, control sub mode changes to Holding.
    // Hold button is pressed again.
    // Control mode changes to back to Virtual Anchor Manoeuvring.
    //
    // Set the current mode to Station Keeping and repeat test.
    using namespace ControlModeSTMMocks;

    ControlModeSTM controlModeStateMachine;
    StartUpInState( controlModeStateMachine, ControlModeSTM::State::VirtualAnchorWithNonZeroInput ); // See ControlModeSTM state machine.
    controlModeStateMachine.InputMovedToNonZero();
    controlModeStateMachine.HoldButtonPress();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Velocity );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Holding );

    controlModeStateMachine.HoldButtonPress();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::VirtualAnchor );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    StartUpInState( controlModeStateMachine, ControlModeSTM::State::StationKeepingWithNonZeroInput ); // See ControlModeSTM state machine.
    controlModeStateMachine.InputMovedToNonZero();
    controlModeStateMachine.HoldButtonPress();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Velocity );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Holding );

    controlModeStateMachine.HoldButtonPress();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::StationKeeping );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );
}

TEST_F( TestControlModeSTM, TestActiveExitVirtualAnchor )
{
    // Three Axis Control Set is in control. Current control mode is Virtual Anchor, control sub mode is Manoeuvring.
    // Virtual Anchor button is pressed.
    // Control mode changes to Thrust, control sub mode is Manoeuvring.
    // Repeat test but pressing MouseBoat Take Control button instead.
    // Repeat test with control sub mode is Holding.
    using namespace ControlModeSTMMocks;

    ControlModeSTM controlModeStateMachine;
    StartUpInState( controlModeStateMachine, ControlModeSTM::State::VirtualAnchorWithNonZeroInput );  // See ControlModeSTM state machine.
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::VirtualAnchor );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    controlModeStateMachine.VirtualAnchorButtonPress();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    StartUpInState( controlModeStateMachine, ControlModeSTM::State::VirtualAnchorWithNonZeroInput );  // See ControlModeSTM state machine.
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::VirtualAnchor );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    controlModeStateMachine.InControlSetTakeControlButtonPress();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    StartUpInState( controlModeStateMachine, ControlModeSTM::State::VirtualAnchorHolding );  // See ControlModeSTM state machine.
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::VirtualAnchor );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Holding );

    controlModeStateMachine.VirtualAnchorButtonPress();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    StartUpInState( controlModeStateMachine, ControlModeSTM::State::VirtualAnchorHolding );  // See ControlModeSTM state machine.
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::VirtualAnchor );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Holding );

    controlModeStateMachine.InControlSetTakeControlButtonPress();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );
}

TEST_F( TestControlModeSTM, TestPassiveExitVirtualAnchor )
{
    // Three Axis Control Set is in control. Current control mode is Virtual Anchor, control sub mode is Manoeuvring.
    // Advanced Control Criteria is no longer met (for whatever reason).
    // Control mode changes to Thrust, control sub mode is Manoeuvring.
    // Repeat but now Propulsion Line Criteria is no longer met.
    // Repeat but now control transfers to a standard control set.
    // Repeat the test with control sub mode is Holding.
    using namespace ControlModeSTMMocks;

    ControlModeSTM controlModeStateMachine;
    StartUpInState( controlModeStateMachine, ControlModeSTM::State::VirtualAnchorWithNonZeroInput );  // See ControlModeSTM state machine.
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::VirtualAnchor );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    controlModeStateMachine.AdvancedControlCriteriaIsNoLongerMet();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    StartUpInState( controlModeStateMachine, ControlModeSTM::State::VirtualAnchorWithNonZeroInput );  // See ControlModeSTM state machine.
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::VirtualAnchor );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    controlModeStateMachine.StandardControlCriteriaIsNoLongerMet();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    StartUpInState( controlModeStateMachine, ControlModeSTM::State::VirtualAnchorWithNonZeroInput );  // See ControlModeSTM state machine.
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::VirtualAnchor );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    controlModeStateMachine.StandardControlSetInControl();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    StartUpInState( controlModeStateMachine, ControlModeSTM::State::VirtualAnchorHolding );  // See ControlModeSTM state machine.
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::VirtualAnchor );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Holding );

    controlModeStateMachine.AdvancedControlCriteriaIsNoLongerMet();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    StartUpInState( controlModeStateMachine, ControlModeSTM::State::VirtualAnchorHolding );  // See ControlModeSTM state machine.
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::VirtualAnchor );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Holding );

    controlModeStateMachine.StandardControlCriteriaIsNoLongerMet();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    StartUpInState( controlModeStateMachine, ControlModeSTM::State::VirtualAnchorHolding );  // See ControlModeSTM state machine.
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::VirtualAnchor );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Holding );

    controlModeStateMachine.StandardControlSetInControl();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );
}

TEST_F( TestControlModeSTM, TestPassiveExitStationKeeping )
{
    // Three Axis Control Set is in control. Current control mode is Station Keeping, control sub mode is Manoeuvring.
    // Advanced Control Criteria is no longer met (for whatever reason).
    // Control mode changes to Thrust, control sub mode is Manoeuvring.
    // Repeat but now Propulsion Line Criteria is no longer met.
    // Repeat but now control transfers to a standard control set.
    // Repeat the test with control sub mode is Holding.
    using namespace ControlModeSTMMocks;

    ControlModeSTM controlModeStateMachine;
    StartUpInState( controlModeStateMachine, ControlModeSTM::State::StationKeepingWithNonZeroInput );  // See ControlModeSTM state machine.
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::StationKeeping );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    controlModeStateMachine.AdvancedControlCriteriaIsNoLongerMet();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    StartUpInState( controlModeStateMachine, ControlModeSTM::State::StationKeepingWithNonZeroInput );  // See ControlModeSTM state machine.
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::StationKeeping );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    controlModeStateMachine.StandardControlCriteriaIsNoLongerMet();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    StartUpInState( controlModeStateMachine, ControlModeSTM::State::StationKeepingWithNonZeroInput );  // See ControlModeSTM state machine.
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::StationKeeping );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    controlModeStateMachine.StandardControlSetInControl();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    StartUpInState( controlModeStateMachine, ControlModeSTM::State::StationKeepingHolding );  // See ControlModeSTM state machine.
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::StationKeeping );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Holding );

    controlModeStateMachine.AdvancedControlCriteriaIsNoLongerMet();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    StartUpInState( controlModeStateMachine, ControlModeSTM::State::StationKeepingHolding );  // See ControlModeSTM state machine.
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::StationKeeping );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Holding );

    controlModeStateMachine.StandardControlCriteriaIsNoLongerMet();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    StartUpInState( controlModeStateMachine, ControlModeSTM::State::StationKeepingHolding );  // See ControlModeSTM state machine.
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::StationKeeping );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Holding );

    controlModeStateMachine.StandardControlSetInControl();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );
}

TEST_F( TestControlModeSTM, TestActiveExitStationKeeping )
{
    // Three Axis Control Set is in control. Current control mode is Station Keeping, control sub mode is Manoeuvring.
    // Station Keeping button is pressed.
    // Control mode changes to Thrust, control sub mode is Manoeuvring.
    // Repeat test but pressing MouseBoat Take Control button instead.
    // Repeat test with control sub mode is Holding.
    using namespace ControlModeSTMMocks;

    ControlModeSTM controlModeStateMachine;
    StartUpInState( controlModeStateMachine, ControlModeSTM::State::StationKeepingWithNonZeroInput );  // See ControlModeSTM state machine.
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::StationKeeping );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    controlModeStateMachine.StationKeepingButtonPress();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    StartUpInState( controlModeStateMachine, ControlModeSTM::State::StationKeepingWithNonZeroInput );  // See ControlModeSTM state machine.
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::StationKeeping );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    controlModeStateMachine.InControlSetTakeControlButtonPress();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    StartUpInState( controlModeStateMachine, ControlModeSTM::State::StationKeepingHolding );  // See ControlModeSTM state machine.
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::StationKeeping );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Holding );

    controlModeStateMachine.StationKeepingButtonPress();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    StartUpInState( controlModeStateMachine, ControlModeSTM::State::StationKeepingHolding );  // See ControlModeSTM state machine.
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::StationKeeping );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Holding );

    controlModeStateMachine.InControlSetTakeControlButtonPress();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );
}

TEST_F( TestControlModeSTM, TestControlMethod )
{
    // Three Axis Control Set is in control. Current mode is Thrust mode.
    // Control Method is Direct Surface
    // Virtual Anchor button is pressed. Entry to Virtual Anchor is not blocked.
    // Control Method changes to Thrust Vector.
    //
    // Repeat test for Station Keeping button is pressed.
    using namespace ControlModeSTMMocks;

    ControlModeSTM controlModeStateMachine;
    StartUpInState( controlModeStateMachine, ControlModeSTM::State::ThreeAxisThrustManoeuvringWithNonZeroInput );
    EXPECT_EQ( ControlModeManager::ControlMethod(), ControlMethod::DirectSurface );

    controlModeStateMachine.SetControlInputCriteriaIsMet( true );
    controlModeStateMachine.SetPropulsionLineCriteriaIsMet( true );

    controlModeStateMachine.InputReturnedToZero();
    controlModeStateMachine.SetAdvancedControllerCriteriaIsMet( true );
    controlModeStateMachine.VirtualAnchorButtonPress();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMethod(), ControlMethod::ThrustVector );

    StartUpInState( controlModeStateMachine, ControlModeSTM::State::ThreeAxisThrustManoeuvringWithNonZeroInput );
    EXPECT_EQ( ControlModeManager::ControlMethod(), ControlMethod::DirectSurface );

    controlModeStateMachine.InputReturnedToZero();
    controlModeStateMachine.SetAdvancedControllerCriteriaIsMet( true );
    controlModeStateMachine.StationKeepingButtonPress();
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMethod(), ControlMethod::ThrustVector );
}

TEST_F( TestControlModeSTM, TestAdvancedControlExternalMode )
{
    // Three Axis Control Set is in control. Current mode is Thrust mode.
    // Test going in and out of 'AdvancedControlExternal' mode.
    using namespace ControlModeSTMMocks;

    ControlModeSTM controlModeStateMachine;
    StartUpInState( controlModeStateMachine, ControlModeSTM::State::ThreeAxisThrustManoeuvringWithNonZeroInput );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    controlModeStateMachine.SetControlInputCriteriaIsMet( true );
    controlModeStateMachine.SetPropulsionLineCriteriaIsMet( true );

    controlModeStateMachine.SetAdvancedControllerCriteriaIsMet( true );
    controlModeStateMachine.EnterAdvancedControlExternalMode();
    EXPECT_EQ( controlModeStateMachine.GetState(), BaseControlModeSTM::State::ThreeAxisThrustManoeuvringWithNonZeroInput );

    controlModeStateMachine.SetAdvancedControllerCriteriaIsMet( false );
    controlModeStateMachine.InputReturnedToZero();
    EXPECT_EQ( controlModeStateMachine.GetState(), BaseControlModeSTM::State::ThreeAxisThrustManoeuvringWithZeroInput );

    controlModeStateMachine.EnterAdvancedControlExternalMode();
    EXPECT_EQ( controlModeStateMachine.GetState(), BaseControlModeSTM::State::ThreeAxisThrustManoeuvringWithZeroInput );
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    controlModeStateMachine.SetAdvancedControllerCriteriaIsMet( true );
    controlModeStateMachine.EnterAdvancedControlExternalMode();
    EXPECT_EQ( controlModeStateMachine.GetState(), BaseControlModeSTM::State::AdvancedControlExternalWaitingForZeroInput );
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::AdvancedControlExternal );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    controlModeStateMachine.InputReturnedToZero();
    EXPECT_EQ( controlModeStateMachine.GetState(), BaseControlModeSTM::State::FollowingAdvancedControlExternalInput );

    controlModeStateMachine.ExitAdvancedControlExternalMode();
    EXPECT_EQ( controlModeStateMachine.GetState(), BaseControlModeSTM::State::ThreeAxisThrustManoeuvringWithNonZeroInput );
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );
}

TEST_F( TestControlModeSTM, TestThrustExternalMode )
{
    // Three Axis Control Set is in control. Current mode is Thrust mode.
    // Test going in and out of 'ThrustExternal' mode.
    using namespace ControlModeSTMMocks;

    ControlModeSTM controlModeStateMachine;
    StartUpInState( controlModeStateMachine, ControlModeSTM::State::ThreeAxisThrustManoeuvringWithNonZeroInput );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    controlModeStateMachine.SetControlInputCriteriaIsMet( true );

    controlModeStateMachine.SetPropulsionLineCriteriaIsMet( true );
    controlModeStateMachine.EnterThreeAxisExternalMode();
    EXPECT_EQ( controlModeStateMachine.GetState(), BaseControlModeSTM::State::ThreeAxisThrustManoeuvringWithNonZeroInput );

    controlModeStateMachine.SetPropulsionLineCriteriaIsMet( false );
    controlModeStateMachine.InputReturnedToZero();
    EXPECT_EQ( controlModeStateMachine.GetState(), BaseControlModeSTM::State::ThreeAxisThrustManoeuvringWithZeroInput );

    controlModeStateMachine.EnterThreeAxisExternalMode();
    EXPECT_EQ( controlModeStateMachine.GetState(), BaseControlModeSTM::State::ThreeAxisThrustManoeuvringWithZeroInput );
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    controlModeStateMachine.SetPropulsionLineCriteriaIsMet( true );
    controlModeStateMachine.EnterThreeAxisExternalMode();
    EXPECT_EQ( controlModeStateMachine.GetState(), BaseControlModeSTM::State::ThreeAxisExternalWaitingForZeroInput );
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::ThreeAxisExternal );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );

    controlModeStateMachine.InputReturnedToZero();
    EXPECT_EQ( controlModeStateMachine.GetState(), BaseControlModeSTM::State::FollowingThreeAxisExternalInput );

    controlModeStateMachine.ExitThrustExternalMode();
    EXPECT_EQ( controlModeStateMachine.GetState(), BaseControlModeSTM::State::ThreeAxisThrustManoeuvringWithNonZeroInput );
    UpdateControlModeActionMethod( controlModeStateMachine );
    EXPECT_EQ( ControlModeManager::ControlMode(), ControlMode::Thrust );
    EXPECT_EQ( ControlModeManager::ControlAction(), ControlAction::Manoeuvring );
}