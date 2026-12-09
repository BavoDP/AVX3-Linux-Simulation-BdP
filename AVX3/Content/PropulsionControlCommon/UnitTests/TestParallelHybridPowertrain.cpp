/// Test the Propulsion Control Hybrid Powertrain class, and associated utility classes
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJTypes/Types.h"
#include "HamRTime/Physics/Physics.h"
#include "HJDataUtilities/Convert.h"
#include "ParallelHybridPowertrain.h"
#include "Dummies/GearboxManagerTestHelper.h"
#include "Dummies/MockPropulsionControlParameters.h"
#include "Dummies/MockJetModelManager.mock.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::RTE::Physics;
using namespace AVX3::PropulsionControl;
using namespace AVX3;

namespace
{
    void SetUpMocks()
    {
        // Throttle Lookup from real values from Aria:
        MockJetModelManager::InitialiseThrottleLookup(
            {
                Point2D{ 790.0f, 0.0f },
                Point2D{ 823.0f, 10.0f },
                Point2D{ 861.0f, 20.0f },
                Point2D{ 946.0f, 30.0f },
                Point2D{ 1041.0f, 40.0f },
                Point2D{ 1148.0f, 50.0f },
                Point2D{ 1235.0f, 60.0f },
                Point2D{ 1325.0f, 70.0f },
                Point2D{ 1621.0f, 82.0f },
                Point2D{ 1820.0f, 87.0f },
                Point2D{ 2545.0f, 100.0f }
            } );

        MockParameters::GearboxDriveRatioParam = Convert::ConstantTo<RatioHigh>( 0.884 );
        MockParameters::IdleRPMParam = Convert::ConstantTo<RPM>( 790 );
        MockParameters::MaximumRPMParam = Convert::ConstantTo<RPM>( 2545 );
        MockParameters::MaximumDieselOnlyRPMParam = Convert::ConstantTo<RPM>( 2100 );
        MockParameters::ImpellerRatingAt1000Param = HamJet::Data::Utilities::Convert::ConstantTo<PowerTremendouslyHighLong>( 35000 );
    }
}

class TestParallelHybridPowertrain : public testing::Test
{
public:
    TestParallelHybridPowertrain()
    {
        SetUpMocks();
    }

    static constexpr auto JetShaftSpeedThreshold = JetShaftRPM{ Convert::ConstantTo<RPM>( 400 ) };
    static constexpr auto MaximumElectricOnlyRPM = JetShaftRPM{ Convert::ConstantTo<RPM>( 1500 ) };

    static constexpr auto MatchedTorqueTolerance = TorqueBipolar::FromConstant( 50 );

    static constexpr bool ZTESHasNotBeenActiveRecently = false;

    GearboxManagerTestHelper GearboxManagerHelper;

};

