// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HamRTime/Dummies/Timing/MockSystemTick.h"

#include "ElectricMachineController.h"
#include "Dummies/MockESIUControlInterfaceParameters.h"
#include "Dummies/MockElectricMachineInterface.h"

#include "AVX3Protocol/Protocol.h"
#include "Dummies/MockNetworkService.mock.h"

using namespace AVX3;
using namespace HamJet::Comms::Network;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Timing;

using HamJet::Protocols::AVX3Protocol::ElectricMachineFeedback;
using HamJet::Protocols::AVX3Protocol::ElectricMachineOutput;

class TestElectricMachineController : public testing::Test
{
public:
    TestElectricMachineController()
    {
    }

    void SetUp() override
    {
    }


protected:
    ElectricMachineModeFlags _availablePortOuterModes;

    ElectricMachineModeFlags AvailableElectricMachineModes( PropulsionLineLocation location )
    {
        if ( location == PropulsionLineLocation::PortOuter )
        {
            return _availablePortOuterModes;
        }
        return {};
    }
    HamJet::RTE::Patterns::Functor<TestElectricMachineController, ElectricMachineModeFlags, PropulsionLineLocation>
        _availableElectricMachineModeFunction{ this, &TestElectricMachineController::AvailableElectricMachineModes };
};

TEST_F( TestElectricMachineController, TestSetOutput )
{
    MockElectricMachineInterface emInterface{ PropulsionLineLocation::PortOuter };
    ElectricMachineController controller{ emInterface, _availableElectricMachineModeFunction };

    // When we call SetOutput, expect the Electric Machine Interface to be updated with the specified outputs
    ElectricMachineOutput expectedOutput{
        PowerUltraHighBipolar::NotFitted,
        TorqueBipolar::NotFitted,
        RPMBipolar{ 100 },
        PropulsionLineLocation::PortOuter,
        ElectricMachineMode::RPM
    };
    controller.SetOutput( expectedOutput.Mode, expectedOutput.RPM, expectedOutput.Power, expectedOutput.Torque );
    EXPECT_EQ( emInterface.LastOutput, expectedOutput );
}

