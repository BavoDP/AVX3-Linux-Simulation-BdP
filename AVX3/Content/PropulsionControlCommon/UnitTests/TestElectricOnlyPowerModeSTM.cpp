/// Test the Propulsion Control utility classes
///

// Includes
#include "gtest/gtest.h"
#include "ElectricOnlyPowerModeSTM.h"

using namespace AVX3;
using PowerMode = ElectricOnlyPowerModeSTM::PowerMode;
using namespace HamJet::Types::HJTypes;

class TestElectricOnlyPowerModeSTM : public testing::Test
{
};

TEST_F( TestElectricOnlyPowerModeSTM, TestInitial )
{
    ElectricOnlyPowerModeSTM stm;
    EXPECT_EQ( PowerMode::Electric, stm.Mode() );
}

TEST_F( TestElectricOnlyPowerModeSTM, TestElectricMachineOff )
{
    // When the Electric machine is Off, we report Electric unless we've detected a Failsafe condition
    {
        ElectricOnlyPowerModeSTM stm;
        stm.ModeFeedbackIsNotRPM( false );
        EXPECT_EQ( PowerMode::Electric, stm.Mode() );
        EXPECT_TRUE( stm.CanDriveElectricMachine() );
    }
    // It also doesn't matter if we're in Local either - we still say Electric
    {
        ElectricOnlyPowerModeSTM stm;
        stm.ModeFeedbackIsNotRPM( true );
        EXPECT_EQ( PowerMode::Electric, stm.Mode() );
        EXPECT_TRUE( stm.CanDriveElectricMachine() );
    }
}

TEST_F( TestElectricOnlyPowerModeSTM, TestElectricMachineRPM )
{
    // When the Electric machine is in RPM mode, we report Electric unless we've detected a Failsafe condition
    {
        ElectricOnlyPowerModeSTM stm;
        stm.ModeOutputIsRPM();
        stm.ModeFeedbackIsRPM( false );
        EXPECT_EQ( PowerMode::Electric, stm.Mode() );
        EXPECT_TRUE( stm.CanDriveElectricMachine() );
    }
    // It also doesn't matter if we're in Local either - we still say Electric
    {
        ElectricOnlyPowerModeSTM stm;
        stm.ModeFeedbackIsRPM( true );
        EXPECT_EQ( PowerMode::Electric, stm.Mode() );
        EXPECT_TRUE( stm.CanDriveElectricMachine() );
    }
}

TEST_F( TestElectricOnlyPowerModeSTM, TestEngageDisengageRPM )
{
    ElectricOnlyPowerModeSTM stm;
    // Set Output to RPM, but feedback hasn't followed up yet
    {
        stm.ModeOutputIsRPM();
        stm.ModeFeedbackIsNotRPM( false );
        EXPECT_EQ( PowerMode::Electric, stm.Mode() );
        EXPECT_TRUE( stm.CanDriveElectricMachine() );
    }
    // Mode follows up
    {
        stm.ModeFeedbackIsRPM( false );
        EXPECT_EQ( PowerMode::Electric, stm.Mode() );
        EXPECT_TRUE( stm.CanDriveElectricMachine() );
    }
    // Set Output to Off, but feedback hasn't followed up yet
    {
        stm.ModeOutputIsNotRPM();
        stm.ModeFeedbackIsRPM( false );
        EXPECT_EQ( PowerMode::Electric, stm.Mode() );
        EXPECT_TRUE( stm.CanDriveElectricMachine() );
    }
    // Mode follows up
    {
        stm.ModeFeedbackIsRPM( false );
        EXPECT_EQ( PowerMode::Electric, stm.Mode() );
        EXPECT_TRUE( stm.CanDriveElectricMachine() );
    }
}

TEST_F( TestElectricOnlyPowerModeSTM, TestElectricMachineRPMDropsOut )
{
    ElectricOnlyPowerModeSTM stm;
    // Get into Electric:
    {
        stm.ModeOutputIsRPM();
        stm.ModeFeedbackIsRPM( false );
        EXPECT_EQ( PowerMode::Electric, stm.Mode() );
        EXPECT_TRUE( stm.CanDriveElectricMachine() );
    }
    // Then drop out (not in Local): Go to Failsafe
    {
        stm.ModeFeedbackIsNotRPM( false );
        EXPECT_EQ( PowerMode::Failsafe, stm.Mode() );
        EXPECT_FALSE( stm.CanDriveElectricMachine() );
    }
}

TEST_F( TestElectricOnlyPowerModeSTM, TestElectricMachineRPMDropsOutInLocal )
{
    ElectricOnlyPowerModeSTM stm;
    // Get into Electric:
    {
        stm.ModeOutputIsRPM();
        stm.ModeFeedbackIsRPM( false );
        EXPECT_EQ( PowerMode::Electric, stm.Mode() );
        EXPECT_TRUE( stm.CanDriveElectricMachine() );
    }
    // Then drop out (in Local): stay in Electric
    {
        stm.ModeFeedbackIsNotRPM( true );
        EXPECT_EQ( PowerMode::Electric, stm.Mode() );
        EXPECT_TRUE( stm.CanDriveElectricMachine() );
    }
    // And now exit Local: stay in Electric
    {
        stm.ModeFeedbackIsNotRPM( false );
        EXPECT_EQ( PowerMode::Electric, stm.Mode() );
        EXPECT_TRUE( stm.CanDriveElectricMachine() );
    }
    // If the output is set to not RPM when this happens, we expect to not see RPM mode
    {
        stm.ModeOutputIsNotRPM();
        stm.ModeFeedbackIsNotRPM( false );
        EXPECT_EQ( PowerMode::Electric, stm.Mode() );
        EXPECT_TRUE( stm.CanDriveElectricMachine() );
    }
}

