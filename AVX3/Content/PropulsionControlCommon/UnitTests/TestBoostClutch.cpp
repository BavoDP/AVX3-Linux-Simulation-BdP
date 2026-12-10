/// Test the Propulsion Control Boost Clutch utility classe
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"
#include "Clutch.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Utilities;
using namespace AVX3::PropulsionControl;

// The Boost Clutch and Generation Clutch are instantiations of the same template.
// So don't worry about testing both.
class TestBoostClutch : public testing::Test
{
public:
    static constexpr auto NominalBoost = Convert::ConstantTo<TorqueBipolar>( 300 );
    static constexpr auto NoBoost = TorqueBipolar::Error;
    static constexpr auto BoostDisengagedThreshold = Convert::ConstantTo<TorqueBipolar>( 50 );
};

TEST_F( TestBoostClutch, TestBoostClutchTransitionEngageWhileDrive )
{
    BoostClutch clutch;
    EXPECT_FALSE( clutch.IsEngaged() );

    BoostClutch::Demand demand = { NominalBoost, GearboxState::Drive };
    BoostClutch::Feedback feedback = { NoBoost, GearboxState::Drive, Discrete::NotFitted };
    BoostClutch::Output expected = { Zero<TorqueBipolar>, GearboxState::Drive, Discrete::NotFitted };
    ElectricMachineMode mode = ElectricMachineMode::Torque;
    const bool mayEngageAuxClutch = false;
    const bool mayDisengageAuxClutch = false;

    BoostClutch::Output output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( clutch.IsEngaged() );

    // should engage and start demanding torque
    feedback.Quantity = Zero<TorqueBipolar>;
    expected.Quantity = NominalBoost;

    output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( clutch.IsEngaged() );

    // And now it will continue to Boost on the next step
    output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( clutch.IsEngaged() );
}

TEST_F( TestBoostClutch, TestBoostClutchEngagedWhileNeutral )
{
    BoostClutch clutch;
    EXPECT_FALSE( clutch.IsEngaged() );

    BoostClutch::Demand demand = { NominalBoost, GearboxState::Neutral };
    BoostClutch::Feedback feedback = { NominalBoost, GearboxState::Neutral, Discrete::NotFitted };
    BoostClutch::Output expected = { NoBoost, GearboxState::Neutral, Discrete::NotFitted };
    ElectricMachineMode mode = ElectricMachineMode::Torque;
    const bool mayEngageAuxClutch = false;
    const bool mayDisengageAuxClutch = false;

    BoostClutch::Output output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( clutch.IsEngaged() );
}