TEST_F( TestElectricMachineController, TestSendFeedback )
{
    MockElectricMachineInterface emInterface{ PropulsionLineLocation::PortOuter };
    ElectricMachineController controller{ emInterface, _availableElectricMachineModeFunction };

    // When we call SendFeedback, expect the Feedback PG to be sent with the latest values from the EM interface
    // (aside from some complications around rate limiting)

    // All NotFitted / not available
    _availablePortOuterModes = {};
    emInterface.Feedback = {
        PowerUltraHighBipolar::NotFitted,
        TorqueBipolar::NotFitted,
        RPMBipolar::NotFitted,
        PropulsionLineLocation::PortOuter,
        ElectricMachineMode::NotFitted,
        // Mode Availability: Off, RPM, Torque, Power
        false, false, false, false,
        // Gearbox Interlock, In Local, Power Limit Active
        false, false, false
    };

    controller.SendFeedback( NetworkPortReference{ 3 } );
    auto* plastSentPG = MockNetworkService::LastSentPG();
    ASSERT_NE( plastSentPG, nullptr );
    EXPECT_EQ( (ElectricMachineFeedback&)*plastSentPG, emInterface.Feedback );


    // When we call SendFeedback, expect the Feedback PG to be sent with the latest values from the EM interface
    // (aside from some complications around rate limiting)

    // RPM Mode, with Power and Torque values set
    _availablePortOuterModes = ElectricMachineModeFlags( { ElectricMachineMode::Off, ElectricMachineMode::RPM } );
    emInterface.Feedback = {
        PowerUltraHighBipolar::FromConstant( 9000 ),
        TorqueBipolar::FromConstant( 1234 ),
        RPMBipolar::FromConstant( 432 ),
        PropulsionLineLocation::PortOuter,
        ElectricMachineMode::RPM,
        // Mode Availability: Off, RPM, Torque, Power
        true, true, false, false,
        // Gearbox Interlock, In Local, Power Limit Active
        false, false, false
    };

    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_EQ( (ElectricMachineFeedback&)*plastSentPG, emInterface.Feedback );

    // Torque Mode, with all modes available
    _availablePortOuterModes = ElectricMachineModeFlags( { ElectricMachineMode::Off, ElectricMachineMode::RPM,
        ElectricMachineMode::Torque, ElectricMachineMode::Power } );
    emInterface.Feedback = {
        PowerUltraHighBipolar::FromConstant( -132'000 ),
        TorqueBipolar::FromConstant( -9'654 ),
        RPMBipolar::FromConstant( -2'923 ),
        PropulsionLineLocation::PortOuter,
        ElectricMachineMode::Torque,
        // Mode Availability: Off, RPM, Torque, Power
        true, true, true, true,
        // Gearbox Interlock, In Local, Power Limit Active
        true, true, false
    };

    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_EQ( (ElectricMachineFeedback&)*plastSentPG, emInterface.Feedback );
}


TEST_F( TestElectricMachineController, TestControllerExpiry )
{
    // If SetOutput isn't called for OutputExpiryTime the Mode should revert to Off
    MockElectricMachineInterface emInterface{ PropulsionLineLocation::PortOuter };
    ElectricMachineController controller{ emInterface, _availableElectricMachineModeFunction };

    ElectricMachineOutput expectedOutput{
        PowerUltraHighBipolar::NotFitted,
        TorqueBipolar::NotFitted,
        RPMBipolar{ 100 },
        PropulsionLineLocation::PortOuter,
        ElectricMachineMode::RPM
    };
    controller.SetOutput( expectedOutput.Mode, expectedOutput.RPM, expectedOutput.Power, expectedOutput.Torque );
    EXPECT_EQ( emInterface.LastOutput, expectedOutput );

    MockSystemTick::Spin( ElectricMachineController::OutputExpiryTime - 1 );
    controller.Tick();
    // Outputs should still be set
    EXPECT_EQ( emInterface.LastOutput, expectedOutput );

    MockSystemTick::Tick();
    // One more tick and should force the Output to Off
    controller.Tick();
    ElectricMachineOutput offOutput{
        PowerUltraHighBipolar::NotFitted,
        TorqueBipolar::NotFitted,
        RPMBipolar::NotFitted,
        PropulsionLineLocation::PortOuter,
        ElectricMachineMode::Off
    };
    EXPECT_EQ( emInterface.LastOutput, offOutput );


    // Calling SetOutput again restores the output
    controller.SetOutput( expectedOutput.Mode, expectedOutput.RPM, expectedOutput.Power, expectedOutput.Torque );
    EXPECT_EQ( emInterface.LastOutput, expectedOutput );
}

TEST_F( TestElectricMachineController, TestClearActiveOutput )
{
    // Following a call to ClearActiveOutput the Mode should revert to Off
    MockElectricMachineInterface emInterface{ PropulsionLineLocation::PortOuter };
    ElectricMachineController controller{ emInterface, _availableElectricMachineModeFunction };

    ElectricMachineOutput expectedOutput{
        PowerUltraHighBipolar::NotFitted,
        TorqueBipolar::NotFitted,
        RPMBipolar{ 100 },
        PropulsionLineLocation::PortOuter,
        ElectricMachineMode::RPM
    };
    controller.SetOutput( expectedOutput.Mode, expectedOutput.RPM, expectedOutput.Power, expectedOutput.Torque );
    EXPECT_EQ( emInterface.LastOutput, expectedOutput );

    MockSystemTick::Spin( ElectricMachineController::ExpectedTickPeriodMs );
    controller.Tick();
    // Outputs should still be set
    EXPECT_EQ( emInterface.LastOutput, expectedOutput );

    // Call to ClearActiveOutput should force the Output to Off
    controller.ClearActiveOutput();
    ElectricMachineOutput offOutput{
        PowerUltraHighBipolar::NotFitted,
        TorqueBipolar::NotFitted,
        RPMBipolar::NotFitted,
        PropulsionLineLocation::PortOuter,
        ElectricMachineMode::Off
    };
    EXPECT_EQ( emInterface.LastOutput, offOutput );

    // Calling SetOutput again restores the output
    controller.SetOutput( expectedOutput.Mode, expectedOutput.RPM, expectedOutput.Power, expectedOutput.Torque );
    EXPECT_EQ( emInterface.LastOutput, expectedOutput );
}

TEST_F( TestElectricMachineController, TestRPMUnknown )
{
    // RPM Unknown should be indicated when the RPM is not InRange. The exceptions are:
    //   - If the EM mode is Off / NotFitted / Unknown (in which case the feedback should be NotFitted, but not Error)
    //   - When the EM is in local
    MockElectricMachineInterface emInterface{ PropulsionLineLocation::PortOuter };
    ElectricMachineController controller{ emInterface, _availableElectricMachineModeFunction };

    // Mode is NotFitted: RPM Feedback NotFitted is OK
    emInterface.Feedback = {
        PowerUltraHighBipolar::NotFitted,
        TorqueBipolar::NotFitted,
        RPMBipolar::NotFitted,
        PropulsionLineLocation::PortOuter,
        ElectricMachineMode::NotFitted,
        // Mode Availability: Off, RPM, Torque, Power
        false, false, false, false,
        // Gearbox Interlock, In Local, Power Limit Active
        false, false, false
    };
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_FALSE( controller.RPMUnknown() );

    // Mode is Off: RPM Feedback NotFitted is OK
    emInterface.Feedback.Mode = ElectricMachineMode::Off;
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_FALSE( controller.RPMUnknown() );

    // Mode is Unknown: RPM Feedback NotFitted is OK
    emInterface.Feedback.Mode = ElectricMachineMode::Unknown;
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_FALSE( controller.RPMUnknown() );

    // Mode is RPM: RPM Feedback NotFitted is NOT OK
    emInterface.Feedback.Mode = ElectricMachineMode::RPM;
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_TRUE( controller.RPMUnknown() );

    // But valid RPM feedback is OK, and we expect the fault to clear immediately
    emInterface.Feedback.RPM = RPMBipolar::FromConstant( 100 );
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_FALSE( controller.RPMUnknown() );

    // RPM Feedback Error is not OK whatever the mode
    emInterface.Feedback.RPM = RPMBipolar::Error;
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_TRUE( controller.RPMUnknown() );

    emInterface.Feedback.Mode = ElectricMachineMode::Unknown;
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_TRUE( controller.RPMUnknown() );

    emInterface.Feedback.Mode = ElectricMachineMode::NotFitted;
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_TRUE( controller.RPMUnknown() );

    emInterface.Feedback.Mode = ElectricMachineMode::Off;
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_TRUE( controller.RPMUnknown() );

    // Unless we're in local!
    emInterface.Feedback.InLocal = true;
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_FALSE( controller.RPMUnknown() );
}

TEST_F( TestElectricMachineController, TestModeUnkown )
{
    // Mode Unknown should be indicated whenever the Mode is Unknown,
    MockElectricMachineInterface emInterface{ PropulsionLineLocation::PortOuter };
    ElectricMachineController controller{ emInterface, _availableElectricMachineModeFunction };

    // Mode = NotFitted is OK
    emInterface.Feedback = {
        PowerUltraHighBipolar::NotFitted,
        TorqueBipolar::NotFitted,
        RPMBipolar::NotFitted,
        PropulsionLineLocation::PortOuter,
        ElectricMachineMode::NotFitted,
        // Mode Availability: Off, RPM, Torque, Power
        false, false, false, false,
        // Gearbox Interlock, In Local, Power Limit Active
        false, false, false
    };
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_FALSE( controller.ModeUnknown() );

    // Mode = RPM is OK
    emInterface.Feedback.Mode = ElectricMachineMode::RPM;
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_FALSE( controller.ModeUnknown() );

    // Mode = Torque is OK
    emInterface.Feedback.Mode = ElectricMachineMode::Torque;
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_FALSE( controller.ModeUnknown() );

    // Mode = Power is OK
    emInterface.Feedback.Mode = ElectricMachineMode::Power;
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_FALSE( controller.ModeUnknown() );

    // Mode = Off is OK
    emInterface.Feedback.Mode = ElectricMachineMode::Off;
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_FALSE( controller.ModeUnknown() );

    // Mode = Unknown is NOT OK
    emInterface.Feedback.Mode = ElectricMachineMode::Unknown;
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_TRUE( controller.ModeUnknown() );
}

TEST_F( TestElectricMachineController, TestModeUnkownAllowedAfterModeChange )
{
    // Mode Unknown should be indicated whenever the Mode is Unknown,
    // unless the mode changed less than ElectricMachineModeChangeWaitTime ago

    // Set the Feedback to the same as the Output (Off)
    // Change the Output to RPM
    // Mode is allowed to be Unknown for ElectricMachineModeChangeWaitTime
    // Mode Unknown should be indicated whenever the Mode is Unknown,
    MockElectricMachineInterface emInterface{ PropulsionLineLocation::PortOuter };
    ElectricMachineController controller{ emInterface, _availableElectricMachineModeFunction };

    MockParameters::ElectricMachineModeChangeWaitTimeParam = TimeIntervalUltraHigh::FromConstant( 2 );

    emInterface.Feedback = {
        PowerUltraHighBipolar::NotFitted,
        TorqueBipolar::NotFitted,
        RPMBipolar::NotFitted,
        PropulsionLineLocation::PortOuter,
        ElectricMachineMode::Off,
        // Mode Availability: Off, RPM, Torque, Power
        true, true, false, false,
        // Gearbox Interlock, In Local, Power Limit Active
        false, false, false
    };
    controller.SetOutput( ElectricMachineMode::RPM, RPMBipolar::FromConstant( 100 ), PowerUltraHighBipolar::NotFitted, TorqueBipolar::NotFitted );
    emInterface.Feedback.Mode = ElectricMachineMode::Unknown;
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_FALSE( controller.ModeUnknown() );

    // Still shouldn't report ModeUnknown
    MockSystemTick::Spin( MockParameters::ElectricMachineModeChangeWaitTimeParam * 1'000 - 1 );
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_FALSE( controller.ModeUnknown() );

    MockSystemTick::Tick();
    // NOW we should indicate ModeUnknown
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_TRUE( controller.ModeUnknown() );

    // Mode follows up so we stop reporting it
    emInterface.Feedback.Mode = ElectricMachineMode::RPM;
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_FALSE( controller.ModeUnknown() );


}

TEST_F( TestElectricMachineController, TestFailedToEnterMode )
{
    // Should indicate failing to enter a mode if the feedback isn't correct
    // after ElectricMachineModeChangeWaitTime. This should clear when we enter
    // the correct mode again
    // Should not report an UnexpectedModeChange

    MockElectricMachineInterface emInterface{ PropulsionLineLocation::PortOuter };
    ElectricMachineController controller{ emInterface, _availableElectricMachineModeFunction };

    MockParameters::ElectricMachineModeChangeWaitTimeParam = TimeIntervalUltraHigh::FromConstant( 2 );

    // Initial condition: in Off mode, feedback matches demand
    controller.SetOutput( ElectricMachineMode::Off, RPMBipolar::NotFitted, PowerUltraHighBipolar::NotFitted, TorqueBipolar::NotFitted );
    emInterface.Feedback = {
        PowerUltraHighBipolar::NotFitted,
        TorqueBipolar::NotFitted,
        RPMBipolar::NotFitted,
        PropulsionLineLocation::PortOuter,
        ElectricMachineMode::Off,
        // Mode Availability: Off, RPM, Torque, Power
        true, true, false, false,
        // Gearbox Interlock, In Local, Power Limit Active
        false, false, false
    };
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::RPM ) );

    // Change to RPM mode, but leave feedback at Off
    controller.SetOutput( ElectricMachineMode::RPM, RPMBipolar::FromConstant( 100 ), PowerUltraHighBipolar::NotFitted, TorqueBipolar::NotFitted );
    controller.SendFeedback( NetworkPortReference{ 3 } );
    for ( uint32_t tick = 0; tick < MockParameters::ElectricMachineModeChangeWaitTimeParam * 1'000u; tick+=ElectricMachineController::ExpectedTickPeriodMs )
    {
        // No faults indicated for ElectricMachineModeChangeWaitTimeParam
        controller.SendFeedback( NetworkPortReference{ 3 } );
        EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Off ) );
        EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::RPM ) );
        EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Off ) );
        EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::RPM ) );
        MockSystemTick::Spin( ElectricMachineController::ExpectedTickPeriodMs );
    }

    controller.SendFeedback( NetworkPortReference{ 3 } );
    // Now expect to see a Failed to Enter RPM
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Off ) );
    EXPECT_TRUE( controller.FailedToEnterMode( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::RPM ) );

    MockSystemTick::Spin( 5000 );
    controller.SendFeedback( NetworkPortReference{ 3 } );
    // This persists while the mode hasn't followed up
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Off ) );
    EXPECT_TRUE( controller.FailedToEnterMode( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::RPM ) );

    // But clears if the mode finally follows up
    emInterface.Feedback.Mode = ElectricMachineMode::RPM;
    controller.SendFeedback( NetworkPortReference{ 3 } );
    // This persists while the mode hasn't followed up
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::RPM ) );
}


