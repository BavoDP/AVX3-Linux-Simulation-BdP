/// Test the ElectricalSystemOperationController
///

// Includes
#include "gtest/gtest.h"

#include "ElectricalSystemOperationController.h"

using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Protocols;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace AVX3;

class TestElectricalSystemOperationController : public testing::Test
{

};

TEST_F( TestElectricalSystemOperationController, TestInitialState )
{
    ElectricalSystemOperationController controller;

    EXPECT_FALSE( controller.StartStopAvailability().Stop );
    EXPECT_FALSE( controller.StartStopAvailability().SwitchboardStart );
    EXPECT_FALSE( controller.StartStopAvailability().GensetStart );

    EXPECT_FALSE( controller.GensetWarmUpAvailability().Begin );
    EXPECT_FALSE( controller.GensetWarmUpAvailability().Cancel );

    EXPECT_FALSE( controller.DequeuePendingReset().has_value() );
    EXPECT_FALSE( controller.DequeuePendingStartStop( false, false, false ).has_value() );
    EXPECT_FALSE( controller.DequeuePendingGensetWarmUp().has_value() );

    EXPECT_FALSE( controller.StartIsPending() );

    EXPECT_FALSE( controller.StopIsInProgress() );
    EXPECT_FALSE( controller.SwitchboardStartIsInProgress() );
    EXPECT_FALSE( controller.GensetStartIsInProgress() );
}

// Stop Availability:
TEST_F( TestElectricalSystemOperationController, TestStopIsAvailableToCancelStart )
{
    ElectricalSystemOperationController controller;
    // Stop will be available if we are currently starting, *even if* the `stopIsAllowed` is false, and regardless of the StartStopStatus
    for ( const auto startStopStatus :
          {
              ElectricalSystemOperationController::StartStopStatus::Unknown,
              ElectricalSystemOperationController::StartStopStatus::Stopped,
              ElectricalSystemOperationController::StartStopStatus::Started,
              ElectricalSystemOperationController::StartStopStatus::Conflicted
          } )
    {
        controller.Update( ElectricalSystemOperationController::StartStop::SwitchboardStart, startStopStatus,
                           ElectricalSystemOperationController::StartAvailability::None, true, false, Discrete::NotFitted );
        EXPECT_TRUE( controller.StartStopAvailability().Stop );

        controller.Update( ElectricalSystemOperationController::StartStop::GensetStart, startStopStatus,
                       ElectricalSystemOperationController::StartAvailability::None, true, false, Discrete::NotFitted );
        EXPECT_TRUE( controller.StartStopAvailability().Stop );

        controller.Update( ElectricalSystemOperationController::StartStop::SwitchboardStart, startStopStatus,
                       ElectricalSystemOperationController::StartAvailability::None, false, false, Discrete::NotFitted );
        EXPECT_TRUE( controller.StartStopAvailability().Stop );

        controller.Update( ElectricalSystemOperationController::StartStop::GensetStart, startStopStatus,
                       ElectricalSystemOperationController::StartAvailability::None, false, false, Discrete::NotFitted );
        EXPECT_TRUE( controller.StartStopAvailability().Stop );
    }
}

TEST_F( TestElectricalSystemOperationController, TestStopIsAvailableWhenStarted )
{
    ElectricalSystemOperationController controller;
    // If we're not currently Starting, Stop should only be available if we are started and allowed to stop,
    // regardless of Switchboard/Genset Start availability:
    for ( const auto startAvailability :
          {
              ElectricalSystemOperationController::StartAvailability::None,
              ElectricalSystemOperationController::StartAvailability::Switchboard,
              ElectricalSystemOperationController::StartAvailability::Genset,
              ElectricalSystemOperationController::StartAvailability::Both
          } )
    {
        controller.Update( {}, ElectricalSystemOperationController::StartStopStatus::Started, startAvailability, true, false, Discrete::NotFitted );
        EXPECT_TRUE( controller.StartStopAvailability().Stop );
        controller.Update( {}, ElectricalSystemOperationController::StartStopStatus::Conflicted, startAvailability, true, false, Discrete::NotFitted );
        EXPECT_TRUE( controller.StartStopAvailability().Stop );
    }
}