TEST_F( TestParallelHybridPowertrain, TestHandoverDieselToElectric )
{
    ParallelHybridPowertrain powertrain( ElectricMachineCoupling::Direct );

    static constexpr auto transitionRPMBipolar = Convert::ConstantTo<RPMBipolar>( 1000 );
    static constexpr auto transitionJetShaftRPM = JetShaftRPM { Convert::ConstantTo<RPM>( 1000 ) };
    static auto jetShaftRPMOutput = JetShaftRPM { Convert::ConstantTo<RPM>( 1200 ) };
    static const auto transitionEngineRPM = EngineRPM{ Convert::MultiplyByRatio( transitionJetShaftRPM.Value, MockParameters::GearboxDriveRatioParam ) };
    static const auto torqueAtTransitionRPM = JetMechanics::JetShaftTorqueAtRPM( transitionJetShaftRPM );
    static const auto closeEnoughTorque = torqueAtTransitionRPM - MatchedTorqueTolerance;

    // Set-up the test: Gearbox in Drive, Electric Machine Off, Diesel spinning the shaft at 1000 RPM
    GearboxManagerHelper.ResetTest( GearboxOutputType::TwoSolenoid, GearboxFeedbackType::TwoSignal );
    GearboxManagerHelper.SetFeedback( GearboxState::Drive );
    GearboxManagerHelper.SetState( GearboxState::Drive );
    powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::Off, transitionRPMBipolar,
                                              Zero<TorqueBipolar>, Zero<PowerUltraHighBipolar> );
    powertrain.UpdateInternalCombustionFeedback( transitionEngineRPM );

    EXPECT_TRUE( powertrain.InDieselOnly() );
    EXPECT_FALSE( powertrain.ElectricTransmissionIsEngaged() );
    EXPECT_EQ( ElectricMachineMode::Off, powertrain.ElectricMachine().Mode );


    // Start the handover, jetShaftRPM is above the transition speed,
    // but we still expect to start priming the electric machine
    auto handoverStatus = powertrain.HandoverDieselToElectric( jetShaftRPMOutput,
                                                               transitionJetShaftRPM,
                                                               GearboxState::Drive,
                                                               JetShaftSpeedThreshold,
                                                               MatchedTorqueTolerance );
    // Initially expect to see the electric machine mode output set to Torque,
    // but with zero reference until the machine follows up on the mode change,
    EXPECT_EQ( ElectricMachineMode::Torque, powertrain.ElectricMachine().Mode );
    EXPECT_EQ( Zero<TorqueBipolar>, powertrain.ElectricMachine().Torque );
    EXPECT_EQ( GearboxState::Drive, powertrain.InternalCombustion().Gearbox );

    // Reported gearbox state must remain in Drive throughout
    EXPECT_EQ( PowertrainStatus::WaitingForThrottleRamp, handoverStatus );
    EXPECT_EQ( GearboxState::Drive, powertrain.ShaftEngagementFeedback() );


    // Set the machine mode feedback to torque and continue the ramp down - now expect to see a torque demand
    jetShaftRPMOutput = JetShaftRPM { Convert::ConstantTo<RPM>( 1100 ) };
    GearboxManagerHelper.SetState( powertrain.InternalCombustion().Gearbox );
    powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::Torque, transitionRPMBipolar,
                                              Zero<TorqueBipolar>, Zero<PowerUltraHighBipolar> );
    handoverStatus = powertrain.HandoverDieselToElectric( jetShaftRPMOutput,
                                                          transitionJetShaftRPM,
                                                          GearboxState::Drive,
                                                          JetShaftSpeedThreshold,
                                                          MatchedTorqueTolerance );

    EXPECT_EQ( PowertrainStatus::WaitingForThrottleRamp, handoverStatus );
    EXPECT_EQ( GearboxState::Drive, powertrain.ShaftEngagementFeedback() );
    EXPECT_EQ( GearboxState::Drive, powertrain.InternalCombustion().Gearbox );
    EXPECT_EQ( ElectricMachineMode::Torque, powertrain.ElectricMachine().Mode );
    EXPECT_EQ( torqueAtTransitionRPM, powertrain.ElectricMachine().Torque );


    // Let the EM ramp up the torque slowly. Gearbox should remain in Drive until we get CloseEnough
    // to the torque
    GearboxManagerHelper.SetState( powertrain.InternalCombustion().Gearbox );
    powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::Torque, transitionRPMBipolar,
                                              torqueAtTransitionRPM / 8, Zero<PowerUltraHighBipolar> );
    // Ramp is now complete
    jetShaftRPMOutput = transitionJetShaftRPM;
    handoverStatus = powertrain.HandoverDieselToElectric( jetShaftRPMOutput,
                                                          transitionJetShaftRPM,
                                                          GearboxState::Drive,
                                                          JetShaftSpeedThreshold,
                                                          MatchedTorqueTolerance );
    EXPECT_EQ( PowertrainStatus::WaitingForElectricMachine, handoverStatus );
    EXPECT_EQ( GearboxState::Drive, powertrain.ShaftEngagementFeedback() );
    EXPECT_EQ( GearboxState::Drive, powertrain.InternalCombustion().Gearbox );
    EXPECT_EQ( ElectricMachineMode::Torque, powertrain.ElectricMachine().Mode );
    EXPECT_EQ( torqueAtTransitionRPM, powertrain.ElectricMachine().Torque );


    // Continue ramping up Torque..
    GearboxManagerHelper.SetState( powertrain.InternalCombustion().Gearbox );
    powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::Torque, transitionRPMBipolar,
                                              torqueAtTransitionRPM / 4, Zero<PowerUltraHighBipolar> );
    handoverStatus = powertrain.HandoverDieselToElectric( jetShaftRPMOutput,
                                                          transitionJetShaftRPM,
                                                          GearboxState::Drive,
                                                          JetShaftSpeedThreshold,
                                                          MatchedTorqueTolerance );
    EXPECT_EQ( PowertrainStatus::WaitingForElectricMachine, handoverStatus );
    EXPECT_EQ( GearboxState::Drive, powertrain.ShaftEngagementFeedback() );
    EXPECT_EQ( GearboxState::Drive, powertrain.InternalCombustion().Gearbox );
    EXPECT_EQ( ElectricMachineMode::Torque, powertrain.ElectricMachine().Mode );
    EXPECT_EQ( torqueAtTransitionRPM, powertrain.ElectricMachine().Torque );


    // Continue ramping up Torque..
    GearboxManagerHelper.SetState( powertrain.InternalCombustion().Gearbox );
    powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::Torque, transitionRPMBipolar,
                                              torqueAtTransitionRPM / 2, Zero<PowerUltraHighBipolar> );
    handoverStatus = powertrain.HandoverDieselToElectric( jetShaftRPMOutput,
                                                          transitionJetShaftRPM,
                                                          GearboxState::Drive,
                                                          JetShaftSpeedThreshold,
                                                          MatchedTorqueTolerance );
    EXPECT_EQ( PowertrainStatus::WaitingForElectricMachine, handoverStatus );
    EXPECT_EQ( GearboxState::Drive, powertrain.ShaftEngagementFeedback() );
    EXPECT_EQ( GearboxState::Drive, powertrain.InternalCombustion().Gearbox );
    EXPECT_EQ( ElectricMachineMode::Torque, powertrain.ElectricMachine().Mode );
    EXPECT_EQ( torqueAtTransitionRPM, powertrain.ElectricMachine().Torque );


    // Now the EM torque is "close-enough" - gearbox demand should go to Neutral, EM remains in Torque mode
    // until the Gearbox has disengaged
    GearboxManagerHelper.SetState( powertrain.InternalCombustion().Gearbox );
    powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::Torque, transitionRPMBipolar,
                                              closeEnoughTorque, Zero<PowerUltraHighBipolar> );
    handoverStatus = powertrain.HandoverDieselToElectric( jetShaftRPMOutput,
                                                          transitionJetShaftRPM,
                                                          GearboxState::Drive,
                                                          JetShaftSpeedThreshold,
                                                          MatchedTorqueTolerance );
    EXPECT_EQ( PowertrainStatus::WaitingForGearboxDisengagement, handoverStatus );
    EXPECT_EQ( GearboxState::Drive, powertrain.ShaftEngagementFeedback() );
    EXPECT_EQ( GearboxState::Neutral, powertrain.InternalCombustion().Gearbox );
    EXPECT_EQ( ElectricMachineMode::Torque, powertrain.ElectricMachine().Mode );
    EXPECT_EQ( torqueAtTransitionRPM, powertrain.ElectricMachine().Torque );


    // Wait for GB to disengage..
    GearboxManagerHelper.SetState( powertrain.InternalCombustion().Gearbox );
    powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::Torque, transitionRPMBipolar,
                                              torqueAtTransitionRPM, Zero<PowerUltraHighBipolar> );
    handoverStatus = powertrain.HandoverDieselToElectric( jetShaftRPMOutput,
                                                          transitionJetShaftRPM,
                                                          GearboxState::Drive,
                                                          JetShaftSpeedThreshold,
                                                          MatchedTorqueTolerance );
    EXPECT_EQ( PowertrainStatus::WaitingForGearboxDisengagement, handoverStatus );
    EXPECT_EQ( GearboxState::Drive, powertrain.ShaftEngagementFeedback() );
    EXPECT_EQ( GearboxState::Neutral, powertrain.InternalCombustion().Gearbox );
    EXPECT_EQ( ElectricMachineMode::Torque, powertrain.ElectricMachine().Mode );
    EXPECT_EQ( torqueAtTransitionRPM, powertrain.ElectricMachine().Torque );


    // Gearbox goes to Neutral - now EM mode should change to RPM
    GearboxManagerHelper.SetFeedback( GearboxState::Neutral );

    GearboxManagerHelper.SetState( powertrain.InternalCombustion().Gearbox );
    powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::Torque, transitionRPMBipolar,
                                              torqueAtTransitionRPM, Zero<PowerUltraHighBipolar> );
    handoverStatus = powertrain.HandoverDieselToElectric( jetShaftRPMOutput,
                                                          transitionJetShaftRPM,
                                                          GearboxState::Drive,
                                                          JetShaftSpeedThreshold,
                                                          MatchedTorqueTolerance );
    EXPECT_EQ( PowertrainStatus::WaitingForElectricMachine, handoverStatus );
    EXPECT_EQ( GearboxState::Drive, powertrain.ShaftEngagementFeedback() );
    EXPECT_EQ( GearboxState::Neutral, powertrain.InternalCombustion().Gearbox );
    EXPECT_EQ( ElectricMachineMode::RPM, powertrain.ElectricMachine().Mode );
    EXPECT_EQ( transitionRPMBipolar, powertrain.ElectricMachine().RPM );


    // Wait for the EM mode to follow up...
    GearboxManagerHelper.SetState( powertrain.InternalCombustion().Gearbox );
    powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::Torque, transitionRPMBipolar,
                                              torqueAtTransitionRPM, Zero<PowerUltraHighBipolar> );
    handoverStatus = powertrain.HandoverDieselToElectric( jetShaftRPMOutput,
                                                          transitionJetShaftRPM,
                                                          GearboxState::Drive,
                                                          JetShaftSpeedThreshold,
                                                          MatchedTorqueTolerance );
    EXPECT_EQ( PowertrainStatus::WaitingForElectricMachine, handoverStatus );
    EXPECT_EQ( GearboxState::Drive, powertrain.ShaftEngagementFeedback() );
    EXPECT_EQ( GearboxState::Neutral, powertrain.InternalCombustion().Gearbox );
    EXPECT_EQ( ElectricMachineMode::RPM, powertrain.ElectricMachine().Mode );
    EXPECT_EQ( transitionRPMBipolar, powertrain.ElectricMachine().RPM );


    // Electric machine switches to RPM mode. Transition should complete
    GearboxManagerHelper.SetState( powertrain.InternalCombustion().Gearbox );
    powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::RPM, transitionRPMBipolar,
                                              torqueAtTransitionRPM, Zero<PowerUltraHighBipolar> );
    handoverStatus = powertrain.HandoverDieselToElectric( jetShaftRPMOutput,
                                                          transitionJetShaftRPM,
                                                          GearboxState::Drive,
                                                          JetShaftSpeedThreshold,
                                                          MatchedTorqueTolerance );
    EXPECT_EQ( PowertrainStatus::Ready, handoverStatus );
    EXPECT_EQ( GearboxState::Drive, powertrain.ShaftEngagementFeedback() );
    EXPECT_EQ( GearboxState::Neutral, powertrain.InternalCombustion().Gearbox );
    EXPECT_EQ( ElectricMachineMode::RPM, powertrain.ElectricMachine().Mode );
    EXPECT_EQ( transitionRPMBipolar, powertrain.ElectricMachine().RPM );

    // Diesel throttle should now be idle
    EXPECT_EQ( Zero<PercentageUnipolar>, powertrain.InternalCombustion().EnginePhysicalThrottle.Value );

}

