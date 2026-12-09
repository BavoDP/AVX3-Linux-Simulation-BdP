/// Test the Propulsion Control Electric Transmission utility class
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"
#include "ElectricOnlyTransmission.h"
#include "Dummies/MockPropulsionControlParameters.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;
using namespace AVX3::PropulsionControl;
using namespace AVX3;

namespace
{
    struct ShaftState
    {
        RPM JetRPM;

        RPMBipolar JetRPMBipolar( bool invert = false ) const
        {
            auto bipolar = Convert::TypeTo<RPMBipolar>( JetRPM );
            return invert ? AdditiveInverse( bipolar ) : bipolar;
        }
    };
}

class TestElectricOnlyTransmissionNoGearbox : public testing::Test
{
public:
    TestElectricOnlyTransmissionNoGearbox()
    {

        MockParameters::ThrottleOutputEngageLimitParam = PercentageUnipolar::NotFitted;
        MockParameters::ThrottleOutputDisengageLimitParam = PercentageUnipolar::NotFitted;
    }
    static constexpr ShaftState NominalRPM{ 1000 };
    static constexpr ShaftState InGearThreshold{ 800 };

    static constexpr auto ElectricMachineStoppedThreshold = Convert::ConstantTo<RPM>( 100 );

    static constexpr Bounds<RPM> NoGearbox{};
    static constexpr GearboxState GearboxNotFitted = GearboxState::NotFitted;
    static constexpr Discrete AuxiliaryClutchNotFitted = Discrete::NotFitted;
    static constexpr bool NoGearboxBackflush = true;
    static constexpr bool ZTESHasNotBeenActiveRecently = false;
};