TEST_F( TestElectricalSystemOperationController, TestStopIsUnavailableWhenStartedButNotAllowedToStop )
{
    ElectricalSystemOperationController controller;
    // If we're not currently Starting, Stop should only be available if we are allowed to stop,
    // regardless of Switchboard/Genset Start availability:
    for ( const auto startAvailability :
          {
              ElectricalSystemOperationController::StartAvailability::None,
              ElectricalSystemOperationController::StartAvailability::Switchboard,
              ElectricalSystemOperationController::StartAvailability::Genset,
              ElectricalSystemOperationController::StartAvailability::Both
          } )
    {
        controller.Update( {}, ElectricalSystemOperationController::StartStopStatus::Started, startAvailability, false, false, Discrete::NotFitted );
        EXPECT_FALSE( controller.StartStopAvailability().Stop );
        controller.Update( {}, ElectricalSystemOperationController::StartStopStatus::Conflicted, startAvailability, false, false, Discrete::NotFitted );
        EXPECT_FALSE( controller.StartStopAvailability().Stop );
    }
}

TEST_F( TestElectricalSystemOperationController, TestStopUnavailableWhenNotStarted )
{
    ElectricalSystemOperationController controller;
    // When we're not started, there's nothing to Stop, regardless of Switchboard/Genset Start availability:
    for ( const auto startAvailability :
          {
              ElectricalSystemOperationController::StartAvailability::None,
              ElectricalSystemOperationController::StartAvailability::Switchboard,
              ElectricalSystemOperationController::StartAvailability::Genset,
              ElectricalSystemOperationController::StartAvailability::Both
          } )
    {

        controller.Update( {}, ElectricalSystemOperationController::StartStopStatus::Stopped, startAvailability, true, false, Discrete::NotFitted );
        EXPECT_FALSE( controller.StartStopAvailability().Stop );

        controller.Update( {}, ElectricalSystemOperationController::StartStopStatus::Unknown, startAvailability, true, false, Discrete::NotFitted );
        EXPECT_FALSE( controller.StartStopAvailability().Stop );
    }
}

// Start Availability:
// Switchboard/Genset Start is available if and only if three conditions are all met:
// 1) The relevant StartAvailability flag must be set
// 2) We are currently Stopped
// 3) A Start is not already in progress or pending
TEST_F( TestElectricalSystemOperationController, TestStartAvailability )
{
    ElectricalSystemOperationController controller;

    // Regardless of whether we are Stopped or Conflicted:
    for ( const auto startStopStatus :
        {
            ElectricalSystemOperationController::StartStopStatus::Stopped,
            ElectricalSystemOperationController::StartStopStatus::Conflicted
        } )
    {
        // None:
        controller.Update( {}, startStopStatus,
                       ElectricalSystemOperationController::StartAvailability::None, false, false, Discrete::NotFitted );
        EXPECT_FALSE( controller.StartStopAvailability().SwitchboardStart );
        EXPECT_FALSE( controller.StartStopAvailability().GensetStart );

        // Switchboard:
        controller.Update( {}, startStopStatus,
                       ElectricalSystemOperationController::StartAvailability::Switchboard, false, false, Discrete::NotFitted );
        EXPECT_TRUE( controller.StartStopAvailability().SwitchboardStart );
        EXPECT_FALSE( controller.StartStopAvailability().GensetStart );

        // Genset:
        controller.Update( {}, startStopStatus,
                       ElectricalSystemOperationController::StartAvailability::Genset, false, false, Discrete::NotFitted );
        EXPECT_FALSE( controller.StartStopAvailability().SwitchboardStart );
        EXPECT_TRUE( controller.StartStopAvailability().GensetStart );

        // Both:
        controller.Update( {}, startStopStatus,
                       ElectricalSystemOperationController::StartAvailability::Both, false, false, Discrete::NotFitted );
        EXPECT_TRUE( controller.StartStopAvailability().SwitchboardStart );
        EXPECT_TRUE( controller.StartStopAvailability().GensetStart );
    }
}