TEST_F( TestParallelHybridPowertrain, TestHandoverDieselToElectricAfterBoost )
{
    // HandoverDieselToElectric behaves slightly  differently if the Boost clutch is engaged when
    // it starts being called - we expect to keep following the curve we were on as we ramp down
    ParallelHybridPowertrain powertrain( ElectricMachineCoupling::Direct );

    // No boost below 1200 RPM, then 50 kW until 1300 RPM, then 100 kW
    Point2D points[PropulsionControl::MaxPowerCurvePoints]
    {
        Point2D{ 0.0f, 0.0f },
        Point2D{ 1000.0f, 0.0f },
        Point2D{ 1199.0f, 0.0f },
        Point2D{ 1200.0f, 50000.0f },
        Point2D{ 1299.0f, 50000.0f },
        Point2D{ 1300.0f, 100000.0f },
        Point2D{ 2000.0f, 100000.0f },
    };
    PowerCurve boostCurve{ points };

    static constexpr auto transitionRPMBipolar = Convert::ConstantTo<RPMBipolar>( 1000 );
    static constexpr auto transitionJetShaftRPM = JetShaftRPM { Convert::ConstantTo<RPM>( 1000 ) };
    static auto jetShaftRPMOutput = JetShaftRPM { Convert::ConstantTo<RPM>( 1300 ) };
    static const auto transitionEngineRPM = EngineRPM{ Convert::MultiplyByRatio( transitionJetShaftRPM.Value, MockParameters::GearboxDriveRatioParam ) };
    static const auto torqueAtTransitionRPM = JetMechanics::JetShaftTorqueAtRPM( transitionJetShaftRPM );
    static const auto closeEnoughTorque = torqueAtTransitionRPM - MatchedTorqueTolerance;

    auto expectedTorque = Convert::FloatTo<TorqueBipolar>( ToTorque( Convert::ToFloat( jetShaftRPMOutput.Value ), 100000.0f ) );

    // Set-up the test: Gearbox in Drive, Electric Machine Off, Diesel spinning the shaft at 1000 RPM
    GearboxManagerHelper.ResetTest( GearboxOutputType::TwoSolenoid, GearboxFeedbackType::TwoSignal );
    GearboxManagerHelper.SetFeedback( GearboxState::Drive );
    GearboxManagerHelper.SetState( GearboxState::Drive );
    powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::Torque, Convert::TypeTo<RPMBipolar>( jetShaftRPMOutput.Value ),
                                              Zero<TorqueBipolar>, Zero<PowerUltraHighBipolar> );
    powertrain.UpdateInternalCombustionFeedback( transitionEngineRPM );

    powertrain.UpdateBoost( jetShaftRPMOutput, GearboxState::Drive, boostCurve );


    // No point carrying on with the test if we haven't set up the pre-conditions correctly
    ASSERT_TRUE( powertrain.BoostIsEngaged() );
    ASSERT_EQ( ElectricMachineMode::Torque, powertrain.ElectricMachine().Mode );
    ASSERT_EQ( expectedTorque, powertrain.ElectricMachine().Torque );


    // Start the handover - expect to keep the boost clutch engaged with Torque determined by the boost curve.
    auto handoverStatus = powertrain.HandoverDieselToElectric( jetShaftRPMOutput,
                                                               transitionJetShaftRPM,
                                                               GearboxState::Drive,
                                                               JetShaftSpeedThreshold,
                                                               MatchedTorqueTolerance );
    // Initially expect to see the electric machine mode output set to Torque,
    // following the torque curve
    EXPECT_TRUE( powertrain.BoostIsEngaged() );
    EXPECT_EQ( ElectricMachineMode::Torque, powertrain.ElectricMachine().Mode );
    EXPECT_EQ( expectedTorque, powertrain.ElectricMachine().Torque );
    EXPECT_EQ( GearboxState::Drive, powertrain.InternalCombustion().Gearbox );

    // Reported gearbox state must remain in Drive throughout
    EXPECT_EQ( PowertrainStatus::WaitingForThrottleRamp, handoverStatus );
    EXPECT_EQ( GearboxState::Drive, powertrain.ShaftEngagementFeedback() );


    // Ramp down - torque should drop following the boost curve
    jetShaftRPMOutput = JetShaftRPM { Convert::ConstantTo<RPM>( 1200 ) };
    expectedTorque = Convert::FloatTo<TorqueBipolar>( ToTorque( Convert::ToFloat( jetShaftRPMOutput.Value ), 50000.0f ) );
    GearboxManagerHelper.SetState( powertrain.InternalCombustion().Gearbox );
    powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::Torque, transitionRPMBipolar,
                                              expectedTorque, Zero<PowerUltraHighBipolar> );
    handoverStatus = powertrain.HandoverDieselToElectric( jetShaftRPMOutput,
                                                          transitionJetShaftRPM,
                                                          GearboxState::Drive,
                                                          JetShaftSpeedThreshold,
                                                          MatchedTorqueTolerance );

    EXPECT_EQ( PowertrainStatus::WaitingForThrottleRamp, handoverStatus );
    EXPECT_EQ( GearboxState::Drive, powertrain.ShaftEngagementFeedback() );
    EXPECT_EQ( GearboxState::Drive, powertrain.InternalCombustion().Gearbox );
    EXPECT_EQ( ElectricMachineMode::Torque, powertrain.ElectricMachine().Mode );
    EXPECT_EQ( expectedTorque, powertrain.ElectricMachine().Torque );


    // Ramp down. The curve is now lower than the match torque, so we should use that instead
    jetShaftRPMOutput = JetShaftRPM { Convert::ConstantTo<RPM>( 1100 ) };
    GearboxManagerHelper.SetState( powertrain.InternalCombustion().Gearbox );
    powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::Torque, transitionRPMBipolar,
                                              expectedTorque, Zero<PowerUltraHighBipolar> );
    handoverStatus = powertrain.HandoverDieselToElectric( jetShaftRPMOutput,
                                                          transitionJetShaftRPM,
                                                          GearboxState::Drive,
                                                          JetShaftSpeedThreshold,
                                                          MatchedTorqueTolerance );
    EXPECT_EQ( PowertrainStatus::WaitingForThrottleRamp, handoverStatus );
    EXPECT_EQ( GearboxState::Drive, powertrain.ShaftEngagementFeedback() );
    EXPECT_EQ( GearboxState::Drive, powertrain.InternalCombustion().Gearbox );
    EXPECT_EQ( ElectricMachineMode::Torque, powertrain.ElectricMachine().Mode );
    EXPECT_EQ( torqueAtTransitionRPM, powertrain.ElectricMachine().Torque );


    // Finish ramping
    // The EM torque is "close-enough" - gearbox demand should go to Neutral, EM remains in Torque mode
    // until the Gearbox has disengaged
    jetShaftRPMOutput = JetShaftRPM { Convert::ConstantTo<RPM>( 1000 ) };
    GearboxManagerHelper.SetState( powertrain.InternalCombustion().Gearbox );
    powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::Torque, transitionRPMBipolar,
                                              closeEnoughTorque, Zero<PowerUltraHighBipolar> );
    handoverStatus = powertrain.HandoverDieselToElectric( jetShaftRPMOutput,
                                                          transitionJetShaftRPM,
                                                          GearboxState::Drive,
                                                          JetShaftSpeedThreshold,
                                                          MatchedTorqueTolerance );
    EXPECT_EQ( PowertrainStatus::WaitingForGearboxDisengagement, handoverStatus );
    EXPECT_EQ( GearboxState::Drive, powertrain.ShaftEngagementFeedback() );
    EXPECT_EQ( GearboxState::Neutral, powertrain.InternalCombustion().Gearbox );
    EXPECT_EQ( ElectricMachineMode::Torque, powertrain.ElectricMachine().Mode );
    EXPECT_EQ( torqueAtTransitionRPM, powertrain.ElectricMachine().Torque );


    // Wait for GB to disengage..
    GearboxManagerHelper.SetState( powertrain.InternalCombustion().Gearbox );
    powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::Torque, transitionRPMBipolar,
                                              torqueAtTransitionRPM, Zero<PowerUltraHighBipolar> );
    handoverStatus = powertrain.HandoverDieselToElectric( jetShaftRPMOutput,
                                                          transitionJetShaftRPM,
                                                          GearboxState::Drive,
                                                          JetShaftSpeedThreshold,
                                                          MatchedTorqueTolerance );
    EXPECT_EQ( PowertrainStatus::WaitingForGearboxDisengagement, handoverStatus );
    EXPECT_EQ( GearboxState::Drive, powertrain.ShaftEngagementFeedback() );
    EXPECT_EQ( GearboxState::Neutral, powertrain.InternalCombustion().Gearbox );
    EXPECT_EQ( ElectricMachineMode::Torque, powertrain.ElectricMachine().Mode );
    EXPECT_EQ( torqueAtTransitionRPM, powertrain.ElectricMachine().Torque );


    // Gearbox goes to Neutral - now EM mode should change to RPM
    GearboxManagerHelper.SetFeedback( GearboxState::Neutral );

    GearboxManagerHelper.SetState( powertrain.InternalCombustion().Gearbox );
    powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::Torque, transitionRPMBipolar,
                                              torqueAtTransitionRPM, Zero<PowerUltraHighBipolar> );
    handoverStatus = powertrain.HandoverDieselToElectric( jetShaftRPMOutput,
                                                          transitionJetShaftRPM,
                                                          GearboxState::Drive,
                                                          JetShaftSpeedThreshold,
                                                          MatchedTorqueTolerance );
    EXPECT_EQ( PowertrainStatus::WaitingForElectricMachine, handoverStatus );
    EXPECT_EQ( GearboxState::Drive, powertrain.ShaftEngagementFeedback() );
    EXPECT_EQ( GearboxState::Neutral, powertrain.InternalCombustion().Gearbox );
    EXPECT_EQ( ElectricMachineMode::RPM, powertrain.ElectricMachine().Mode );
    EXPECT_EQ( transitionRPMBipolar, powertrain.ElectricMachine().RPM );


    // Wait for the EM mode to follow up...
    GearboxManagerHelper.SetState( powertrain.InternalCombustion().Gearbox );
    powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::Torque, transitionRPMBipolar,
                                              torqueAtTransitionRPM, Zero<PowerUltraHighBipolar> );
    handoverStatus = powertrain.HandoverDieselToElectric( jetShaftRPMOutput,
                                                          transitionJetShaftRPM,
                                                          GearboxState::Drive,
                                                          JetShaftSpeedThreshold,
                                                          MatchedTorqueTolerance );
    EXPECT_EQ( PowertrainStatus::WaitingForElectricMachine, handoverStatus );
    EXPECT_EQ( GearboxState::Drive, powertrain.ShaftEngagementFeedback() );
    EXPECT_EQ( GearboxState::Neutral, powertrain.InternalCombustion().Gearbox );
    EXPECT_EQ( ElectricMachineMode::RPM, powertrain.ElectricMachine().Mode );
    EXPECT_EQ( transitionRPMBipolar, powertrain.ElectricMachine().RPM );


    // Electric machine switches to RPM mode. Transition should complete
    GearboxManagerHelper.SetState( powertrain.InternalCombustion().Gearbox );
    powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::RPM, transitionRPMBipolar,
                                              torqueAtTransitionRPM, Zero<PowerUltraHighBipolar> );
    handoverStatus = powertrain.HandoverDieselToElectric( jetShaftRPMOutput,
                                                          transitionJetShaftRPM,
                                                          GearboxState::Drive,
                                                          JetShaftSpeedThreshold,
                                                          MatchedTorqueTolerance );
    EXPECT_EQ( PowertrainStatus::Ready, handoverStatus );
    EXPECT_EQ( GearboxState::Drive, powertrain.ShaftEngagementFeedback() );
    EXPECT_EQ( GearboxState::Neutral, powertrain.InternalCombustion().Gearbox );
    EXPECT_EQ( ElectricMachineMode::RPM, powertrain.ElectricMachine().Mode );
    EXPECT_EQ( transitionRPMBipolar, powertrain.ElectricMachine().RPM );

    // Diesel throttle should now be idle
    EXPECT_EQ( Zero<PercentageUnipolar>, powertrain.InternalCombustion().EnginePhysicalThrottle.Value );

}