TEST_F( TestElectricOnlyTransmissionNoGearbox, TestInitial )
{
    ElectricOnlyTransmission transmission{ false };
    // Electric Only transmission is always engaged
    EXPECT_TRUE( transmission.IsEngaged() );

    ElectricOnlyTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Neutral };
    ElectricOnlyTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxNotFitted, AuxiliaryClutchNotFitted };
    ElectricOnlyTransmission::Output expected{ Zero<RPMBipolar>, GearboxState::Neutral, GearboxNotFitted };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    ElectricOnlyTransmission::Output output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                                                   NoGearbox, NoGearbox, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  NoGearbox, NoGearbox, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestElectricOnlyTransmissionNoGearbox, TestNToD )
{
    ElectricOnlyTransmission transmission{ false };
    EXPECT_TRUE( transmission.IsEngaged() );

    ElectricOnlyTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Drive };
    ElectricOnlyTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxNotFitted, AuxiliaryClutchNotFitted };
    ElectricOnlyTransmission::Output expected{ NominalRPM.JetRPMBipolar(), GearboxState::Neutral, GearboxNotFitted };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    ElectricOnlyTransmission::Output output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                                                   NoGearbox, NoGearbox, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    feedback.Quantity = InGearThreshold.JetRPMBipolar();
    expected.ShaftEngagement = GearboxState::Drive;

    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  NoGearbox, NoGearbox, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  NoGearbox, NoGearbox, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestElectricOnlyTransmissionNoGearbox, TestNToB )
{
    ElectricOnlyTransmission transmission{ false };
    EXPECT_TRUE( transmission.IsEngaged() );

    ElectricOnlyTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Backflush };
    ElectricOnlyTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxNotFitted, AuxiliaryClutchNotFitted };
    ElectricOnlyTransmission::Output expected{ NominalRPM.JetRPMBipolar( true ), GearboxState::Neutral, GearboxNotFitted };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    ElectricOnlyTransmission::Output output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                                                   NoGearbox, NoGearbox, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    feedback.Quantity = InGearThreshold.JetRPMBipolar( true );
    expected.ShaftEngagement = GearboxState::Backflush;

    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  NoGearbox, NoGearbox, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  NoGearbox, NoGearbox, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestElectricOnlyTransmissionNoGearbox, TestDToN )
{
    ElectricOnlyTransmission transmission{ false };
    ElectricOnlyTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Drive };
    ElectricOnlyTransmission::Feedback feedback{ NominalRPM.JetRPMBipolar(), GearboxNotFitted, AuxiliaryClutchNotFitted };
    ElectricOnlyTransmission::Output expected{ NominalRPM.JetRPMBipolar(), GearboxState::Drive, GearboxNotFitted };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    {
        ElectricOnlyTransmission::Output output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                                                       NoGearbox, NoGearbox, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
        EXPECT_TRUE( transmission.IsEngaged() );
        EXPECT_EQ( expected, output );
    }


    // Goes instantly to Neutral, but stays Engaged
    demand.ShaftEngagement = GearboxState::Neutral;
    expected.ShaftEngagement = GearboxState::Neutral;
    expected.RPM = Zero<RPMBipolar>;

    ElectricOnlyTransmission::Output output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                                                   NoGearbox, NoGearbox, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestElectricOnlyTransmissionNoGearbox, TestBToN )
{
    ElectricOnlyTransmission transmission{ false };
    ElectricOnlyTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Backflush };
    ElectricOnlyTransmission::Feedback feedback{ NominalRPM.JetRPMBipolar( true ), GearboxNotFitted, AuxiliaryClutchNotFitted };
    ElectricOnlyTransmission::Output expected{ NominalRPM.JetRPMBipolar( true ), GearboxState::Backflush, GearboxNotFitted };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    {
        ElectricOnlyTransmission::Output output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                                                       NoGearbox, NoGearbox, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
        EXPECT_TRUE( transmission.IsEngaged() );
        EXPECT_EQ( expected, output );
    }


    // Goes instantly to Neutral, but stays Engaged
    demand.ShaftEngagement = GearboxState::Neutral;
    expected.ShaftEngagement = GearboxState::Neutral;
    expected.RPM = Zero<RPMBipolar>;

    ElectricOnlyTransmission::Output output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                                                   NoGearbox, NoGearbox, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestElectricOnlyTransmissionNoGearbox, TestDToB )
{
    ElectricOnlyTransmission transmission{ false };
    ElectricOnlyTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Drive };
    ElectricOnlyTransmission::Feedback feedback{ InGearThreshold.JetRPMBipolar(), GearboxNotFitted, AuxiliaryClutchNotFitted };
    ElectricOnlyTransmission::Output expected{ NominalRPM.JetRPMBipolar(), GearboxState::Drive, GearboxNotFitted };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    {
        ElectricOnlyTransmission::Output output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                                                       NoGearbox, NoGearbox, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
        EXPECT_TRUE( transmission.IsEngaged() );
        EXPECT_EQ( expected, output );
    }

    demand.ShaftEngagement = GearboxState::Backflush;
    expected.RPM = Zero<RPMBipolar>;
    expected.ShaftEngagement = GearboxState::Neutral;
    ElectricOnlyTransmission::Output output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                                                   NoGearbox, NoGearbox, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    expected.RPM = NominalRPM.JetRPMBipolar( true );

    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  NoGearbox, NoGearbox, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    feedback.Quantity = InGearThreshold.JetRPMBipolar( true );
    expected.ShaftEngagement = GearboxState::Backflush;

    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  NoGearbox, NoGearbox, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestElectricOnlyTransmissionNoGearbox, TestBToD )
{
    // Shouldn't be possible to happen without going via N, but just covering bases
    ElectricOnlyTransmission transmission{ false };
    ElectricOnlyTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Backflush };
    ElectricOnlyTransmission::Feedback feedback{ InGearThreshold.JetRPMBipolar( true ), GearboxNotFitted, AuxiliaryClutchNotFitted };
    ElectricOnlyTransmission::Output expected{ NominalRPM.JetRPMBipolar( true ), GearboxState::Backflush, GearboxNotFitted };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Same as EngageToB
    {
        ElectricOnlyTransmission::Output output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                                                       NoGearbox, NoGearbox, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
        EXPECT_TRUE( transmission.IsEngaged() );
        EXPECT_EQ( expected, output );
    }

    demand.ShaftEngagement = GearboxState::Drive;
    feedback.Quantity = Zero<RPMBipolar>;
    ElectricOnlyTransmission::Output output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                                                   NoGearbox, NoGearbox, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    expected.RPM = NominalRPM.JetRPMBipolar();
    expected.ShaftEngagement = GearboxState::Neutral;

    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  NoGearbox, NoGearbox, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    feedback.Quantity = InGearThreshold.JetRPMBipolar();
    expected.ShaftEngagement = GearboxState::Drive;

    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  NoGearbox, NoGearbox, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}