TEST_F( TestElectricalSystemOperationController, TestStartUnavailableWhenNotStopped )
{
    ElectricalSystemOperationController controller;
    // Regardless of Start Availability:
    for ( const auto startAvailability :
        {
            ElectricalSystemOperationController::StartAvailability::None,
            ElectricalSystemOperationController::StartAvailability::Switchboard,
            ElectricalSystemOperationController::StartAvailability::Genset,
            ElectricalSystemOperationController::StartAvailability::Both
        } )
    {
        // If we aren't stopped:
        controller.Update( {}, ElectricalSystemOperationController::StartStopStatus::Started,
                       startAvailability, false, false, Discrete::NotFitted );
        EXPECT_FALSE( controller.StartStopAvailability().SwitchboardStart );
        EXPECT_FALSE( controller.StartStopAvailability().GensetStart );

        controller.Update( {}, ElectricalSystemOperationController::StartStopStatus::Unknown,
                       startAvailability, false, false, Discrete::NotFitted );
        EXPECT_FALSE( controller.StartStopAvailability().SwitchboardStart );
        EXPECT_FALSE( controller.StartStopAvailability().GensetStart );
    }
}

TEST_F( TestElectricalSystemOperationController, TestStartUnavailableWhenAlreadyStarting )
{
    ElectricalSystemOperationController controller;
    // Regardless of Start Availability:
    for ( const auto startAvailability :
        {
            ElectricalSystemOperationController::StartAvailability::None,
            ElectricalSystemOperationController::StartAvailability::Switchboard,
            ElectricalSystemOperationController::StartAvailability::Genset,
            ElectricalSystemOperationController::StartAvailability::Both
        } )
    {
        // If we are already starting:
        controller.Update( ElectricalSystemOperationController::StartStop::SwitchboardStart,
                       ElectricalSystemOperationController::StartStopStatus::Stopped,
                       startAvailability, false, false, Discrete::NotFitted );
        EXPECT_FALSE( controller.StartStopAvailability().SwitchboardStart );
        EXPECT_FALSE( controller.StartStopAvailability().GensetStart );

        controller.Update( ElectricalSystemOperationController::StartStop::GensetStart,
                       ElectricalSystemOperationController::StartStopStatus::Stopped,
                       startAvailability, false, false, Discrete::NotFitted );
        EXPECT_FALSE( controller.StartStopAvailability().SwitchboardStart );
        EXPECT_FALSE( controller.StartStopAvailability().GensetStart );
    }
}

/// Begin is Available when Started and in a mode where the Genset isn't already running.
/// Cancel is Available when a Genset Warm-Up is currently in progress.
///
TEST_F( TestElectricalSystemOperationController, TestGensetWarmUpAvailability )
{
    ElectricalSystemOperationController controller;
    // Regardless of Start/Stop Availability
    const auto startStopAvailability = ElectricalSystemOperationController::StartAvailability::None;
    // If we are Started or Conflicted:
    for ( const auto startStopStatus :
          {
              ElectricalSystemOperationController::StartStopStatus::Started,
              ElectricalSystemOperationController::StartStopStatus::Conflicted
          } )
    {
        // Warm-Up not in progress:
        controller.Update( {}, startStopStatus, startStopAvailability, false, true, Discrete::Off );
        EXPECT_TRUE( controller.GensetWarmUpAvailability().Begin );
        EXPECT_FALSE( controller.GensetWarmUpAvailability().Cancel );

        // Warm-Up in progress:
        controller.Update( {}, startStopStatus, startStopAvailability, false, true, Discrete::On );
        EXPECT_FALSE( controller.GensetWarmUpAvailability().Begin );
        EXPECT_TRUE( controller.GensetWarmUpAvailability().Cancel );
    }
    // Otherwise:
    for ( const auto startStopStatus :
          {
              ElectricalSystemOperationController::StartStopStatus::Stopped,
              ElectricalSystemOperationController::StartStopStatus::Unknown
          } )
    {
        // Warm-Up not in progress:
        controller.Update( {}, startStopStatus, startStopAvailability, false, true, Discrete::Off );
        EXPECT_FALSE( controller.GensetWarmUpAvailability().Begin );
        EXPECT_FALSE( controller.GensetWarmUpAvailability().Cancel );

        // Warm-Up in progress (despite being not Started, should never happen in reality but if it does there's no harm in being able to cancel it):
        controller.Update( {}, startStopStatus, startStopAvailability, false, true, Discrete::On );
        EXPECT_FALSE( controller.GensetWarmUpAvailability().Begin );
        EXPECT_TRUE( controller.GensetWarmUpAvailability().Cancel );
    }

    // If Genset Warm-Up is not allowed, then we won't be allowed to begin even if the criteria are otherwise met:
    for ( const auto startStopStatus :
          {
              ElectricalSystemOperationController::StartStopStatus::Started,
              ElectricalSystemOperationController::StartStopStatus::Conflicted
          } )
    {
        // Genset Not Running:
        controller.Update( {}, startStopStatus, startStopAvailability, false, false, Discrete::Off );
        EXPECT_FALSE( controller.GensetWarmUpAvailability().Begin );
        EXPECT_FALSE( controller.GensetWarmUpAvailability().Cancel );

        // Warm-Up in progress (cancel is still available):
        controller.Update( {}, startStopStatus, startStopAvailability, false, false, Discrete::On );
        EXPECT_FALSE( controller.GensetWarmUpAvailability().Begin );
        EXPECT_TRUE( controller.GensetWarmUpAvailability().Cancel );
    }
}