TEST_F( TestElectricMachineController, TestEnteredModeUnexpectedlyFromCorrectMode )
{
    // After being in the correct mode, if the mode feedback changes we should
    // report EnteredModeUnexpectedly
    // Should heal 3.2s seconds after the mode feedback matches the output again
    // PENDING: Currently this is masked for ElectricMachineModeChangeWaitTime after the output changed
    // Should not report a FailedToEnterMode

    MockElectricMachineInterface emInterface{ PropulsionLineLocation::PortOuter };
    ElectricMachineController controller{ emInterface, _availableElectricMachineModeFunction };

    MockParameters::ElectricMachineModeChangeWaitTimeParam = TimeIntervalUltraHigh::FromConstant( 2 );

    // Initial condition: in Off mode, feedback matches demand
    controller.SetOutput( ElectricMachineMode::Off, RPMBipolar::NotFitted, PowerUltraHighBipolar::NotFitted, TorqueBipolar::NotFitted );
    emInterface.Feedback = {
        PowerUltraHighBipolar::NotFitted,
        TorqueBipolar::NotFitted,
        RPMBipolar::NotFitted,
        PropulsionLineLocation::PortOuter,
        ElectricMachineMode::Off,
        // Mode Availability: Off, RPM, Torque, Power
        true, true, false, false,
        // Gearbox Interlock, In Local, Power Limit Active
        false, false, false
    };
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::RPM ) );

    // Change feedback to RPM. Immediately signal "Entered RPM unexpectedly".
    // Although the mode Output changed recently, it was to Off not RPM so there's no delay applied
    // before reporting the fault.
    emInterface.Feedback.Mode = ElectricMachineMode::RPM;

    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Off ) );
    EXPECT_TRUE( controller.EnteredModeUnexpectedly( ElectricMachineMode::RPM ) );

    MockSystemTick::Spin( 5000 );
    controller.SendFeedback( NetworkPortReference{ 3 } );
    // This persists while the mode remains "incorrect"
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Off ) );
    EXPECT_TRUE( controller.EnteredModeUnexpectedly( ElectricMachineMode::RPM ) );

    emInterface.Feedback.Mode = ElectricMachineMode::Off;
    for ( uint32_t tick = 0; tick <  3'100u; tick+=ElectricMachineController::ExpectedTickPeriodMs )
    {
        // And for 3.1s after the mode changes back to expectation
        controller.SendFeedback( NetworkPortReference{ 3 } );
        EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Off ) );
        EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::RPM ) );
        EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Off ) );
        EXPECT_TRUE( controller.EnteredModeUnexpectedly( ElectricMachineMode::RPM ) );
        MockSystemTick::Spin( ElectricMachineController::ExpectedTickPeriodMs );
    }
    // But heal after 3.2s
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::RPM ) );
}

