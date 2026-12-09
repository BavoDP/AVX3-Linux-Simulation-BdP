/// Test the Propulsion Control utility classes
///

// Includes
#include "gtest/gtest.h"
#include "ParallelHybridPowerModeSTM.h"
#include "Dummies/MockHybridOutputController.h"
#include "Dummies/MockPropulsionControlParameters.h"
#include "HamRTime/Dummies/Timing/MockSystemTick.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::RTE::Timing;
using namespace AVX3;

class TestParallelHybridPowerModeSTM : public testing::Test
{
public:
    static constexpr auto HighElectricThrottle = Convert::ConstantTo<PercentageUnipolar>( 22 );
    static constexpr auto IntoElectricFromDieselThrottle = Convert::ConstantTo<PercentageUnipolar>( 11 );
    static constexpr auto MinimumRemainInDieselThrottle = Convert::ConstantTo<PercentageUnipolar>( 12 );
    static constexpr auto MinimumDieselThrottle = Convert::ConstantTo<PercentageUnipolar>( 30 );
    static constexpr auto MinimumBoostThrottle = Convert::ConstantTo<PercentageUnipolar>( 95 );

    TestParallelHybridPowerModeSTM()
    {
        MockParameters::IdleRPMParam = Convert::ConstantTo<RPM>( 790 );
        // Note: 23.36% Throttle %
        MockParameters::MaximumElectricOnlyRPMParam = Convert::ConstantTo<RPM>( 1200 );
        // Note: 11.965% Throttle %
        MockParameters::MinimumAutomaticDieselRPMParam = Convert::ConstantTo<RPM>( 1000 );
        MockParameters::MaximumDieselOnlyRPMParam = Convert::ConstantTo<RPM>( 2100 );
        MockParameters::MaximumRPMParam = Convert::ConstantTo<RPM>( 2545 );

        MockParameters::AutomaticDieselToElectricDelayParam = Convert::ConstantTo<TimeInterval>( 5 );
    }

    struct Transition
    {
        PropulsionLinePowerMode Engaging;
        PropulsionLinePowerMode Final;
    };

    static Transition Start( ParallelHybridPowerModeSTM& stm )
    {
        stm.Start();
        const auto engaging = stm.Mode();
        stm.EngagementComplete();
        return { engaging, stm.Mode() };
    }

    static PropulsionLinePowerMode Update( ParallelHybridPowerModeSTM& stm, PercentageUnipolar throttle, VesselPowerMode vesselPowerMode, bool inAuto )
    {
        stm.Update( Unlimited<LinearThrottle>{ LinearThrottle{ throttle } },
                    vesselPowerMode,
                    0,
                    PropulsionLineMode::Remote,
                    false, false, inAuto );
        return stm.Mode();
    }

    static Transition UpdateAndEngage( ParallelHybridPowerModeSTM& stm, PercentageUnipolar throttle, VesselPowerMode vesselPowerMode, bool inAuto )
    {
        stm.Update( Unlimited<LinearThrottle>{ LinearThrottle{ throttle } },
                    vesselPowerMode,
                    0,
                    PropulsionLineMode::Remote,
                    false, false, inAuto );
        const auto engaging = stm.Mode();
        stm.EngagementComplete();
        return { engaging, stm.Mode() };
    }
};

TEST_F( TestParallelHybridPowerModeSTM, TestStart )
{
    MockHybridOutputController::MockOutputController controller;
    ParallelHybridPowerModeSTM stm( controller );
    // Start the STM and engage Diesel
    {
        const auto [engaging, final] = Start( stm );
        EXPECT_EQ( PropulsionLinePowerMode::EngagingDiesel, engaging ) << ToString( engaging );
        EXPECT_EQ( PropulsionLinePowerMode::Diesel, final ) << ToString( final );
    }
}

