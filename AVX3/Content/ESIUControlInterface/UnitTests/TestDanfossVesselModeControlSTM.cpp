
// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HamRTime/Dummies/Timing/MockSystemTick.h"

#include "DanfossVesselModeControlSTM.h"
#include "Dummies/MockESIUControlInterfaceParameters.h"
#include "Dummies/MockElectricMachineInterface.h"

#include "AVX3Protocol/Protocol.h"
#include "Dummies/MockNetworkService.mock.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::DanfossECSTypes;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Timing;
using namespace HamJet::RTE::Patterns;
using namespace MockParameters;
using namespace HamJet::Models::System::DanfossECS;

using HamJet::Protocols::AVX3Protocol::ElectricMachineFeedback;
using HamJet::Protocols::AVX3Protocol::ElectricMachineOutput;


class TestDanfossVesselModeControlSTM : public testing::Test
{
public:
    TestDanfossVesselModeControlSTM() :
        _resultHandler( this, &TestDanfossVesselModeControlSTM::HandleResult ),
        _fullyInModeFunctor( this, &TestDanfossVesselModeControlSTM::FullyInMode )
    {
    }


protected:
    void HandleResult( DanfossVesselModeControlSTM::CommandResult result )
    {
        // Unit Tests pre-date the "Started" results, so expect no signal when a command starts.
        if ( result != DanfossVesselModeControlSTM::CommandResult::ModeCommandStarted &&
             result != DanfossVesselModeControlSTM::CommandResult::ResetCommandStarted )
        {
            _lastCommandResult = result;
        }
    }

    bool FullyInMode( SeriesMode mode )
    {
        (void)mode;
        return _isFullyInMode;
    }

    std::optional<DanfossVesselModeControlSTM::CommandResult> _lastCommandResult;
    Functor<TestDanfossVesselModeControlSTM, void, DanfossVesselModeControlSTM::CommandResult> _resultHandler;

    bool _isFullyInMode = true;
    Functor<TestDanfossVesselModeControlSTM, bool, SeriesMode> _fullyInModeFunctor;
};

TEST_F( TestDanfossVesselModeControlSTM, TestInit )
{
    DanfossVesselModeControlSTM stm( _resultHandler, _fullyInModeFunctor );

    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Off );
    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Off );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    EXPECT_FALSE( stm.InRunning() );
    EXPECT_FALSE( _lastCommandResult.has_value() );
}

// Test a transition where everything goes according to plan
TEST_F( TestDanfossVesselModeControlSTM, TestHappyPathTransition )
{
    DanfossVesselModeControlSTM stm( _resultHandler, _fullyInModeFunctor );

    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Off );
    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Off );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    EXPECT_FALSE( _lastCommandResult.has_value() );

    ECSFeedback feedback =
    {
        // Current Vessel Mode
        Discretionary<SeriesMode>{ SeriesMode::Off },
        // Vessel Mode Feedback
        Discretionary<SeriesMode>{ SeriesMode::Off },
        // Mode Reset Feedback
        Discretionary<ModeResetCommand>{ ModeResetCommand::NoAction },
        // Mode Change Not Completed
        false,
        // Mode Change Timeout
        false
    };

    ModeStatusFlags allowedModes( ModeStatusFlagID::Electric );
    bool resetIsAvailable = false;
    bool ecsCommandingIsAllowed = true;
    bool ecsIsOnline = true;
    SeriesMode desiredMode = SeriesMode::Electric;
    _isFullyInMode = false;

    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    // Wait for the start-up delay
    MockSystemTick::Spin( DanfossVesselModeControlSTM::StableFeedbackDelay );
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    // Expect to see the desired mode and mode command change immediately
    EXPECT_EQ( stm.DesiredMode(), desiredMode );
    EXPECT_EQ( stm.VesselModeCommand(), desiredMode );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );

    // Acknowledge the command
    feedback.VesselModeFeedback = SeriesMode::Electric;
    feedback.ModeChangeNotCompleted = true;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    // Expect no change in the exposed state
    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    EXPECT_FALSE( _lastCommandResult.has_value() );

    // Wait for some time for the transition to complete
    for ( uint32_t tick = 0; tick < 5000; tick += 100 )
    {
        stm.Update( feedback, desiredMode,
                    allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
        MockSystemTick::Spin( 100 );

        EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
        EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
        EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
        EXPECT_FALSE( _lastCommandResult.has_value() );
    }

    // Now set the current mode to the commanded mode
    _isFullyInMode = true;
    feedback.ModeChangeNotCompleted = false;
    feedback.CurrentVesselMode = SeriesMode::Electric;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    ASSERT_TRUE( _lastCommandResult.has_value() );
    EXPECT_EQ( _lastCommandResult.value(), DanfossVesselModeControlSTM::CommandResult::ModeCommandSucceeded );
}
// Test a transition where Danfoss fail to start the transition
// After a timeout, we report a CommandNotAccepted fault, then wait for the
// stand-off time before retrying - because in this case we set
// "ecsCommandingIsAllowed" to true throughout

// Test that a transition isn't started if the mode isn't available
TEST_F( TestDanfossVesselModeControlSTM, TestTransitionNotAvailable )
{
    DanfossVesselModeControlSTM stm( _resultHandler, _fullyInModeFunctor );

    ECSFeedback feedback =
    {
        // Current Vessel Mode
        Discretionary<SeriesMode>{ SeriesMode::Off },
        // Vessel Mode Feedback
        Discretionary<SeriesMode>{ SeriesMode::Off },
        // Mode Reset Feedback
        Discretionary<ModeResetCommand>{ ModeResetCommand::NoAction },
        // Mode Change Not Completed
        false,
        // Mode Change Timeout
        false
    };

    ModeStatusFlags allowedModes;
    bool resetIsAvailable = false;
    bool ecsCommandingIsAllowed = true;
    bool ecsIsOnline = true;
    SeriesMode desiredMode = SeriesMode::Electric;
    _isFullyInMode = false;

    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    // Wait for the start-up delay
    MockSystemTick::Spin( DanfossVesselModeControlSTM::StableFeedbackDelay );
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 100 );

    // Don't expect to see the VesselModeCommand change because the desired mode isn't available
    EXPECT_EQ( stm.DesiredMode(), desiredMode );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Off );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    EXPECT_FALSE( _lastCommandResult.has_value() );

    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 100 );

    // *Still* Don't expect to see the VesselModeCommand change because the desired mode isn't available
    EXPECT_EQ( stm.DesiredMode(), desiredMode );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Off );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    EXPECT_FALSE( _lastCommandResult.has_value() );


    // Now the mode is available
    allowedModes.Add( { ModeStatusFlagID::Electric } );
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 100 );

    // NOW Expect to see the VesselModeCommand change because the desired mode is now available
    EXPECT_EQ( stm.DesiredMode(), desiredMode );
    EXPECT_EQ( stm.VesselModeCommand(), desiredMode );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    EXPECT_FALSE( _lastCommandResult.has_value() );
}

