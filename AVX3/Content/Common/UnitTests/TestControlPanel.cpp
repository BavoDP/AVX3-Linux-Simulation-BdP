/// Test the ControlPanel class
/// PENDING: limited tests on gearbox control at this stage - 08/JUN/2021
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"

#include "ControlPanel.h"

#include "HJTypes/Types.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

class TestControlPanel : public testing::Test
{
public:
    void SetUp() override
    {

    }

protected:


};
HJ_CONTAINS_DEATH( TestControlPanel );

TEST_F( TestControlPanel, TestControlPanelReverseDemand )
{
    // When1: Create a Control Panel
    // Then1: Check initial Reverse Demand is None
    // When2: Handle short and long button presses on reverse increment
    // Then2: Check increment demand generated for each press event
    // When3: Handle short and long button presses on reverse decrement
    // Then3: Check decrement demand generated for each press event

    // 1
    ControlPanel controlPanel;
    ASSERT_EQ( controlPanel.ReverseDemand(), IncDec::None );

    // 2
    ASSERT_TRUE( controlPanel.HandleReverseButtonEvent( ButtonEvent::ShortPress, ButtonEvent::None ) );
    ASSERT_EQ( controlPanel.ReverseDemand(), IncDec::Increment );
    controlPanel.RegisterDemandsSent();
    controlPanel.RegisterDemandsSent();
    ASSERT_TRUE( controlPanel.HandleReverseButtonEvent( ButtonEvent::LongPress, ButtonEvent::None ) );
    ASSERT_EQ( controlPanel.ReverseDemand(), IncDec::Increment );
    controlPanel.RegisterDemandsSent();
    controlPanel.RegisterDemandsSent();

    // 3
    ASSERT_TRUE( controlPanel.HandleReverseButtonEvent( ButtonEvent::None, ButtonEvent::ShortPress ) );
    ASSERT_EQ( controlPanel.ReverseDemand(), IncDec::Decrement );
    controlPanel.RegisterDemandsSent();
    controlPanel.RegisterDemandsSent();
    ASSERT_TRUE( controlPanel.HandleReverseButtonEvent( ButtonEvent::None, ButtonEvent::LongPress ) );
    ASSERT_EQ( controlPanel.ReverseDemand(), IncDec::Decrement );
    controlPanel.RegisterDemandsSent();
    controlPanel.RegisterDemandsSent();
}

TEST_F( TestControlPanel, TestControlPanelSteeringDemand )
{
    // When1: Create a Control Panel and let it handle short and long button presses on Steering increment
    // Then1: Check increment demand generated for each press event
    // When2: Handle short and long button presses on Steering decrement
    // Then2: Check decrement demand generated for each press event

    // 1
    ControlPanel controlPanel;
    ASSERT_TRUE( controlPanel.HandleSteeringButtonEvent( ButtonEvent::ShortPress, ButtonEvent::None ) );
    ASSERT_EQ( controlPanel.SteeringDemand(), IncDec::Increment );
    controlPanel.RegisterDemandsSent();
    controlPanel.RegisterDemandsSent();
    ASSERT_TRUE( controlPanel.HandleSteeringButtonEvent( ButtonEvent::LongPress, ButtonEvent::None ) );
    ASSERT_EQ( controlPanel.SteeringDemand(), IncDec::Increment );
    controlPanel.RegisterDemandsSent();
    controlPanel.RegisterDemandsSent();

    // 2
    ASSERT_TRUE( controlPanel.HandleSteeringButtonEvent( ButtonEvent::None, ButtonEvent::ShortPress ) );
    ASSERT_EQ( controlPanel.SteeringDemand(), IncDec::Decrement );
    controlPanel.RegisterDemandsSent();
    controlPanel.RegisterDemandsSent();
    ASSERT_TRUE( controlPanel.HandleSteeringButtonEvent( ButtonEvent::None, ButtonEvent::LongPress ) );
    ASSERT_EQ( controlPanel.SteeringDemand(), IncDec::Decrement );
    controlPanel.RegisterDemandsSent();
    controlPanel.RegisterDemandsSent();
}