TEST_F( TestElectricalSystemOperationController, TestFailEnqueueUnavailableStop )
{
    ElectricalSystemOperationController controller;
    // If we don't update, all Operations will be unavailable
    ASSERT_FALSE( controller.StartStopAvailability().Stop );

    const auto startStop = ElectricalSystemOperationController::StartStop::Stop;
    controller.EnqueuePendingStartStop( startStop );
    EXPECT_FALSE( controller.DequeuePendingStartStop( false, false, false ).has_value() );
}

TEST_F( TestElectricalSystemOperationController, TestFailEnqueueUnavailableSwitchboardStart )
{
    ElectricalSystemOperationController controller;
    // If we don't update, all Operations will be unavailable
    ASSERT_FALSE( controller.StartStopAvailability().SwitchboardStart );

    const auto startStop = ElectricalSystemOperationController::StartStop::SwitchboardStart;
    controller.EnqueuePendingStartStop( startStop );
    EXPECT_FALSE( controller.DequeuePendingStartStop( false, false, false ).has_value() );
}

TEST_F( TestElectricalSystemOperationController, TestFailEnqueueUnavailableGensetStart )
{
    ElectricalSystemOperationController controller;
    // If we don't update, all Operations will be unavailable
    ASSERT_FALSE( controller.StartStopAvailability().GensetStart );

    const auto startStop = ElectricalSystemOperationController::StartStop::GensetStart;
    controller.EnqueuePendingStartStop( startStop );
    EXPECT_FALSE( controller.DequeuePendingStartStop( false, false, false ).has_value() );
}

TEST_F( TestElectricalSystemOperationController, TestFailEnqueueUnavailableBeginGensetWarmUp )
{
    ElectricalSystemOperationController controller;
    // If we don't update, all Operations will be unavailable
    ASSERT_FALSE( controller.GensetWarmUpAvailability().Begin );

    controller.EnqueuePendingGensetWarmUp( true );
    EXPECT_FALSE( controller.DequeuePendingGensetWarmUp().has_value() );
}

TEST_F( TestElectricalSystemOperationController, TestFailEnqueueUnavailableCancelGensetWarmUp )
{
    ElectricalSystemOperationController controller;
    // If we don't update, all Operations will be unavailable
    ASSERT_FALSE( controller.GensetWarmUpAvailability().Cancel );

    controller.EnqueuePendingGensetWarmUp( false );
    EXPECT_FALSE( controller.DequeuePendingGensetWarmUp().has_value() );
}

// Enqueue/Dequeue:
TEST_F( TestElectricalSystemOperationController, TestEnqueueDequeueReset )
{
    ElectricalSystemOperationController controller;
    const ElectricalSystemOperationController::Reset reset{ ElectricalSystemComponent::ElectricalControlSystem, ElectricalSystemScope::Starboard };

    controller.EnqueuePendingReset( reset );
    const auto actual = controller.DequeuePendingReset();
    ASSERT_TRUE( actual.has_value() );
    EXPECT_EQ( reset, actual.value() );
    // Only one queued Reset is currently supported. If more are supported, we could test that too.

    EXPECT_FALSE( controller.DequeuePendingReset().has_value() );
}

TEST_F( TestElectricalSystemOperationController, TestEnqueueDequeueStop )
{
    ElectricalSystemOperationController controller;

    // To make Stop available, we need to Update first:
    controller.Update( {}, ElectricalSystemOperationController::StartStopStatus::Started,
                   ElectricalSystemOperationController::StartAvailability::None, true, false, Discrete::NotFitted );
    ASSERT_TRUE( controller.StartStopAvailability().Stop );

    const auto startStop = ElectricalSystemOperationController::StartStop::Stop;
    controller.EnqueuePendingStartStop( startStop );
    const auto actual = controller.DequeuePendingStartStop( false, false, false );
    ASSERT_TRUE( actual.has_value() );
    EXPECT_EQ( startStop, actual.value() );

    EXPECT_FALSE( controller.DequeuePendingStartStop( false, false, false ).has_value() );
}