TEST_F( TestParallelHybridPowerModeSTM, TestAutoIntoElectric )
{
    MockHybridOutputController::MockOutputController controller;
    ParallelHybridPowerModeSTM stm( controller );
    // Start the STM and engage Diesel
    {
        const auto [engaging, final] = Start( stm );
        EXPECT_EQ( PropulsionLinePowerMode::EngagingDiesel, engaging ) << ToString( engaging );
        EXPECT_EQ( PropulsionLinePowerMode::Diesel, final ) << ToString( final );
    }

    // Update with auto at low Throttle to get into Electric
    {
        const auto [engaging, final] = UpdateAndEngage( stm, HighElectricThrottle, VesselPowerMode::ElectricOrDieselOrBoost, true );
        EXPECT_EQ( PropulsionLinePowerMode::EngagingElectric, engaging ) << ToString( engaging );
        EXPECT_EQ( PropulsionLinePowerMode::Electric, final ) << ToString( final );
    }
}

TEST_F( TestParallelHybridPowerModeSTM, TestAutoElectricToDiesel )
{
    MockHybridOutputController::MockOutputController controller;
    ParallelHybridPowerModeSTM stm( controller );
    // Start the STM and engage Diesel
    {
        const auto [engaging, final] = Start( stm );
        EXPECT_EQ( PropulsionLinePowerMode::EngagingDiesel, engaging ) << ToString( engaging );
        EXPECT_EQ( PropulsionLinePowerMode::Diesel, final ) << ToString( final );
    }

    // Update with auto at low Throttle to get into Electric
    {
        const auto [engaging, final] = UpdateAndEngage( stm, HighElectricThrottle, VesselPowerMode::ElectricOrDieselOrBoost, true );
        EXPECT_EQ( PropulsionLinePowerMode::EngagingElectric, engaging ) << ToString( engaging );
        EXPECT_EQ( PropulsionLinePowerMode::Electric, final ) << ToString( final );
    }

    // Now increase throttle to get into Diesel
    {
        const auto [engaging, final] = UpdateAndEngage( stm, MinimumDieselThrottle, VesselPowerMode::ElectricOrDieselOrBoost, true );
        EXPECT_EQ( PropulsionLinePowerMode::EngagingDiesel, engaging ) << ToString( engaging );
        EXPECT_EQ( PropulsionLinePowerMode::Diesel, final ) << ToString( final );
    }
}

TEST_F( TestParallelHybridPowerModeSTM, TestAutoDieselBackToElectric )
{
    MockHybridOutputController::MockOutputController controller;
    ParallelHybridPowerModeSTM stm( controller );
    // Start the STM and engage Diesel
    {
        const auto [engaging, final] = Start( stm );
        EXPECT_EQ( PropulsionLinePowerMode::EngagingDiesel, engaging ) << ToString( engaging );
        EXPECT_EQ( PropulsionLinePowerMode::Diesel, final ) << ToString( final );
    }

    // Update with auto at low Throttle to get into Electric
    {
        const auto [engaging, final] = UpdateAndEngage( stm, HighElectricThrottle, VesselPowerMode::ElectricOrDieselOrBoost, true );
        EXPECT_EQ( PropulsionLinePowerMode::EngagingElectric, engaging ) << ToString( engaging );
        EXPECT_EQ( PropulsionLinePowerMode::Electric, final ) << ToString( final );
    }

    // Now increase throttle to get into Diesel
    {
        const auto [engaging, final] = UpdateAndEngage( stm, MinimumDieselThrottle, VesselPowerMode::ElectricOrDieselOrBoost, true );
        EXPECT_EQ( PropulsionLinePowerMode::EngagingDiesel, engaging ) << ToString( engaging );
        EXPECT_EQ( PropulsionLinePowerMode::Diesel, final ) << ToString( final );
    }

    // Now go back to Electric, which starts a Timer:
    {
        const auto noChange = Update( stm, IntoElectricFromDieselThrottle, VesselPowerMode::ElectricOrDieselOrBoost, true );
        EXPECT_EQ( PropulsionLinePowerMode::Diesel, noChange ) << ToString( noChange );
    }

    // Almost there...
    MockSystemTick::Spin( 4999 );
    {
        const auto noChange = Update( stm, IntoElectricFromDieselThrottle, VesselPowerMode::ElectricOrDieselOrBoost, true );
        EXPECT_EQ( PropulsionLinePowerMode::Diesel, noChange ) << ToString( noChange );
    }

    // And on Expiry, will start the transition
    MockSystemTick::Spin( 1 );
    {
        const auto [engaging, final] = UpdateAndEngage( stm, IntoElectricFromDieselThrottle, VesselPowerMode::ElectricOrDieselOrBoost, true );
        EXPECT_EQ( PropulsionLinePowerMode::EngagingElectric, engaging ) << ToString( engaging );
        EXPECT_EQ( PropulsionLinePowerMode::Electric, final ) << ToString( final );
    }
}