TEST_F( TestControlPanel, TestControlPanelThrottleDemand )
{
    // When1: Create a Control Panel and let it handle short and long button presses on Throttle increment
    // Then1: Check increment demand generated for each press event
    // When2: Handle short and long button presses on Throttle decrement
    // Then2: Check decrement demand generated for each press event

    // 1 - Short Press
    ControlPanel controlPanel;
    ASSERT_TRUE( controlPanel.HandleRPMButtonEvent( ButtonEvent::None, ButtonState::IsPressed, ButtonEvent::None, ButtonState::IsUp ) );
    ASSERT_EQ( controlPanel.ThrottleDemand(), IncDec::None );
    ASSERT_EQ( controlPanel.ThrottleIncrement(), Discrete::On );
    controlPanel.RegisterDemandsSent();
    controlPanel.RegisterDemandsSent();
    ASSERT_TRUE( controlPanel.HandleRPMButtonEvent( ButtonEvent::ShortPress, ButtonState::IsUp, ButtonEvent::None, ButtonState::IsUp ) );
    ASSERT_EQ( controlPanel.ThrottleDemand(), IncDec::Increment );
    ASSERT_EQ( controlPanel.ThrottleIncrement(), Discrete::Off );
    controlPanel.RegisterDemandsSent();
    controlPanel.RegisterDemandsSent();

    // 1 - Long Press
    ASSERT_TRUE( controlPanel.HandleRPMButtonEvent( ButtonEvent::None, ButtonState::IsHeld, ButtonEvent::None, ButtonState::IsUp ) );
    ASSERT_EQ( controlPanel.ThrottleDemand(), IncDec::None );
    ASSERT_EQ( controlPanel.ThrottleIncrement(), Discrete::On );
    controlPanel.RegisterDemandsSent();
    controlPanel.RegisterDemandsSent();
    ASSERT_TRUE( controlPanel.HandleRPMButtonEvent( ButtonEvent::LongPress, ButtonState::IsUp, ButtonEvent::None, ButtonState::IsUp ) );
    ASSERT_EQ( controlPanel.ThrottleDemand(), IncDec::Increment );
    ASSERT_EQ( controlPanel.ThrottleIncrement(), Discrete::Off );
    controlPanel.RegisterDemandsSent();
    controlPanel.RegisterDemandsSent();

    // 2 - Short Press
    ASSERT_TRUE( controlPanel.HandleRPMButtonEvent( ButtonEvent::None, ButtonState::IsUp, ButtonEvent::None, ButtonState::IsPressed ) );
    ASSERT_EQ( controlPanel.ThrottleDemand(), IncDec::None );
    ASSERT_EQ( controlPanel.ThrottleDecrement(), Discrete::On );
    controlPanel.RegisterDemandsSent();
    controlPanel.RegisterDemandsSent();
    ASSERT_TRUE( controlPanel.HandleRPMButtonEvent( ButtonEvent::None, ButtonState::IsUp, ButtonEvent::ShortPress, ButtonState::IsUp ) );
    ASSERT_EQ( controlPanel.ThrottleDemand(), IncDec::Decrement );
    ASSERT_EQ( controlPanel.ThrottleDecrement(), Discrete::Off );
    controlPanel.RegisterDemandsSent();
    controlPanel.RegisterDemandsSent();

    // 2 - Long Press
    ASSERT_TRUE( controlPanel.HandleRPMButtonEvent( ButtonEvent::None, ButtonState::IsUp, ButtonEvent::None, ButtonState::IsHeld ) );
    ASSERT_EQ( controlPanel.ThrottleDemand(), IncDec::None );
    ASSERT_EQ( controlPanel.ThrottleDecrement(), Discrete::On );
    controlPanel.RegisterDemandsSent();
    controlPanel.RegisterDemandsSent();
    ASSERT_TRUE( controlPanel.HandleRPMButtonEvent( ButtonEvent::None, ButtonState::IsUp, ButtonEvent::LongPress, ButtonState::IsUp ) );
    ASSERT_EQ( controlPanel.ThrottleDemand(), IncDec::Decrement );
    ASSERT_EQ( controlPanel.ThrottleDecrement(), Discrete::Off );
    controlPanel.RegisterDemandsSent();
    controlPanel.RegisterDemandsSent();
}