TEST_F( TestParallelHybridPowertrain, TestHandoverElectricToDiesel )
{
    ParallelHybridPowertrain powertrain( ElectricMachineCoupling::Direct );

    static constexpr auto transitionRPMBipolar = Convert::ConstantTo<RPMBipolar>( 1000 );
    static constexpr auto transitionJetShaftRPM = JetShaftRPM{ Convert::ConstantTo<RPM>( 1000 ) };
    static const auto transitionEngineRPM = EngineRPM{ Convert::MultiplyByRatio( transitionJetShaftRPM.Value, MockParameters::GearboxDriveRatioParam ) };
    static const auto torqueAtTransitionRPM = JetMechanics::JetShaftTorqueAtRPM( transitionJetShaftRPM );
    static const auto closeEnoughTorque = torqueAtTransitionRPM - MatchedTorqueTolerance;

    // Set-up the test: Gearbox in Neutral, Electric Machine in RPM mode at 1000, Diesel shutdown
    GearboxManagerHelper.ResetTest( GearboxOutputType::TwoSolenoid, GearboxFeedbackType::TwoSignal );
    GearboxManagerHelper.SetFeedback( GearboxState::Neutral );
    GearboxManagerHelper.SetState( GearboxState::Neutral );
    powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::RPM, transitionRPMBipolar,
                                              Zero<TorqueBipolar>, Zero<PowerUltraHighBipolar> );
    // Engine is already spun up before starting the handover
    powertrain.UpdateInternalCombustionFeedback( transitionEngineRPM );

    powertrain.UpdateElectric( transitionJetShaftRPM, GearboxState::Drive, JetShaftSpeedThreshold, ZTESHasNotBeenActiveRecently );

    EXPECT_TRUE( powertrain.ElectricTransmissionIsEngaged() );
    EXPECT_EQ( ElectricMachineMode::RPM, powertrain.ElectricMachine().Mode );

    PowertrainStatus handoverStatus = PowertrainStatus::Invalid;

    // Start the handover.
    handoverStatus = powertrain.HandoverElectricToDiesel( Protected{ transitionJetShaftRPM },
                                                          GearboxState::Drive,
                                                          JetShaftSpeedThreshold,
                                                          MaximumElectricOnlyRPM,
                                                          MatchedTorqueTolerance );

    // Reported gearbox state must remain in Drive throughout
    EXPECT_EQ( PowertrainStatus::WaitingForElectricMachine, handoverStatus );
    EXPECT_EQ( GearboxState::Drive, powertrain.ShaftEngagementFeedback() );

    // Initially expect to see the electric machine mode output set to Torque,
    // with an appropriate torque and the physical gearbox to remain in Neutral
    EXPECT_EQ( ElectricMachineMode::Torque, powertrain.ElectricMachine().Mode );
    EXPECT_EQ( torqueAtTransitionRPM, powertrain.ElectricMachine().Torque );
    EXPECT_EQ( GearboxState::Neutral, powertrain.InternalCombustion().Gearbox );

    // Set the machine mode feedback to torque - now expect to see the gearbox go to Drive
    GearboxManagerHelper.SetState( powertrain.InternalCombustion().Gearbox );
    powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::Torque, transitionRPMBipolar,
                                              torqueAtTransitionRPM, Zero<PowerUltraHighBipolar> );
    handoverStatus = powertrain.HandoverElectricToDiesel( Protected{ transitionJetShaftRPM },
                                                          GearboxState::Drive,
                                                          JetShaftSpeedThreshold,
                                                          MaximumElectricOnlyRPM,
                                                          MatchedTorqueTolerance );

    EXPECT_EQ( PowertrainStatus::WaitingForGearboxEngagement, handoverStatus );
    EXPECT_EQ( GearboxState::Drive, powertrain.ShaftEngagementFeedback() );
    EXPECT_EQ( GearboxState::Drive, powertrain.InternalCombustion().Gearbox );
    EXPECT_EQ( ElectricMachineMode::Torque, powertrain.ElectricMachine().Mode );
    EXPECT_EQ( torqueAtTransitionRPM, powertrain.ElectricMachine().Torque );

    // Gearbox goes to Drive - now transition should be marked as complete
    // EM remains in torque - will spin down after handover
    GearboxManagerHelper.SetFeedback( GearboxState::Drive );

    GearboxManagerHelper.SetState( powertrain.InternalCombustion().Gearbox );
    powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::Torque, transitionRPMBipolar,
                                              torqueAtTransitionRPM, Zero<PowerUltraHighBipolar> );
    handoverStatus = powertrain.HandoverElectricToDiesel( Protected{ transitionJetShaftRPM },
                                                          GearboxState::Drive,
                                                          JetShaftSpeedThreshold,
                                                          MaximumElectricOnlyRPM,
                                                          MatchedTorqueTolerance );
    EXPECT_EQ( PowertrainStatus::Ready, handoverStatus );
    EXPECT_EQ( GearboxState::Drive, powertrain.ShaftEngagementFeedback() );
    EXPECT_EQ( GearboxState::Drive, powertrain.InternalCombustion().Gearbox );
    EXPECT_EQ( ElectricMachineMode::Torque, powertrain.ElectricMachine().Mode );
}