class TestElectricOnlyTransmissionWithGearbox : public testing::Test
{
public:
    static constexpr ShaftState NominalRPM{ 1000 };
    static constexpr ShaftState InGearThreshold{ 800 };

    static constexpr auto ElectricMachineStoppedThreshold = Convert::ConstantTo<RPM>( 100 );

    // Note that these (and in fact, all RPMs in the Electric Transmission Interface) are
    // Jet Shaft equivalent RPMs, so these tests don't need to be concerned with any Gearbox Ratios.
    static inline const Bounds GearboxEngageRPM
    {
        RPM::FromConstant( 500 ),
        RPM::FromConstant( 500 ),
        RPM::FromConstant( 100 )
    };
    static inline const Bounds GearboxDisengageRPM
    {
        RPM::FromConstant( 200 ),
        RPM::FromConstant( 200 ),
        RPM::FromConstant( 100 )
    };

    // The RPM provided to Engage in Backflush is the same, but the resulting Output will be inverted:
    static constexpr auto NominalEngageRPM = Convert::ConstantTo<RPMBipolar>( 500 );
    static constexpr auto NominalDisengageRPM = Convert::ConstantTo<RPMBipolar>( 200 );
    // With gearbox backflush, the EM RPM is always positive
    static constexpr auto NominalEngageRPMBackflush = NominalEngageRPM;
    static constexpr auto NominalDisengageRPMBackflush = NominalDisengageRPM;

    static constexpr bool WithGearboxBackflush = true;
    static constexpr Discrete AuxiliaryClutchNotFitted = Discrete::NotFitted;
    static constexpr bool ZTESHasNotBeenActiveRecently = false;
};