TEST_F( TestElectricMachineController, TestEnteredModeThenOutputFollowedUp )
{
    // After entering a mode unexpectedly, the fault should be cleared after 3.2s is the output changes to match the feedback
    // Should not report a FailedToEnterMode
    MockElectricMachineInterface emInterface{ PropulsionLineLocation::PortOuter };
    ElectricMachineController controller{ emInterface, _availableElectricMachineModeFunction };

    constexpr uint32_t ElectricMachineModeChangeWaitTimeMs = 2000;
    MockParameters::ElectricMachineModeChangeWaitTimeParam = TimeIntervalUltraHigh::FromConstant( ElectricMachineModeChangeWaitTimeMs / 1'000 );
    static_assert( ElectricMachineModeChangeWaitTimeMs < ElectricMachineController::UnexpectedChangeHealTimeMs,
        "Mock lectricMachineModeChangeWaitTimeParam is too long to expose behaviour under test" );

    // Initial condition: in Off mode, feedback matches demand
    controller.SetOutput( ElectricMachineMode::Off, RPMBipolar::NotFitted, PowerUltraHighBipolar::NotFitted, TorqueBipolar::NotFitted );
    emInterface.Feedback = {
        PowerUltraHighBipolar::NotFitted,
        TorqueBipolar::NotFitted,
        RPMBipolar::NotFitted,
        PropulsionLineLocation::PortOuter,
        ElectricMachineMode::Off,
        // Mode Availability: Off, RPM, Torque, Power
        true, true, false, false,
        // Gearbox Interlock, In Local, Power Limit Active
        false, false, false
    };
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Power ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Power ) );

    // Change feedback to RPM. Immediately signal "Entered RPM unexpectedly"
    // Although the mode Output changed recently, it was to Off not RPM so there's no delay applied
    // before reporting the fault.
    emInterface.Feedback.Mode = ElectricMachineMode::RPM;

    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Power ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Off ) );
    EXPECT_TRUE( controller.EnteredModeUnexpectedly( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Power ) );

    // Change feedback to Power. Immediately signal "Entered Power unexpectedly" (and stop signalling "Entered RPM Unexpectedly")
    emInterface.Feedback.Mode = ElectricMachineMode::Power;

    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Power ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::RPM ) );
    EXPECT_TRUE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Power ) );


    // Change Output to Power mode - the feedback should now match the output
    controller.SetOutput( ElectricMachineMode::Power, RPMBipolar::NotFitted, PowerUltraHighBipolar::NotFitted, TorqueBipolar::NotFitted );

    // The fault will stay set for the heal time
    for ( uint32_t tick = 0; tick < ( ElectricMachineController::UnexpectedChangeHealTimeMs - ElectricMachineController::ExpectedTickPeriodMs );
        tick+=ElectricMachineController::ExpectedTickPeriodMs )
    {
        controller.SendFeedback( NetworkPortReference{ 3 } );
        EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Off ) );
        EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::RPM ) );
        EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Power ) );
        EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Off ) );
        EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::RPM ) );
        EXPECT_TRUE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Power ) );
        MockSystemTick::Spin( ElectricMachineController::ExpectedTickPeriodMs );
    }
    // Once the rest of the heal time has passed, it will heal
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Power ) );
}