TEST_F( TestParallelHybridPowertrain, TestGenerationNeutralAndBackToDiesel )
{
    ParallelHybridPowertrain powertrain( ElectricMachineCoupling::Direct );

    static constexpr auto transitionRPMBipolar = Convert::ConstantTo<RPMBipolar>( 1000 );
    static constexpr auto transitionJetShaftRPM = Protected{ JetShaftRPM { Convert::ConstantTo<RPM>( 1000 ) } };
    static const auto transitionEngineRPM = EngineRPM{ Convert::MultiplyByRatio( transitionJetShaftRPM.Ideal.Value, MockParameters::GearboxDriveRatioParam ) };
    static const auto torqueAtTransitionRPM = JetMechanics::JetShaftTorqueAtRPM( transitionJetShaftRPM.Ideal );
    static const auto closeEnoughTorque = torqueAtTransitionRPM - MatchedTorqueTolerance;

    // Set-up the test: Gearbox in Neutral, Electric Machine Off, Diesel spinning the shaft at 1000 RPM
    GearboxManagerHelper.ResetTest( GearboxOutputType::TwoSolenoid, GearboxFeedbackType::TwoSignal );
    GearboxManagerHelper.SetFeedback( GearboxState::Neutral );
    GearboxManagerHelper.SetState( GearboxState::Neutral );
    powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::Off, transitionRPMBipolar,
                                              Zero<TorqueBipolar>, Zero<PowerUltraHighBipolar> );
    powertrain.UpdateInternalCombustionFeedback( transitionEngineRPM );

    EXPECT_TRUE( powertrain.InDieselOnly() );
    EXPECT_FALSE( powertrain.GenerationIsEngaged() );

    // Start Updating generation
    powertrain.UpdateGeneration( transitionJetShaftRPM.Limited(), GearboxState::Neutral, PowerUltraHighBipolar::NotFitted );

    // Not engaged yet (we're in Neutral)
    EXPECT_FALSE( powertrain.GenerationIsEngaged() );

    for( uint32_t i = 0; i < 10; i++ )
    {
        powertrain.UpdateGeneration( transitionJetShaftRPM.Limited(), GearboxState::Drive, PowerUltraHighBipolar::NotFitted );
        // Still not engaged
        EXPECT_FALSE( powertrain.GenerationIsEngaged() );
    }

    // Go back to Diesel
    auto status = powertrain.UpdateDiesel( transitionJetShaftRPM.Limited(), GearboxState::Neutral );
    // Still not engaged
    EXPECT_FALSE( powertrain.GenerationIsEngaged() );
    // But should be Ready, i.e. fully in Diesel
    EXPECT_EQ( PowertrainStatus::Ready, status );

    EXPECT_EQ( GearboxState::Neutral, powertrain.ShaftEngagementFeedback() );
    EXPECT_EQ( GearboxState::Neutral, powertrain.InternalCombustion().Gearbox );

    // Try and engage Drive
    status = powertrain.UpdateDiesel( transitionJetShaftRPM.Limited(), GearboxState::Drive );
    // Still not engaged
    EXPECT_FALSE( powertrain.GenerationIsEngaged() );
    // But should be Ready, i.e. fully in Diesel
    EXPECT_EQ( PowertrainStatus::Ready, status );

    EXPECT_EQ( GearboxState::Drive, powertrain.InternalCombustion().Gearbox );

}