TEST_F( TestElectricOnlyTransmissionWithGearbox, TestInitial )
{
    ElectricOnlyTransmission transmission{ true };
    // Electric Only transmission is always engaged
    EXPECT_TRUE( transmission.IsEngaged() );

    ElectricOnlyTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Neutral };
    ElectricOnlyTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, AuxiliaryClutchNotFitted };
    ElectricOnlyTransmission::Output expected{ Zero<RPMBipolar>, GearboxState::Neutral, GearboxState::Neutral };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    ElectricOnlyTransmission::Output output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                                                   GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestElectricOnlyTransmissionWithGearbox, TestNToD )
{
    ElectricOnlyTransmission transmission{ true };
    EXPECT_TRUE( transmission.IsEngaged() );

    ElectricOnlyTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Neutral };
    ElectricOnlyTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, AuxiliaryClutchNotFitted };
    ElectricOnlyTransmission::Output expected{ Zero<RPMBipolar>, GearboxState::Neutral, GearboxState::Neutral };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Start up in Neutral
    ElectricOnlyTransmission::Output output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                                                   GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    mode = ElectricMachineMode::RPM;

    // Ask for Drive - should spin up the EM
    demand.ShaftEngagement = GearboxState::Drive;
    expected.RPM = NominalEngageRPM;
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // EM spinning within bounds - should try and engage the gearbox
    feedback.Quantity = NominalEngageRPM;
    expected.PhysicalGearbox = GearboxState::Drive;
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Gearbox engages, but RPM is still below threshold so still report Shaft Engagement Neutral
    feedback.PhysicalGearbox = GearboxState::Drive;
    expected.RPM = NominalRPM.JetRPMBipolar();
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Achieve nominal RPM - should report Shaft Engagement as Drive
    feedback.Quantity = NominalRPM.JetRPMBipolar();
    expected.ShaftEngagement = GearboxState::Drive;
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Then should stay engaged
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestElectricOnlyTransmissionWithGearbox, TestNToB )
{
    ElectricOnlyTransmission transmission{ true };
    EXPECT_TRUE( transmission.IsEngaged() );

    ElectricOnlyTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Neutral };
    ElectricOnlyTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, AuxiliaryClutchNotFitted };
    ElectricOnlyTransmission::Output expected{ Zero<RPMBipolar>, GearboxState::Neutral, GearboxState::Neutral };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Start up in Neutral
    ElectricOnlyTransmission::Output output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                                                   GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    mode = ElectricMachineMode::RPM;

    // Ask for Backflush - should spin up the EM
    demand.ShaftEngagement = GearboxState::Backflush;
    expected.RPM = NominalEngageRPMBackflush;
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // EM spinning within bounds - should try and engage the gearbox
    feedback.Quantity = NominalEngageRPMBackflush;
    expected.PhysicalGearbox = GearboxState::Backflush;
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Gearbox engages, but RPM is still below threshold so still report Shaft Engagement Neutral
    feedback.PhysicalGearbox = GearboxState::Backflush;
    expected.RPM = NominalRPM.JetRPMBipolar();
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Achieve nominal RPM - should report Shaft Engagement as Backflush
    feedback.Quantity = NominalRPM.JetRPMBipolar();
    expected.ShaftEngagement = GearboxState::Backflush;
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Then should stay engaged
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestElectricOnlyTransmissionWithGearbox, TestDToN )
{
    ElectricOnlyTransmission transmission{ true };
    EXPECT_TRUE( transmission.IsEngaged() );

    ElectricOnlyTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Drive };
    ElectricOnlyTransmission::Feedback feedback{ NominalEngageRPM, GearboxState::Neutral, AuxiliaryClutchNotFitted };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Same as NToD
    {
        (void) transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                    GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );

        feedback.PhysicalGearbox = GearboxState::Drive;
        feedback.Quantity = NominalRPM.JetRPMBipolar();
        auto output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                           GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );

        ElectricOnlyTransmission::Output expected{ NominalRPM.JetRPMBipolar(), GearboxState::Drive, GearboxState::Drive };
        EXPECT_EQ( expected, output );
        EXPECT_TRUE( transmission.IsEngaged() );
    }

    // Ask for Neutral - should spin to the disengage RPM
    demand.ShaftEngagement = GearboxState::Neutral;
    auto output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                       GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );

    ElectricOnlyTransmission::Output expected{ NominalDisengageRPM, GearboxState::Drive, GearboxState::Drive };
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // EM spinning within bounds - should try and disengage the gearbox
    feedback.Quantity = NominalDisengageRPM;
    expected.PhysicalGearbox = GearboxState::Neutral;
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Gearbox disengages, should get Neutral Shaft Engagement and stop the EM
    feedback.PhysicalGearbox = GearboxState::Neutral;
    expected.ShaftEngagement = GearboxState::Neutral;
    expected.RPM = Zero<RPMBipolar>;
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

}

TEST_F( TestElectricOnlyTransmissionWithGearbox, TestBToN )
{
    ElectricOnlyTransmission transmission{ true };
    EXPECT_TRUE( transmission.IsEngaged() );

    ElectricOnlyTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Backflush };
    ElectricOnlyTransmission::Feedback feedback{ NominalEngageRPMBackflush, GearboxState::Neutral, AuxiliaryClutchNotFitted };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Same as NToB
    {
        (void) transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                    GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );

        feedback.PhysicalGearbox = GearboxState::Backflush;
        feedback.Quantity = NominalRPM.JetRPMBipolar();
        auto output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                           GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );

        ElectricOnlyTransmission::Output expected{ NominalRPM.JetRPMBipolar(), GearboxState::Backflush, GearboxState::Backflush };
        EXPECT_EQ( expected, output );
        EXPECT_TRUE( transmission.IsEngaged() );
    }

    // Ask for Neutral - should spin to the disengage RPM
    demand.ShaftEngagement = GearboxState::Neutral;
    auto output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                       GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );

    ElectricOnlyTransmission::Output expected{ NominalDisengageRPMBackflush, GearboxState::Backflush, GearboxState::Backflush };
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // EM spinning within bounds - should try and disengage the gearbox
    feedback.Quantity = NominalDisengageRPMBackflush;
    expected.PhysicalGearbox = GearboxState::Neutral;
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Gearbox disengages, should get Neutral Shaft Engagement and stop the EM
    feedback.PhysicalGearbox = GearboxState::Neutral;
    expected.ShaftEngagement = GearboxState::Neutral;
    expected.RPM = Zero<RPMBipolar>;
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

}

