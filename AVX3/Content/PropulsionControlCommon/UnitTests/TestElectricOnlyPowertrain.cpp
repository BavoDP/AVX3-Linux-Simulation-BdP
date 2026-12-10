/// Test the Propulsion Control Electric-Only Powertrain
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"
#include "HJDataUtilities/Utilities.h"
#include "ElectricOnlyPowertrain.h"
#include "Dummies/GearboxManagerTestHelper.h"
#include "Dummies/MockPropulsionControlParameters.h"
#include "Dummies/MockShaftBrakeManager.h"
#include <cmath>

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Utilities;
using namespace AVX3::PropulsionControl;
using namespace AVX3;

class TestElectricOnlyPowertrainNoGearbox : public testing::Test
{
public:
    TestElectricOnlyPowertrainNoGearbox()
    {
        MockParameters::IdleRPMParam = Idle.JetRPM.Value;
        MockParameters::MaximumRPMParam = MaximumRPM;
        MockParameters::ThrottleOutputEngageLimitParam = PercentageUnipolar::NotFitted;
        MockParameters::ThrottleOutputDisengageLimitParam = PercentageUnipolar::NotFitted;
        MockParameters::ElectricMachineCouplingParam = ElectricMachineCoupling::Direct;
        MockParameters::ImpellerRatingAt1000Param = Convert::ConstantTo < PowerTremendouslyHighLong>( 35000 );

        GearboxManagerHelper.ResetTest( GearboxOutputType::NotFitted, GearboxFeedbackType::NotFitted );
        GearboxManagerHelper.SetFeedback( GearboxState::NotFitted );
        GearboxManagerHelper.SetState( GearboxState::NotFitted );

        MockShaftBrakeManager::ShiftInhibit = false;
    }

    ~TestElectricOnlyPowertrainNoGearbox()
    {
        MockShaftBrakeManager::ShiftInhibit = false;
    }

    struct PowertrainState
    {
        JetShaftRPM JetRPM;

        RPMBipolar ElectricMachineRPM( bool backflush = false ) const
        {
            auto bipolar = Convert::FloatTo<RPMBipolar>( JetRPM.Value );
            return backflush ? AdditiveInverse( bipolar ) : bipolar;
        }

        JetShaftRPMBipolar JetRPMBipolar( bool backflush = false ) const
        {
            return JetShaftRPMBipolar{ ElectricMachineRPM( backflush ) };
        }

        LinearThrottle Throttle() const
        {
            return LinearThrottle{ Convert::ScaleTo<PercentageUnipolar>( JetRPM.Value, Idle.JetRPM.Value, MaximumRPM ) };
        }

        PowerUltraHighBipolar Power() const
        {
            float power = powf( Convert::ToFloat( JetRPM.Value ) / 1000, 3 ) * Convert::ToFloat( MockParameters::ImpellerRatingAt1000Param );
            return Convert::FloatTo<PowerUltraHighBipolar>( power );
        }
    };

    static constexpr auto MaximumRPM = Convert::ConstantTo<RPM>( 1500 );

    static constexpr PowertrainState Stopped{ JetShaftRPM{ 0 } };
    static constexpr PowertrainState Idle{ JetShaftRPM{ 500 } };
    static constexpr PowertrainState Nominal{ JetShaftRPM{ 1000 } };

    static constexpr auto InGearRPMThreshold = JetShaftRPM{ Convert::ConstantTo<RPM>( 400 ) };
    static constexpr bool ZTESHasNotBeenActiveRecently = false;

    GearboxManagerTestHelper GearboxManagerHelper;
};