TEST_F( TestElectricalSystemOperationController, TestEnqueueDequeueSwitchboardStart )
{
    ElectricalSystemOperationController controller;

    // To make SwitchboardStart available, we need to Update first:
    controller.Update( {}, ElectricalSystemOperationController::StartStopStatus::Stopped,
                   ElectricalSystemOperationController::StartAvailability::Switchboard, false, false, Discrete::NotFitted );
    ASSERT_TRUE( controller.StartStopAvailability().SwitchboardStart );

    const auto startStop = ElectricalSystemOperationController::StartStop::SwitchboardStart;
    controller.EnqueuePendingStartStop( startStop );
    const auto actual = controller.DequeuePendingStartStop( false, false, false );
    ASSERT_TRUE( actual.has_value() );
    EXPECT_EQ( startStop, actual.value() );

    EXPECT_FALSE( controller.DequeuePendingStartStop( false, false, false ).has_value() );
}

TEST_F( TestElectricalSystemOperationController, TestEnqueueDequeueGensetStart )
{
    ElectricalSystemOperationController controller;

    // To make GensetStart available, we need to Update first:
    controller.Update( {}, ElectricalSystemOperationController::StartStopStatus::Stopped,
                   ElectricalSystemOperationController::StartAvailability::Genset, false, false, Discrete::NotFitted );
    ASSERT_TRUE( controller.StartStopAvailability().GensetStart );

    const auto startStop = ElectricalSystemOperationController::StartStop::GensetStart;
    controller.EnqueuePendingStartStop( startStop );
    const auto actual = controller.DequeuePendingStartStop( false, false, false );
    ASSERT_TRUE( actual.has_value() );
    EXPECT_EQ( startStop, actual.value() );

    EXPECT_FALSE( controller.DequeuePendingStartStop( false, false, false ).has_value() );
}

// More detailed testing on the NextElectricalSystemOperation function,
// which handles the interactions between multiple ElectricalSystemOperationControllers.
class TestNextElectricalSystemOperation : public testing::Test
{

};

TEST_F( TestNextElectricalSystemOperation, TestEmpty )
{
    ElectricalSystemOperationControllerMap controllers;
    // Deliberately left empty
    const auto actual = NextElectricalSystemOperation( controllers );
    EXPECT_FALSE( actual.has_value() );
}

TEST_F( TestNextElectricalSystemOperation, TestSingleSystemEnqueueResetAndGensetStart )
{
    ElectricalSystemOperationControllerMap controllers;
    controllers.Insert( { ElectricalSystemScope::Vessel, {} } );

    const ElectricalSystemOperationController::Reset reset
    {
        ElectricalSystemComponent::ElectricalControlSystem,
        ElectricalSystemScope::Vessel
    };

    {
        auto& controller = *controllers.At( ElectricalSystemScope::Vessel );
        controller.Update( {}, ElectricalSystemOperationController::StartStopStatus::Stopped,
                           ElectricalSystemOperationController::StartAvailability::Genset, false, false, Discrete::NotFitted );
        ASSERT_TRUE( controller.StartStopAvailability().GensetStart );
        controller.EnqueuePendingReset( reset );
        const auto startStop = ElectricalSystemOperationController::StartStop::GensetStart;
        controller.EnqueuePendingStartStop( startStop );
    }

    // Reset will take priority:
    {
        const auto actual = NextElectricalSystemOperation( controllers );
        ASSERT_TRUE( actual.has_value() );
        const HamJet::Protocols::AVX3Protocol::ElectricalSystemOperation expected
        {
            AVX3Types::ElectricalSystemOperation::Reset,
            reset.Component,
            ElectricalSystemScope::Vessel,
            reset.Instance,
            reset.SystemInstance,
            reset.SubSystemInstance
        };
        EXPECT_EQ( expected, actual.value() );
    }

    // Then the Genset Start:
    {
        const auto actual = NextElectricalSystemOperation( controllers );
        ASSERT_TRUE( actual.has_value() );
        const HamJet::Protocols::AVX3Protocol::ElectricalSystemOperation expected
        {
            AVX3Types::ElectricalSystemOperation::GensetStart,
            HJTypes::ElectricalSystemComponent::ElectricalSystem,
            ElectricalSystemScope::Vessel,
            HJTypes::InstanceLonger::None,
            HJTypes::SystemInstance::None,
            HJTypes::SubSystemInstance::None
        };
        EXPECT_EQ( expected, actual.value() );
    }

    // Then, nothing
    {
        const auto actual = NextElectricalSystemOperation( controllers );
        EXPECT_FALSE( actual.has_value() );
    }

}