//
TEST_F( TestElectricOnlyTransmissionWithGearbox, TestDToB )
{
    // Shouldn't be possible to happen without going via N, but just covering bases
    ElectricOnlyTransmission transmission{ true };
    EXPECT_TRUE( transmission.IsEngaged() );

    ElectricOnlyTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Drive };
    ElectricOnlyTransmission::Feedback feedback{ NominalEngageRPM, GearboxState::Neutral, AuxiliaryClutchNotFitted };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Same as NToD
    {
        (void) transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                    GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );

        feedback.PhysicalGearbox = GearboxState::Drive;
        feedback.Quantity = NominalRPM.JetRPMBipolar();
        auto output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                           GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );

        ElectricOnlyTransmission::Output expected{ NominalRPM.JetRPMBipolar(), GearboxState::Drive, GearboxState::Drive };
        EXPECT_EQ( expected, output );
        EXPECT_TRUE( transmission.IsEngaged() );
    }

    // Ask for Backflush - should spin to the disengage RPM
    demand.ShaftEngagement = GearboxState::Backflush;
    auto output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                       GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );

    ElectricOnlyTransmission::Output expected{ NominalDisengageRPM, GearboxState::Drive, GearboxState::Drive };
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // EM spinning within bounds - should try and disengage the gearbox
    feedback.Quantity = NominalDisengageRPM;
    expected.PhysicalGearbox = GearboxState::Neutral;
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Gearbox disengages, now should set to the Backflush engage RPM
    feedback.PhysicalGearbox = GearboxState::Neutral;
    expected.ShaftEngagement = GearboxState::Neutral;
    expected.RPM = NominalEngageRPMBackflush;
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // EM spinning within bounds - should try and engage the gearbox
    feedback.Quantity = NominalEngageRPMBackflush;
    expected.PhysicalGearbox = GearboxState::Backflush;
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Gearbox engages, but RPM is still below threshold so still report Shaft Engagement Neutral
    feedback.PhysicalGearbox = GearboxState::Backflush;
    expected.RPM = NominalRPM.JetRPMBipolar();
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Achieve nominal RPM - should report Shaft Engagement as Backflush
    feedback.Quantity = NominalRPM.JetRPMBipolar();
    expected.ShaftEngagement = GearboxState::Backflush;
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Then should stay engaged
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestElectricOnlyTransmissionWithGearbox, TestBToD )
{
    // Shouldn't be possible to happen without going via N, but just covering bases
    ElectricOnlyTransmission transmission{ true };
    EXPECT_TRUE( transmission.IsEngaged() );

    ElectricOnlyTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Backflush };
    ElectricOnlyTransmission::Feedback feedback{ NominalEngageRPMBackflush, GearboxState::Neutral, AuxiliaryClutchNotFitted };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Same as NToB
    {
        (void) transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                    GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );

        feedback.PhysicalGearbox = GearboxState::Backflush;
        feedback.Quantity = NominalRPM.JetRPMBipolar();
        auto output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                           GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );

        ElectricOnlyTransmission::Output expected{ NominalRPM.JetRPMBipolar(), GearboxState::Backflush, GearboxState::Backflush };
        EXPECT_EQ( expected, output );
        EXPECT_TRUE( transmission.IsEngaged() );
    }

    // Ask for Drive - should spin to the disengage RPM
    demand.ShaftEngagement = GearboxState::Drive;
    auto output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                       GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );

    ElectricOnlyTransmission::Output expected{ NominalDisengageRPMBackflush, GearboxState::Backflush, GearboxState::Backflush };
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // EM spinning within bounds - should try and disengage the gearbox
    feedback.Quantity = NominalDisengageRPMBackflush;
    expected.PhysicalGearbox = GearboxState::Neutral;
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Gearbox disengages, now should set to the Backflush engage RPM
    feedback.PhysicalGearbox = GearboxState::Neutral;
    expected.ShaftEngagement = GearboxState::Neutral;
    expected.RPM = NominalEngageRPM;
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // EM spinning within bounds - should try and engage the gearbox
    feedback.Quantity = NominalEngageRPM;
    expected.PhysicalGearbox = GearboxState::Drive;
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Gearbox engages, but RPM is still below threshold so still report Shaft Engagement Neutral
    feedback.PhysicalGearbox = GearboxState::Drive;
    expected.RPM = NominalRPM.JetRPMBipolar();
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Achieve nominal RPM - should report Shaft Engagement as Backflush
    feedback.Quantity = NominalRPM.JetRPMBipolar();
    expected.ShaftEngagement = GearboxState::Drive;
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Then should stay engaged
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, WithGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