TEST_F( TestElectricMachineController, TestEnteredModeUnexpectedlyFromIncorrectMode )
{
    // After ElectricMachineModeChangeWaitTime after a transition that failed to enter the correct mode,
    // any further changes in mode should report a EnteredModeUnexpectedly and stop reporting FailedToEnterMode
    MockElectricMachineInterface emInterface{ PropulsionLineLocation::PortOuter };
    ElectricMachineController controller{ emInterface, _availableElectricMachineModeFunction };

    constexpr uint32_t ElectricMachineModeChangeWaitTimeMs = 2000;
    MockParameters::ElectricMachineModeChangeWaitTimeParam = TimeIntervalUltraHigh::FromConstant( ElectricMachineModeChangeWaitTimeMs / 1'000 );

    // Initial condition: in Off mode, feedback matches demand
    controller.SetOutput( ElectricMachineMode::Off, RPMBipolar::NotFitted, PowerUltraHighBipolar::NotFitted, TorqueBipolar::NotFitted );
    emInterface.Feedback = {
        PowerUltraHighBipolar::NotFitted,
        TorqueBipolar::NotFitted,
        RPMBipolar::NotFitted,
        PropulsionLineLocation::PortOuter,
        ElectricMachineMode::Off,
        // Mode Availability: Off, RPM, Torque, Power
        true, true, false, false,
        // Gearbox Interlock, In Local, Power Limit Active
        false, false, false
    };
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Power ) );

    // Change to RPM mode, but leave feedback at Off
    controller.SetOutput( ElectricMachineMode::RPM, RPMBipolar::FromConstant( 100 ), PowerUltraHighBipolar::NotFitted, TorqueBipolar::NotFitted );
    controller.SendFeedback( NetworkPortReference{ 3 } );
    for ( uint32_t tick = 0; tick < ElectricMachineModeChangeWaitTimeMs; tick+=ElectricMachineController::ExpectedTickPeriodMs )
    {
        // No faults indicated for ElectricMachineModeChangeWaitTimeParam
        controller.SendFeedback( NetworkPortReference{ 3 } );
        EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Off ) );
        EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::RPM ) );
        EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Off ) );
        EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::RPM ) );
        EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Power ) );
        MockSystemTick::Spin( ElectricMachineController::ExpectedTickPeriodMs );
    }

    controller.SendFeedback( NetworkPortReference{ 3 } );
    // Now expect to see a Failed to Enter RPM
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Off ) );
    EXPECT_TRUE( controller.FailedToEnterMode( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Power ) );

    // Now change the Feedback to Power
    // Should immediately get an "EnteredModeUnexpectedly" fault. The FailedToEnterMode remains set
    emInterface.Feedback.Mode = ElectricMachineMode::Power;
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Off ) );
    EXPECT_TRUE( controller.FailedToEnterMode( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::RPM ) );
    EXPECT_TRUE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Power ) );

    // Finally we enter RPM mode
    emInterface.Feedback.Mode = ElectricMachineMode::RPM;
    // Entered Power Unexpectedly fault will heal after its heal time
    // Failed to Enter RPM will heal immediately
    for ( uint32_t tick = 0; tick < ( ElectricMachineController::UnexpectedChangeHealTimeMs - ElectricMachineController::ExpectedTickPeriodMs );
        tick+=ElectricMachineController::ExpectedTickPeriodMs )
    {
        controller.SendFeedback( NetworkPortReference{ 3 } );
        EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Off ) );
        EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::RPM ) );
        EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Off ) );
        EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::RPM ) );
        EXPECT_TRUE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Power ) );
        MockSystemTick::Spin( ElectricMachineController::ExpectedTickPeriodMs );
    }
    // All healed now
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Power ) );
}