TEST_F( TestParallelHybridPowerModeSTM, TestAutoDieselHysteresis )
{
    // Just like the TestAutoDieselBackToElectric, but with a slightly higher RPM (that is still lower than Maximum Electric)
    // This will result in it remaining in Diesel.
    MockHybridOutputController::MockOutputController controller;
    ParallelHybridPowerModeSTM stm( controller );
    // Start the STM and engage Diesel
    {
        const auto [engaging, final] = Start( stm );
        EXPECT_EQ( PropulsionLinePowerMode::EngagingDiesel, engaging ) << ToString( engaging );
        EXPECT_EQ( PropulsionLinePowerMode::Diesel, final ) << ToString( final );
    }

    // Update with auto at low Throttle to get into Electric
    {
        const auto [engaging, final] = UpdateAndEngage( stm, HighElectricThrottle, VesselPowerMode::ElectricOrDieselOrBoost, true );
        EXPECT_EQ( PropulsionLinePowerMode::EngagingElectric, engaging ) << ToString( engaging );
        EXPECT_EQ( PropulsionLinePowerMode::Electric, final ) << ToString( final );
    }

    // Now increase throttle to get into Diesel
    {
        const auto [engaging, final] = UpdateAndEngage( stm, MinimumDieselThrottle, VesselPowerMode::ElectricOrDieselOrBoost, true );
        EXPECT_EQ( PropulsionLinePowerMode::EngagingDiesel, engaging ) << ToString( engaging );
        EXPECT_EQ( PropulsionLinePowerMode::Diesel, final ) << ToString( final );
    }

    // Now go back to a low Throttle, but not too low, which will not start a Timer. However pretend it does to make sure:
    {
        const auto noChange = Update( stm, MinimumRemainInDieselThrottle, VesselPowerMode::ElectricOrDieselOrBoost, true );
        EXPECT_EQ( PropulsionLinePowerMode::Diesel, noChange ) << ToString( noChange );
    }

    // Almost there...
    MockSystemTick::Spin( 4999 );
    {
        const auto noChange = Update( stm, MinimumRemainInDieselThrottle, VesselPowerMode::ElectricOrDieselOrBoost, true );
        EXPECT_EQ( PropulsionLinePowerMode::Diesel, noChange ) << ToString( noChange );
    }

    // And even after waiting, won't start the transition
    MockSystemTick::Spin( 1 );
    {
        const auto noChange = Update( stm, MinimumRemainInDieselThrottle, VesselPowerMode::ElectricOrDieselOrBoost, true );
        EXPECT_EQ( PropulsionLinePowerMode::Diesel, noChange ) << ToString( noChange );
    }
}

TEST_F( TestParallelHybridPowerModeSTM, TestAutoDieselToBoost )
{
    MockHybridOutputController::MockOutputController controller;
    ParallelHybridPowerModeSTM stm( controller );
    // Start the STM and engage Diesel
    {
        const auto [engaging, final] = Start( stm );
        EXPECT_EQ( PropulsionLinePowerMode::EngagingDiesel, engaging ) << ToString( engaging );
        EXPECT_EQ( PropulsionLinePowerMode::Diesel, final ) << ToString( final );
    }

    // Update with auto at low Throttle to get into Electric
    {
        const auto [engaging, final] = UpdateAndEngage( stm, HighElectricThrottle, VesselPowerMode::ElectricOrDieselOrBoost, true );
        EXPECT_EQ( PropulsionLinePowerMode::EngagingElectric, engaging ) << ToString( engaging );
        EXPECT_EQ( PropulsionLinePowerMode::Electric, final ) << ToString( final );
    }

    // Now increase throttle to get into Diesel
    {
        const auto [engaging, final] = UpdateAndEngage( stm, MinimumDieselThrottle, VesselPowerMode::ElectricOrDieselOrBoost, true );
        EXPECT_EQ( PropulsionLinePowerMode::EngagingDiesel, engaging ) << ToString( engaging );
        EXPECT_EQ( PropulsionLinePowerMode::Diesel, final ) << ToString( final );
    }

    // Now increase throttle again to get into Boost
    {
        const auto [engaging, final] = UpdateAndEngage( stm, MinimumBoostThrottle, VesselPowerMode::ElectricOrDieselOrBoost, true );
        EXPECT_EQ( PropulsionLinePowerMode::EngagingBoost, engaging ) << ToString( engaging );
        EXPECT_EQ( PropulsionLinePowerMode::Boost, final ) << ToString( final );
    }
}