// Test that a transition isn't started if transitioning isn't allowed
TEST_F( TestDanfossVesselModeControlSTM, TestTransitionNotAllowed )
{
    DanfossVesselModeControlSTM stm( _resultHandler, _fullyInModeFunctor );

    ECSFeedback feedback =
    {
        // Current Vessel Mode
        Discretionary<SeriesMode>{ SeriesMode::Off },
        // Vessel Mode Feedback
        Discretionary<SeriesMode>{ SeriesMode::Off },
        // Mode Reset Feedback
        Discretionary<ModeResetCommand>{ ModeResetCommand::NoAction },
        // Mode Change Not Completed
        false,
        // Mode Change Timeout
        false
    };

    ModeStatusFlags allowedModes( ModeStatusFlagID::Electric );
    bool resetIsAvailable = true;
    bool ecsCommandingIsAllowed = false;
    bool ecsIsOnline = true;
    SeriesMode desiredMode = SeriesMode::Electric;
    _isFullyInMode = false;

    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    // Wait for the start-up delay
    MockSystemTick::Spin( DanfossVesselModeControlSTM::StableFeedbackDelay );
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 100 );

    // Don't expect to see the VesselModeCommand change because commanding isn't allowed
    EXPECT_EQ( stm.DesiredMode(), desiredMode );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Off );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    EXPECT_FALSE( _lastCommandResult.has_value() );

    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 100 );

    // *Still* Don't expect to see the VesselModeCommand change because commanding isn't allowed
    EXPECT_EQ( stm.DesiredMode(), desiredMode );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Off );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    EXPECT_FALSE( _lastCommandResult.has_value() );

    // Now commanding is allowed
    ecsCommandingIsAllowed = true;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 100 );

    // NOW Expect to see the VesselModeCommand change because commanding is now allowed
    EXPECT_EQ( stm.DesiredMode(), desiredMode );
    EXPECT_EQ( stm.VesselModeCommand(), desiredMode );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    EXPECT_FALSE( _lastCommandResult.has_value() );
}

// Test a transition that fails because Danfoss don't acknowledge the command by mirroring it in
// VesselModeFeedback.  After a timeout, we report a CommandNotAccepted fault, then wait for the
// stand-off time before retrying - because in this case we set "ecsCommandingIsAllowed" to true throughout.
// In this case we need to retry the command, rather than doing a reset, because Danfoss never
// acknowledged the command.
TEST_F( TestDanfossVesselModeControlSTM, TestTransitionFailCommandNotAcknowledged )
{
    DanfossVesselModeControlSTM stm( _resultHandler, _fullyInModeFunctor );

    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Off );
    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Off );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    EXPECT_FALSE( _lastCommandResult.has_value() );

    ECSFeedback feedback =
    {
        // Current Vessel Mode
        Discretionary<SeriesMode>{ SeriesMode::Off },
        // Vessel Mode Feedback
        Discretionary<SeriesMode>{ SeriesMode::Off },
        // Mode Reset Feedback
        Discretionary<ModeResetCommand>{ ModeResetCommand::NoAction },
        // Mode Change Not Completed
        false,
        // Mode Change Timeout
        false
    };

    ModeStatusFlags allowedModes( ModeStatusFlagID::Electric );
    bool resetIsAvailable = true;
    bool ecsCommandingIsAllowed = true;
    bool ecsIsOnline = true;
    SeriesMode desiredMode = SeriesMode::Electric;
    _isFullyInMode = false;

    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    // Wait for the start-up delay
    MockSystemTick::Spin( DanfossVesselModeControlSTM::StableFeedbackDelay );
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );


    // Expect to see the desired mode and mode command change immediately
    EXPECT_EQ( stm.DesiredMode(), desiredMode );
    EXPECT_EQ( stm.VesselModeCommand(), desiredMode );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );

    // Don't acknowledge the command or start the transition
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    // Expect no change in the exposed state
    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    EXPECT_FALSE( _lastCommandResult.has_value() );

    // Wait for some time - should keep trying
    for ( uint32_t seconds = 0; seconds < Convert::ToInteger<uint32_t>( MockParameters::ElectricalSystemModeCommandAcknowledgeWaitTimeParam ); seconds++ )
    {
        stm.Update( feedback, desiredMode,
                    allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
        MockSystemTick::Spin( 1000 );

        EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
        EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
        EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
        EXPECT_FALSE( _lastCommandResult.has_value() );
    }

    // Now expect to be notified of a failure, and the command should be set back to Off
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Off );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    ASSERT_TRUE( _lastCommandResult.has_value() );
    EXPECT_EQ( _lastCommandResult.value(), DanfossVesselModeControlSTM::CommandResult::ModeCommandNotAccepted );
    _lastCommandResult.reset();

    // Should expect a retry, once the stand-off time has expired
    for ( uint32_t tick = 0; tick < DanfossVesselModeControlSTM::CommandStandOffTime; tick += 1000 )
    {
        stm.Update( feedback, desiredMode,
                    allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
        MockSystemTick::Spin( 1000 );

        EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
        EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Off );
        EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
        EXPECT_FALSE( _lastCommandResult.has_value() );
    }

    // Now expect a retry
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 1000 );

    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    EXPECT_FALSE( _lastCommandResult.has_value() );

    // Acknowledge the command
    feedback.ModeChangeNotCompleted = true;
    feedback.VesselModeFeedback = SeriesMode::Electric;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 1000 );

    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );

    // Transition succeeds
    feedback.CurrentVesselMode = SeriesMode::Electric;
    feedback.ModeChangeNotCompleted = false;
    _isFullyInMode = true;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
}