TEST_F( TestElectricOnlyPowertrainNoGearbox, TestInitial )
{
    ElectricOnlyPowertrain powertrain;

    const auto electricMachineModeFeedback = ElectricMachineMode::Off;

    powertrain.UpdateElectricMachineFeedback( electricMachineModeFeedback, Stopped.ElectricMachineRPM(), PowerUltraHighBipolar::NotFitted );
    powertrain.UpdateJetShaftFeedback( Stopped.JetRPM );

    EXPECT_EQ( electricMachineModeFeedback, powertrain.ElectricMachineModeFeedback() );
    EXPECT_EQ( Stopped.JetRPM, powertrain.JetShaftRPMFeedback() );

    EXPECT_EQ( Stopped.JetRPMBipolar(), powertrain.JetShaftEquivalentElectricMachineRPMFeedback() );

    powertrain.Update( Stopped.JetRPM, GearboxState::Neutral, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

    // Expect the output to be Off when in Neutral
    ElectricMachine expectedElecticMachineOutput{ ElectricMachineMode::Off, PowerUltraHighBipolar::NotFitted, RPMBipolar::NotFitted, TorqueBipolar::NotFitted };
    EXPECT_EQ( expectedElecticMachineOutput, powertrain.ElectricMachine() );

    EXPECT_EQ( LinearThrottle{ Zero<PercentageUnipolar> }, powertrain.ThrottleOutput() );
    EXPECT_EQ( GearboxState::NotFitted, powertrain.PhysicalGearboxOutput() );
    EXPECT_EQ( GearboxState::Neutral, powertrain.ShaftEngagementFeedback() );
}

TEST_F( TestElectricOnlyPowertrainNoGearbox, TestEngageDrive )
{
    ElectricOnlyPowertrain powertrain;

    auto electricMachineModeFeedback = ElectricMachineMode::Off;

    // Set disengaged feedback
    {
        powertrain.UpdateElectricMachineFeedback( electricMachineModeFeedback, Stopped.ElectricMachineRPM(), PowerUltraHighBipolar::NotFitted );
        powertrain.UpdateJetShaftFeedback( Stopped.JetRPM );

        EXPECT_EQ( electricMachineModeFeedback, powertrain.ElectricMachineModeFeedback() );
        EXPECT_EQ( Stopped.JetRPM, powertrain.JetShaftRPMFeedback() );
        EXPECT_EQ( Stopped.JetRPMBipolar(), powertrain.JetShaftEquivalentElectricMachineRPMFeedback() );
    }

    // Ask for Nominal RPM, in drive
    powertrain.Update( Nominal.JetRPM, GearboxState::Drive, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

    // No gearbox, so we expect the EM output to go straight to the Demand, but the Shaft Engagement feedback remains Neutral as we haven't spun up yet
    ElectricMachine expectedElecticMachineOutput{ ElectricMachineMode::RPM, Nominal.Power(), Nominal.ElectricMachineRPM(), TorqueBipolar::NotFitted };
    EXPECT_EQ( expectedElecticMachineOutput, powertrain.ElectricMachine() );
    EXPECT_EQ( Nominal.Throttle(), powertrain.ThrottleOutput() );
    EXPECT_EQ( GearboxState::NotFitted, powertrain.PhysicalGearboxOutput() );
    EXPECT_EQ( GearboxState::Neutral, powertrain.ShaftEngagementFeedback() );

    // Update the Feedbacks to match the outputs, and Update again
    electricMachineModeFeedback = ElectricMachineMode::RPM;
    powertrain.UpdateElectricMachineFeedback( electricMachineModeFeedback, Nominal.ElectricMachineRPM(), PowerUltraHighBipolar::NotFitted );
    powertrain.UpdateJetShaftFeedback( Nominal.JetRPM );
    powertrain.Update( Nominal.JetRPM, GearboxState::Drive, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

    // Outputs should stay the same, but we expect the Shaft Engagement to go to Neutral
    EXPECT_EQ( electricMachineModeFeedback, powertrain.ElectricMachineModeFeedback() );
    EXPECT_EQ( Nominal.JetRPM, powertrain.JetShaftRPMFeedback() );
    EXPECT_EQ( Nominal.JetRPMBipolar(), powertrain.JetShaftEquivalentElectricMachineRPMFeedback() );
    EXPECT_EQ( expectedElecticMachineOutput, powertrain.ElectricMachine() );
    EXPECT_EQ( Nominal.Throttle(), powertrain.ThrottleOutput() );
    EXPECT_EQ( GearboxState::NotFitted, powertrain.PhysicalGearboxOutput() );
    EXPECT_EQ( GearboxState::Drive, powertrain.ShaftEngagementFeedback() );
}

TEST_F( TestElectricOnlyPowertrainNoGearbox, TestDisengageDrive )
{
    ElectricOnlyPowertrain powertrain;

    auto electricMachineModeFeedback = ElectricMachineMode::Off;

    // Same as Engage Drive
    {
        powertrain.UpdateElectricMachineFeedback( electricMachineModeFeedback, Stopped.ElectricMachineRPM(), PowerUltraHighBipolar::NotFitted );
        powertrain.UpdateJetShaftFeedback( Stopped.JetRPM );

        // Ask for Nominal RPM, in drive
        powertrain.Update( Nominal.JetRPM, GearboxState::Drive, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

        // No gearbox, so we expect the EM output to go straight to the Demand, but the Shaft Engagement feedback remains Neutral as we haven't spun up yet
        ElectricMachine expectedElecticMachineOutput{ ElectricMachineMode::RPM, Nominal.Power(), Nominal.ElectricMachineRPM(), TorqueBipolar::NotFitted };

        // Update the Feedbacks to match the outputs, and Update again
        electricMachineModeFeedback = ElectricMachineMode::RPM;
        powertrain.UpdateElectricMachineFeedback( electricMachineModeFeedback, Nominal.ElectricMachineRPM(), PowerUltraHighBipolar::NotFitted );
        powertrain.UpdateJetShaftFeedback( Nominal.JetRPM );
        powertrain.Update( Nominal.JetRPM, GearboxState::Drive, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

        // Outputs should stay the same, but we expect the Shaft Engagement to go to Neutral
        EXPECT_EQ( electricMachineModeFeedback, powertrain.ElectricMachineModeFeedback() );
        EXPECT_EQ( Nominal.JetRPM, powertrain.JetShaftRPMFeedback() );
        EXPECT_EQ( Nominal.JetRPMBipolar(), powertrain.JetShaftEquivalentElectricMachineRPMFeedback() );
        EXPECT_EQ( expectedElecticMachineOutput, powertrain.ElectricMachine() );
        EXPECT_EQ( Nominal.Throttle(), powertrain.ThrottleOutput() );
        EXPECT_EQ( GearboxState::NotFitted, powertrain.PhysicalGearboxOutput() );
        EXPECT_EQ( GearboxState::Drive, powertrain.ShaftEngagementFeedback() );
    }

    // Ask for Stopped RPM and Neutral
    powertrain.Update( Stopped.JetRPM, GearboxState::Neutral, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

    // No gearbox, so we expect the EM output to go straight to the Demand
    // Currently the Shaft Engagement feedback goes straight to Neutral even though we haven't spun down yet
    ElectricMachine expectedElecticMachineOutput{ ElectricMachineMode::Off, PowerUltraHighBipolar::NotFitted, RPMBipolar::NotFitted, TorqueBipolar::NotFitted };
    EXPECT_EQ( expectedElecticMachineOutput, powertrain.ElectricMachine() );
    EXPECT_EQ( Stopped.Throttle(), powertrain.ThrottleOutput() );
    EXPECT_EQ( GearboxState::NotFitted, powertrain.PhysicalGearboxOutput() );
    EXPECT_EQ( GearboxState::Neutral, powertrain.ShaftEngagementFeedback() );

    // Update the Feedbacks to match the outputs, and Update again
    powertrain.UpdateElectricMachineFeedback( electricMachineModeFeedback, Stopped.ElectricMachineRPM(), PowerUltraHighBipolar::NotFitted );
    powertrain.UpdateJetShaftFeedback( Stopped.JetRPM );
    powertrain.Update( Stopped.JetRPM, GearboxState::Neutral, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

    // Outputs should stay the same
    EXPECT_EQ( electricMachineModeFeedback, powertrain.ElectricMachineModeFeedback() );
    EXPECT_EQ( Stopped.JetRPM, powertrain.JetShaftRPMFeedback() );
    EXPECT_EQ( Stopped.JetRPMBipolar(), powertrain.JetShaftEquivalentElectricMachineRPMFeedback() );
    EXPECT_EQ( expectedElecticMachineOutput, powertrain.ElectricMachine() );
    EXPECT_EQ( Stopped.Throttle(), powertrain.ThrottleOutput() );
    EXPECT_EQ( GearboxState::NotFitted, powertrain.PhysicalGearboxOutput() );
    EXPECT_EQ( GearboxState::Neutral, powertrain.ShaftEngagementFeedback() );
}

TEST_F( TestElectricOnlyPowertrainNoGearbox, TestEngageBackflush )
{
    ElectricOnlyPowertrain powertrain;

    auto electricMachineModeFeedback = ElectricMachineMode::Off;
    const bool Backflush = true;

    // Set disengaged feedback
    {
        powertrain.UpdateElectricMachineFeedback( electricMachineModeFeedback, Stopped.ElectricMachineRPM(), PowerUltraHighBipolar::NotFitted );
        powertrain.UpdateJetShaftFeedback( Stopped.JetRPM );

        EXPECT_EQ( electricMachineModeFeedback, powertrain.ElectricMachineModeFeedback() );
        EXPECT_EQ( Stopped.JetRPM, powertrain.JetShaftRPMFeedback() );
        EXPECT_EQ( Stopped.JetRPMBipolar(), powertrain.JetShaftEquivalentElectricMachineRPMFeedback() );
    }

    // Ask for Nominal RPM, in drive
    powertrain.Update( Nominal.JetRPM, GearboxState::Backflush, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

    // No gearbox, so we expect the EM output to go straight to the Demand, but the Shaft Engagement feedback remains Neutral as we haven't spun up yet
    ElectricMachine expectedElecticMachineOutput{ ElectricMachineMode::RPM, PowerUltraHighBipolar::NotFitted, Nominal.ElectricMachineRPM( Backflush ), TorqueBipolar::NotFitted };
    EXPECT_EQ( expectedElecticMachineOutput, powertrain.ElectricMachine() );
    EXPECT_EQ( Nominal.Throttle(), powertrain.ThrottleOutput() );
    EXPECT_EQ( GearboxState::NotFitted, powertrain.PhysicalGearboxOutput() );
    EXPECT_EQ( GearboxState::Neutral, powertrain.ShaftEngagementFeedback() );

    // Update the Feedbacks to match the outputs, and Update again
    electricMachineModeFeedback = ElectricMachineMode::RPM;
    powertrain.UpdateElectricMachineFeedback( electricMachineModeFeedback, Nominal.ElectricMachineRPM( Backflush ), PowerUltraHighBipolar::NotFitted );
    powertrain.UpdateJetShaftFeedback( Nominal.JetRPM );
    powertrain.Update( Nominal.JetRPM, GearboxState::Backflush, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

    // Outputs should stay the same, but we expect the Shaft Engagement to go to Neutral
    EXPECT_EQ( electricMachineModeFeedback, powertrain.ElectricMachineModeFeedback() );
    EXPECT_EQ( Nominal.JetRPM, powertrain.JetShaftRPMFeedback() );
    EXPECT_EQ( Nominal.JetRPMBipolar( Backflush ), powertrain.JetShaftEquivalentElectricMachineRPMFeedback() );
    EXPECT_EQ( expectedElecticMachineOutput, powertrain.ElectricMachine() );
    EXPECT_EQ( Nominal.Throttle(), powertrain.ThrottleOutput() );
    EXPECT_EQ( GearboxState::NotFitted, powertrain.PhysicalGearboxOutput() );
    EXPECT_EQ( GearboxState::Backflush, powertrain.ShaftEngagementFeedback() );
}

TEST_F( TestElectricOnlyPowertrainNoGearbox, TestDisengageBackflush )
{
    ElectricOnlyPowertrain powertrain;

    auto electricMachineModeFeedback = ElectricMachineMode::Off;
    const bool Backflush = true;

    // Same as Engage Backflush
    {
        powertrain.UpdateElectricMachineFeedback( electricMachineModeFeedback, Stopped.ElectricMachineRPM(), PowerUltraHighBipolar::NotFitted );
        powertrain.UpdateJetShaftFeedback( Stopped.JetRPM );

        // Ask for Nominal RPM, in backflush
        powertrain.Update( Nominal.JetRPM, GearboxState::Backflush, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

        // No gearbox, so we expect the EM output to go straight to the Demand, but the Shaft Engagement feedback remains Neutral as we haven't spun up yet
        ElectricMachine expectedElecticMachineOutput{ ElectricMachineMode::RPM, PowerUltraHighBipolar::NotFitted, Nominal.ElectricMachineRPM( Backflush ), TorqueBipolar::NotFitted };

        // Update the Feedbacks to match the outputs, and Update again
        electricMachineModeFeedback = ElectricMachineMode::RPM;
        powertrain.UpdateElectricMachineFeedback( electricMachineModeFeedback, Nominal.ElectricMachineRPM( Backflush ), PowerUltraHighBipolar::NotFitted );
        powertrain.UpdateJetShaftFeedback( Nominal.JetRPM );
        powertrain.Update( Nominal.JetRPM, GearboxState::Backflush, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

        // Outputs should stay the same, but we expect the Shaft Engagement to go to Neutral
        EXPECT_EQ( electricMachineModeFeedback, powertrain.ElectricMachineModeFeedback() );
        EXPECT_EQ( Nominal.JetRPM, powertrain.JetShaftRPMFeedback() );
        EXPECT_EQ( Nominal.JetRPMBipolar( Backflush ), powertrain.JetShaftEquivalentElectricMachineRPMFeedback() );
        EXPECT_EQ( expectedElecticMachineOutput, powertrain.ElectricMachine() );
        EXPECT_EQ( Nominal.Throttle(), powertrain.ThrottleOutput() );
        EXPECT_EQ( GearboxState::NotFitted, powertrain.PhysicalGearboxOutput() );
        EXPECT_EQ( GearboxState::Backflush, powertrain.ShaftEngagementFeedback() );
    }

    // Ask for Stopped RPM and Neutral
    powertrain.Update( Stopped.JetRPM, GearboxState::Neutral, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

    // No gearbox, so we expect the EM output to go straight to the Demand
    // Currently the Shaft Engagement feedback goes straight to Neutral even though we haven't spun down yet
    ElectricMachine expectedElecticMachineOutput{ ElectricMachineMode::Off, PowerUltraHighBipolar::NotFitted, RPMBipolar::NotFitted, TorqueBipolar::NotFitted };
    EXPECT_EQ( expectedElecticMachineOutput, powertrain.ElectricMachine() );
    EXPECT_EQ( Stopped.Throttle(), powertrain.ThrottleOutput() );
    EXPECT_EQ( GearboxState::NotFitted, powertrain.PhysicalGearboxOutput() );
    EXPECT_EQ( GearboxState::Neutral, powertrain.ShaftEngagementFeedback() );

    // Update the Feedbacks to match the outputs, and Update again
    powertrain.UpdateElectricMachineFeedback( electricMachineModeFeedback, Stopped.ElectricMachineRPM(), PowerUltraHighBipolar::NotFitted );
    powertrain.UpdateJetShaftFeedback( Stopped.JetRPM );
    powertrain.Update( Stopped.JetRPM, GearboxState::Neutral, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

    // Outputs should stay the same
    EXPECT_EQ( electricMachineModeFeedback, powertrain.ElectricMachineModeFeedback() );
    EXPECT_EQ( Stopped.JetRPM, powertrain.JetShaftRPMFeedback() );
    EXPECT_EQ( Stopped.JetRPMBipolar(), powertrain.JetShaftEquivalentElectricMachineRPMFeedback() );
    EXPECT_EQ( expectedElecticMachineOutput, powertrain.ElectricMachine() );
    EXPECT_EQ( Stopped.Throttle(), powertrain.ThrottleOutput() );
    EXPECT_EQ( GearboxState::NotFitted, powertrain.PhysicalGearboxOutput() );
    EXPECT_EQ( GearboxState::Neutral, powertrain.ShaftEngagementFeedback() );
}

TEST_F( TestElectricOnlyPowertrainNoGearbox, TestShaftBrakeShiftInhibit )
{
    ElectricOnlyPowertrain powertrain;
    powertrain.Update( Stopped.JetRPM, GearboxState::Neutral, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

    EXPECT_FALSE( powertrain.ShiftWouldBeInhibited() );
    MockShaftBrakeManager::ShiftInhibit = true;
    EXPECT_TRUE( powertrain.ShiftWouldBeInhibited() );

    powertrain.Update( Nominal.JetRPM, GearboxState::Drive, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

    EXPECT_TRUE( powertrain.ShiftWouldBeInhibited() );
    EXPECT_EQ( 1, powertrain.ElectricOnlyGearboxShiftInhibitCount() );
}

TEST_F( TestElectricOnlyPowertrainNoGearbox, TestHighThrottleEngageShiftInhibit )
{
    ElectricOnlyPowertrain powertrain;
    // Set disengaged feedback
    {
        powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::Off, Stopped.ElectricMachineRPM(), PowerUltraHighBipolar::NotFitted );
        powertrain.UpdateJetShaftFeedback( Stopped.JetRPM );

        EXPECT_EQ( ElectricMachineMode::Off, powertrain.ElectricMachineModeFeedback() );
        EXPECT_EQ( Stopped.JetRPM, powertrain.JetShaftRPMFeedback() );
        EXPECT_EQ( Stopped.JetRPMBipolar(), powertrain.JetShaftEquivalentElectricMachineRPMFeedback() );

        powertrain.Update( Idle.JetRPM, GearboxState::Neutral, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );
    }

    // We are going to test against MaximumRPM, 100%, so it doesn't matter what this value is as long as it's not NotFitted.
    MockParameters::ThrottleOutputEngageLimitParam = PercentageUnipolar::FromConstant( 50 );

    EXPECT_FALSE( powertrain.ShiftWouldBeInhibited() );
    EXPECT_EQ( 0, powertrain.ElectricOnlyGearboxShiftInhibitCount() );

    // Ask for Maximum RPM, still in neutral
    powertrain.Update( JetShaftRPM{ MaximumRPM }, GearboxState::Neutral, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

    EXPECT_TRUE( powertrain.ShiftWouldBeInhibited() );
    EXPECT_EQ( 0, powertrain.ElectricOnlyGearboxShiftInhibitCount() );

    // Try to shift to Drive
    powertrain.Update( JetShaftRPM{ MaximumRPM }, GearboxState::Drive, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

    EXPECT_TRUE( powertrain.ShiftWouldBeInhibited() );
    EXPECT_EQ( 1, powertrain.ElectricOnlyGearboxShiftInhibitCount() );
}

TEST_F( TestElectricOnlyPowertrainNoGearbox, TestHighThrottleDisengageShiftInhibit )
{
    ElectricOnlyPowertrain powertrain;
    auto electricMachineModeFeedback = ElectricMachineMode::Off;

    // Same as Engage Drive
    {
        powertrain.UpdateElectricMachineFeedback( electricMachineModeFeedback, Stopped.ElectricMachineRPM(), PowerUltraHighBipolar::NotFitted );
        powertrain.UpdateJetShaftFeedback( Stopped.JetRPM );

        // Ask for Nominal RPM, in drive
        powertrain.Update( Nominal.JetRPM, GearboxState::Drive, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

        // No gearbox, so we expect the EM output to go straight to the Demand, but the Shaft Engagement feedback remains Neutral as we haven't spun up yet
        ElectricMachine expectedElecticMachineOutput{ ElectricMachineMode::RPM, PowerUltraHighBipolar::NotFitted, Nominal.ElectricMachineRPM(), TorqueBipolar::NotFitted };

        // Update the Feedbacks to match the outputs, and Update again
        electricMachineModeFeedback = ElectricMachineMode::RPM;
        powertrain.UpdateElectricMachineFeedback( electricMachineModeFeedback, Nominal.ElectricMachineRPM(), PowerUltraHighBipolar::NotFitted );
        powertrain.UpdateJetShaftFeedback( Nominal.JetRPM );
        powertrain.Update( Nominal.JetRPM, GearboxState::Drive, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

        // Outputs should stay the same, but we expect the Shaft Engagement to go to Neutral
        EXPECT_EQ( electricMachineModeFeedback, powertrain.ElectricMachineModeFeedback() );
        EXPECT_EQ( Nominal.JetRPM, powertrain.JetShaftRPMFeedback() );
        EXPECT_EQ( Nominal.JetRPMBipolar(), powertrain.JetShaftEquivalentElectricMachineRPMFeedback() );
        // We only compare the RPMs here because powertrain.Update() will set the EM's Power according to the impeller rating.
        EXPECT_EQ( expectedElecticMachineOutput.RPM, powertrain.ElectricMachine().RPM );
        EXPECT_EQ( Nominal.Throttle(), powertrain.ThrottleOutput() );
        EXPECT_EQ( GearboxState::NotFitted, powertrain.PhysicalGearboxOutput() );
        EXPECT_EQ( GearboxState::Drive, powertrain.ShaftEngagementFeedback() );
    }

    // NominalRPM is 1000/1500RPM: 2/3 or 66.66...%. Set the test up so we can shift to N at Nominal but no higher
    MockParameters::ThrottleOutputDisengageLimitParam = PercentageUnipolar::FromConstant( 67 );

    EXPECT_FALSE( powertrain.ShiftWouldBeInhibited() );
    EXPECT_EQ( 0, powertrain.ElectricOnlyGearboxShiftInhibitCount() );

    // Ask for Maximum RPM, still in drive
    powertrain.Update( JetShaftRPM{ MaximumRPM }, GearboxState::Drive, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

    EXPECT_TRUE( powertrain.ShiftWouldBeInhibited() );
    EXPECT_EQ( 0, powertrain.ElectricOnlyGearboxShiftInhibitCount() );

    // Try to shift to Neutral
    powertrain.Update( JetShaftRPM{ MaximumRPM }, GearboxState::Neutral, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

    EXPECT_TRUE( powertrain.ShiftWouldBeInhibited() );
    EXPECT_EQ( 1, powertrain.ElectricOnlyGearboxShiftInhibitCount() );
}

class TestElectricOnlyPowertrainWithGearbox : public testing::Test
{
public:
    TestElectricOnlyPowertrainWithGearbox()
    {
        MockParameters::IdleRPMParam = Idle.JetRPM.Value;
        MockParameters::MaximumRPMParam = MaximumRPM;
        MockParameters::ThrottleOutputEngageLimitParam = MaximumEngage.Throttle().Value;
        MockParameters::ThrottleOutputDisengageLimitParam = MaximumDisengage.Throttle().Value;
        MockParameters::ElectricMachineCouplingParam = ElectricMachineCoupling::Gearbox;

        MockParameters::GearboxDriveRatioParam = Convert::FloatTo<RatioHigh>( DriveRatio );
        MockParameters::GearboxBackflushRatioParam = Convert::FloatTo<RatioHigh>( BackflushRatio );
        // These tests assume Gearbox Backflush
        // EM Backflush with a Gearbox is not tested yet as it is unlikely to be needed
        MockParameters::GearboxBackflushIsFittedParam = true;
        MockShaftBrakeManager::ShiftInhibit = false;

        GearboxManagerHelper.ResetTest( GearboxOutputType::TwoSolenoid, GearboxFeedbackType::TwoSignal );
        GearboxManagerHelper.SetFeedback( GearboxState::NotFitted );
        GearboxManagerHelper.SetState( GearboxState::NotFitted );
    }

    ~TestElectricOnlyPowertrainWithGearbox()
    {
        MockShaftBrakeManager::ShiftInhibit = false;
    }

    // Ratio of 0.5 - Jet Shaft spins twice as fast as the EM
    static constexpr auto DriveRatio = 0.5f;
    // Ratio of 2.0 - EM spins twice as fast as the Jet Shaft
    static constexpr auto BackflushRatio = 2.0f;

    struct PowertrainState
    {
        JetShaftRPM JetRPM;

        RPMBipolar ElectricMachineRPM( bool backflush = false ) const
        {
            // Assumes gearbox backflush
            const auto ratio = ( backflush ) ? BackflushRatio : DriveRatio;
            return Convert::FloatTo<RPMBipolar>( ratio * Convert::ToFloat( JetRPM.Value ) );
        }

        JetShaftRPMBipolar JetRPMBipolar( bool backflush = false ) const
        {
            if ( backflush )
            {
                return JetShaftRPMBipolar{ -1 * Convert::TypeTo<RPMBipolar>( JetRPM.Value ) };
            }
            else
            {

                return JetShaftRPMBipolar{ Convert::TypeTo<RPMBipolar>( JetRPM.Value ) };
            }
        }

        LinearThrottle Throttle() const
        {
            return LinearThrottle{ Convert::ScaleTo<PercentageUnipolar>( JetRPM.Value, Idle.JetRPM.Value, MaximumRPM ) };
        }

        PowerUltraHighBipolar Power() const
        {
            float power = powf( Convert::ToFloat( JetRPM.Value ) / 1000, 3 ) * Convert::ToFloat( MockParameters::ImpellerRatingAt1000Param );
            return Convert::FloatTo<PowerUltraHighBipolar>( power );
        }
    };

    static constexpr auto MaximumRPM = Convert::ConstantTo<RPM>( 1500 );

    static constexpr PowertrainState Stopped{ JetShaftRPM{ 0 } };
    static constexpr PowertrainState Idle{ JetShaftRPM{ 500 } };
    static constexpr PowertrainState Nominal{ JetShaftRPM{ 1000 } };
    static constexpr PowertrainState MaximumEngage{ JetShaftRPM{ 750 } };
    static constexpr PowertrainState MaximumDisengage{ JetShaftRPM{ 800 } };

    static constexpr auto InGearRPMThreshold = JetShaftRPM{ Convert::ConstantTo<RPM>( 400 ) };
    static constexpr auto InBackflushRPMThreshold = Convert::ConstantTo<RPMBipolar>( -400 );
    static constexpr bool ZTESHasNotBeenActiveRecently = false;

    GearboxManagerTestHelper GearboxManagerHelper;
};

TEST_F( TestElectricOnlyPowertrainWithGearbox, TestInitial )
{
    ElectricOnlyPowertrain powertrain;

    const auto electricMachineModeFeedback = ElectricMachineMode::Off;

    powertrain.UpdateElectricMachineFeedback( electricMachineModeFeedback, Stopped.ElectricMachineRPM(), PowerUltraHighBipolar::NotFitted );
    powertrain.UpdateJetShaftFeedback( Stopped.JetRPM );

    EXPECT_EQ( electricMachineModeFeedback, powertrain.ElectricMachineModeFeedback() );
    EXPECT_EQ( Stopped.JetRPM, powertrain.JetShaftRPMFeedback() );

    EXPECT_EQ( Stopped.JetRPMBipolar(), powertrain.JetShaftEquivalentElectricMachineRPMFeedback() );

    powertrain.Update( Stopped.JetRPM, GearboxState::Neutral, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

    ElectricMachine expectedElecticMachineOutput{ ElectricMachineMode::Off, PowerUltraHighBipolar::NotFitted, RPMBipolar::NotFitted, TorqueBipolar::NotFitted };
    EXPECT_EQ( expectedElecticMachineOutput, powertrain.ElectricMachine() );

    EXPECT_EQ( LinearThrottle{ Zero<PercentageUnipolar> }, powertrain.ThrottleOutput() );
    EXPECT_EQ( GearboxState::Neutral, powertrain.PhysicalGearboxOutput() );
    EXPECT_EQ( GearboxState::Neutral, powertrain.ShaftEngagementFeedback() );
}

TEST_F( TestElectricOnlyPowertrainWithGearbox, TestElectricMachineFeedback )
{
    ElectricOnlyPowertrain powertrain;
    // This test doesn't use the helpers just to avoid any logic errors carried over from the code under test
    static_assert( DriveRatio == 0.5, "Invalid assumption in test" );

    // Entering Drive - should use drive ratios for everything
    powertrain.Update( Nominal.JetRPM, GearboxState::Drive, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );
    powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::RPM, RPMBipolar{ 0 }, PowerUltraHighBipolar{ 0 } );
    EXPECT_EQ( JetShaftRPMBipolar{ 0 }, powertrain.JetShaftEquivalentElectricMachineRPMFeedback() );

    powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::RPM, RPMBipolar{ 500 }, PowerUltraHighBipolar{ 0 } );
    EXPECT_EQ( JetShaftRPMBipolar{ 1000 }, powertrain.JetShaftEquivalentElectricMachineRPMFeedback() );

    // EM in reverse, should get that through in the feedback
    powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::RPM, RPMBipolar{ -1000 }, PowerUltraHighBipolar{ 0 } );
    EXPECT_EQ( JetShaftRPMBipolar{ -2000 }, powertrain.JetShaftEquivalentElectricMachineRPMFeedback() );

    static_assert( BackflushRatio == 2.0, "Invalid assumption in test" );

    // Entering Backflush - should use drive ratios for everything
    powertrain.Update( Nominal.JetRPM, GearboxState::Backflush, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );
    powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::RPM, RPMBipolar{ 0 }, PowerUltraHighBipolar{ 0 } );
    EXPECT_EQ( JetShaftRPMBipolar{ 0 }, powertrain.JetShaftEquivalentElectricMachineRPMFeedback() );

    powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::RPM, RPMBipolar{ 1000 }, PowerUltraHighBipolar{ 0 } );
    EXPECT_EQ( JetShaftRPMBipolar{ 500 }, powertrain.JetShaftEquivalentElectricMachineRPMFeedback() );

    // EM in reverse, should get that through in the feedback
    powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::RPM, RPMBipolar{ -2000 }, PowerUltraHighBipolar{ 0 } );
    EXPECT_EQ( JetShaftRPMBipolar{ -1000 }, powertrain.JetShaftEquivalentElectricMachineRPMFeedback() );
}

TEST_F( TestElectricOnlyPowertrainWithGearbox, TestEngageDrive )
{
    ElectricOnlyPowertrain powertrain;

    auto electricMachineModeFeedback = ElectricMachineMode::Off;

    powertrain.UpdateElectricMachineFeedback( electricMachineModeFeedback, Stopped.ElectricMachineRPM(), PowerUltraHighBipolar::NotFitted );
    powertrain.UpdateJetShaftFeedback( Stopped.JetRPM );

    EXPECT_EQ( electricMachineModeFeedback, powertrain.ElectricMachineModeFeedback() );
    EXPECT_EQ( Stopped.JetRPM, powertrain.JetShaftRPMFeedback() );

    EXPECT_EQ( Stopped.JetRPMBipolar(), powertrain.JetShaftEquivalentElectricMachineRPMFeedback() );

    // Ask for Nominal RPM, in drive
    powertrain.Update( Nominal.JetRPM, GearboxState::Drive, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

    // Should first spin the EM up to the engage RPM
    ElectricMachine expectedElecticMachineOutput{ ElectricMachineMode::RPM, MaximumEngage.Power(), MaximumEngage.ElectricMachineRPM(), TorqueBipolar::NotFitted };
    EXPECT_EQ( expectedElecticMachineOutput, powertrain.ElectricMachine() );
    EXPECT_EQ( MaximumEngage.Throttle(), powertrain.ThrottleOutput() );
    EXPECT_EQ( GearboxState::Neutral, powertrain.PhysicalGearboxOutput() );
    EXPECT_EQ( GearboxState::Neutral, powertrain.ShaftEngagementFeedback() );

    // Update EM feedback to demanded speed
    electricMachineModeFeedback = ElectricMachineMode::RPM;
    powertrain.UpdateElectricMachineFeedback( electricMachineModeFeedback, MaximumEngage.ElectricMachineRPM(), PowerUltraHighBipolar::NotFitted );
    powertrain.UpdateJetShaftFeedback( MaximumEngage.JetRPM );

    powertrain.Update( Nominal.JetRPM, GearboxState::Drive, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

    // Now expect Gearbox demand = Drive
    EXPECT_EQ( expectedElecticMachineOutput, powertrain.ElectricMachine() );
    EXPECT_EQ( MaximumEngage.Throttle(), powertrain.ThrottleOutput() );
    EXPECT_EQ( GearboxState::Drive, powertrain.PhysicalGearboxOutput() );
    EXPECT_EQ( GearboxState::Neutral, powertrain.ShaftEngagementFeedback() );

    // Gearbox engages
    GearboxManagerHelper.SetFeedback( GearboxState::Drive );
    GearboxManagerHelper.SetState( GearboxState::Drive );

    powertrain.Update( Nominal.JetRPM, GearboxState::Drive, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

    // Now expect nominal RPM
    expectedElecticMachineOutput.RPM = Nominal.ElectricMachineRPM();
    expectedElecticMachineOutput.Power = Nominal.Power();
    EXPECT_EQ( expectedElecticMachineOutput, powertrain.ElectricMachine() );
    EXPECT_EQ( Nominal.Throttle(), powertrain.ThrottleOutput() );
    EXPECT_EQ( GearboxState::Drive, powertrain.PhysicalGearboxOutput() );
    EXPECT_EQ( GearboxState::Drive, powertrain.ShaftEngagementFeedback() );
}

TEST_F( TestElectricOnlyPowertrainWithGearbox, TestDisengageDrive )
{
    ElectricOnlyPowertrain powertrain;

    auto electricMachineModeFeedback = ElectricMachineMode::Off;

    // Same as Engage Drive
    {
        powertrain.UpdateElectricMachineFeedback( electricMachineModeFeedback, Stopped.ElectricMachineRPM(), PowerUltraHighBipolar::NotFitted );
        powertrain.UpdateJetShaftFeedback( Stopped.JetRPM );

        // Ask for Nominal RPM, in drive
        powertrain.Update( Nominal.JetRPM, GearboxState::Drive, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

        // Update EM feedback to demanded speed
        electricMachineModeFeedback = ElectricMachineMode::RPM;
        powertrain.UpdateElectricMachineFeedback( electricMachineModeFeedback, MaximumEngage.ElectricMachineRPM(), MaximumEngage.Power() );
        powertrain.UpdateJetShaftFeedback( MaximumEngage.JetRPM );
        powertrain.Update( Nominal.JetRPM, GearboxState::Drive, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

        // Gearbox engages
        GearboxManagerHelper.SetFeedback( GearboxState::Drive );
        GearboxManagerHelper.SetState( GearboxState::Drive );
        powertrain.Update( Nominal.JetRPM, GearboxState::Drive, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

        // Now expect nominal RPM
        ElectricMachine expectedElecticMachineOutput{ ElectricMachineMode::RPM, Nominal.Power(), Nominal.ElectricMachineRPM(), TorqueBipolar::NotFitted };
        EXPECT_EQ( expectedElecticMachineOutput, powertrain.ElectricMachine() );
        EXPECT_EQ( Nominal.Throttle(), powertrain.ThrottleOutput() );
        EXPECT_EQ( GearboxState::Drive, powertrain.PhysicalGearboxOutput() );
        EXPECT_EQ( GearboxState::Drive, powertrain.ShaftEngagementFeedback() );

        powertrain.UpdateElectricMachineFeedback( electricMachineModeFeedback, Nominal.ElectricMachineRPM(), Nominal.Power() );
        powertrain.UpdateJetShaftFeedback( Nominal.JetRPM );
    }

    {
        powertrain.Update( Stopped.JetRPM, GearboxState::Neutral, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

    // Should first spin the EM to idle
    ElectricMachine expectedElecticMachineOutput{ ElectricMachineMode::RPM, Idle.Power(), Idle.ElectricMachineRPM(), TorqueBipolar::NotFitted };
    EXPECT_EQ( expectedElecticMachineOutput, powertrain.ElectricMachine() );
    EXPECT_EQ( Idle.Throttle(), powertrain.ThrottleOutput() );
    EXPECT_EQ( GearboxState::Drive, powertrain.PhysicalGearboxOutput() );
    EXPECT_EQ( GearboxState::Drive, powertrain.ShaftEngagementFeedback() );

    // Update EM feedback to demanded speed
    electricMachineModeFeedback = ElectricMachineMode::RPM;
    powertrain.UpdateElectricMachineFeedback( electricMachineModeFeedback, Idle.ElectricMachineRPM(), Idle.Power() );
    powertrain.UpdateJetShaftFeedback( Idle.JetRPM );

        powertrain.Update( Stopped.JetRPM, GearboxState::Neutral, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );
        // Now expect Gearbox demand = Neutral
        EXPECT_EQ( expectedElecticMachineOutput, powertrain.ElectricMachine() );
        EXPECT_EQ( Idle.Throttle(), powertrain.ThrottleOutput() );
        EXPECT_EQ( GearboxState::Neutral, powertrain.PhysicalGearboxOutput() );
        EXPECT_EQ( GearboxState::Drive, powertrain.ShaftEngagementFeedback() );

        // Gearbox disengages
        GearboxManagerHelper.SetFeedback( GearboxState::Neutral );
        GearboxManagerHelper.SetState( GearboxState::Neutral );

        powertrain.Update( Stopped.JetRPM, GearboxState::Neutral, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );
    }

    {
        // Now expect the EM to stop
        ElectricMachine expectedElecticMachineOutput{ ElectricMachineMode::Off, PowerUltraHighBipolar::NotFitted, RPMBipolar::NotFitted, TorqueBipolar::NotFitted };
        EXPECT_EQ( expectedElecticMachineOutput, powertrain.ElectricMachine() );
        EXPECT_EQ( Stopped.Throttle(), powertrain.ThrottleOutput() );
        EXPECT_EQ( GearboxState::Neutral, powertrain.PhysicalGearboxOutput() );
        EXPECT_EQ( GearboxState::Neutral, powertrain.ShaftEngagementFeedback() );
    }
}

TEST_F( TestElectricOnlyPowertrainWithGearbox, TestEngageBackflush )
{
    ElectricOnlyPowertrain powertrain;

    auto electricMachineModeFeedback = ElectricMachineMode::Off;
    const bool Backflush = true;

    powertrain.UpdateElectricMachineFeedback( electricMachineModeFeedback, Stopped.ElectricMachineRPM( Backflush ), PowerUltraHighBipolar::NotFitted );
    powertrain.UpdateJetShaftFeedback( Stopped.JetRPM );

    EXPECT_EQ( electricMachineModeFeedback, powertrain.ElectricMachineModeFeedback() );
    EXPECT_EQ( Stopped.JetRPM, powertrain.JetShaftRPMFeedback() );

    EXPECT_EQ( Stopped.JetRPMBipolar(), powertrain.JetShaftEquivalentElectricMachineRPMFeedback() );

    // Ask for Nominal RPM, in Backflush
    powertrain.Update( Nominal.JetRPM, GearboxState::Backflush, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

    // Should first spin the EM up to the engage RPM
    ElectricMachine expectedElecticMachineOutput{ ElectricMachineMode::RPM, PowerUltraHighBipolar::NotFitted, MaximumEngage.ElectricMachineRPM( Backflush ), TorqueBipolar::NotFitted };
    EXPECT_EQ( expectedElecticMachineOutput, powertrain.ElectricMachine() );
    EXPECT_EQ( MaximumEngage.Throttle(), powertrain.ThrottleOutput() );
    EXPECT_EQ( GearboxState::Neutral, powertrain.PhysicalGearboxOutput() );
    EXPECT_EQ( GearboxState::Neutral, powertrain.ShaftEngagementFeedback() );

    // Update EM feedback to demanded speed
    electricMachineModeFeedback = ElectricMachineMode::RPM;
    powertrain.UpdateElectricMachineFeedback( electricMachineModeFeedback, MaximumEngage.ElectricMachineRPM( Backflush ), PowerUltraHighBipolar::NotFitted );
    powertrain.UpdateJetShaftFeedback( MaximumEngage.JetRPM );

    powertrain.Update( Nominal.JetRPM, GearboxState::Backflush, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

    // Now expect Gearbox demand Backflush
    EXPECT_EQ( expectedElecticMachineOutput, powertrain.ElectricMachine() );
    EXPECT_EQ( MaximumEngage.Throttle(), powertrain.ThrottleOutput() );
    EXPECT_EQ( GearboxState::Backflush, powertrain.PhysicalGearboxOutput() );
    EXPECT_EQ( GearboxState::Neutral, powertrain.ShaftEngagementFeedback() );

    // Gearbox engages
    GearboxManagerHelper.SetFeedback( GearboxState::Backflush );
    GearboxManagerHelper.SetState( GearboxState::Backflush );

    powertrain.Update( Nominal.JetRPM, GearboxState::Backflush, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

    // Now expect nominal RPM
    expectedElecticMachineOutput.RPM = Nominal.ElectricMachineRPM( Backflush );
    expectedElecticMachineOutput.Power = PowerUltraHighBipolar::NotFitted;
    EXPECT_EQ( expectedElecticMachineOutput, powertrain.ElectricMachine() );
    EXPECT_EQ( Nominal.Throttle(), powertrain.ThrottleOutput() );
    EXPECT_EQ( GearboxState::Backflush, powertrain.PhysicalGearboxOutput() );
    EXPECT_EQ( GearboxState::Backflush, powertrain.ShaftEngagementFeedback() );
}

TEST_F( TestElectricOnlyPowertrainWithGearbox, TestDisengageBackflush )
{
    ElectricOnlyPowertrain powertrain;

    auto electricMachineModeFeedback = ElectricMachineMode::Off;
    const bool Backflush = true;

    // Same as Engage Backflush
    {
        powertrain.UpdateElectricMachineFeedback( electricMachineModeFeedback, Stopped.ElectricMachineRPM(), PowerUltraHighBipolar::NotFitted );
        powertrain.UpdateJetShaftFeedback( Stopped.JetRPM );

        // Ask for Nominal RPM, backflush
        powertrain.Update( Nominal.JetRPM, GearboxState::Backflush, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );


        // Update EM feedback to demanded speed
        electricMachineModeFeedback = ElectricMachineMode::RPM;
        powertrain.UpdateElectricMachineFeedback( electricMachineModeFeedback, MaximumEngage.ElectricMachineRPM( Backflush ), PowerUltraHighBipolar::NotFitted );
        powertrain.UpdateJetShaftFeedback( MaximumEngage.JetRPM );
        powertrain.Update( Nominal.JetRPM, GearboxState::Backflush, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

        // Gearbox engages
        GearboxManagerHelper.SetFeedback( GearboxState::Backflush );
        GearboxManagerHelper.SetState( GearboxState::Backflush );
        powertrain.Update( Nominal.JetRPM, GearboxState::Backflush, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

        // Now expect nominal RPM
        ElectricMachine expectedElecticMachineOutput{ ElectricMachineMode::RPM, PowerUltraHighBipolar::NotFitted, Nominal.ElectricMachineRPM( Backflush ), TorqueBipolar::NotFitted };
        EXPECT_EQ( expectedElecticMachineOutput, powertrain.ElectricMachine() );
        EXPECT_EQ( Nominal.Throttle(), powertrain.ThrottleOutput() );
        EXPECT_EQ( GearboxState::Backflush, powertrain.PhysicalGearboxOutput() );
        EXPECT_EQ( GearboxState::Backflush, powertrain.ShaftEngagementFeedback() );

        powertrain.UpdateElectricMachineFeedback( electricMachineModeFeedback, Nominal.ElectricMachineRPM(), PowerUltraHighBipolar::NotFitted );
        powertrain.UpdateJetShaftFeedback( Nominal.JetRPM );
    }

    {
        powertrain.Update( Stopped.JetRPM, GearboxState::Neutral, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

        // Should first spin the EM to idle
        ElectricMachine expectedElecticMachineOutput{ ElectricMachineMode::RPM, PowerUltraHighBipolar::NotFitted, Idle.ElectricMachineRPM( Backflush ), TorqueBipolar::NotFitted };
        EXPECT_EQ( expectedElecticMachineOutput, powertrain.ElectricMachine() );
        EXPECT_EQ( Idle.Throttle(), powertrain.ThrottleOutput() );
        EXPECT_EQ( GearboxState::Backflush, powertrain.PhysicalGearboxOutput() );
        EXPECT_EQ( GearboxState::Backflush, powertrain.ShaftEngagementFeedback() );

    // Update EM feedback to demanded speed
    electricMachineModeFeedback = ElectricMachineMode::RPM;
    powertrain.UpdateElectricMachineFeedback( electricMachineModeFeedback, Idle.ElectricMachineRPM( Backflush ), PowerUltraHighBipolar::NotFitted );
    powertrain.UpdateJetShaftFeedback( Idle.JetRPM );

        powertrain.Update( Stopped.JetRPM, GearboxState::Neutral, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );
        // Now expect Gearbox demand = Neutral
        EXPECT_EQ( expectedElecticMachineOutput, powertrain.ElectricMachine() );
        EXPECT_EQ( Idle.Throttle(), powertrain.ThrottleOutput() );
        EXPECT_EQ( GearboxState::Neutral, powertrain.PhysicalGearboxOutput() );
        EXPECT_EQ( GearboxState::Backflush, powertrain.ShaftEngagementFeedback() );

        // Gearbox disengages
        GearboxManagerHelper.SetFeedback( GearboxState::Neutral );
        GearboxManagerHelper.SetState( GearboxState::Neutral );

        powertrain.Update( Stopped.JetRPM, GearboxState::Neutral, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );
    }

    {
        // Now expect the EM to stop
        ElectricMachine expectedElecticMachineOutput{ ElectricMachineMode::Off, PowerUltraHighBipolar::NotFitted, RPMBipolar::NotFitted, TorqueBipolar::NotFitted };
        EXPECT_EQ( expectedElecticMachineOutput, powertrain.ElectricMachine() );
        EXPECT_EQ( Stopped.Throttle(), powertrain.ThrottleOutput() );
        EXPECT_EQ( GearboxState::Neutral, powertrain.PhysicalGearboxOutput() );
        EXPECT_EQ( GearboxState::Neutral, powertrain.ShaftEngagementFeedback() );
    }
}

TEST_F( TestElectricOnlyPowertrainWithGearbox, TestShaftBrakeShiftInhibit )
{
    ElectricOnlyPowertrain powertrain;
    powertrain.Update( Stopped.JetRPM, GearboxState::Neutral, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

    EXPECT_FALSE( powertrain.ShiftWouldBeInhibited() );
    MockShaftBrakeManager::ShiftInhibit = true;
    EXPECT_TRUE( powertrain.ShiftWouldBeInhibited() );

    powertrain.Update( Nominal.JetRPM, GearboxState::Drive, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

    EXPECT_TRUE( powertrain.ShiftWouldBeInhibited() );
    // It's up to the GearboxManager to track these when there is a Gearbox fitted, so we expect this to be 0
    EXPECT_EQ( 0, powertrain.ElectricOnlyGearboxShiftInhibitCount() );
}

// This test cannot pass until we actually support this configuration in GearboxManager.
// Gearbox Manager's Throttle Inhibit is based only off the Physical, Diesel Throttle in Throttle Manager.
// For now, leave this test in so we can keep it compiling, but don't actually run it.
TEST_F( TestElectricOnlyPowertrainWithGearbox, DISABLED_TestHighThrottleEngageShiftInhibit )
{
    ElectricOnlyPowertrain powertrain;
    // Set disengaged feedback
    {
        powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::Off, Stopped.ElectricMachineRPM(), PowerUltraHighBipolar::NotFitted );
        powertrain.UpdateJetShaftFeedback( Stopped.JetRPM );

        EXPECT_EQ( ElectricMachineMode::Off, powertrain.ElectricMachineModeFeedback() );
        EXPECT_EQ( Stopped.JetRPM, powertrain.JetShaftRPMFeedback() );
        EXPECT_EQ( Stopped.JetRPMBipolar(), powertrain.JetShaftEquivalentElectricMachineRPMFeedback() );

        powertrain.Update( Idle.JetRPM, GearboxState::Neutral, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );
    }

    // We are going to test against MaximumRPM, 100%, so it doesn't matter what this value is as long as it's not NotFitted.
    MockParameters::ThrottleOutputEngageLimitParam = PercentageUnipolar::FromConstant( 50 );

    EXPECT_FALSE( powertrain.ShiftWouldBeInhibited() );
    EXPECT_EQ( 0, powertrain.ElectricOnlyGearboxShiftInhibitCount() );

    // Ask for Maximum RPM, still in neutral
    powertrain.Update( JetShaftRPM{ MaximumRPM }, GearboxState::Neutral, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

    EXPECT_TRUE( powertrain.ShiftWouldBeInhibited() );
    EXPECT_EQ( 0, powertrain.ElectricOnlyGearboxShiftInhibitCount() );

    // Try to shift to Drive
    powertrain.Update( JetShaftRPM{ MaximumRPM }, GearboxState::Drive, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

    EXPECT_TRUE( powertrain.ShiftWouldBeInhibited() );
    // It's up to the GearboxManager to track these when there is a Gearbox fitted, so we expect this to be 0
    EXPECT_EQ( 0, powertrain.ElectricOnlyGearboxShiftInhibitCount() );
}

// This test cannot pass until we actually support this configuration in GearboxManager.
// Gearbox Manager's Throttle Inhibit is based only off the Physical, Diesel Throttle in Throttle Manager.
// For now, leave this test in so we can keep it compiling, but don't actually run it.
TEST_F( TestElectricOnlyPowertrainWithGearbox, DISABLED_TestHighThrottleDisengageShiftInhibit )
{
    ElectricOnlyPowertrain powertrain;
    auto electricMachineModeFeedback = ElectricMachineMode::Off;

    // Same as Engage Drive
    {
        powertrain.UpdateElectricMachineFeedback( electricMachineModeFeedback, Stopped.ElectricMachineRPM(), PowerUltraHighBipolar::NotFitted );
        powertrain.UpdateJetShaftFeedback( Stopped.JetRPM );

        // Ask for Nominal RPM, in drive
        powertrain.Update( Nominal.JetRPM, GearboxState::Drive, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

        // No gearbox, so we expect the EM output to go straight to the Demand, but the Shaft Engagement feedback remains Neutral as we haven't spun up yet
        ElectricMachine expectedElecticMachineOutput{ ElectricMachineMode::RPM, PowerUltraHighBipolar::NotFitted, Nominal.ElectricMachineRPM(), TorqueBipolar::NotFitted };

        // Update the Feedbacks to match the outputs, and Update again
        electricMachineModeFeedback = ElectricMachineMode::RPM;
        powertrain.UpdateElectricMachineFeedback( electricMachineModeFeedback, Nominal.ElectricMachineRPM(), PowerUltraHighBipolar::NotFitted );
        powertrain.UpdateJetShaftFeedback( Nominal.JetRPM );
        powertrain.Update( Nominal.JetRPM, GearboxState::Drive, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

        // Outputs should stay the same, but we expect the Shaft Engagement to go to Neutral
        EXPECT_EQ( electricMachineModeFeedback, powertrain.ElectricMachineModeFeedback() );
        EXPECT_EQ( Nominal.JetRPM, powertrain.JetShaftRPMFeedback() );
        EXPECT_EQ( Nominal.JetRPMBipolar(), powertrain.JetShaftEquivalentElectricMachineRPMFeedback() );
        EXPECT_EQ( expectedElecticMachineOutput, powertrain.ElectricMachine() );
        EXPECT_EQ( Nominal.Throttle(), powertrain.ThrottleOutput() );
        EXPECT_EQ( GearboxState::NotFitted, powertrain.PhysicalGearboxOutput() );
        EXPECT_EQ( GearboxState::Drive, powertrain.ShaftEngagementFeedback() );
    }

    // NominalRPM is 1000/1500RPM: 2/3 or 66.66...%. Set the test up so we can shift to N at Nominal but no higher
    MockParameters::ThrottleOutputDisengageLimitParam = PercentageUnipolar::FromConstant( 67 );

    EXPECT_FALSE( powertrain.ShiftWouldBeInhibited() );
    EXPECT_EQ( 0, powertrain.ElectricOnlyGearboxShiftInhibitCount() );

    // Ask for Maximum RPM, still in drive
    powertrain.Update( JetShaftRPM{ MaximumRPM }, GearboxState::Drive, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

    EXPECT_TRUE( powertrain.ShiftWouldBeInhibited() );
    EXPECT_EQ( 0, powertrain.ElectricOnlyGearboxShiftInhibitCount() );

    // Try to shift to Neutral
    powertrain.Update( JetShaftRPM{ MaximumRPM }, GearboxState::Neutral, InGearRPMThreshold, ZTESHasNotBeenActiveRecently );

    EXPECT_TRUE( powertrain.ShiftWouldBeInhibited() );
    // It's up to the GearboxManager to track these when there is a Gearbox fitted, so we expect this to be 0
    EXPECT_EQ( 0, powertrain.ElectricOnlyGearboxShiftInhibitCount() );
}