class TestElectricOnlyTransmissionWithGearboxNoGearboxBackflush : public testing::Test
{
public:
    static constexpr ShaftState NominalRPM{ 1000 };
    static constexpr ShaftState InGearThreshold{ 800 };

    static constexpr auto ElectricMachineStoppedThreshold = Convert::ConstantTo<RPM>( 100 );

    // Note that these (and in fact, all RPMs in the Electric Transmission Interface) are
    // Jet Shaft equivalent RPMs, so these tests don't need to be concerned with any Gearbox Ratios.
    static inline const Bounds GearboxEngageRPM
    {
        RPM::FromConstant( 500 ),
        RPM::FromConstant( 500 ),
        RPM::FromConstant( 100 )
    };
    static inline const Bounds GearboxDisengageRPM
    {
        RPM::FromConstant( 200 ),
        RPM::FromConstant( 200 ),
        RPM::FromConstant( 100 )
    };

    // The RPM provided to Engage in Backflush is the same, but the resulting Output will be inverted:
    static constexpr auto NominalEngageRPM = Convert::ConstantTo<RPMBipolar>( 500 );
    static constexpr auto NominalDisengageRPM = Convert::ConstantTo<RPMBipolar>( 200 );
    static constexpr auto NominalEngageRPMBackflush = Convert::ConstantTo<RPMBipolar>( -500 );
    static constexpr auto NominalDisengageRPMBackflush = Convert::ConstantTo<RPMBipolar>( -200 );

    static constexpr bool NoGearboxBackflush = false;
    static constexpr Discrete AuxiliaryClutchNotFitted = Discrete::NotFitted;
    static constexpr bool ZTESHasNotBeenActiveRecently = false;
};