// Test a transition that fails due to a timeout imposed by Danfoss
// Because Danfoss accepted the command, once the stand-off time has passed we
// expect (given that ecsCommandingIsAllowed is still true) to see a reset command
TEST_F( TestDanfossVesselModeControlSTM, TestTransitionFailDanfossTimeout )
{
    DanfossVesselModeControlSTM stm( _resultHandler, _fullyInModeFunctor );

    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Off );
    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Off );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    EXPECT_FALSE( _lastCommandResult.has_value() );

    ECSFeedback feedback =
    {
        // Current Vessel Mode
        Discretionary<SeriesMode>{ SeriesMode::Off },
        // Vessel Mode Feedback
        Discretionary<SeriesMode>{ SeriesMode::Off },
        // Mode Reset Feedback
        Discretionary<ModeResetCommand>{ ModeResetCommand::NoAction },
        // Mode Change Not Completed
        false,
        // Mode Change Timeout
        false
    };

    ModeStatusFlags allowedModes( ModeStatusFlagID::Electric );
    bool resetIsAvailable = false;
    bool ecsCommandingIsAllowed = true;
    bool ecsIsOnline = true;
    SeriesMode desiredMode = SeriesMode::Electric;
    _isFullyInMode = false;

    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    // Wait for the start-up delay
    MockSystemTick::Spin( DanfossVesselModeControlSTM::StableFeedbackDelay );
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    // Expect to see the desired mode and mode command change immediately
    EXPECT_EQ( stm.DesiredMode(), desiredMode );
    EXPECT_EQ( stm.VesselModeCommand(), desiredMode );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );

    // Acknowledge the command
    feedback.VesselModeFeedback = SeriesMode::Electric;
    feedback.ModeChangeNotCompleted = true;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    // Expect no change in the exposed state
    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    EXPECT_FALSE( _lastCommandResult.has_value() );

    // Wait for the slightly less than the AVX CommandCompletionTimeout
    for ( uint32_t seconds = 0; seconds < Convert::ToInteger<uint32_t>( MockParameters::ElectricalSystemModeCommandCompletionWaitTimeParam ); seconds++ )
    {
        stm.Update( feedback, desiredMode,
                    allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
        MockSystemTick::Spin( 1000 );

        EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
        EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
        EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
        EXPECT_FALSE( _lastCommandResult.has_value() );
    }

    // Now set a timeout from Danfoss
    feedback.ModeChangeNotCompleted = false;
    feedback.ModeChangeTimeout = true;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    // Mode Command should remain at Electric as we may have partially entered the
    // mode, and our next step should be reset - once the stand-off time has expired
    resetIsAvailable = true;
    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    ASSERT_TRUE( _lastCommandResult.has_value() );
    EXPECT_EQ( _lastCommandResult.value(), DanfossVesselModeControlSTM::CommandResult::ModeCommandTimedOut );
    _lastCommandResult.reset();

    for ( uint32_t tick = 0; tick < DanfossVesselModeControlSTM::CommandStandOffTime; tick += 1000 )
    {
        stm.Update( feedback, desiredMode,
                    allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
        MockSystemTick::Spin( 1000 );

        EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
        EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
        EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
        EXPECT_FALSE( _lastCommandResult.has_value() );
    }

    // Now expect the STM to start a reset
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 1000 );

    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::ModeReset );
    EXPECT_FALSE( _lastCommandResult.has_value() );

    // Acknowledge the reset
    feedback.ModeChangeNotCompleted = true;
    feedback.ModeResetFeedback = ModeResetCommand::ModeReset;
    feedback.ModeChangeTimeout = false;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 1000 );

    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::ModeReset );

    // Reset succeeds
    _isFullyInMode = true;
    feedback.ModeChangeNotCompleted = false;
    feedback.CurrentVesselMode = SeriesMode::Electric;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    // Should clear the Reset Command
    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    ASSERT_TRUE( _lastCommandResult.has_value() );
    EXPECT_EQ( _lastCommandResult.value(), DanfossVesselModeControlSTM::CommandResult::ResetCommandSucceeded );
}


// Test a transition that fails due to a timeout imposed by AVX
// Because Danfoss accepted the command, once the stand-off time has passed we
// expect (given that ecsCommandingIsAllowed and resetIsAvailable are true) to see a reset command
TEST_F( TestDanfossVesselModeControlSTM, TestTransitionFailAVXTimeout )
{
    DanfossVesselModeControlSTM stm( _resultHandler, _fullyInModeFunctor );

    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Off );
    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Off );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    EXPECT_FALSE( _lastCommandResult.has_value() );

    ECSFeedback feedback =
    {
        // Current Vessel Mode
        Discretionary<SeriesMode>{ SeriesMode::Off },
        // Vessel Mode Feedback
        Discretionary<SeriesMode>{ SeriesMode::Off },
        // Mode Reset Feedback
        Discretionary<ModeResetCommand>{ ModeResetCommand::NoAction },
        // Mode Change Not Completed
        false,
        // Mode Change Timeout
        false
    };

    ModeStatusFlags allowedModes( ModeStatusFlagID::Electric );
    bool resetIsAvailable = false;
    bool ecsCommandingIsAllowed = true;
    bool ecsIsOnline = true;
    SeriesMode desiredMode = SeriesMode::Electric;
    _isFullyInMode = false;

    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    // Wait for the start-up delay
    MockSystemTick::Spin( DanfossVesselModeControlSTM::StableFeedbackDelay );
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    // Expect to see the desired mode and mode command change immediately
    EXPECT_EQ( stm.DesiredMode(), desiredMode );
    EXPECT_EQ( stm.VesselModeCommand(), desiredMode );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );

    // Acknowledge the command
    feedback.VesselModeFeedback = SeriesMode::Electric;
    feedback.ModeChangeNotCompleted = true;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    // Expect no change in the exposed state
    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    EXPECT_FALSE( _lastCommandResult.has_value() );

    // Wait for the AVX CommandCompletionTimeout
    for ( uint32_t seconds = 0; seconds < Convert::ToInteger<uint32_t>( MockParameters::ElectricalSystemModeCommandCompletionWaitTimeParam );  seconds++ )
    {
        stm.Update( feedback, desiredMode,
                    allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
        MockSystemTick::Spin( 1000 );

        EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
        EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
        EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
        EXPECT_FALSE( _lastCommandResult.has_value() );
    }

    // Now expect a timeout
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    resetIsAvailable = true;

    // Mode Command should remain at Electric as we may have partially entered the
    // mode, and our next step should be reset - once the stand-off time has expired
    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    ASSERT_TRUE( _lastCommandResult.has_value() );
    EXPECT_EQ( _lastCommandResult.value(), DanfossVesselModeControlSTM::CommandResult::ModeCommandTimedOut );
    _lastCommandResult.reset();

    for ( uint32_t tick = 0; tick < DanfossVesselModeControlSTM::CommandStandOffTime; tick += 1000 )
    {
        stm.Update( feedback, desiredMode,
                    allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
        MockSystemTick::Spin( 1000 );

        EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
        EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
        EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
        EXPECT_FALSE( _lastCommandResult.has_value() );
    }

    // Now expect the STM to start a reset
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 1000 );

    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::ModeReset );
    EXPECT_FALSE( _lastCommandResult.has_value() );

    // Acknowledge the reset
    feedback.ModeChangeNotCompleted = true;
    feedback.ModeResetFeedback = ModeResetCommand::ModeReset;
    feedback.ModeChangeTimeout = false;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 1000 );

    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::ModeReset );

    // Reset succeeds
    feedback.ModeChangeNotCompleted = false;
    feedback.CurrentVesselMode = SeriesMode::Electric;
    _isFullyInMode = true;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    // Should clear the Reset Command
    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    ASSERT_TRUE( _lastCommandResult.has_value() );
    EXPECT_EQ( _lastCommandResult.value(), DanfossVesselModeControlSTM::CommandResult::ResetCommandSucceeded );
}