TEST_F( TestParallelHybridPowerModeSTM, TestAutoElectricToBoost )
{
    MockHybridOutputController::MockOutputController controller;
    ParallelHybridPowerModeSTM stm( controller );
    // Start the STM and engage Diesel
    {
        const auto [engaging, final] = Start( stm );
        EXPECT_EQ( PropulsionLinePowerMode::EngagingDiesel, engaging ) << ToString( engaging );
        EXPECT_EQ( PropulsionLinePowerMode::Diesel, final ) << ToString( final );
    }

    // Update with auto at low Throttle to get into Electric
    {
        const auto [engaging, final] = UpdateAndEngage( stm, HighElectricThrottle, VesselPowerMode::ElectricOrDieselOrBoost, true );
        EXPECT_EQ( PropulsionLinePowerMode::EngagingElectric, engaging ) << ToString( engaging );
        EXPECT_EQ( PropulsionLinePowerMode::Electric, final ) << ToString( final );
    }

    // Now jump straight into Boost!
    {
        const auto [engaging, final] = UpdateAndEngage( stm, MinimumBoostThrottle, VesselPowerMode::ElectricOrDieselOrBoost, true );
        EXPECT_EQ( PropulsionLinePowerMode::EngagingBoost, engaging ) << ToString( engaging );
        EXPECT_EQ( PropulsionLinePowerMode::Boost, final ) << ToString( final );
    }
}

TEST_F( TestParallelHybridPowerModeSTM, TestAutoBoostBackToDiesel )
{
    MockHybridOutputController::MockOutputController controller;
    ParallelHybridPowerModeSTM stm( controller );
    // Start the STM and engage Diesel
    {
        const auto [engaging, final] = Start( stm );
        EXPECT_EQ( PropulsionLinePowerMode::EngagingDiesel, engaging ) << ToString( engaging );
        EXPECT_EQ( PropulsionLinePowerMode::Diesel, final ) << ToString( final );
    }

    // Update with auto at low Throttle to get into Electric
    {
        const auto [engaging, final] = UpdateAndEngage( stm, HighElectricThrottle, VesselPowerMode::ElectricOrDieselOrBoost, true );
        EXPECT_EQ( PropulsionLinePowerMode::EngagingElectric, engaging ) << ToString( engaging );
        EXPECT_EQ( PropulsionLinePowerMode::Electric, final ) << ToString( final );
    }

    // Now increase throttle to get into Diesel
    {
        const auto [engaging, final] = UpdateAndEngage( stm, MinimumDieselThrottle, VesselPowerMode::ElectricOrDieselOrBoost, true );
        EXPECT_EQ( PropulsionLinePowerMode::EngagingDiesel, engaging ) << ToString( engaging );
        EXPECT_EQ( PropulsionLinePowerMode::Diesel, final ) << ToString( final );
    }

    // Now increase throttle again to get into Boost
    {
        const auto [engaging, final] = UpdateAndEngage( stm, MinimumBoostThrottle, VesselPowerMode::ElectricOrDieselOrBoost, true );
        EXPECT_EQ( PropulsionLinePowerMode::EngagingBoost, engaging ) << ToString( engaging );
        EXPECT_EQ( PropulsionLinePowerMode::Boost, final ) << ToString( final );
    }

    // And finally, back down into Diesel
    {
        const auto [engaging, final] = UpdateAndEngage( stm, MinimumDieselThrottle, VesselPowerMode::ElectricOrDieselOrBoost, true );
        EXPECT_EQ( PropulsionLinePowerMode::EngagingDiesel, engaging ) << ToString( engaging );
        EXPECT_EQ( PropulsionLinePowerMode::Diesel, final ) << ToString( final );
    }
}