TEST_F( TestParallelHybridPowertrain, TestSelectedRPMFeedbackFromElectricMachineEvenWhenStoppedJetShaftAndEngine )
{
    ParallelHybridPowertrain powertrain( ElectricMachineCoupling::Direct );
    GearboxManagerHelper.ResetTest( GearboxOutputType::TwoSolenoid, GearboxFeedbackType::TwoSignal );
    GearboxManagerHelper.SetFeedback( GearboxState::Neutral );

    powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::RPM,
                                              Convert::ConstantTo<RPMBipolar>( 1000 ),
                                              TorqueBipolar::NotFitted,
                                              PowerUltraHighBipolar::NotFitted );

    constexpr auto brokenJetShaftSensor = JetShaftRPM::FromConstant( 0.0 );
    powertrain.UpdateJetShaftFeedback( brokenJetShaftSensor );

    constexpr auto engineNotRunning = EngineRPM::FromConstant( 0.0 );
    powertrain.UpdateInternalCombustionFeedback( engineNotRunning );

    ASSERT_EQ( JetShaftRPMBipolar::FromConstant( 1000 ).AbsoluteValue(),
               powertrain.SelectedJetShaftRPMFeedback() );
}

TEST_F( TestParallelHybridPowertrain, TestSelectedRPMFeedbackFromJetShaftWhenBrokenResolver )
{
    ParallelHybridPowertrain powertrain( ElectricMachineCoupling::Direct );
    GearboxManagerHelper.ResetTest( GearboxOutputType::TwoSolenoid, GearboxFeedbackType::TwoSignal );
    GearboxManagerHelper.SetFeedback( GearboxState::Neutral );

    powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::RPM,
                                              RPMBipolar::NotFitted,
                                              TorqueBipolar::NotFitted,
                                              PowerUltraHighBipolar::NotFitted );

    constexpr auto workingJetShaftSensor = MaximumElectricOnlyRPM;
    powertrain.UpdateJetShaftFeedback( workingJetShaftSensor );

    constexpr auto engineNotRunning = EngineRPM::FromConstant( 0.0 );
    powertrain.UpdateInternalCombustionFeedback( engineNotRunning );

    ASSERT_EQ( MaximumElectricOnlyRPM,
               powertrain.SelectedJetShaftRPMFeedback() );
}