TEST_F( TestElectricMachineController, TestModeAlarmsInLocal )
{
    // When in local, we should not report EnteredModeUnexpectedly or FailedToEnterMode alarms
    // When we exit local, should resume the normal behaviour

    MockElectricMachineInterface emInterface{ PropulsionLineLocation::PortOuter };
    ElectricMachineController controller{ emInterface, _availableElectricMachineModeFunction };

    constexpr uint32_t ElectricMachineModeChangeWaitTimeMs = 2000;
    MockParameters::ElectricMachineModeChangeWaitTimeParam = TimeIntervalUltraHigh::FromConstant( ElectricMachineModeChangeWaitTimeMs / 1'000 );

    // Initial condition: in Off mode, feedback matches demand, EM in local
    controller.SetOutput( ElectricMachineMode::Off, RPMBipolar::NotFitted, PowerUltraHighBipolar::NotFitted, TorqueBipolar::NotFitted );
    emInterface.Feedback = {
        PowerUltraHighBipolar::NotFitted,
        TorqueBipolar::NotFitted,
        RPMBipolar::NotFitted,
        PropulsionLineLocation::PortOuter,
        ElectricMachineMode::Off,
        // Mode Availability: Off, RPM, Torque, Power
        true, true, false, false,
        // Gearbox Interlock, In Local, Power Limit Active
        false, true,false
    };
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Power ) );

    // Spin to ensure the delay after changing mode has expired
    MockSystemTick::Spin( ElectricMachineModeChangeWaitTimeMs * 2 );

    // Change mode to RPM - shouldn't see any faults reported
    emInterface.Feedback.Mode = ElectricMachineMode::RPM;
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Power ) );

    // Change mode to Power - shouldn't see any faults reported
    emInterface.Feedback.Mode = ElectricMachineMode::Power;
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Power ) );

    // Change mode output RPM - shouldn't see any faults reported, even after the delay
    controller.SetOutput( ElectricMachineMode::RPM, RPMBipolar::NotFitted, PowerUltraHighBipolar::NotFitted, TorqueBipolar::NotFitted );
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Power ) );

    MockSystemTick::Spin( ElectricMachineModeChangeWaitTimeMs * 2 );
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Power ) );

    // Leave Local, still in the wrong mode. Expect to see FailedToEnterMode after ElectricMachineModeChangeWaitTimeMs
    emInterface.Feedback.InLocal = false;
    for ( uint32_t tick = 0; tick < ElectricMachineModeChangeWaitTimeMs; tick+=ElectricMachineController::ExpectedTickPeriodMs )
    {
        // No faults indicated for ElectricMachineModeChangeWaitTimeParam
        controller.SendFeedback( NetworkPortReference{ 3 } );
        EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Off ) );
        EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::RPM ) );
        EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Off ) );
        EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::RPM ) );
        EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Power ) );
        MockSystemTick::Spin( ElectricMachineController::ExpectedTickPeriodMs );
    }

    controller.SendFeedback( NetworkPortReference{ 3 } );
    // Now expect to see a Failed to Enter RPM
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Off ) );
    EXPECT_TRUE( controller.FailedToEnterMode( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Power ) );

    // Mode follows up - failed to enter mode clears immediately
    emInterface.Feedback.Mode = ElectricMachineMode::RPM;
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Power ) );

    // And now that we're not in local unexpected mode change should be reported as normal
    emInterface.Feedback.Mode = ElectricMachineMode::Off;
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::RPM ) );
    EXPECT_TRUE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Power ) );
}