// Test a transition that fails to result in the correct mode
// Because Danfoss accepted the command, once the stand-off time has passed we
// expect (given that ecsCommandingIsAllowed and resetIsAvailable are true) to see a reset command
TEST_F( TestDanfossVesselModeControlSTM, TestTransitionFailIncorrectMode )
{
    DanfossVesselModeControlSTM stm( _resultHandler, _fullyInModeFunctor );

    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Off );
    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Off );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    EXPECT_FALSE( _lastCommandResult.has_value() );

    ECSFeedback feedback =
    {
        // Current Vessel Mode
        Discretionary<SeriesMode>{ SeriesMode::Off },
        // Vessel Mode Feedback
        Discretionary<SeriesMode>{ SeriesMode::Off },
        // Mode Reset Feedback
        Discretionary<ModeResetCommand>{ ModeResetCommand::NoAction },
        // Mode Change Not Completed
        false,
        // Mode Change Timeout
        false
    };

    ModeStatusFlags allowedModes( ModeStatusFlagID::Electric );
    bool resetIsAvailable = false;
    bool ecsCommandingIsAllowed = true;
    bool ecsIsOnline = true;
    SeriesMode desiredMode = SeriesMode::Electric;
    _isFullyInMode = false;

    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    // Wait for the start-up delay
    MockSystemTick::Spin( DanfossVesselModeControlSTM::StableFeedbackDelay );
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    // Expect to see the desired mode and mode command change immediately
    EXPECT_EQ( stm.DesiredMode(), desiredMode );
    EXPECT_EQ( stm.VesselModeCommand(), desiredMode );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );

    // Acknowledge the command
    feedback.VesselModeFeedback = SeriesMode::Electric;
    feedback.ModeChangeNotCompleted = true;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    // Expect no change in the exposed state
    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    EXPECT_FALSE( _lastCommandResult.has_value() );

    // Wait for the slightly less than the AVX CommandCompletionTimeout
    const auto commandCompletionSeconds = Convert::ToInteger<uint32_t>( MockParameters::ElectricalSystemModeCommandCompletionWaitTimeParam );
    for ( uint32_t seconds = 0; seconds < ( commandCompletionSeconds - 1 ); seconds++ )
    {
        stm.Update( feedback, desiredMode,
                    allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
        MockSystemTick::Spin( 1000 );

        EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
        EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
        EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
        EXPECT_FALSE( _lastCommandResult.has_value() );
    }

    // Now say the transition is complete, but don't change the CurrentVesselMode or fullyInMode
    feedback.ModeChangeNotCompleted = false;
    resetIsAvailable = true;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    // Now we wait for the fully-in-mode timeout before reporting failure
    for ( uint32_t seconds = 0; seconds < commandCompletionSeconds; seconds++ )
    {
        stm.Update( feedback, desiredMode,
                    allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
        MockSystemTick::Spin( 1000 );

        EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
        EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
        EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
        EXPECT_FALSE( _lastCommandResult.has_value() );
    }

    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    // Mode Command should remain at Electric as we may have partially entered the
    // mode, and our next step should be reset - once the stand-off time has expired
    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    ASSERT_TRUE( _lastCommandResult.has_value() );
    EXPECT_EQ( _lastCommandResult.value(), DanfossVesselModeControlSTM::CommandResult::ModeCommandFailed );
    _lastCommandResult.reset();

    for ( uint32_t tick = 0; tick < DanfossVesselModeControlSTM::CommandStandOffTime; tick += 1000 )
    {
        stm.Update( feedback, desiredMode,
                    allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
        MockSystemTick::Spin( 1000 );

        EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
        EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
        EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
        EXPECT_FALSE( _lastCommandResult.has_value() );
    }

    // Now expect the STM to start a reset
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 1000 );

    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::ModeReset );
    EXPECT_FALSE( _lastCommandResult.has_value() );

    // Acknowledge the reset
    feedback.ModeChangeNotCompleted = true;
    feedback.ModeResetFeedback = ModeResetCommand::ModeReset;
    feedback.ModeChangeTimeout = false;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 1000 );

    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::ModeReset );

    // Reset succeeds
    feedback.ModeChangeNotCompleted = false;
    feedback.CurrentVesselMode = SeriesMode::Electric;
    _isFullyInMode = true;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    // Should clear the Reset Command
    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    ASSERT_TRUE( _lastCommandResult.has_value() );
    EXPECT_EQ( _lastCommandResult.value(), DanfossVesselModeControlSTM::CommandResult::ResetCommandSucceeded );
}