TEST_F( TestParallelHybridPowertrain, TestSelectedRPMFeedbackFromEngineWhenStoppedResolverAndStoppedJetShaft )
{
    ParallelHybridPowertrain powertrain( ElectricMachineCoupling::Direct );
    GearboxManagerHelper.ResetTest( GearboxOutputType::TwoSolenoid, GearboxFeedbackType::TwoSignal );
    GearboxManagerHelper.SetFeedback( GearboxState::Drive );

    powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::RPM,
                                              RPMBipolar::FromConstant( 0.0 ),
                                              TorqueBipolar::NotFitted,
                                              PowerUltraHighBipolar::NotFitted );

    constexpr auto brokenJetShaftSensor = JetShaftRPM::FromConstant( 0.0 );
    powertrain.UpdateJetShaftFeedback( brokenJetShaftSensor );

    const auto engineRunning = GearboxMechanics::InputShaftFromJetShaftRPM( MaximumElectricOnlyRPM, GearboxState::Drive );
    powertrain.UpdateInternalCombustionFeedback( EngineRPM{ engineRunning.Value } );

    ASSERT_EQ( MaximumElectricOnlyRPM,
               powertrain.SelectedJetShaftRPMFeedback() );
}

TEST_F( TestParallelHybridPowertrain, TestSelectedRPMFeedbackFromEngineWhenBrokenResolverAndStoppedJetShaft )
{
    ParallelHybridPowertrain powertrain( ElectricMachineCoupling::Direct );
    GearboxManagerHelper.ResetTest( GearboxOutputType::TwoSolenoid, GearboxFeedbackType::TwoSignal );
    GearboxManagerHelper.SetFeedback( GearboxState::Drive );

    powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::RPM,
                                              RPMBipolar::NotFitted,
                                              TorqueBipolar::NotFitted,
                                              PowerUltraHighBipolar::NotFitted );

    constexpr auto brokenJetShaftSensor = JetShaftRPM::FromConstant( 0.0 );
    powertrain.UpdateJetShaftFeedback( brokenJetShaftSensor );

    const auto engineRunning = GearboxMechanics::InputShaftFromJetShaftRPM( MaximumElectricOnlyRPM, GearboxState::Drive );
    powertrain.UpdateInternalCombustionFeedback( EngineRPM{ engineRunning.Value } );

    ASSERT_EQ( MaximumElectricOnlyRPM,
               powertrain.SelectedJetShaftRPMFeedback() );
}