TEST_F( TestBoostClutch, TestBoostClutchDisengagedWhileNeutral )
{
    BoostClutch clutch;
    EXPECT_FALSE( clutch.IsEngaged() );

    BoostClutch::Demand demand = { NominalBoost, GearboxState::Neutral };
    BoostClutch::Feedback feedback = { NominalBoost, GearboxState::Neutral, Discrete::NotFitted };
    BoostClutch::Output expected = { NoBoost, GearboxState::Neutral, Discrete::NotFitted };
    const bool mayDisengageAuxClutch = false;

    BoostClutch::Output output = clutch.Disengage( demand.ShaftEngagement, feedback, BoostDisengagedThreshold, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( clutch.IsEngaged() );
}

TEST_F( TestBoostClutch, TestBoostClutchTransitionEngageWhenNeutralToDrive )
{
    BoostClutch clutch;
    EXPECT_FALSE( clutch.IsEngaged() );

    // Same as EngageWhileNeutral
    BoostClutch::Demand demand = { NominalBoost, GearboxState::Neutral };
    BoostClutch::Feedback feedback = { NoBoost, GearboxState::Neutral, Discrete::NotFitted };
    BoostClutch::Output expected = { NoBoost, GearboxState::Neutral, Discrete::NotFitted };
    ElectricMachineMode mode = ElectricMachineMode::Torque;
    const bool mayEngageAuxClutch = false;
    const bool mayDisengageAuxClutch = false;

    BoostClutch::Output output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( clutch.IsEngaged() );

    // Demand Drive, should flow through and start priming
    demand.ShaftEngagement = GearboxState::Drive;
    expected.Quantity = Zero<TorqueBipolar>;
    expected.PhysicalGearbox = GearboxState::Drive;

    output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( clutch.IsEngaged() );

    // Feedback to Drive, should engage and start demanding torque
    feedback.Quantity = Zero<TorqueBipolar>;
    feedback.PhysicalGearbox = GearboxState::Drive;
    expected.Quantity = NominalBoost;

    output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( clutch.IsEngaged() );

    // Should continue Boosting on the next step

    output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( clutch.IsEngaged() );
}

TEST_F( TestBoostClutch, TestBoostClutchTransitionDisengageWhenDriveToNeutral )
{
    BoostClutch clutch;
    EXPECT_FALSE( clutch.IsEngaged() );

    // Start with the same scenario as TestBoostClutchTransitionEngageWhileDrive
    BoostClutch::Demand demand = { NominalBoost, GearboxState::Drive };
    BoostClutch::Feedback feedback = { NoBoost, GearboxState::Drive, Discrete::NotFitted };
    ElectricMachineMode mode = ElectricMachineMode::Torque;
    const bool mayEngageAuxClutch = false;
    const bool mayDisengageAuxClutch = false;

    {
        (void)clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
        // Engaged once it sees Zero Boost
        feedback.Quantity = Zero<TorqueBipolar>;
        (void)clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
        // And now it will Boost on the next step
        (void)clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
        EXPECT_TRUE( clutch.IsEngaged() );
        // Now we're boosting
        feedback.Quantity = NominalBoost;
    }

    // Demand Neutral, expect Zero<TorqueBipolar>
    demand.ShaftEngagement = GearboxState::Neutral;
    BoostClutch::Output expected = { Zero<TorqueBipolar>, GearboxState::Drive, Discrete::NotFitted };

    BoostClutch::Output output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( clutch.IsEngaged() );

    // Boost Feedback Zero, clutch now allows the physical gearbox to disengage
    feedback.Quantity = Zero<TorqueBipolar>;
    expected.PhysicalGearbox = GearboxState::Neutral;

    output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( clutch.IsEngaged() );

    // Once Gearbox Feedback Neutral, clutch disengages
    feedback.PhysicalGearbox = GearboxState::Neutral;
    expected.Quantity = NoBoost;

    output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( clutch.IsEngaged() );
}

TEST_F( TestBoostClutch, TestBoostClutchTransitionDisengageWhileInDrive )
{
    BoostClutch clutch;
    EXPECT_FALSE( clutch.IsEngaged() );

    // Start with the same scenario as TestBoostClutchTransitionEngageWhileDrive
    BoostClutch::Demand demand = { NominalBoost, GearboxState::Drive };
    BoostClutch::Feedback feedback = { NoBoost, GearboxState::Drive, Discrete::NotFitted };
    ElectricMachineMode mode = ElectricMachineMode::Torque;
    const bool mayEngageAuxClutch = false;
    const bool mayDisengageAuxClutch = false;

    {
        (void)clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
        // Engaged once it sees Zero Boost
        feedback.Quantity = Zero<TorqueBipolar>;
        (void)clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
        // And now it will Boost on the next step
        (void)clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
        EXPECT_TRUE( clutch.IsEngaged() );
        // Now we're boosting
        feedback.Quantity = NominalBoost;
    }

    // Demand Disengage, expect Zero<TorqueBipolar>
    BoostClutch::Output expected = { Zero<TorqueBipolar>, GearboxState::Drive, Discrete::NotFitted };

    BoostClutch::Output output = clutch.Disengage( demand.ShaftEngagement, feedback, BoostDisengagedThreshold, false );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( clutch.IsEngaged() );

    // Boost Feedback Zero, clutch now allows the physical gearbox to disengage
    feedback.Quantity = Zero<TorqueBipolar>;

    output = clutch.Disengage( demand.ShaftEngagement, feedback, BoostDisengagedThreshold, false );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( clutch.IsEngaged() );
}

TEST_F( TestBoostClutch, TestBoostClutchTransitionDisengageWhenUnexpectedlyInNeutral )
{
    BoostClutch clutch;
    EXPECT_FALSE( clutch.IsEngaged() );

    // Start with the same scenario as TestBoostClutchTransitionEngageWhileDrive
    BoostClutch::Demand demand = { NominalBoost, GearboxState::Drive };
    BoostClutch::Feedback feedback = { NoBoost, GearboxState::Drive, Discrete::NotFitted };
    ElectricMachineMode mode = ElectricMachineMode::Torque;
    const bool mayEngageAuxClutch = false;
    const bool mayDisengageAuxClutch = false;

    {
        (void)clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
        // Engaged once it sees Zero Boost
        feedback.Quantity = Zero<TorqueBipolar>;
        (void)clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
        // And now it will Boost on the next step
        (void)clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
        EXPECT_TRUE( clutch.IsEngaged() );
        // Now we're boosting
        feedback.Quantity = NominalBoost;
    }

    // Immediate disengage
    feedback.PhysicalGearbox = GearboxState::Neutral;
    BoostClutch::Output expected = { NoBoost, GearboxState::Drive, Discrete::NotFitted };

    BoostClutch::Output output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( clutch.IsEngaged() );
}

TEST_F( TestBoostClutch, TestBoostClutchTransitionDisengageWhenUnexpectedlyInBackflush )
{
    BoostClutch clutch;
    EXPECT_FALSE( clutch.IsEngaged() );

    // Start with the same scenario as TestBoostClutchTransitionEngageWhileDrive
    BoostClutch::Demand demand = { NominalBoost, GearboxState::Drive };
    BoostClutch::Feedback feedback = { NoBoost, GearboxState::Drive, Discrete::NotFitted };
    ElectricMachineMode mode = ElectricMachineMode::Torque;
    const bool mayEngageAuxClutch = false;
    const bool mayDisengageAuxClutch = false;

    {
        (void)clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
        // Engaged once it sees Zero Boost
        feedback.Quantity = Zero<TorqueBipolar>;
        (void)clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
        // And now it will Boost on the next step
        (void)clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
        EXPECT_TRUE( clutch.IsEngaged() );
        // Now we're boosting
        feedback.Quantity = NominalBoost;
    }

    // Immediate disengage
    feedback.PhysicalGearbox = GearboxState::Backflush;
    BoostClutch::Output expected = { NoBoost, GearboxState::Drive, Discrete::NotFitted };

    BoostClutch::Output output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( clutch.IsEngaged() );
}

TEST_F( TestBoostClutch, TestBoostClutchTransitionCancelEngageWhenDriveToNeutral )
{
    BoostClutch clutch;
    EXPECT_FALSE( clutch.IsEngaged() );

    BoostClutch::Demand demand = { NominalBoost, GearboxState::Drive };
    BoostClutch::Feedback feedback = { NoBoost, GearboxState::Drive, Discrete::NotFitted };
    BoostClutch::Output expected = { Zero<TorqueBipolar>, GearboxState::Drive, Discrete::NotFitted };
    ElectricMachineMode mode = ElectricMachineMode::Torque;
    const bool mayEngageAuxClutch = false;
    const bool mayDisengageAuxClutch = false;

    BoostClutch::Output output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( clutch.IsEngaged() );

    // Demand Neutral at the same time as it sees Zero Boost
    demand.ShaftEngagement = GearboxState::Neutral;
    feedback.Quantity = Zero<TorqueBipolar>;
    expected.PhysicalGearbox = GearboxState::Neutral;

    output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( clutch.IsEngaged() );
}

class TestBoostClutchWithAuxiliaryClutch : public testing::Test
{
public:
    static constexpr auto NominalBoost = Convert::ConstantTo<TorqueBipolar>( 300 );
    static constexpr auto NoBoost = TorqueBipolar::Error;
    static constexpr auto BoostDisengagedThreshold = Convert::ConstantTo<TorqueBipolar>( 50 );
};

TEST_F( TestBoostClutchWithAuxiliaryClutch, TestBoostClutchTransitionEngageWhileDrive )
{
    BoostClutch clutch;
    EXPECT_FALSE( clutch.IsEngaged() );

    BoostClutch::Demand demand = { NominalBoost, GearboxState::Drive };
    BoostClutch::Feedback feedback = { NoBoost, GearboxState::Drive, Discrete::Off };
    BoostClutch::Output expected = { NoBoost, GearboxState::Drive, Discrete::On };
    ElectricMachineMode mode = ElectricMachineMode::Off;
    const bool mayEngageAuxClutch = true;
    const bool mayDisengageAuxClutch = true;

    BoostClutch::Output output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( clutch.IsEngaged() );

    // Once the Auxiliary Clutch is engaged it will turn on the Boost:
    feedback.AuxiliaryClutch = Discrete::On;
    expected.Quantity = Zero<TorqueBipolar>;

    output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( clutch.IsEngaged() );

    // Once the Electric Machine Mode is Torque and the Feedback matches:
    mode = ElectricMachineMode::Torque;
    feedback.Quantity = Zero<TorqueBipolar>;
    expected.Quantity = NominalBoost;

    output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( clutch.IsEngaged() );

    // And now it will continue to Boost on the next step
    output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( clutch.IsEngaged() );
}

TEST_F( TestBoostClutchWithAuxiliaryClutch, TestBoostClutchEngagedWhileNeutral )
{
    BoostClutch clutch;
    EXPECT_FALSE( clutch.IsEngaged() );

    BoostClutch::Demand demand = { NominalBoost, GearboxState::Neutral };
    BoostClutch::Feedback feedback = { NoBoost, GearboxState::Neutral, Discrete::Off };
    BoostClutch::Output expected = { NoBoost, GearboxState::Neutral, Discrete::Off };
    ElectricMachineMode mode = ElectricMachineMode::Off;
    const bool mayEngageAuxClutch = true;
    const bool mayDisengageAuxClutch = true;

    BoostClutch::Output output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( clutch.IsEngaged() );
}

TEST_F( TestBoostClutchWithAuxiliaryClutch, TestBoostClutchDisengagedWhileNeutral )
{
    BoostClutch clutch;
    EXPECT_FALSE( clutch.IsEngaged() );

    BoostClutch::Demand demand = { NominalBoost, GearboxState::Neutral };
    BoostClutch::Feedback feedback = { NominalBoost, GearboxState::Neutral, Discrete::On };
    BoostClutch::Output expected = { NoBoost, GearboxState::Neutral, Discrete::Off };
    const bool mayEngageAuxClutch = true;
    const bool mayDisengageAuxClutch = true;

    BoostClutch::Output output = clutch.Disengage( demand.ShaftEngagement, feedback, BoostDisengagedThreshold, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( clutch.IsEngaged() );
}

TEST_F( TestBoostClutchWithAuxiliaryClutch, TestBoostClutchTransitionEngageWhenNeutralToDrive )
{
    BoostClutch clutch;
    EXPECT_FALSE( clutch.IsEngaged() );

    // Same as EngageWhileNeutral
    BoostClutch::Demand demand = { NominalBoost, GearboxState::Neutral };
    BoostClutch::Feedback feedback = { NoBoost, GearboxState::Neutral, Discrete::Off };
    BoostClutch::Output expected = { NoBoost, GearboxState::Neutral, Discrete::Off };
    ElectricMachineMode mode = ElectricMachineMode::Off;
    const bool mayEngageAuxClutch = true;
    const bool mayDisengageAuxClutch = true;

    BoostClutch::Output output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( clutch.IsEngaged() );

    // Demand Drive, does NOT start priming in this implementation but does immediately pass-through
    // the Shaft Engagement demand to the Physical Gearbox
    demand.ShaftEngagement = GearboxState::Drive;
    expected.PhysicalGearbox = GearboxState::Drive;

    output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( clutch.IsEngaged() );

    // Feedback to Drive, should now attempt to engage
    feedback.PhysicalGearbox = GearboxState::Drive;
    expected.AuxiliaryClutch = Discrete::On;

    output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( clutch.IsEngaged() );

    // Once the Auxiliary Clutch is engaged, the Boost clutch will now demand some torque:
    feedback.AuxiliaryClutch = Discrete::On;
    expected.Quantity = Zero<TorqueBipolar>;

    output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( clutch.IsEngaged() );

    mode = ElectricMachineMode::Torque;
    feedback.Quantity = Zero<TorqueBipolar>;
    expected.Quantity = NominalBoost;

    output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( clutch.IsEngaged() );

    // Should continue Boosting on the next step

    output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( clutch.IsEngaged() );
}

TEST_F( TestBoostClutchWithAuxiliaryClutch, TestBoostClutchTransitionDisengageWhenDriveToNeutral )
{
    BoostClutch clutch;
    EXPECT_FALSE( clutch.IsEngaged() );

    BoostClutch::Demand demand = { NominalBoost, GearboxState::Drive };
    BoostClutch::Feedback feedback = { Zero<TorqueBipolar>, GearboxState::Drive, Discrete::On };
    BoostClutch::Output expected = { NominalBoost, GearboxState::Drive, Discrete::On };
    ElectricMachineMode mode = ElectricMachineMode::Torque;
    const bool mayEngageAuxClutch = true;
    const bool mayDisengageAuxClutch = true;

    {
        // Set everything up so it will jump straight to boost
        BoostClutch::Output output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
        EXPECT_EQ( expected, output );
        EXPECT_TRUE( clutch.IsEngaged() );
    }

    feedback.Quantity = NominalBoost;

    // Demand Neutral, expect Zero<TorqueBipolar>
    demand.ShaftEngagement = GearboxState::Neutral;
    expected.Quantity = Zero<TorqueBipolar>;

    BoostClutch::Output output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( clutch.IsEngaged() );

    // Boost Feedback Zero, clutch now allows the physical Auxiliary Clutch to disengage
    feedback.Quantity = Zero<TorqueBipolar>;
    expected.AuxiliaryClutch = Discrete::Off;

    output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( clutch.IsEngaged() );

    // Auxiliary Clutch disengaged, now allows the physical gearbox to disengage
    feedback.AuxiliaryClutch = Discrete::Off;
    expected.Quantity = NoBoost;
    expected.PhysicalGearbox = GearboxState::Neutral;

    output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( clutch.IsEngaged() );

    // Once Gearbox Feedback Neutral, clutch disengages
    feedback.PhysicalGearbox = GearboxState::Neutral;

    output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( clutch.IsEngaged() );
}

TEST_F( TestBoostClutchWithAuxiliaryClutch, TestBoostClutchTransitionDisengageWhileInDrive )
{
    BoostClutch clutch;
    EXPECT_FALSE( clutch.IsEngaged() );

    BoostClutch::Demand demand = { NominalBoost, GearboxState::Drive };
    BoostClutch::Feedback feedback = { Zero<TorqueBipolar>, GearboxState::Drive, Discrete::On };
    BoostClutch::Output expected = { NominalBoost, GearboxState::Drive, Discrete::On };
    ElectricMachineMode mode = ElectricMachineMode::Torque;
    const bool mayEngageAuxClutch = true;
    const bool mayDisengageAuxClutch = true;

    {
        // Set everything up so it will jump straight to boost
        BoostClutch::Output output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
        EXPECT_EQ( expected, output );
        EXPECT_TRUE( clutch.IsEngaged() );
    }

    feedback.Quantity = NominalBoost;

    // Demand Disengage, expect Zero<TorqueBipolar>
    expected = { Zero<TorqueBipolar>, GearboxState::Drive, Discrete::On };

    BoostClutch::Output output = clutch.Disengage( demand.ShaftEngagement, feedback, BoostDisengagedThreshold, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( clutch.IsEngaged() );

    // Boost Feedback Zero, clutch now allows the Auxiliary Clutch to disengage
    feedback.Quantity = Zero<TorqueBipolar>;
    expected.AuxiliaryClutch = Discrete::Off;

    output = clutch.Disengage( demand.ShaftEngagement, feedback, BoostDisengagedThreshold, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( clutch.IsEngaged() );

    // Finally, once the Auxiliary Clutch is disengaged, so too is the Clutch
    feedback.AuxiliaryClutch = Discrete::Off;

    output = clutch.Disengage( demand.ShaftEngagement, feedback, BoostDisengagedThreshold, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( clutch.IsEngaged() );
}

TEST_F( TestBoostClutchWithAuxiliaryClutch, TestBoostClutchTransitionDisengageWhenUnexpectedlyInNeutral )
{
    BoostClutch clutch;
    EXPECT_FALSE( clutch.IsEngaged() );

    BoostClutch::Demand demand = { NominalBoost, GearboxState::Drive };
    BoostClutch::Feedback feedback = { Zero<TorqueBipolar>, GearboxState::Drive, Discrete::On };
    BoostClutch::Output expected = { NominalBoost, GearboxState::Drive, Discrete::On };
    ElectricMachineMode mode = ElectricMachineMode::Torque;
    const bool mayEngageAuxClutch = true;
    const bool mayDisengageAuxClutch = true;

    {
        // Set everything up so it will jump straight to boost
        BoostClutch::Output output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode , mayEngageAuxClutch, mayDisengageAuxClutch);
        EXPECT_EQ( expected, output );
        EXPECT_TRUE( clutch.IsEngaged() );
    }

    feedback.Quantity = NominalBoost;

    // Immediately attempt to disengage the Auxiliary Clutch
    feedback.PhysicalGearbox = GearboxState::Neutral;
    expected = { NoBoost, GearboxState::Drive, Discrete::Off };

    BoostClutch::Output output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( clutch.IsEngaged() );

    // Once the Auxiliary Clutch is disengaged, the Clutch itself will consider it disengaged
    feedback.AuxiliaryClutch = Discrete::Off;
    output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( clutch.IsEngaged() );
}

TEST_F( TestBoostClutchWithAuxiliaryClutch, TestBoostClutchTransitionDisengageWhenUnexpectedlyInBackflush )
{

    BoostClutch clutch;
    EXPECT_FALSE( clutch.IsEngaged() );

    BoostClutch::Demand demand = { NominalBoost, GearboxState::Drive };
    BoostClutch::Feedback feedback = { Zero<TorqueBipolar>, GearboxState::Drive, Discrete::On };
    BoostClutch::Output expected = { NominalBoost, GearboxState::Drive, Discrete::On };
    ElectricMachineMode mode = ElectricMachineMode::Torque;
    const bool mayEngageAuxClutch = true;
    const bool mayDisengageAuxClutch = true;

    {
        // Set everything up so it will jump straight to boost
        BoostClutch::Output output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
        EXPECT_EQ( expected, output );
        EXPECT_TRUE( clutch.IsEngaged() );
    }

    feedback.Quantity = NominalBoost;

    // Immediately attempt to disengage the Auxiliary Clutch
    feedback.PhysicalGearbox = GearboxState::Backflush;
    expected = { NoBoost, GearboxState::Drive, Discrete::Off };

    BoostClutch::Output output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( clutch.IsEngaged() );

    // Once the Auxiliary Clutch is disengaged, the Clutch itself will consider it disengaged
    feedback.AuxiliaryClutch = Discrete::Off;
    output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( clutch.IsEngaged() );
}

TEST_F( TestBoostClutchWithAuxiliaryClutch, TestBoostClutchTransitionCancelEngageWhenDriveToNeutral )
{
    BoostClutch clutch;
    EXPECT_FALSE( clutch.IsEngaged() );

    BoostClutch::Demand demand = { NominalBoost, GearboxState::Drive };
    BoostClutch::Feedback feedback = { NoBoost, GearboxState::Drive, Discrete::Off };
    BoostClutch::Output expected = { NoBoost, GearboxState::Drive, Discrete::On };
    ElectricMachineMode mode = ElectricMachineMode::Off;
    const bool mayEngageAuxClutch = true;
    const bool mayDisengageAuxClutch = true;

    BoostClutch::Output output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( clutch.IsEngaged() );

    // Once the Auxiliary Clutch is engaged it will turn on the Boost:
    feedback.AuxiliaryClutch = Discrete::On;
    expected.Quantity = Zero<TorqueBipolar>;

    output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( clutch.IsEngaged() );

    // Once the Electric Machine Mode is Torque and the Feedback matches:
    mode = ElectricMachineMode::Torque;
    // Demand Neutral at the same time as it sees Zero Boost
    demand.ShaftEngagement = GearboxState::Neutral;
    feedback.Quantity = Zero<TorqueBipolar>;
    expected.PhysicalGearbox = GearboxState::Neutral;
    expected.AuxiliaryClutch = Discrete::Off;

    output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( clutch.IsEngaged() );
}

TEST_F( TestBoostClutchWithAuxiliaryClutch, TestBoostClutchHandlesAuxiliaryClutchDropOut )
{
    BoostClutch clutch;
    EXPECT_FALSE( clutch.IsEngaged() );

    BoostClutch::Demand demand = { NominalBoost, GearboxState::Drive };
    BoostClutch::Feedback feedback = { Zero<TorqueBipolar>, GearboxState::Drive, Discrete::On };
    BoostClutch::Output expected = { NominalBoost, GearboxState::Drive, Discrete::On };
    ElectricMachineMode mode = ElectricMachineMode::Torque;
    const bool mayEngageAuxClutch = true;
    const bool mayDisengageAuxClutch = true;

    {
        // Set everything up so it will jump straight to boost
        BoostClutch::Output output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
        EXPECT_EQ( expected, output );
        EXPECT_TRUE( clutch.IsEngaged() );
    }

    feedback.Quantity = NominalBoost;

    // Auxiliary Clutch drops out while Boosting: Turn off the Boost but keep demanding Auxiliary Clutch Engagement
    feedback.AuxiliaryClutch = Discrete::Off;
    expected.Quantity = NoBoost;

    BoostClutch::Output output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( clutch.IsEngaged() );

    // Once the Auxiliary Clutch is re-engaged, the Clutch will resume Boosting
    feedback.AuxiliaryClutch = Discrete::On;
    expected.Quantity = NominalBoost;

    output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( clutch.IsEngaged() );
}

TEST_F( TestBoostClutchWithAuxiliaryClutch, TestBoostClutchTransitionEngageWhileMayNotEngageAuxiliary )
{
    BoostClutch clutch;
    EXPECT_FALSE( clutch.IsEngaged() );

    BoostClutch::Demand demand = { NominalBoost, GearboxState::Drive };
    BoostClutch::Feedback feedback = { NoBoost, GearboxState::Drive, Discrete::Off };
    BoostClutch::Output expected = { NoBoost, GearboxState::Drive, Discrete::Off };
    ElectricMachineMode mode = ElectricMachineMode::Off;
    const bool mayEngageAuxClutch = false;
    const bool mayDisengageAuxClutch = true;

    BoostClutch::Output output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( clutch.IsEngaged() );
}

TEST_F( TestBoostClutchWithAuxiliaryClutch, TestBoostClutchTransitionDisengageWhileMayNotDisengageAuxiliary )
{
    BoostClutch clutch;
    EXPECT_FALSE( clutch.IsEngaged() );

    BoostClutch::Demand demand = { NominalBoost, GearboxState::Drive };
    BoostClutch::Feedback feedback = { Zero<TorqueBipolar>, GearboxState::Drive, Discrete::On };
    BoostClutch::Output expected = { NominalBoost, GearboxState::Drive, Discrete::On };
    ElectricMachineMode mode = ElectricMachineMode::Torque;
    const bool mayEngageAuxClutch = true;
    const bool mayDisengageAuxClutch = false;

    {
        // Set everything up so it will jump straight to boost
        BoostClutch::Output output = clutch.Engage( demand, feedback, BoostDisengagedThreshold, mode, mayEngageAuxClutch, mayDisengageAuxClutch );
        EXPECT_EQ( expected, output );
        EXPECT_TRUE( clutch.IsEngaged() );
    }

    feedback.Quantity = NominalBoost;

    // Demand Disengage, expect Zero<TorqueBipolar>
    expected = { Zero<TorqueBipolar>, GearboxState::Drive, Discrete::On };

    BoostClutch::Output output = clutch.Disengage( demand.ShaftEngagement, feedback, BoostDisengagedThreshold, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( clutch.IsEngaged() );

    // Boost Feedback Zero, but clutch does not allow the Auxiliary Clutch to disengage
    feedback.Quantity = Zero<TorqueBipolar>;
    expected.AuxiliaryClutch = Discrete::On;

    output = clutch.Disengage( demand.ShaftEngagement, feedback, BoostDisengagedThreshold, mayDisengageAuxClutch );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( clutch.IsEngaged() );

}