// From being in a situation where we are fully in the desired mode,
// set isFullyInMode to false, but ecsCommmandingIsAllowed to false.
// Initially we should see no change in output, then after setting ecsCommadingIsAllowed
// expect to see a reset
TEST_F( TestDanfossVesselModeControlSTM, TestLeftFullyInMode )
{
    DanfossVesselModeControlSTM stm( _resultHandler, _fullyInModeFunctor );

    ECSFeedback feedback =
    {
        // Current Vessel Mode
        Discretionary<SeriesMode>{ SeriesMode::Off },
        // Vessel Mode Feedback
        Discretionary<SeriesMode>{ SeriesMode::Off },
        // Mode Reset Feedback
        Discretionary<ModeResetCommand>{ ModeResetCommand::NoAction },
        // Mode Change Not Completed
        false,
        // Mode Change Timeout
        false
    };

    ModeStatusFlags allowedModes( ModeStatusFlagID::Electric );
    bool resetIsAvailable = false;
    bool ecsCommandingIsAllowed = true;
    bool ecsIsOnline = true;
    SeriesMode desiredMode = SeriesMode::Electric;
    _isFullyInMode = false;

    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    // Wait for the start-up delay
    MockSystemTick::Spin( DanfossVesselModeControlSTM::StableFeedbackDelay );
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    // Acknowledge the command
    feedback.VesselModeFeedback = SeriesMode::Electric;
    feedback.ModeChangeNotCompleted = true;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    // Check that we are in the desired mode
    feedback.ModeChangeNotCompleted = false;
    feedback.CurrentVesselMode = SeriesMode::Electric;
    _isFullyInMode = true;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    ASSERT_TRUE( _lastCommandResult.has_value() );
    EXPECT_EQ( _lastCommandResult.value(), DanfossVesselModeControlSTM::CommandResult::ModeCommandSucceeded );
    _lastCommandResult.reset();

    // Everything is OK for a bit
    ecsCommandingIsAllowed = false;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 100 );
    ASSERT_FALSE( _lastCommandResult.has_value() );

    // Set fully in mode to false, and clear the mode availability.
    // The STM probably changed state, but there should be no change to the commanded mode
    // or mode reset because ecsCommandingIsAllowed is false
    _isFullyInMode = false;
    resetIsAvailable = true;
    allowedModes = {};
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 1'200 );

    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    EXPECT_FALSE( _lastCommandResult.has_value() );

    // ... even some time after the feedback wait time
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    EXPECT_FALSE( _lastCommandResult.has_value() );

    // Now enable Electric mode - we don't expect to see a reset yet
    // because ecsCommandingIsAllowed is still false
    allowedModes.Add( { ModeStatusFlagID::Electric } );
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 100 );

    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    EXPECT_FALSE( _lastCommandResult.has_value() );

    // Now set ecsCommandingIsAllowed to true - we expect to see a reset
    ecsCommandingIsAllowed = true;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 100 );

    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::ModeReset );
    EXPECT_FALSE( _lastCommandResult.has_value() );

    // Acknowledge the reset
    feedback.ModeChangeNotCompleted = true;
    feedback.ModeResetFeedback = ModeResetCommand::ModeReset;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 1000 );

    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::ModeReset );

    // Reset succeeds
    feedback.ModeChangeNotCompleted = false;
    _isFullyInMode = true;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    // Should clear the Reset Command and report success
    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    ASSERT_TRUE( _lastCommandResult.has_value() );
    EXPECT_EQ( _lastCommandResult.value(), DanfossVesselModeControlSTM::CommandResult::ResetCommandSucceeded );
}


// Test behaviour when the current vessel mode changes unexpectedly.
// We expect nothing to happen until desireModeIsAvailable and ecsCommandingIsAllowed are set to true,
// Then we expect to see a mode reset
TEST_F( TestDanfossVesselModeControlSTM, TestUnexpectedCurrentVesselModeChange )
{
    DanfossVesselModeControlSTM stm( _resultHandler, _fullyInModeFunctor );

    ECSFeedback feedback =
    {
        // Current Vessel Mode
        Discretionary<SeriesMode>{ SeriesMode::Off },
        // Vessel Mode Feedback
        Discretionary<SeriesMode>{ SeriesMode::Off },
        // Mode Reset Feedback
        Discretionary<ModeResetCommand>{ ModeResetCommand::NoAction },
        // Mode Change Not Completed
        false,
        // Mode Change Timeout
        false
    };

    ModeStatusFlags allowedModes( ModeStatusFlagID::Electric );
    bool resetIsAvailable = false;
    bool ecsCommandingIsAllowed = true;
    bool ecsIsOnline = true;
    SeriesMode desiredMode = SeriesMode::Electric;
    _isFullyInMode = false;

    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    // Wait for the start-up delay
    MockSystemTick::Spin( DanfossVesselModeControlSTM::StableFeedbackDelay );
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 100 );

    // Acknowledge the command
    feedback.VesselModeFeedback = SeriesMode::Electric;
    feedback.ModeChangeNotCompleted = true;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 100 );

    // Check that we are in the desired mode
    feedback.ModeChangeNotCompleted = false;
    feedback.CurrentVesselMode = SeriesMode::Electric;
    _isFullyInMode = true;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 100 );

    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    ASSERT_TRUE( _lastCommandResult.has_value() );
    EXPECT_EQ( _lastCommandResult.value(), DanfossVesselModeControlSTM::CommandResult::ModeCommandSucceeded );
    _lastCommandResult.reset();


    // Now set the current mode to something unexpected
    feedback.CurrentVesselMode = SeriesMode::Hybrid;
    allowedModes = {};
    ecsCommandingIsAllowed = false;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 100 );

    // Expect no change in the exposed state
    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    EXPECT_FALSE( _lastCommandResult.has_value() );

    // Even after the stable feedback time..
    MockSystemTick::Spin( DanfossVesselModeControlSTM::StableFeedbackDelay );
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    ASSERT_FALSE( _lastCommandResult.has_value() );

    // Set ecsCommandingIsAllowed to true and resetIsAvailable to false -
    // we don't expect to see any change yet because resetIsAvailable is false
    ecsCommandingIsAllowed = true;
    resetIsAvailable = false;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 100 );

    // Expect no change in the exposed state
    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    EXPECT_FALSE( _lastCommandResult.has_value() );

    // Set resetIsAvailable to true - we expect to see a reset
    resetIsAvailable = true;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 100 );

    // Expect to see a mode reset command
    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::ModeReset );
    EXPECT_FALSE( _lastCommandResult.has_value() );
}