TEST_F( TestNextElectricalSystemOperation, TestDualSystemSequentialStarts )
{
    ElectricalSystemOperationControllerMap controllers;
    controllers.Insert( { ElectricalSystemScope::Port, {} } );
    controllers.Insert( { ElectricalSystemScope::Starboard, {} } );

    for ( const auto scope : { ElectricalSystemScope::Port, ElectricalSystemScope::Starboard } )
    {
        auto& controller = *controllers.At( scope );
        controller.Update(
            {},
            ElectricalSystemOperationController::StartStopStatus::Stopped,
            ElectricalSystemOperationController::StartAvailability::Genset,
            false, false, Discrete::NotFitted );
        ASSERT_TRUE( controller.StartStopAvailability().GensetStart );
        const auto startStop = ElectricalSystemOperationController::StartStop::GensetStart;
        controller.EnqueuePendingStartStop( startStop );
    }

    // Port Genset Start:
    {
        const auto actual = NextElectricalSystemOperation( controllers );
        ASSERT_TRUE( actual.has_value() );
        const HamJet::Protocols::AVX3Protocol::ElectricalSystemOperation expected
        {
            AVX3Types::ElectricalSystemOperation::GensetStart,
            HJTypes::ElectricalSystemComponent::ElectricalSystem,
            ElectricalSystemScope::Port,
            HJTypes::InstanceLonger::None,
            HJTypes::SystemInstance::None,
            HJTypes::SubSystemInstance::None
        };
        EXPECT_EQ( expected, actual.value() );
    }

    // Starboard Genset Start is now blocked:
    {
        const auto actual = NextElectricalSystemOperation( controllers );
        EXPECT_FALSE( actual.has_value() );
    }

    // Still blocked when Port is starting:
    {
        auto& controller = *controllers.At( ElectricalSystemScope::Port );
        controller.Update(
            ElectricalSystemOperationController::StartStop::GensetStart,
            ElectricalSystemOperationController::StartStopStatus::Stopped,
            ElectricalSystemOperationController::StartAvailability::Genset,
            false, false, Discrete::NotFitted );

        const auto actual = NextElectricalSystemOperation( controllers );
        EXPECT_FALSE( actual.has_value() );
    }

    // Once it's done, unblocked:
    {
        auto& controller = *controllers.At( ElectricalSystemScope::Port );
        controller.Update(
            {},
            ElectricalSystemOperationController::StartStopStatus::Stopped,
            ElectricalSystemOperationController::StartAvailability::Genset,
            false, false, Discrete::NotFitted );

        const auto actual = NextElectricalSystemOperation( controllers );
        ASSERT_TRUE( actual.has_value() );
        const HamJet::Protocols::AVX3Protocol::ElectricalSystemOperation expected
        {
            AVX3Types::ElectricalSystemOperation::GensetStart,
            HJTypes::ElectricalSystemComponent::ElectricalSystem,
            ElectricalSystemScope::Starboard,
            HJTypes::InstanceLonger::None,
            HJTypes::SystemInstance::None,
            HJTypes::SubSystemInstance::None
        };
        EXPECT_EQ( expected, actual.value() );
    }
}