TEST_F( TestElectricOnlyTransmissionWithGearboxNoGearboxBackflush, TestInitial )
{
    ElectricOnlyTransmission transmission{ true };
    // Electric Only transmission is always engaged
    EXPECT_TRUE( transmission.IsEngaged() );

    ElectricOnlyTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Neutral };
    ElectricOnlyTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, AuxiliaryClutchNotFitted };
    ElectricOnlyTransmission::Output expected{ Zero<RPMBipolar>, GearboxState::Neutral, GearboxState::Neutral };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    ElectricOnlyTransmission::Output output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                                                   GearboxEngageRPM, GearboxDisengageRPM, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestElectricOnlyTransmissionWithGearboxNoGearboxBackflush, TestNToD )
{
    ElectricOnlyTransmission transmission{ true };
    EXPECT_TRUE( transmission.IsEngaged() );

    ElectricOnlyTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Neutral };
    ElectricOnlyTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, AuxiliaryClutchNotFitted };
    ElectricOnlyTransmission::Output expected{ Zero<RPMBipolar>, GearboxState::Neutral, GearboxState::Neutral };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Start up in Neutral
    ElectricOnlyTransmission::Output output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                                                   GearboxEngageRPM, GearboxDisengageRPM, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    mode = ElectricMachineMode::RPM;

    // Ask for Drive - should spin up the EM
    demand.ShaftEngagement = GearboxState::Drive;
    expected.RPM = NominalEngageRPM;
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // EM spinning within bounds - should try and engage the gearbox
    feedback.Quantity = NominalEngageRPM;
    expected.PhysicalGearbox = GearboxState::Drive;
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Gearbox engages, but RPM is still below threshold so still report Shaft Engagement Neutral
    feedback.PhysicalGearbox = GearboxState::Drive;
    expected.RPM = NominalRPM.JetRPMBipolar();
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Achieve nominal RPM - should report Shaft Engagement as Drive
    feedback.Quantity = NominalRPM.JetRPMBipolar();
    expected.ShaftEngagement = GearboxState::Drive;
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Then should stay engaged
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestElectricOnlyTransmissionWithGearboxNoGearboxBackflush, TestNToB )
{
    ElectricOnlyTransmission transmission{ true };
    EXPECT_TRUE( transmission.IsEngaged() );

    ElectricOnlyTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Neutral };
    ElectricOnlyTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, AuxiliaryClutchNotFitted };
    ElectricOnlyTransmission::Output expected{ Zero<RPMBipolar>, GearboxState::Neutral, GearboxState::Neutral };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Start up in Neutral
    ElectricOnlyTransmission::Output output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                                                   GearboxEngageRPM, GearboxDisengageRPM, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    mode = ElectricMachineMode::RPM;

    // Ask for Backflush - should spin up the EM
    demand.ShaftEngagement = GearboxState::Backflush;
    expected.RPM = NominalEngageRPMBackflush;
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // EM spinning within bounds - should try and engage the gearbox
    feedback.Quantity = NominalEngageRPMBackflush;
    expected.PhysicalGearbox = GearboxState::Drive;
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Gearbox engages, but RPM is still below threshold so still report Shaft Engagement Neutral
    feedback.PhysicalGearbox = GearboxState::Drive;
    expected.RPM = NominalRPM.JetRPMBipolar( true );
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Achieve nominal RPM - should report Shaft Engagement as Backflush
    feedback.Quantity = NominalRPM.JetRPMBipolar( true );
    expected.ShaftEngagement = GearboxState::Backflush;
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Then should stay engaged
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestElectricOnlyTransmissionWithGearboxNoGearboxBackflush, TestDToN )
{
    ElectricOnlyTransmission transmission{ true };
    EXPECT_TRUE( transmission.IsEngaged() );

    ElectricOnlyTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Drive };
    ElectricOnlyTransmission::Feedback feedback{ NominalEngageRPM, GearboxState::Neutral, AuxiliaryClutchNotFitted };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Same as NToD
    {
        (void) transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                    GearboxEngageRPM, GearboxDisengageRPM, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );

        feedback.PhysicalGearbox = GearboxState::Drive;
        feedback.Quantity = NominalRPM.JetRPMBipolar();
        auto output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                           GearboxEngageRPM, GearboxDisengageRPM, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );

        ElectricOnlyTransmission::Output expected{ NominalRPM.JetRPMBipolar(), GearboxState::Drive, GearboxState::Drive };
        EXPECT_EQ( expected, output );
        EXPECT_TRUE( transmission.IsEngaged() );
    }

    // Ask for Neutral - should spin to the disengage RPM
    demand.ShaftEngagement = GearboxState::Neutral;
    auto output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                       GearboxEngageRPM, GearboxDisengageRPM, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );

    ElectricOnlyTransmission::Output expected{ NominalDisengageRPM, GearboxState::Drive, GearboxState::Drive };
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // EM spinning within bounds - should try and disengage the gearbox
    feedback.Quantity = NominalDisengageRPM;
    expected.PhysicalGearbox = GearboxState::Neutral;
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Gearbox disengages, should get Neutral Shaft Engagement and stop the EM
    feedback.PhysicalGearbox = GearboxState::Neutral;
    expected.ShaftEngagement = GearboxState::Neutral;
    expected.RPM = Zero<RPMBipolar>;
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

}

TEST_F( TestElectricOnlyTransmissionWithGearboxNoGearboxBackflush, TestBToN )
{
    ElectricOnlyTransmission transmission{ true };
    EXPECT_TRUE( transmission.IsEngaged() );

    ElectricOnlyTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Backflush };
    ElectricOnlyTransmission::Feedback feedback{ NominalEngageRPMBackflush, GearboxState::Neutral, AuxiliaryClutchNotFitted };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Same as NToB
    {
        (void) transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                    GearboxEngageRPM, GearboxDisengageRPM, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );

        feedback.PhysicalGearbox = GearboxState::Drive;
        feedback.Quantity = NominalRPM.JetRPMBipolar( true );
        auto output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                           GearboxEngageRPM, GearboxDisengageRPM, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );

        ElectricOnlyTransmission::Output expected{ NominalRPM.JetRPMBipolar( true ), GearboxState::Backflush, GearboxState::Drive };
        EXPECT_EQ( expected, output );
        EXPECT_TRUE( transmission.IsEngaged() );
    }

    // Ask for Neutral - should spin to the disengage RPM
    demand.ShaftEngagement = GearboxState::Neutral;
    auto output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                       GearboxEngageRPM, GearboxDisengageRPM, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );

    ElectricOnlyTransmission::Output expected{ NominalDisengageRPMBackflush, GearboxState::Backflush, GearboxState::Drive };
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // EM spinning within bounds - should try and disengage the gearbox
    feedback.Quantity = NominalDisengageRPMBackflush;
    expected.PhysicalGearbox = GearboxState::Neutral;
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Gearbox disengages, should get Neutral Shaft Engagement and stop the EM
    feedback.PhysicalGearbox = GearboxState::Neutral;
    expected.ShaftEngagement = GearboxState::Neutral;
    expected.RPM = Zero<RPMBipolar>;
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

}