// Test behaviour when the current vessel mode and vessel mode feedback changes unexpectedly.
// We expect nothing to happen until desireModeIsAvailable and ecsCommandingIsAllowed are set to true,
// Then we expect to see a mode transition
TEST_F( TestDanfossVesselModeControlSTM, TestUnexpectedCurrentVesselModeAndFeedbackChange )
{
    DanfossVesselModeControlSTM stm( _resultHandler, _fullyInModeFunctor );

    ECSFeedback feedback =
    {
        // Current Vessel Mode
        Discretionary<SeriesMode>{ SeriesMode::Off },
        // Vessel Mode Feedback
        Discretionary<SeriesMode>{ SeriesMode::Off },
        // Mode Reset Feedback
        Discretionary<ModeResetCommand>{ ModeResetCommand::NoAction },
        // Mode Change Not Completed
        false,
        // Mode Change Timeout
        false
    };

    ModeStatusFlags allowedModes( ModeStatusFlagID::Electric );
    bool resetIsAvailable = false;
    bool ecsCommandingIsAllowed = true;
    bool ecsIsOnline = true;
    _isFullyInMode = false;
    SeriesMode desiredMode = SeriesMode::Electric;

    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    // Wait for the start-up delay
    MockSystemTick::Spin( DanfossVesselModeControlSTM::StableFeedbackDelay );
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 100 );

    // Acknowledge the command
    feedback.VesselModeFeedback = SeriesMode::Electric;
    feedback.ModeChangeNotCompleted = true;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 100 );

    // Check that we are in the desired mode
    feedback.ModeChangeNotCompleted = false;
    feedback.CurrentVesselMode = SeriesMode::Electric;
    _isFullyInMode = true;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 100 );

    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    ASSERT_TRUE( _lastCommandResult.has_value() );
    EXPECT_EQ( _lastCommandResult.value(), DanfossVesselModeControlSTM::CommandResult::ModeCommandSucceeded );
    _lastCommandResult.reset();


    // Now set the current mode to something unexpected
    feedback.CurrentVesselMode = SeriesMode::Hybrid;
    feedback.VesselModeFeedback = SeriesMode::Hybrid;
    allowedModes = {};
    ecsCommandingIsAllowed = false;
    _isFullyInMode = false;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    // Need to wait for the stable feedback time before anything changes
    MockSystemTick::Spin( DanfossVesselModeControlSTM::StableFeedbackDelay );

    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    ASSERT_FALSE( _lastCommandResult.has_value() );


    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 100 );

    // Expect to see the mode command to match the vessel mode feedback advertised by the ECS
    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Hybrid );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    EXPECT_FALSE( _lastCommandResult.has_value() );


    // Set ecsCommandingIsAllowed to true - we don't expect to see any change yet because resetIsAvailable is false
    ecsCommandingIsAllowed = true;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 100 );

    // Expect no change in the exposed state
    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Hybrid );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    EXPECT_FALSE( _lastCommandResult.has_value() );

    // Set enable the desired mode - we expect to see a transition
    allowedModes.Add( ModeStatusFlagID::Electric );
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 100 );

    // Expect to see a mode transition
    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    EXPECT_FALSE( _lastCommandResult.has_value() );
}

// Test behaviour when the feedback goes dysfunctional for a bit, then comes back as it was before
// We don't expect any change in the commanded mode or a mode reset
TEST_F( TestDanfossVesselModeControlSTM, TestFeedbackDysfunctionalThenRecovers )
{
    DanfossVesselModeControlSTM stm( _resultHandler, _fullyInModeFunctor );

    ECSFeedback feedback =
    {
        // Current Vessel Mode
        Discretionary<SeriesMode>{ SeriesMode::Off },
        // Vessel Mode Feedback
        Discretionary<SeriesMode>{ SeriesMode::Off },
        // Mode Reset Feedback
        Discretionary<ModeResetCommand>{ ModeResetCommand::NoAction },
        // Mode Change Not Completed
        false,
        // Mode Change Timeout
        false
    };

    ModeStatusFlags allowedModes( ModeStatusFlagID::Electric );
    bool resetIsAvailable = false;
    bool ecsCommandingIsAllowed = true;
    bool ecsIsOnline = true;
    SeriesMode desiredMode = SeriesMode::Electric;
    _isFullyInMode = false;

    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 100 );
    // Wait for the start-up delay
    MockSystemTick::Spin( DanfossVesselModeControlSTM::StableFeedbackDelay );
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    // Acknowledge the command
    feedback.VesselModeFeedback = SeriesMode::Electric;
    feedback.ModeChangeNotCompleted = true;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 100 );

    // Check that we are in the desired mode
    feedback.ModeChangeNotCompleted = false;
    feedback.CurrentVesselMode = SeriesMode::Electric;
    _isFullyInMode = true;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 100 );

    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    ASSERT_TRUE( _lastCommandResult.has_value() );
    EXPECT_EQ( _lastCommandResult.value(), DanfossVesselModeControlSTM::CommandResult::ModeCommandSucceeded );
    _lastCommandResult.reset();

    // Make feedback dysfunctional
    feedback.CurrentVesselMode = Error;
    feedback.VesselModeFeedback = Error;
    feedback.ModeResetFeedback = Error;

    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 100 );

    // No change in output
    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    ASSERT_FALSE( _lastCommandResult.has_value() );

    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 100 );

    // Still no change in output
    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    ASSERT_FALSE( _lastCommandResult.has_value() );

    // Now set the feedback back to what it was before
    feedback.CurrentVesselMode = SeriesMode::Electric;
    feedback.VesselModeFeedback = SeriesMode::Electric;
    feedback.ModeResetFeedback = ModeResetCommand::NoAction;

    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 100 );

    // No change in output
    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    ASSERT_FALSE( _lastCommandResult.has_value() );
}