TEST_F( TestNextElectricalSystemOperation, TestDualSystemCanCancelSwitchboardStartWithStop )
{
    // Because it's using a Switchboard Start on Starboard too, this tests both that a Stop can cancel,
    // and that any other Switchboard Start is blocked on both Start and Stop.
    ElectricalSystemOperationControllerMap controllers;
    controllers.Insert( { ElectricalSystemScope::Port, {} } );
    controllers.Insert( { ElectricalSystemScope::Starboard, {} } );

    for ( const auto scope : { ElectricalSystemScope::Port, ElectricalSystemScope::Starboard } )
    {
        auto& controller = *controllers.At( scope );
        controller.Update(
            {},
            ElectricalSystemOperationController::StartStopStatus::Stopped,
            ElectricalSystemOperationController::StartAvailability::Switchboard,
            false, false, Discrete::NotFitted );
        ASSERT_TRUE( controller.StartStopAvailability().SwitchboardStart );
        const auto startStop = ElectricalSystemOperationController::StartStop::SwitchboardStart;
        controller.EnqueuePendingStartStop( startStop );
    }

    // Port Genset Start:
    {
        const auto actual = NextElectricalSystemOperation( controllers );
        ASSERT_TRUE( actual.has_value() );
        const HamJet::Protocols::AVX3Protocol::ElectricalSystemOperation expected
        {
            AVX3Types::ElectricalSystemOperation::SwitchboardStart,
            HJTypes::ElectricalSystemComponent::ElectricalSystem,
            ElectricalSystemScope::Port,
            HJTypes::InstanceLonger::None,
            HJTypes::SystemInstance::None,
            HJTypes::SubSystemInstance::None
        };
        EXPECT_EQ( expected, actual.value() );
    }

    // Starboard Genset Start is now blocked:
    {
        const auto actual = NextElectricalSystemOperation( controllers );
        EXPECT_FALSE( actual.has_value() );
    }

    // Cancel Start with a Stop:
    {
        auto& controller = *controllers.At( ElectricalSystemScope::Port );
        controller.Update(
            ElectricalSystemOperationController::StartStop::SwitchboardStart,
            ElectricalSystemOperationController::StartStopStatus::Stopped,
            ElectricalSystemOperationController::StartAvailability::Switchboard,
            false, false, Discrete::NotFitted );

        controller.EnqueuePendingStartStop( ElectricalSystemOperationController::StartStop::Stop );

        const auto actual = NextElectricalSystemOperation( controllers );
        ASSERT_TRUE( actual.has_value() );
        const HamJet::Protocols::AVX3Protocol::ElectricalSystemOperation expected
        {
            AVX3Types::ElectricalSystemOperation::Stop,
            HJTypes::ElectricalSystemComponent::ElectricalSystem,
            ElectricalSystemScope::Port,
            HJTypes::InstanceLonger::None,
            HJTypes::SystemInstance::None,
            HJTypes::SubSystemInstance::None
        };
        EXPECT_EQ( expected, actual.value() );
    }

    // Start is still blocked as long as the Starboard is still Starting, even though we've sent a Stop:
    {
        auto& controller = *controllers.At( ElectricalSystemScope::Port );
        controller.Update(
            ElectricalSystemOperationController::StartStop::SwitchboardStart,
            ElectricalSystemOperationController::StartStopStatus::Stopped,
            ElectricalSystemOperationController::StartAvailability::Switchboard,
            false, false, Discrete::NotFitted );

        const auto actual = NextElectricalSystemOperation( controllers );
        EXPECT_FALSE( actual.has_value() );
    }

    // Even once it's begun Stopping, Switchboard Start on Port is still blocked:
    {
        auto& controller = *controllers.At( ElectricalSystemScope::Port );
        controller.Update(
            ElectricalSystemOperationController::StartStop::Stop,
            ElectricalSystemOperationController::StartStopStatus::Stopped,
            ElectricalSystemOperationController::StartAvailability::Switchboard,
            false, false, Discrete::NotFitted );

        const auto actual = NextElectricalSystemOperation( controllers );
        EXPECT_FALSE( actual.has_value() );
    }

    // Only once it's done, the pending Start can be sent:
    {
        auto& controller = *controllers.At( ElectricalSystemScope::Port );
        controller.Update(
            {},
            ElectricalSystemOperationController::StartStopStatus::Stopped,
            ElectricalSystemOperationController::StartAvailability::Switchboard,
            false, false, Discrete::NotFitted );

        const auto actual = NextElectricalSystemOperation( controllers );
        ASSERT_TRUE( actual.has_value() );
        const HamJet::Protocols::AVX3Protocol::ElectricalSystemOperation expected
        {
            AVX3Types::ElectricalSystemOperation::SwitchboardStart,
            HJTypes::ElectricalSystemComponent::ElectricalSystem,
            ElectricalSystemScope::Starboard,
            HJTypes::InstanceLonger::None,
            HJTypes::SystemInstance::None,
            HJTypes::SubSystemInstance::None
        };
        EXPECT_EQ( expected, actual.value() );
    }
}