//
TEST_F( TestElectricOnlyTransmissionWithGearboxNoGearboxBackflush, TestDToB )
{
    // Shouldn't be possible to happen without going via N, but just covering bases
    ElectricOnlyTransmission transmission{ true };
    EXPECT_TRUE( transmission.IsEngaged() );

    ElectricOnlyTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Drive };
    ElectricOnlyTransmission::Feedback feedback{ NominalEngageRPM, GearboxState::Neutral, AuxiliaryClutchNotFitted };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Same as NToD
    {
        (void) transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                    GearboxEngageRPM, GearboxDisengageRPM, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );

        feedback.PhysicalGearbox = GearboxState::Drive;
        feedback.Quantity = NominalRPM.JetRPMBipolar();
        auto output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                           GearboxEngageRPM, GearboxDisengageRPM, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );

        ElectricOnlyTransmission::Output expected{ NominalRPM.JetRPMBipolar(), GearboxState::Drive, GearboxState::Drive };
        EXPECT_EQ( expected, output );
        EXPECT_TRUE( transmission.IsEngaged() );
    }

    // Ask for Drive - should just reverse the sign of the EM output
    demand.ShaftEngagement = GearboxState::Backflush;
    auto output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                       GearboxEngageRPM, GearboxDisengageRPM, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );

    ElectricOnlyTransmission::Output expected{ NominalRPM.JetRPMBipolar( true ), GearboxState::Neutral, GearboxState::Drive };
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Achieve nominal RPM - should report Shaft Engagement as Backflush
    feedback.Quantity = NominalRPM.JetRPMBipolar( true );
    expected.ShaftEngagement = GearboxState::Backflush;
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Then should stay engaged
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestElectricOnlyTransmissionWithGearboxNoGearboxBackflush, TestBToD )
{
    // Shouldn't be possible to happen without going via N, but just covering bases
    ElectricOnlyTransmission transmission{ true };
    EXPECT_TRUE( transmission.IsEngaged() );

    ElectricOnlyTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Backflush };
    ElectricOnlyTransmission::Feedback feedback{ NominalEngageRPMBackflush, GearboxState::Neutral, AuxiliaryClutchNotFitted };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Same as NToB
    {
        (void) transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                    GearboxEngageRPM, GearboxDisengageRPM, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );

        feedback.PhysicalGearbox = GearboxState::Drive;
        feedback.Quantity = NominalRPM.JetRPMBipolar( true );
        auto output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                           GearboxEngageRPM, GearboxDisengageRPM, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );

        ElectricOnlyTransmission::Output expected{ NominalRPM.JetRPMBipolar( true ), GearboxState::Backflush, GearboxState::Drive };
        EXPECT_EQ( expected, output );
        EXPECT_TRUE( transmission.IsEngaged() );
    }

    // Ask for Drive - should just reverse the sign of the EM output
    demand.ShaftEngagement = GearboxState::Drive;
    auto output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                       GearboxEngageRPM, GearboxDisengageRPM, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );

    ElectricOnlyTransmission::Output expected{ NominalRPM.JetRPMBipolar(), GearboxState::Neutral, GearboxState::Drive };
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Achieve nominal RPM - should report Shaft Engagement as Backflush
    feedback.Quantity = NominalRPM.JetRPMBipolar();
    expected.ShaftEngagement = GearboxState::Drive;
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Then should stay engaged
    output = transmission.Update( demand, feedback, mode, InGearThreshold.JetRPM,
                                  GearboxEngageRPM, GearboxDisengageRPM, NoGearboxBackflush, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