TEST_F( TestElectricOnlyPowerModeSTM, TestReengageAfterElectricMachineRPMDropsOut )
{
    ElectricOnlyPowerModeSTM stm;
    // Get into Electric:
    {
        stm.ModeOutputIsRPM();
        stm.ModeFeedbackIsRPM( false );
        EXPECT_EQ( PowerMode::Electric, stm.Mode() );
        EXPECT_TRUE( stm.CanDriveElectricMachine() );
    }
    // Then drop out (not in Local): Go to Failsafe
    {
        stm.ModeFeedbackIsNotRPM( false );
        EXPECT_EQ( PowerMode::Failsafe, stm.Mode() );
        EXPECT_FALSE( stm.CanDriveElectricMachine() );
    }
    // Jet Shaft successfully stops: We go to Electric, and will immediately drive the machine if thats what we're being told
    {
        stm.JetShaftIsStopped();
        EXPECT_EQ( PowerMode::Electric, stm.Mode() );
        EXPECT_TRUE( stm.CanDriveElectricMachine() );
    }
}

TEST_F( TestElectricOnlyPowerModeSTM, TestReengageAfterElectricMachineRPMDropsOutInLocal )
{
    ElectricOnlyPowerModeSTM stm;
    // Get into Electric:
    {
        stm.ModeOutputIsRPM();
        stm.ModeFeedbackIsRPM( false );
        EXPECT_EQ( PowerMode::Electric, stm.Mode() );
        EXPECT_TRUE( stm.CanDriveElectricMachine() );
    }
    // Then drop out (in Local): stay in Electric
    {
        stm.ModeFeedbackIsNotRPM( true );
        EXPECT_EQ( PowerMode::Electric, stm.Mode() );
        EXPECT_TRUE( stm.CanDriveElectricMachine() );
    }
    // And now exit Local: stay in Electric
    {
        stm.ModeFeedbackIsNotRPM( false );
        EXPECT_EQ( PowerMode::Electric, stm.Mode() );
        EXPECT_TRUE( stm.CanDriveElectricMachine() );
    }
    // The internal state will be engaging, so a subsequent engagment is expected
    // and doesn't cause failsafe
    {
        stm.ModeFeedbackIsRPM( false );
        EXPECT_EQ( PowerMode::Electric, stm.Mode() );
        EXPECT_TRUE( stm.CanDriveElectricMachine() );
    }
}

TEST_F( TestElectricOnlyPowerModeSTM, TestElectricMachineRPMDropsOutButGoesBackOnItsOwn )
{
    ElectricOnlyPowerModeSTM stm;
    // Get into Electric:
    {
        stm.ModeOutputIsRPM();
        stm.ModeFeedbackIsRPM( false );
        EXPECT_EQ( PowerMode::Electric, stm.Mode() );
        EXPECT_TRUE( stm.CanDriveElectricMachine() );
    }
    // Then drop out (not in Local): Go to Failsafe
    {
        stm.ModeFeedbackIsNotRPM( false );
        EXPECT_EQ( PowerMode::Failsafe, stm.Mode() );
        EXPECT_FALSE( stm.CanDriveElectricMachine() );
    }
    // The machine has re-engaged itself, but we are in Failsafe and not driving it, remain in Failsafe:
    {
        stm.ModeFeedbackIsRPM( false );
        EXPECT_EQ( PowerMode::Failsafe, stm.Mode() );
        EXPECT_FALSE( stm.CanDriveElectricMachine() );
    }
}

TEST_F( TestElectricOnlyPowerModeSTM, TestElectricMachineRPMDropsOutButGoesBackOnItsOwnInLocal )
{
    ElectricOnlyPowerModeSTM stm;
    // Get into Electric:
    {
        stm.ModeOutputIsRPM();
        stm.ModeFeedbackIsRPM( false );
        EXPECT_EQ( PowerMode::Electric, stm.Mode() );
        EXPECT_TRUE( stm.CanDriveElectricMachine() );
    }
    // Then drop out (not in Local): Go to Failsafe
    {
        stm.ModeFeedbackIsNotRPM( false );
        EXPECT_EQ( PowerMode::Failsafe, stm.Mode() );
        EXPECT_FALSE( stm.CanDriveElectricMachine() );
    }
    // The machine has re-engaged itself in Local, but we are in Failsafe and not driving it, remain in Failsafe:
    {
        stm.ModeFeedbackIsRPM( true );
        EXPECT_EQ( PowerMode::Failsafe, stm.Mode() );
        EXPECT_FALSE( stm.CanDriveElectricMachine() );
    }
    // Jet shaft stops - go back to electric
    {
        stm.ModeFeedbackIsNotRPM( false );
        stm.JetShaftIsStopped();
        EXPECT_EQ( PowerMode::Electric, stm.Mode() );
        EXPECT_TRUE( stm.CanDriveElectricMachine() );
    }
}