// Test behaviour when the feedback goes dysfunctional for a bit, then we change desired mode
// We expect that the STM will change the desired mode, but it will be handled like the CommandNotAcknowledged case
TEST_F( TestDanfossVesselModeControlSTM, TestFeedbackDysfunctionalThenChangeMode )
{
    DanfossVesselModeControlSTM stm( _resultHandler, _fullyInModeFunctor );

    ECSFeedback feedback =
    {
        // Current Vessel Mode
        Discretionary<SeriesMode>{ SeriesMode::Off },
        // Vessel Mode Feedback
        Discretionary<SeriesMode>{ SeriesMode::Off },
        // Mode Reset Feedback
        Discretionary<ModeResetCommand>{ ModeResetCommand::NoAction },
        // Mode Change Not Completed
        false,
        // Mode Change Timeout
        false
    };

    ModeStatusFlags allowedModes( { ModeStatusFlagID::DieselElectric, ModeStatusFlagID::Electric } );
    bool resetIsAvailable = false;
    bool ecsCommandingIsAllowed = true;
    bool ecsIsOnline = true;
    _isFullyInMode = false;
    SeriesMode desiredMode = SeriesMode::Electric;

    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    // Wait for the start-up delay
    MockSystemTick::Spin( DanfossVesselModeControlSTM::StableFeedbackDelay );
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    // Acknowledge the command
    feedback.VesselModeFeedback = SeriesMode::Electric;
    feedback.ModeChangeNotCompleted = true;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 100 );

    // Check that we are in the desired mode
    feedback.ModeChangeNotCompleted = false;
    feedback.CurrentVesselMode = SeriesMode::Electric;
    _isFullyInMode = true;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 100 );

    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    ASSERT_TRUE( _lastCommandResult.has_value() );
    EXPECT_EQ( _lastCommandResult.value(), DanfossVesselModeControlSTM::CommandResult::ModeCommandSucceeded );
    _lastCommandResult.reset();

    // Make feedback dysfunctional
    feedback.CurrentVesselMode = Error;
    feedback.VesselModeFeedback = Error;
    feedback.ModeResetFeedback = Error;
    _isFullyInMode = false;

    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 100 );

    // No change in output
    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    ASSERT_FALSE( _lastCommandResult.has_value() );

    // Even after the feedback wait time..
    MockSystemTick::Spin( DanfossVesselModeControlSTM::StableFeedbackDelay );
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    ASSERT_FALSE( _lastCommandResult.has_value() );

    // Now change the desired mode
    desiredMode = SeriesMode::DieselElectric;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 100 );


    // Expect to see the desired mode and mode command change immediately
    EXPECT_EQ( stm.DesiredMode(), SeriesMode::DieselElectric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::DieselElectric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );

    // But the feedback is still dysfunctional, so we won't see the command acknowledged
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    // Expect no change in the exposed state
    EXPECT_EQ( stm.DesiredMode(), SeriesMode::DieselElectric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::DieselElectric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    EXPECT_FALSE( _lastCommandResult.has_value() );

    // Wait for some time - should keep trying
    for ( uint32_t seconds = 0; seconds < Convert::ToInteger<uint32_t>( MockParameters::ElectricalSystemModeCommandAcknowledgeWaitTimeParam ); seconds++ )
    {
        stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
        MockSystemTick::Spin( 1000 );

        EXPECT_EQ( stm.DesiredMode(), SeriesMode::DieselElectric );
        EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::DieselElectric );
        EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
        EXPECT_FALSE( _lastCommandResult.has_value() );
    }

    // Now expect to be notified of a failure, and the command should be set back to Electric
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    EXPECT_EQ( stm.DesiredMode(), SeriesMode::DieselElectric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    ASSERT_TRUE( _lastCommandResult.has_value() );
    EXPECT_EQ( _lastCommandResult.value(), DanfossVesselModeControlSTM::CommandResult::ModeCommandNotAccepted );
    _lastCommandResult.reset();

    // Restore the feedback
    feedback.CurrentVesselMode = SeriesMode::Electric;
    feedback.VesselModeFeedback = SeriesMode::Electric;
    feedback.ModeResetFeedback = ModeResetCommand::NoAction;
    resetIsAvailable = true;

    // Should expect a retry, once the stand-off time has expired
    for ( uint32_t tick = 0; tick < DanfossVesselModeControlSTM::CommandStandOffTime; tick += 1000 )
    {
        stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
        MockSystemTick::Spin( 1000 );

        EXPECT_EQ( stm.DesiredMode(), SeriesMode::DieselElectric );
        EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
        EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
        EXPECT_FALSE( _lastCommandResult.has_value() );
    }

    // Now expect a retry
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 1000 );

    EXPECT_EQ( stm.DesiredMode(), SeriesMode::DieselElectric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::DieselElectric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    EXPECT_FALSE( _lastCommandResult.has_value() );

    // Acknowledge the command
    feedback.ModeChangeNotCompleted = true;
    feedback.VesselModeFeedback = SeriesMode::DieselElectric;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 1000 );

    EXPECT_EQ( stm.DesiredMode(), SeriesMode::DieselElectric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::DieselElectric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );

    // Transition succeeds
    feedback.ModeChangeNotCompleted = false;
    _isFullyInMode = true;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    EXPECT_EQ( stm.DesiredMode(), SeriesMode::DieselElectric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::DieselElectric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
}