TEST_F( TestElectricMachineController, TestDelayedModeResponse )
{
    // Change mode Output from RPM to Off the back to RPM
    // The feedback is delayed such that it is still RPM when the output changes back to RPM
    // but then changes to Off briefly, before back to RPM
    // We don't expect to see any of the faults reported

    MockElectricMachineInterface emInterface{ PropulsionLineLocation::PortOuter };
    ElectricMachineController controller{ emInterface, _availableElectricMachineModeFunction };

    constexpr uint32_t ElectricMachineModeChangeWaitTimeMs = 2000;
    MockParameters::ElectricMachineModeChangeWaitTimeParam = TimeIntervalUltraHigh::FromConstant( ElectricMachineModeChangeWaitTimeMs / 1'000 );

    // Initial condition: in RPM mode, feedback matches demand
    controller.SetOutput( ElectricMachineMode::RPM, RPMBipolar::NotFitted, PowerUltraHighBipolar::NotFitted, TorqueBipolar::NotFitted );
    emInterface.Feedback = {
        PowerUltraHighBipolar::NotFitted,
        TorqueBipolar::NotFitted,
        RPMBipolar::NotFitted,
        PropulsionLineLocation::PortOuter,
        ElectricMachineMode::RPM,
        // Mode Availability: Off, RPM, Torque, Power
        true, true, false, false,
        // Gearbox Interlock, In Local, Power Limit Active
        false, false, false
    };

    // Spin to ensure the delay after changing mode has expired
    MockSystemTick::Spin( ElectricMachineModeChangeWaitTimeMs * 2 );

    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::RPM ) );

    // Change mode Output to Off, but leave feedback unchanged
    controller.SetOutput( ElectricMachineMode::Off, RPMBipolar::NotFitted, PowerUltraHighBipolar::NotFitted, TorqueBipolar::NotFitted );

    // Wait for a few ticks
    for ( uint32_t i = 0; i < 4; i++ )
    {
        MockSystemTick::Spin( ElectricMachineController::ExpectedTickPeriodMs );
        controller.SendFeedback( NetworkPortReference{ 3 } );
    }

    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::RPM ) );

    // Now set the output back to RPM
    controller.SetOutput( ElectricMachineMode::RPM, RPMBipolar::NotFitted, PowerUltraHighBipolar::NotFitted, TorqueBipolar::NotFitted );

    MockSystemTick::Spin( ElectricMachineController::ExpectedTickPeriodMs );
    controller.SendFeedback( NetworkPortReference{ 3 } );

    MockSystemTick::Spin( ElectricMachineController::ExpectedTickPeriodMs );
    controller.SendFeedback( NetworkPortReference{ 3 } );

    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::RPM ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Off ) );
    EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::RPM ) );

    // The ECS finally follows up to the initial demand for Off:
    emInterface.Feedback.Mode = ElectricMachineMode::Off;

    // This should NOT trigger any faults
    for ( uint32_t i = 0; i < 4; i++ )
    {
        MockSystemTick::Spin( ElectricMachineController::ExpectedTickPeriodMs );
        controller.SendFeedback( NetworkPortReference{ 3 } );

        EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Off ) );
        EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::RPM ) );
        EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Off ) );
        EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::RPM ) );
    }

    // The ECS finally follows up to the RPM demand
    emInterface.Feedback.Mode = ElectricMachineMode::RPM;

    // This should NOT trigger any faults
    for ( uint32_t i = 0; i < 32; i++ )
    {
        MockSystemTick::Spin( ElectricMachineController::ExpectedTickPeriodMs );
        controller.SendFeedback( NetworkPortReference{ 3 } );

        EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::Off ) );
        EXPECT_FALSE( controller.FailedToEnterMode( ElectricMachineMode::RPM ) );
        EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::Off ) );
        EXPECT_FALSE( controller.EnteredModeUnexpectedly( ElectricMachineMode::RPM ) );
    }
    // PENDING:
    //  - TestRPMNotFollowingUp
    //  - TestPowerUnknown
    //  - TestTorqueUnknown

}

TEST_F( TestElectricMachineController, TestRPMIncreasedUnexpectedly )
{
    // We need the electric machine to follow up and become stable, then change the RPM unexpectedly.

    MockElectricMachineInterface emInterface{ PropulsionLineLocation::PortOuter };
    ElectricMachineController controller{ emInterface, _availableElectricMachineModeFunction };

    ElectricMachineOutput output{
        PowerUltraHighBipolar::NotFitted,
        TorqueBipolar::NotFitted,
        RPMBipolar{ 500 },
        PropulsionLineLocation::PortOuter,
        ElectricMachineMode::RPM
    };
    controller.SetOutput( output.Mode, output.RPM, output.Power, output.Torque );
    emInterface.Feedback = ElectricMachineFeedback
    {
        output.Power, output.Torque, output.RPM,
        PropulsionLineLocation::PortOuter,
        output.Mode, true, true, true, true,
        false, false,false
    };
    // Wait until the stable timer expires:
    const uint32_t followUpTimeMs = Convert::ToInteger<uint32_t>( MockParameters::ElectricMachineRPMFollowUpWaitTimeParam, 1000 );
    const uint32_t followUpTicks = followUpTimeMs / ElectricMachineController::ExpectedTickPeriodMs;
    for ( uint32_t i = 0; i < followUpTicks; i++ )
    {
        MockSystemTick::Spin( ElectricMachineController::ExpectedTickPeriodMs );
        controller.SendFeedback( NetworkPortReference{ 3 } );

        EXPECT_FALSE( controller.RPMChangedUnexpectedly() );
    }

    // Now increase the RPM unexpectedly (current hard-coded threshold 120):
    emInterface.Feedback.RPM = 620;
    MockSystemTick::Spin( ElectricMachineController::ExpectedTickPeriodMs );
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_FALSE( controller.RPMChangedUnexpectedly() );

    emInterface.Feedback.RPM = 621;
    MockSystemTick::Spin( ElectricMachineController::ExpectedTickPeriodMs );
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_TRUE( controller.RPMChangedUnexpectedly() );
}

TEST_F( TestElectricMachineController, TestRPMDecreasedUnexpectedly )
{
    // We need the electric machine to follow up and become stable, then change the RPM unexpectedly.

    MockElectricMachineInterface emInterface{ PropulsionLineLocation::PortOuter };
    ElectricMachineController controller{ emInterface, _availableElectricMachineModeFunction };

    ElectricMachineOutput output{
        PowerUltraHighBipolar::NotFitted,
        TorqueBipolar::NotFitted,
        RPMBipolar{ 500 },
        PropulsionLineLocation::PortOuter,
        ElectricMachineMode::RPM
    };
    controller.SetOutput( output.Mode, output.RPM, output.Power, output.Torque );
    emInterface.Feedback = ElectricMachineFeedback
    {
        output.Power, output.Torque, output.RPM,
        PropulsionLineLocation::PortOuter,
        output.Mode, true, true, true, true,
        false, false, false
    };
    // Wait until the stable timer expires:
    const uint32_t followUpTimeMs = Convert::ToInteger<uint32_t>( MockParameters::ElectricMachineRPMFollowUpWaitTimeParam, 1000 );
    const uint32_t followUpTicks = followUpTimeMs / ElectricMachineController::ExpectedTickPeriodMs;
    for ( uint32_t i = 0; i < followUpTicks; i++ )
    {
        MockSystemTick::Spin( ElectricMachineController::ExpectedTickPeriodMs );
        controller.SendFeedback( NetworkPortReference{ 3 } );

        EXPECT_FALSE( controller.RPMChangedUnexpectedly() );
    }

    // Now decrease the RPM unexpectedly (current hard-coded threshold 50):
    emInterface.Feedback.RPM = 450;
    MockSystemTick::Spin( ElectricMachineController::ExpectedTickPeriodMs );
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_FALSE( controller.RPMChangedUnexpectedly() );

    emInterface.Feedback.RPM = 449;
    MockSystemTick::Spin( ElectricMachineController::ExpectedTickPeriodMs );
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_TRUE( controller.RPMChangedUnexpectedly() );
}