TEST_F( TestControlPanel, TestControlPanelPendingDemand )
{
    // When1: Create a default ControlPanel and let it handle a ShortPress on Reverse
    // Then1: ControlPanel should ask for demands to be sent immediately
    // When2: Send one demand from ControlPanel
    // Then2: ControlPanel should NOT ask for demands to be sent immediately
    // When3: Change propulsion line count to 2 and let it handle a ShortPress on Reverse
    // Then3: ControlPanel should ask for demands to be sent immediately
    // When4: Send one demand from ControlPanel
    // Then4: ControlPanel should STILL ask for demands to be sent immediately until the second demand is sent

    // 1
    ControlPanel controlPanel;
    ASSERT_EQ( controlPanel.ThrottleDemand(), IncDec::None );
    ASSERT_TRUE( controlPanel.HandleReverseButtonEvent( ButtonEvent::ShortPress, ButtonEvent::None ) );
    ASSERT_TRUE( controlPanel.DemandsShouldBeSentImmediately() );

    // 2
    controlPanel.RegisterDemandsSent();
    ASSERT_FALSE( controlPanel.DemandsShouldBeSentImmediately() );
    // Clear the rest
    controlPanel.RegisterDemandsSent();

    // 3
    controlPanel.SetPropulsionLineCount( 2 );
    ASSERT_TRUE( controlPanel.HandleReverseButtonEvent( ButtonEvent::ShortPress, ButtonEvent::None ) );
    ASSERT_TRUE( controlPanel.DemandsShouldBeSentImmediately() );

    // 4
    controlPanel.RegisterDemandsSent();
    ASSERT_TRUE( controlPanel.DemandsShouldBeSentImmediately() );
    controlPanel.RegisterDemandsSent();
    ASSERT_FALSE( controlPanel.DemandsShouldBeSentImmediately() );
}

TEST_F( TestControlPanel, TestControlGearboxDemand )
{
    // When1: Create a ControlPanel with gearbox demand control.
    //        Gearbox output and feedback are neutral.
    //        Gearbox button is available and we have a short press event.
    // Then1: Gearbox demand from Control Panel is Drive.

    // 1
    GearboxDemandSTM gearboxDemandSTM{};
    ControlPanel controlPanel( &gearboxDemandSTM );

    controlPanel.HandleShaftEngagementOutput( GearboxState::Neutral, PropulsionLineMode::Backup, PropulsionLineMode::Backup );
    controlPanel.HandleShaftEngagementFeedback( GearboxState::Neutral, false, true );

    controlPanel.SetGearboxButtonIsAvailable( true );
    controlPanel.HandleGearboxButtonEvent( ButtonEvent::ShortPress, false );
    ASSERT_EQ( controlPanel.GearboxDemand(), GearboxState::Drive );
}

HJ_DEATH_TEST_F( TestControlPanel, TestInvalidGearboxHandling )
{
    // WHEN1: Create a default ControlPanel ( no gearbox handling )
    // THEN1: DEBUG_ASSERT when gearbox related function is called.
    ControlPanel controlPanel;

    EXPECT_HJ_DEBUG_ASSERTS( controlPanel.SetShaftEngagementControlIsFitted( true ) );
    EXPECT_HJ_DEBUG_ASSERTS( controlPanel.SetBackflushIsAvailable( true ) );
    EXPECT_HJ_DEBUG_ASSERTS( controlPanel.SetGearboxButtonIsAvailable( true ) );
    EXPECT_HJ_DEBUG_ASSERTS( controlPanel.HandleShaftEngagementOutput( GearboxState::Drive, PropulsionLineMode::Backup, PropulsionLineMode::Backup ) );
    EXPECT_HJ_DEBUG_ASSERTS( controlPanel.HandleShaftEngagementFeedback( GearboxState::Drive, false, true ) );
    EXPECT_HJ_DEBUG_ASSERTS( controlPanel.HandleGearboxButtonEvent( ButtonEvent::ShortPress, false ) );
    EXPECT_HJ_DEBUG_ASSERTS( controlPanel.GearboxDemand() );
}