TEST_F( TestDanfossVesselModeControlSTM, TestECSOfflineWhileTransitioning )
{
    DanfossVesselModeControlSTM stm( _resultHandler, _fullyInModeFunctor );

    ECSFeedback feedback =
    {
        // Current Vessel Mode
        Discretionary<SeriesMode>{ SeriesMode::Off },
        // Vessel Mode Feedback
        Discretionary<SeriesMode>{ SeriesMode::Off },
        // Mode Reset Feedback
        Discretionary<ModeResetCommand>{ ModeResetCommand::NoAction },
        // Mode Change Not Completed
        false,
        // Mode Change Timeout
        false
    };

    ModeStatusFlags allowedModes( ModeStatusFlagID::Electric );
    bool resetIsAvailable = false;
    bool ecsCommandingIsAllowed = true;
    bool ecsIsOnline = true;
    _isFullyInMode = false;
    SeriesMode desiredMode = SeriesMode::Electric;

    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    // Wait for the start-up delay
    MockSystemTick::Spin( DanfossVesselModeControlSTM::StableFeedbackDelay );
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    // Set ECS to Offline
    ecsIsOnline = false;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    // We should have cancelled the operation immediately
    EXPECT_TRUE( _lastCommandResult.has_value() );
    EXPECT_EQ( _lastCommandResult.value(), DanfossVesselModeControlSTM::CommandResult::ModeCommandCancelled );

    // Go back online
    ecsIsOnline = true;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    // Should still be commanding Off while waiting for feedback
    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Off );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );

    // Wait for feedback to synchronise
    MockSystemTick::Spin( 5000 );
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Electric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Electric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );

    // Check that command succeeded
    feedback.CurrentVesselMode = SeriesMode::Electric;
    feedback.VesselModeFeedback = SeriesMode::Electric;
    _isFullyInMode = true;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    ASSERT_TRUE( _lastCommandResult.has_value() );
    EXPECT_EQ( _lastCommandResult.value(), DanfossVesselModeControlSTM::CommandResult::ModeCommandSucceeded );
}


// Start/Stop Operations only demand the relevant mode until Concluded.
// If a Start Operation fails, the desired mode is returned to Off.
//
// Test a transition of this type that fails due to the Commanding timing out.
// Because Danfoss accepted the command, but stayed Off, the desired mode will match the
// actual vessel mode, so the STM should be FullyInMode. We need to be careful in this state
// that we don't hold on to the prior Vessel Mode Command.
TEST_F( TestDanfossVesselModeControlSTM, TestGensetStartFailCommandingTimeout )
{
    DanfossVesselModeControlSTM stm( _resultHandler, _fullyInModeFunctor );

    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Off );
    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Off );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    EXPECT_FALSE( _lastCommandResult.has_value() );

    ECSFeedback feedback =
    {
        // Current Vessel Mode
        Discretionary<SeriesMode>{ SeriesMode::Off },
        // Vessel Mode Feedback
        Discretionary<SeriesMode>{ SeriesMode::Off },
        // Mode Reset Feedback
        Discretionary<ModeResetCommand>{ ModeResetCommand::NoAction },
        // Mode Change Not Completed
        false,
        // Mode Change Timeout
        false
    };

    ModeStatusFlags allowedModes( { ModeStatusFlagID::Off, ModeStatusFlagID::DieselElectric } );
    bool resetIsAvailable = false;
    bool ecsCommandingIsAllowed = true;
    bool ecsIsOnline = true;
    SeriesMode desiredMode = SeriesMode::Off;
    _isFullyInMode = true;

    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    // Wait for the start-up delay
    MockSystemTick::Spin( DanfossVesselModeControlSTM::StableFeedbackDelay );
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    // Now set the demand
    desiredMode = SeriesMode::DieselElectric;
    _isFullyInMode = false;

    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    // Expect to see the desired mode and mode command change immediately
    EXPECT_EQ( stm.DesiredMode(), desiredMode );
    EXPECT_EQ( stm.VesselModeCommand(), desiredMode );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );

    // Acknowledge the command
    feedback.VesselModeFeedback = SeriesMode::DieselElectric;
    feedback.ModeChangeNotCompleted = true;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    // Expect no change in the exposed state
    EXPECT_EQ( stm.DesiredMode(), SeriesMode::DieselElectric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::DieselElectric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    EXPECT_FALSE( _lastCommandResult.has_value() );

    // Wait for the AVX Command Allowed Timeout (shorter than Command Completion Timeout)
    for ( uint32_t seconds = 0; seconds < Convert::ToInteger<uint32_t>( MockParameters::ElectricalSystemModeCommandAllowedTimeoutParam ); seconds++ )
    {
        stm.Update( feedback, desiredMode,
                    allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
        MockSystemTick::Spin( 1000 );

        EXPECT_EQ( stm.DesiredMode(), SeriesMode::DieselElectric );
        EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::DieselElectric );
        EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
        EXPECT_FALSE( _lastCommandResult.has_value() );
    }
    // It's the job of the *caller* to handle this timeout, so we need to simulate it here:
    ecsCommandingIsAllowed = false;
    // We need Danfoss to report a timeout for anything to actually happen though:
    feedback.ModeChangeTimeout = true;
    // Now expect a timeout
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );

    // Mode Command should remain at DieselElectric as we may have partially entered the
    // mode, and our next step should be reset - once the stand-off time has expired
    EXPECT_EQ( stm.DesiredMode(), SeriesMode::DieselElectric );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::DieselElectric );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    ASSERT_TRUE( _lastCommandResult.has_value() );
    EXPECT_EQ( _lastCommandResult.value(), DanfossVesselModeControlSTM::CommandResult::ModeCommandTimedOut );
    _lastCommandResult.reset();

    // However, because this was a failed Start Operation, the desired mode is now Off,
    // and because it has changed, ECS Commanding is now allowed again.
    desiredMode = SeriesMode::Off;
    _isFullyInMode = true;
    ecsCommandingIsAllowed = stm.DesiredMode() != desiredMode;

    // Because the desired mode changed, the stand-off doesn't apply.
    // Expect the STM to go back to commanding Off (not a reset as we are in the desired mode already).
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 1000 );

    feedback.VesselModeFeedback = SeriesMode::Off;
    feedback.ModeChangeNotCompleted = false;
    stm.Update( feedback, desiredMode,
                allowedModes, resetIsAvailable, ecsCommandingIsAllowed, ecsIsOnline );
    MockSystemTick::Spin( 1000 );

    EXPECT_EQ( stm.DesiredMode(), SeriesMode::Off );
    EXPECT_EQ( stm.VesselModeCommand(), SeriesMode::Off );
    EXPECT_EQ( stm.ModeResetCommand(), ModeResetCommand::NoAction );
    ASSERT_TRUE( _lastCommandResult.has_value() );
    EXPECT_EQ( _lastCommandResult.value(), DanfossVesselModeControlSTM::CommandResult::ModeCommandSucceeded );
    _lastCommandResult.reset();
}