TEST_F( TestParallelHybridPowertrain, TestSelectedRPMFeedbackFromEngineWhenBrokenResolverAndBrokenJetShaft )
{
    ParallelHybridPowertrain powertrain( ElectricMachineCoupling::Direct );
    GearboxManagerHelper.ResetTest( GearboxOutputType::TwoSolenoid, GearboxFeedbackType::TwoSignal );
    GearboxManagerHelper.SetFeedback( GearboxState::Drive );

    powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::RPM,
                                              RPMBipolar::NotFitted,
                                              TorqueBipolar::NotFitted,
                                              PowerUltraHighBipolar::NotFitted );

    constexpr auto brokenJetShaftSensor = JetShaftRPM{ JetShaftRPM::Error };
    powertrain.UpdateJetShaftFeedback( brokenJetShaftSensor );

    const auto engineRunning = GearboxMechanics::InputShaftFromJetShaftRPM( MaximumElectricOnlyRPM, GearboxState::Drive );
    powertrain.UpdateInternalCombustionFeedback( EngineRPM{ engineRunning.Value } );

    ASSERT_EQ( MaximumElectricOnlyRPM,
               powertrain.SelectedJetShaftRPMFeedback() );
}

TEST_F( TestParallelHybridPowertrain, TestSelectedRPMFeedbackErrorWhenBrokenResolverAndBrokenJetShaftAndNoEngine )
{
    ParallelHybridPowertrain powertrain( ElectricMachineCoupling::Direct );
    GearboxManagerHelper.ResetTest( GearboxOutputType::TwoSolenoid, GearboxFeedbackType::TwoSignal );
    GearboxManagerHelper.SetFeedback( GearboxState::Drive );

    powertrain.UpdateElectricMachineFeedback( ElectricMachineMode::RPM,
                                              RPMBipolar::NotFitted,
                                              TorqueBipolar::NotFitted,
                                              PowerUltraHighBipolar::NotFitted );

    constexpr auto brokenJetShaftSensor = JetShaftRPM{ JetShaftRPM::Error };
    powertrain.UpdateJetShaftFeedback( brokenJetShaftSensor );

    const auto engineRunning = EngineRPM{ EngineRPM::NotFitted };
    powertrain.UpdateInternalCombustionFeedback( engineRunning );

    ASSERT_EQ( JetShaftRPM{ JetShaftRPM::Error },
               powertrain.SelectedJetShaftRPMFeedback() );
}