TEST_F( TestElectricMachineController, TestPowerLimitIsReducingRPMOnceStable )
{
    // We need the electric machine to follow up and become stable, then decrease the RPM.
    MockElectricMachineInterface emInterface{ PropulsionLineLocation::PortOuter };
    ElectricMachineController controller{ emInterface, _availableElectricMachineModeFunction };

    ElectricMachineOutput output{
        PowerUltraHighBipolar::FromConstant( 500'000 ),
        TorqueBipolar::NotFitted,
        RPMBipolar{ 500 },
        PropulsionLineLocation::PortOuter,
        ElectricMachineMode::RPM
    };
    controller.SetOutput( output.Mode, output.RPM, output.Power, output.Torque );
    emInterface.Feedback = ElectricMachineFeedback
    {
        output.Power, output.Torque, output.RPM,
        PropulsionLineLocation::PortOuter,
        output.Mode, true, true, true, true,
        false, false,false
    };
    // Wait until the stable timer expires:
    const uint32_t followUpTimeMs = Convert::ToInteger<uint32_t>( MockParameters::ElectricMachineRPMFollowUpWaitTimeParam, 1000 );
    const uint32_t followUpTicks = followUpTimeMs / ElectricMachineController::ExpectedTickPeriodMs;
    for ( uint32_t i = 0; i < followUpTicks; i++ )
    {
        MockSystemTick::Spin( ElectricMachineController::ExpectedTickPeriodMs );
        controller.SendFeedback( NetworkPortReference{ 3 } );

        EXPECT_FALSE( controller.RPMChangedUnexpectedly() );
    }

    // Now decrease the RPM unexpectedly (current hard-coded threshold 50)
    // and also show a corresponding power limit:
    emInterface.Feedback.RPM = 450;
    emInterface.SetPropulsionPowerLimitIsActive = true;

    MockSystemTick::Spin( ElectricMachineController::ExpectedTickPeriodMs );
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_FALSE( controller.RPMChangedUnexpectedly() );
    EXPECT_FALSE( controller.PowerLimitIsReducingRPM() );

    emInterface.Feedback.RPM = 449;
    emInterface.SetPropulsionPowerLimitIsActive = true;

    MockSystemTick::Spin( ElectricMachineController::ExpectedTickPeriodMs );
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_TRUE( controller.RPMChangedUnexpectedly() );
    EXPECT_TRUE( controller.PowerLimitIsReducingRPM() );
}

TEST_F( TestElectricMachineController, TestPowerLimitIsReducingRPMFailToAchieve )
{
    // We need the electric machine to follow up and become stable, then decrease the RPM.
    MockElectricMachineInterface emInterface{ PropulsionLineLocation::PortOuter };
    ElectricMachineController controller{ emInterface, _availableElectricMachineModeFunction };

    ElectricMachineOutput output{
        PowerUltraHighBipolar::FromConstant( 500'000 ),
        TorqueBipolar::NotFitted,
        RPMBipolar{ 500 },
        PropulsionLineLocation::PortOuter,
        ElectricMachineMode::RPM
    };
    controller.SetOutput( output.Mode, output.RPM, output.Power, output.Torque );
    // Never get to RPM
    emInterface.SetPropulsionPowerLimitIsActive = true;
    emInterface.Feedback = ElectricMachineFeedback
    {
        output.Power, output.Torque, 449,
        PropulsionLineLocation::PortOuter,
        output.Mode, true, true, true, true,
        false, false, false
    };
    // Wait until the stable timer expires:
    const uint32_t followUpTimeMs = Convert::ToInteger<uint32_t>( MockParameters::ElectricMachineRPMFollowUpWaitTimeParam, 1000 );
    const uint32_t followUpTicks = followUpTimeMs / ElectricMachineController::ExpectedTickPeriodMs;
    for ( uint32_t i = 0; i < followUpTicks; i++ )
    {
        MockSystemTick::Spin( ElectricMachineController::ExpectedTickPeriodMs );
        controller.SendFeedback( NetworkPortReference{ 3 } );

        EXPECT_FALSE( controller.RPMNotFollowingUp() );
        EXPECT_TRUE( controller.PowerLimitIsReducingRPM() );
    }

    MockSystemTick::Spin( ElectricMachineController::ExpectedTickPeriodMs );
    controller.SendFeedback( NetworkPortReference{ 3 } );
    EXPECT_TRUE( controller.RPMNotFollowingUp() );
    EXPECT_TRUE( controller.PowerLimitIsReducingRPM() );
}
