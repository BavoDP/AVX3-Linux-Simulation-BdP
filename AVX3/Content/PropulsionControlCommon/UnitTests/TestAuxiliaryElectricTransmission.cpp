/// Test the Propulsion Control Electric Transmission utility class
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"
#include "AuxiliaryElectricTransmission.h"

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

class TestAuxiliaryElectricTransmission : public testing::Test
{
public:

    static constexpr ShaftState NominalRPM{ 1000 };
    static constexpr ShaftState InGearThreshold{ 800 };

    static constexpr auto ElectricMachineStoppedThreshold = Convert::ConstantTo<RPM>( 100 );

    static constexpr Bounds<RPM> NoAuxiliaryClutch{};

    static constexpr bool ZTESHasNotBeenActiveRecently = false;
};

TEST_F( TestAuxiliaryElectricTransmission, TestAuxiliaryElectricTransmissionEngageToD )
{
    AuxiliaryElectricTransmission transmission;
    EXPECT_FALSE( transmission.IsEngaged() );

    AuxiliaryElectricTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Drive };
    AuxiliaryElectricTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::NotFitted };
    AuxiliaryElectricTransmission::Output expected{ NominalRPM.JetRPMBipolar(), GearboxState::Neutral, Discrete::NotFitted };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    AuxiliaryElectricTransmission::Output output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                                                        NoAuxiliaryClutch, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );

    feedback.Quantity = InGearThreshold.JetRPMBipolar();
    expected.ShaftEngagement = GearboxState::Drive;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  NoAuxiliaryClutch, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  NoAuxiliaryClutch, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestAuxiliaryElectricTransmission, TestAuxiliaryElectricTransmissionEngageToN )
{
    AuxiliaryElectricTransmission transmission;
    EXPECT_FALSE( transmission.IsEngaged() );

    AuxiliaryElectricTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Neutral };
    AuxiliaryElectricTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::NotFitted };
    AuxiliaryElectricTransmission::Output expected{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::NotFitted };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    AuxiliaryElectricTransmission::Output output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                                               NoAuxiliaryClutch, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  NoAuxiliaryClutch, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestAuxiliaryElectricTransmission, TestAuxiliaryElectricTransmissionEngageToB )
{
    AuxiliaryElectricTransmission transmission;
    EXPECT_FALSE( transmission.IsEngaged() );

    AuxiliaryElectricTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Backflush };
    AuxiliaryElectricTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::NotFitted };
    AuxiliaryElectricTransmission::Output expected{ NominalRPM.JetRPMBipolar( true ), GearboxState::Neutral, Discrete::NotFitted };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    AuxiliaryElectricTransmission::Output output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                                               NoAuxiliaryClutch, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );

    feedback.Quantity = InGearThreshold.JetRPMBipolar( true );
    expected.ShaftEngagement = GearboxState::Backflush;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  NoAuxiliaryClutch, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  NoAuxiliaryClutch, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestAuxiliaryElectricTransmission, TestAuxiliaryElectricTransmissionTransitionFromNToD )
{
    AuxiliaryElectricTransmission transmission;
    AuxiliaryElectricTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Neutral };
    AuxiliaryElectricTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::NotFitted };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Same as EngageToN
    {
        AuxiliaryElectricTransmission::Output output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                                                            NoAuxiliaryClutch, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );
        EXPECT_TRUE( transmission.IsEngaged() );
    }

    AuxiliaryElectricTransmission::Output expected{ NominalRPM.JetRPMBipolar(), GearboxState::Neutral, Discrete::NotFitted };
    demand.ShaftEngagement = GearboxState::Drive;
    AuxiliaryElectricTransmission::Output output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                                                        NoAuxiliaryClutch, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    feedback.Quantity = InGearThreshold.JetRPMBipolar();
    expected.ShaftEngagement = GearboxState::Drive;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  NoAuxiliaryClutch, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestAuxiliaryElectricTransmission, TestAuxiliaryElectricTransmissionTransitionFromNToB )
{
    AuxiliaryElectricTransmission transmission;
    AuxiliaryElectricTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Neutral };
    AuxiliaryElectricTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::NotFitted };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Same as EngageToN
    {
        AuxiliaryElectricTransmission::Output output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                                                   NoAuxiliaryClutch, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );
        EXPECT_TRUE( transmission.IsEngaged() );
    }

    AuxiliaryElectricTransmission::Output expected{ NominalRPM.JetRPMBipolar( true ), GearboxState::Neutral, Discrete::NotFitted };
    demand.ShaftEngagement = GearboxState::Backflush;
    AuxiliaryElectricTransmission::Output output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                                               NoAuxiliaryClutch, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    feedback.Quantity = InGearThreshold.JetRPMBipolar( true );
    expected.ShaftEngagement = GearboxState::Backflush;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  NoAuxiliaryClutch, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestAuxiliaryElectricTransmission, TestAuxiliaryElectricTransmissionTransitionFromDToN )
{
    AuxiliaryElectricTransmission transmission;
    AuxiliaryElectricTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Drive };
    AuxiliaryElectricTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::NotFitted };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Same as EngageToD
    {
        feedback.Quantity = InGearThreshold.JetRPMBipolar();
        (void)transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                   NoAuxiliaryClutch, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );
        EXPECT_TRUE( transmission.IsEngaged() );
    }

    AuxiliaryElectricTransmission::Output expected{ Zero<RPMBipolar>, GearboxState::Drive, Discrete::NotFitted };

    // Goes instantly to Neutral, but stays Engaged
    demand.ShaftEngagement = GearboxState::Neutral;
    expected.ShaftEngagement = GearboxState::Neutral;

    AuxiliaryElectricTransmission::Output output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                                               NoAuxiliaryClutch, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestAuxiliaryElectricTransmission, TestAuxiliaryElectricTransmissionTransitionFromBToN )
{
    AuxiliaryElectricTransmission transmission;
    AuxiliaryElectricTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Backflush };
    AuxiliaryElectricTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::NotFitted };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Same as EngageToB
    {
        (void)transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                   NoAuxiliaryClutch, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );
        feedback.Quantity = InGearThreshold.JetRPMBipolar( true );
        (void)transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                   NoAuxiliaryClutch, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );
        EXPECT_TRUE( transmission.IsEngaged() );
    }

    AuxiliaryElectricTransmission::Output expected{ Zero<RPMBipolar>, GearboxState::Backflush, Discrete::NotFitted };

    // Goes instantly to Neutral, but stays Engaged
    demand.ShaftEngagement = GearboxState::Neutral;
    expected.ShaftEngagement = GearboxState::Neutral;

    AuxiliaryElectricTransmission::Output output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                                               NoAuxiliaryClutch, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestAuxiliaryElectricTransmission, TestAuxiliaryElectricTransmissionTransitionFromDToB )
{
    // Shouldn't be possible to happen without going via N, but just covering bases
    AuxiliaryElectricTransmission transmission;
    AuxiliaryElectricTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Drive };
    AuxiliaryElectricTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::NotFitted };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Same as EngageToD
    {
        feedback.Quantity = InGearThreshold.JetRPMBipolar();
        (void)transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                   NoAuxiliaryClutch, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );
        EXPECT_TRUE( transmission.IsEngaged() );
    }

    AuxiliaryElectricTransmission::Output expected{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::NotFitted };
    demand.ShaftEngagement = GearboxState::Backflush;
    AuxiliaryElectricTransmission::Output output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                                               NoAuxiliaryClutch, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );
    expected.RPM = NominalRPM.JetRPMBipolar( true );

    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    feedback.Quantity = InGearThreshold.JetRPMBipolar( true );
    expected.ShaftEngagement = GearboxState::Backflush;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  NoAuxiliaryClutch, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestAuxiliaryElectricTransmission, TestAuxiliaryElectricTransmissionTransitionFromBToD )
{
    // Shouldn't be possible to happen without going via N, but just covering bases
    AuxiliaryElectricTransmission transmission;
    AuxiliaryElectricTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Backflush };
    AuxiliaryElectricTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::NotFitted };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Same as EngageToB
    {
        feedback.Quantity = InGearThreshold.JetRPMBipolar( true );
        (void)transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                   NoAuxiliaryClutch, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );
        EXPECT_TRUE( transmission.IsEngaged() );
    }

    AuxiliaryElectricTransmission::Output expected{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::NotFitted };
    demand.ShaftEngagement = GearboxState::Drive;
    feedback.Quantity = Zero<RPMBipolar>;
    AuxiliaryElectricTransmission::Output output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                                               NoAuxiliaryClutch, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );
    expected.RPM = NominalRPM.JetRPMBipolar();

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  NoAuxiliaryClutch, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    feedback.Quantity = InGearThreshold.JetRPMBipolar();
    expected.ShaftEngagement = GearboxState::Drive;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  NoAuxiliaryClutch, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestAuxiliaryElectricTransmission, TestAuxiliaryElectricTransmissionDisengageFromD )
{
    AuxiliaryElectricTransmission transmission;
    AuxiliaryElectricTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Drive };
    AuxiliaryElectricTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::NotFitted };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Same as EngageToD
    {
        feedback.Quantity = InGearThreshold.JetRPMBipolar();
        (void)transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                   NoAuxiliaryClutch, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );
        EXPECT_TRUE( transmission.IsEngaged() );
    }

    AuxiliaryElectricTransmission::Output expected{ Zero<RPMBipolar>, GearboxState::Drive, Discrete::NotFitted };
    AuxiliaryElectricTransmission::Output output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Drop the RPM to Zero
    feedback.Quantity = Zero<RPMBipolar>;

    output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );

    // Remains disengaged if called again, however now turns the RPM off and returns the physical gearbox feedback
    expected.RPM = RPMBipolar::Error;
    expected.ShaftEngagement = GearboxState::Neutral;

    output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );

    // Disengage shouldn't really be called once Disengaged and back in Diesel, but if it does it keeps the EM off.
    feedback.PhysicalGearbox = GearboxState::Drive;
    expected.ShaftEngagement = GearboxState::Drive;
    feedback.Quantity = NominalRPM.JetRPMBipolar();
    expected.RPM = RPMBipolar::Error;

    output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );
}

TEST_F( TestAuxiliaryElectricTransmission, TestAuxiliaryElectricTransmissionDisengageFromN )
{
    AuxiliaryElectricTransmission transmission;
    AuxiliaryElectricTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Neutral };
    AuxiliaryElectricTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::NotFitted };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Same as EngageToN
    {
        AuxiliaryElectricTransmission::Output output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                                                   NoAuxiliaryClutch, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );
        EXPECT_TRUE( transmission.IsEngaged() );
    }

    // Fake spinning to cause it to not Disengage
    feedback.Quantity = NominalRPM.JetRPMBipolar();
    AuxiliaryElectricTransmission::Output expected{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::NotFitted };

    AuxiliaryElectricTransmission::Output output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Drop the RPM to Zero
    feedback.Quantity = Zero<RPMBipolar>;

    output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );

    // Remains disengaged if called again, however now turns the RPM off and returns the physical gearbox feedback
    expected.RPM = RPMBipolar::Error;

    output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );

    // Disengage shouldn't really be called once Disengaged and back in Diesel, but if it does it keeps the EM off.
    feedback.PhysicalGearbox = GearboxState::Drive;
    expected.ShaftEngagement = GearboxState::Drive;
    feedback.Quantity = NominalRPM.JetRPMBipolar();
    expected.RPM = RPMBipolar::Error;

    output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );
}

TEST_F( TestAuxiliaryElectricTransmission, TestAuxiliaryElectricTransmissionDisengageFromB )
{
    AuxiliaryElectricTransmission transmission;
    AuxiliaryElectricTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Backflush };
    AuxiliaryElectricTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::NotFitted };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Same as EngageToB
    {
        feedback.Quantity = InGearThreshold.JetRPMBipolar( true );
        (void)transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                   NoAuxiliaryClutch, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );
        EXPECT_TRUE( transmission.IsEngaged() );
    }

    AuxiliaryElectricTransmission::Output expected{ Zero<RPMBipolar>, GearboxState::Backflush, Discrete::NotFitted };
    AuxiliaryElectricTransmission::Output output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Drop the RPM to Zero
    feedback.Quantity = Zero<RPMBipolar>;

    output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );

    // Remains disengaged if called again, however now turns the RPM off and returns the physical gearbox feedback
    expected.RPM = RPMBipolar::Error;
    expected.ShaftEngagement = GearboxState::Neutral;

    output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );

    // Disengage shouldn't really be called once Disengaged and back in Diesel, but if it does it keeps the EM off.
    feedback.PhysicalGearbox = GearboxState::Drive;
    expected.ShaftEngagement = GearboxState::Drive;
    feedback.Quantity = NominalRPM.JetRPMBipolar( true );
    expected.RPM = RPMBipolar::Error;

    output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, NoAuxiliaryClutch, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );
}

class TestAuxiliaryElectricTransmissionWithAuxClutchAndNoEngageOrDisengageRPM : public testing::Test
{
public:
    static constexpr ShaftState NominalRPM{ 1000 };
    static constexpr ShaftState InGearThreshold{ 800 };

    static constexpr auto ElectricMachineStoppedThreshold = Convert::ConstantTo<RPM>( 100 );

    // Not Fitted means "Any RPM": It will engage at whatever the demanded RPM is and Disengage at whatever RPM it is at.
    // To Engage before spinning up, the Engage RPM should be 0.
    // To only Disengage after spinning down, the Disengage RPM should be 0.
    //
    // Note that these (and in fact, all RPMs in the Electric Transmission Interface) are
    // Jet Shaft equivalent RPMs, so these tests don't need to be concerned with any Gearbox Ratios.
    static constexpr Bounds<RPM> AuxiliaryClutchEngageRPM{};
    static constexpr Bounds<RPM> AuxiliaryClutchDisengageRPM{};
    static constexpr Bounds<RPM> AuxiliaryClutchEngageRPMBackflush{};
    static constexpr Bounds<RPM> AuxiliaryClutchDisengageRPMBackflush{};
    static constexpr bool ZTESHasNotBeenActiveRecently = false;
};

TEST_F( TestAuxiliaryElectricTransmissionWithAuxClutchAndNoEngageOrDisengageRPM, TestAuxiliaryElectricTransmissionEngageToD )
{
    AuxiliaryElectricTransmission transmission;
    EXPECT_FALSE( transmission.IsEngaged() );

    AuxiliaryElectricTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Drive };
    AuxiliaryElectricTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::Off };
    AuxiliaryElectricTransmission::Output expected{ NominalRPM.JetRPMBipolar(), GearboxState::Neutral, Discrete::Off };
    ElectricMachineMode mode = ElectricMachineMode::Off;

    AuxiliaryElectricTransmission::Output output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                                               AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );

    // It should spin straight up to the Demanded RPM, and try to engage immediately (no Bounds on RPM)
    mode = ElectricMachineMode::RPM;
    expected.AuxiliaryClutch = Discrete::On;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );

    feedback.Quantity = NominalRPM.JetRPMBipolar();
    expected.AuxiliaryClutch = Discrete::On;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );

    feedback.AuxiliaryClutch = Discrete::On;
    expected.ShaftEngagement = GearboxState::Drive;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestAuxiliaryElectricTransmissionWithAuxClutchAndNoEngageOrDisengageRPM, TestAuxiliaryElectricTransmissionEngageToN )
{
    AuxiliaryElectricTransmission transmission;
    EXPECT_FALSE( transmission.IsEngaged() );

    AuxiliaryElectricTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Neutral };
    AuxiliaryElectricTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::Off };
    AuxiliaryElectricTransmission::Output expected{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::Off };
    ElectricMachineMode mode = ElectricMachineMode::Off;

    AuxiliaryElectricTransmission::Output output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                                               AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );

    mode = ElectricMachineMode::RPM;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestAuxiliaryElectricTransmissionWithAuxClutchAndNoEngageOrDisengageRPM, TestAuxiliaryElectricTransmissionEngageToB )
{
    AuxiliaryElectricTransmission transmission;
    EXPECT_FALSE( transmission.IsEngaged() );

    AuxiliaryElectricTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Backflush };
    AuxiliaryElectricTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::Off };
    AuxiliaryElectricTransmission::Output expected{ NominalRPM.JetRPMBipolar( true ), GearboxState::Neutral, Discrete::Off };
    ElectricMachineMode mode = ElectricMachineMode::Off;

    AuxiliaryElectricTransmission::Output output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                                               AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );

    // It should spin straight up to the Demanded RPM, and try to engage immediately (no Bounds on RPM)
    mode = ElectricMachineMode::RPM;
    expected.AuxiliaryClutch = Discrete::On;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );

    feedback.Quantity = NominalRPM.JetRPMBipolar( true );
    expected.AuxiliaryClutch = Discrete::On;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );

    feedback.AuxiliaryClutch = Discrete::On;
    expected.ShaftEngagement = GearboxState::Backflush;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestAuxiliaryElectricTransmissionWithAuxClutchAndNoEngageOrDisengageRPM, TestAuxiliaryElectricTransmissionTransitionFromNToD )
{
    AuxiliaryElectricTransmission transmission;
    AuxiliaryElectricTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Neutral };
    AuxiliaryElectricTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::Off };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Same as EngageToN
    {
        AuxiliaryElectricTransmission::Output output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                                                   AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
        EXPECT_TRUE( transmission.IsEngaged() );
    }

    AuxiliaryElectricTransmission::Output expected{ NominalRPM.JetRPMBipolar(), GearboxState::Neutral, Discrete::On };
    demand.ShaftEngagement = GearboxState::Drive;
    AuxiliaryElectricTransmission::Output output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                                               AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    feedback.AuxiliaryClutch = Discrete::On;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    feedback.Quantity = NominalRPM.JetRPMBipolar();
    expected.ShaftEngagement = GearboxState::Drive;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestAuxiliaryElectricTransmissionWithAuxClutchAndNoEngageOrDisengageRPM, TestAuxiliaryElectricTransmissionTransitionFromNToB )
{
    AuxiliaryElectricTransmission transmission;
    AuxiliaryElectricTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Neutral };
    AuxiliaryElectricTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::Off };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Same as EngageToN
    {
        AuxiliaryElectricTransmission::Output output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                                                   AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
        EXPECT_TRUE( transmission.IsEngaged() );
    }

    AuxiliaryElectricTransmission::Output expected{ NominalRPM.JetRPMBipolar( true ), GearboxState::Neutral, Discrete::On };
    demand.ShaftEngagement = GearboxState::Backflush;
    AuxiliaryElectricTransmission::Output output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                                               AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    feedback.Quantity = NominalRPM.JetRPMBipolar( true );

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    feedback.AuxiliaryClutch = Discrete::On;
    expected.ShaftEngagement = GearboxState::Backflush;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestAuxiliaryElectricTransmissionWithAuxClutchAndNoEngageOrDisengageRPM, TestAuxiliaryElectricTransmissionTransitionFromDToN )
{
    AuxiliaryElectricTransmission transmission;
    AuxiliaryElectricTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Drive };
    AuxiliaryElectricTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::On };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Same as EngageToD
    {
        (void)transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                   AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
        (void)transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                   AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
        (void)transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                   AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
        feedback.Quantity = NominalRPM.JetRPMBipolar();
        (void)transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                   AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
        (void)transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                   AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
        EXPECT_TRUE( transmission.IsEngaged() );
    }

    // Stays in Drive until the Aux Clutch is disengaged, demand stays where it is until it has finished Disengaging.
    AuxiliaryElectricTransmission::Output expected{ NominalRPM.JetRPMBipolar(), GearboxState::Drive, Discrete::Off };
    feedback.Quantity = NominalRPM.JetRPMBipolar();
    demand.ShaftEngagement = GearboxState::Neutral;

    AuxiliaryElectricTransmission::Output output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                                               AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Once the Auxiliary Clutch is disengaged, the shift to Neutral is complete.
    // The Electric Motor will be turned off, but as it's no longer connected to the shaft,
    // it doesn't need to be stopped for N to be achieved.
    feedback.AuxiliaryClutch = Discrete::Off;
    expected.RPM = Zero<RPMBipolar>;
    expected.ShaftEngagement = GearboxState::Neutral;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestAuxiliaryElectricTransmissionWithAuxClutchAndNoEngageOrDisengageRPM, TestAuxiliaryElectricTransmissionTransitionFromBToN )
{
    AuxiliaryElectricTransmission transmission;
    AuxiliaryElectricTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Backflush };
    AuxiliaryElectricTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::On };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Same as EngageToB
    {
        (void)transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                   AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
        (void)transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                   AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
        (void)transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                   AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
        feedback.Quantity = NominalRPM.JetRPMBipolar( true );
        (void)transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                   AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
        (void)transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                   AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
        EXPECT_TRUE( transmission.IsEngaged() );
    }

    // Stays in Backflush until the Aux Clutch is disengaged, demand stays where it is until it has finished Disengaging.
    AuxiliaryElectricTransmission::Output expected{ NominalRPM.JetRPMBipolar( true ), GearboxState::Backflush, Discrete::Off };
    feedback.Quantity = NominalRPM.JetRPMBipolar( true );
    demand.ShaftEngagement = GearboxState::Neutral;

    AuxiliaryElectricTransmission::Output output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                                               AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Once the Auxiliary Clutch is disengaged, the shift to Neutral is complete.
    // The Electric Motor will be turned off, but as it's no longer connected to the shaft,
    // it doesn't need to be stopped for N to be achieved.
    feedback.AuxiliaryClutch = Discrete::Off;
    expected.RPM = Zero<RPMBipolar>;
    expected.ShaftEngagement = GearboxState::Neutral;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestAuxiliaryElectricTransmissionWithAuxClutchAndNoEngageOrDisengageRPM, TestAuxiliaryElectricTransmissionTransitionFromDToB )
{
    // Shouldn't be possible to happen without going via N, but just covering bases
    AuxiliaryElectricTransmission transmission;
    AuxiliaryElectricTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Drive };
    AuxiliaryElectricTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::On };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Same as EngageToD
    {
        feedback.Quantity = NominalRPM.JetRPMBipolar();
        (void)transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                   AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
        EXPECT_TRUE( transmission.IsEngaged() );
    }

    AuxiliaryElectricTransmission::Output expected{ NominalRPM.JetRPMBipolar( true ), GearboxState::Neutral, Discrete::On };
    demand.ShaftEngagement = GearboxState::Backflush;
    AuxiliaryElectricTransmission::Output output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                                               AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    feedback.Quantity = InGearThreshold.JetRPMBipolar( true );
    expected.ShaftEngagement = GearboxState::Backflush;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestAuxiliaryElectricTransmissionWithAuxClutchAndNoEngageOrDisengageRPM, TestAuxiliaryElectricTransmissionTransitionFromBToD )
{
    // Shouldn't be possible to happen without going via N, but just covering bases
    AuxiliaryElectricTransmission transmission;
    AuxiliaryElectricTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Backflush };
    AuxiliaryElectricTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::On };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Same as EngageToB
    {
        feedback.Quantity = NominalRPM.JetRPMBipolar( true );
        (void)transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                   AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
        EXPECT_TRUE( transmission.IsEngaged() );
    }

    AuxiliaryElectricTransmission::Output expected{ NominalRPM.JetRPMBipolar(), GearboxState::Neutral, Discrete::On };
    demand.ShaftEngagement = GearboxState::Drive;
    AuxiliaryElectricTransmission::Output output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                                               AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    feedback.Quantity = InGearThreshold.JetRPMBipolar();
    expected.ShaftEngagement = GearboxState::Drive;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestAuxiliaryElectricTransmissionWithAuxClutchAndNoEngageOrDisengageRPM, TestAuxiliaryElectricTransmissionDisengageFromD )
{
    AuxiliaryElectricTransmission transmission;
    AuxiliaryElectricTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Drive };
    AuxiliaryElectricTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::On };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Same as EngageToD
    {
        (void)transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                   AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
        (void)transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                   AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
        (void)transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                   AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
        feedback.Quantity = NominalRPM.JetRPMBipolar();
        (void)transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                   AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
        (void)transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                   AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
        EXPECT_TRUE( transmission.IsEngaged() );
    }

    AuxiliaryElectricTransmission::Output expected{ NominalRPM.JetRPMBipolar(), GearboxState::Drive, Discrete::Off };
    AuxiliaryElectricTransmission::Output output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // The Auxiliary Clutch is disengaged, therefore so is the Electric Transmission.
    // It will now drive Zero RPM. It does not need to wait for the Electric Machine RPM Feedback, as it is now
    // disconnected completely from the shaft.
    feedback.AuxiliaryClutch = Discrete::Off;
    expected.RPM = Zero<RPMBipolar>;

    output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );

    // Remains disengaged if called again, however now turns the RPM off and returns the physical gearbox feedback
    expected.RPM = RPMBipolar::Error;
    expected.ShaftEngagement = GearboxState::Neutral;

    output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );

    // Disengage shouldn't really be called once Disengaged and back in Diesel, but if it does it keeps the EM off.
    feedback.PhysicalGearbox = GearboxState::Drive;
    expected.ShaftEngagement = GearboxState::Drive;
    feedback.Quantity = NominalRPM.JetRPMBipolar();
    expected.RPM = RPMBipolar::Error;

    output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );
}

TEST_F( TestAuxiliaryElectricTransmissionWithAuxClutchAndNoEngageOrDisengageRPM, TestAuxiliaryElectricTransmissionDisengageFromN )
{
    AuxiliaryElectricTransmission transmission;
    AuxiliaryElectricTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Neutral };
    AuxiliaryElectricTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::On };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Same as EngageToN
    {
        AuxiliaryElectricTransmission::Output output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                                                   AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
        EXPECT_TRUE( transmission.IsEngaged() );
    }

    // Fake Aux Clutch engaged to cause it to not Disengage:
    AuxiliaryElectricTransmission::Output expected{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::Off };

    AuxiliaryElectricTransmission::Output output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // The Auxiliary Clutch is disengaged, therefore so is the Electric Transmission.
    // It does not need to wait for the Electric Machine RPM Feedback, as it is now disconnected completely from the shaft.
    feedback.AuxiliaryClutch = Discrete::Off;

    output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );

    // Remains disengaged if called again, however now turns the RPM off and returns the physical gearbox feedback
    expected.RPM = RPMBipolar::Error;

    output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );

    // Disengage shouldn't really be called once Disengaged and back in Diesel, but if it does it keeps the EM off.
    feedback.PhysicalGearbox = GearboxState::Drive;
    expected.ShaftEngagement = GearboxState::Drive;
    feedback.Quantity = NominalRPM.JetRPMBipolar();
    expected.RPM = RPMBipolar::Error;

    output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );
}

TEST_F( TestAuxiliaryElectricTransmissionWithAuxClutchAndNoEngageOrDisengageRPM, TestAuxiliaryElectricTransmissionDisengageFromB )
{
    AuxiliaryElectricTransmission transmission;
    AuxiliaryElectricTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Backflush };
    AuxiliaryElectricTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::On };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Same as EngageToB
    {
        (void)transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                   AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
        (void)transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                   AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
        (void)transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                   AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
        feedback.Quantity = NominalRPM.JetRPMBipolar( true );
        (void)transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                   AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
        (void)transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                   AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
        EXPECT_TRUE( transmission.IsEngaged() );
    }

    AuxiliaryElectricTransmission::Output expected{ NominalRPM.JetRPMBipolar( true ), GearboxState::Backflush, Discrete::Off };
    AuxiliaryElectricTransmission::Output output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // The Auxiliary Clutch is disengaged, therefore so is the Electric Transmission.
    // It will now drive Zero RPM. It does not need to wait for the Electric Machine RPM Feedback, as it is now
    // disconnected completely from the shaft.
    feedback.AuxiliaryClutch = Discrete::Off;
    expected.RPM = Zero<RPMBipolar>;

    output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );

    // Remains disengaged if called again, however now turns the RPM off and returns the physical gearbox feedback
    expected.RPM = RPMBipolar::Error;
    expected.ShaftEngagement = GearboxState::Neutral;

    output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );

    // Disengage shouldn't really be called once Disengaged and back in Diesel, but if it does it keeps the EM off.
    feedback.PhysicalGearbox = GearboxState::Drive;
    expected.ShaftEngagement = GearboxState::Drive;
    feedback.Quantity = NominalRPM.JetRPMBipolar();
    expected.RPM = RPMBipolar::Error;

    output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );
}

class TestAuxiliaryElectricTransmissionWithAuxClutch : public testing::Test
{
public:
    static constexpr ShaftState NominalRPM{ 1000 };
    static constexpr ShaftState InGearThreshold{ 800 };

    static constexpr auto ElectricMachineStoppedThreshold = Convert::ConstantTo<RPM>( 100 );

    // Note that these (and in fact, all RPMs in the Electric Transmission Interface) are
    // Jet Shaft equivalent RPMs, so these tests don't need to be concerned with any Gearbox Ratios.
    static inline const Bounds AuxiliaryClutchEngageRPM
    {
        RPM::FromConstant( 500 ),
        RPM::FromConstant( 500 ),
        RPM::FromConstant( 100 )
    };
    static inline const Bounds AuxiliaryClutchDisengageRPM
    {
        RPM::FromConstant( 200 ),
        RPM::FromConstant( 200 ),
        RPM::FromConstant( 100 )
    };

    static inline const auto AuxiliaryClutchEngageRPMMaximum = Convert::ConstantTo<RPMBipolar>( AuxiliaryClutchEngageRPM.Maximum() );
    static inline const auto AuxiliaryClutchDisengageRPMMaximum = Convert::ConstantTo<RPMBipolar>( AuxiliaryClutchDisengageRPM.Maximum() );

    // The RPM provided to Engage in Backflush is the same, but the resulting Output will be inverted:
    static constexpr auto AuxiliaryClutchEngageRPMBackflush = Convert::ConstantTo<RPMBipolar>( -500 );
    static constexpr auto AuxiliaryClutchDisengageRPMBackflush = Convert::ConstantTo<RPMBipolar>( -200 );

    static constexpr bool ZTESHasNotBeenActiveRecently = false;

};

TEST_F( TestAuxiliaryElectricTransmissionWithAuxClutch, TestAuxiliaryElectricTransmissionEngageToD )
{
    AuxiliaryElectricTransmission transmission;
    EXPECT_FALSE( transmission.IsEngaged() );

    AuxiliaryElectricTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Drive };
    AuxiliaryElectricTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::Off };
    AuxiliaryElectricTransmission::Output expected{ AuxiliaryClutchEngageRPMMaximum, GearboxState::Neutral, Discrete::Off };
    ElectricMachineMode mode = ElectricMachineMode::Off;

    AuxiliaryElectricTransmission::Output output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                                               AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );

    mode = ElectricMachineMode::RPM;
    expected.RPM = AuxiliaryClutchEngageRPMMaximum;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );

    feedback.Quantity = AuxiliaryClutchEngageRPMMaximum;
    expected.AuxiliaryClutch = Discrete::On;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );

    feedback.AuxiliaryClutch = Discrete::On;
    expected.RPM = NominalRPM.JetRPMBipolar();

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );

    feedback.Quantity = NominalRPM.JetRPMBipolar();
    expected.ShaftEngagement = GearboxState::Drive;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestAuxiliaryElectricTransmissionWithAuxClutch, TestAuxiliaryElectricTransmissionEngageToN )
{
    AuxiliaryElectricTransmission transmission;
    EXPECT_FALSE( transmission.IsEngaged() );

    AuxiliaryElectricTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Neutral };
    AuxiliaryElectricTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::Off };
    AuxiliaryElectricTransmission::Output expected{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::Off };
    ElectricMachineMode mode = ElectricMachineMode::Off;

    AuxiliaryElectricTransmission::Output output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                                               AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );

    mode = ElectricMachineMode::RPM;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestAuxiliaryElectricTransmissionWithAuxClutch, TestAuxiliaryElectricTransmissionEngageToB )
{
    AuxiliaryElectricTransmission transmission;
    EXPECT_FALSE( transmission.IsEngaged() );

    AuxiliaryElectricTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Backflush };
    AuxiliaryElectricTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::Off };
    AuxiliaryElectricTransmission::Output expected{ AuxiliaryClutchEngageRPMBackflush, GearboxState::Neutral, Discrete::Off };
    ElectricMachineMode mode = ElectricMachineMode::Off;

    AuxiliaryElectricTransmission::Output output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                                               AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );

    mode = ElectricMachineMode::RPM;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );

    feedback.Quantity = AuxiliaryClutchEngageRPMBackflush;
    expected.AuxiliaryClutch = Discrete::On;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );

    feedback.AuxiliaryClutch = Discrete::On;
    expected.RPM = NominalRPM.JetRPMBipolar( true );

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );

    feedback.Quantity = NominalRPM.JetRPMBipolar( true );
    expected.ShaftEngagement = GearboxState::Backflush;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestAuxiliaryElectricTransmissionWithAuxClutch, TestAuxiliaryElectricTransmissionTransitionFromNToD )
{
    AuxiliaryElectricTransmission transmission;
    AuxiliaryElectricTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Neutral };
    AuxiliaryElectricTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::Off };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Same as EngageToN
    {
        AuxiliaryElectricTransmission::Output output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                                                   AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
        EXPECT_TRUE( transmission.IsEngaged() );
    }

    AuxiliaryElectricTransmission::Output expected{ AuxiliaryClutchEngageRPMMaximum, GearboxState::Neutral, Discrete::Off };
    demand.ShaftEngagement = GearboxState::Drive;
    AuxiliaryElectricTransmission::Output output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                                               AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    feedback.Quantity = AuxiliaryClutchEngageRPMMaximum;
    expected.AuxiliaryClutch = Discrete::On;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    feedback.AuxiliaryClutch = Discrete::On;
    expected.RPM = NominalRPM.JetRPMBipolar();

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    feedback.Quantity = NominalRPM.JetRPMBipolar();
    expected.ShaftEngagement = GearboxState::Drive;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestAuxiliaryElectricTransmissionWithAuxClutch, TestAuxiliaryElectricTransmissionTransitionFromNToB )
{
    AuxiliaryElectricTransmission transmission;
    AuxiliaryElectricTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Neutral };
    AuxiliaryElectricTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::Off };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Same as EngageToN
    {
        AuxiliaryElectricTransmission::Output output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                                                   AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
        EXPECT_TRUE( transmission.IsEngaged() );
    }

    AuxiliaryElectricTransmission::Output expected{ AuxiliaryClutchEngageRPMBackflush, GearboxState::Neutral, Discrete::Off };
    demand.ShaftEngagement = GearboxState::Backflush;
    AuxiliaryElectricTransmission::Output output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                                               AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    feedback.Quantity = AuxiliaryClutchEngageRPMBackflush;
    expected.AuxiliaryClutch = Discrete::On;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    feedback.AuxiliaryClutch = Discrete::On;
    expected.RPM = NominalRPM.JetRPMBipolar( true );

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    feedback.Quantity = NominalRPM.JetRPMBipolar( true );
    expected.ShaftEngagement = GearboxState::Backflush;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestAuxiliaryElectricTransmissionWithAuxClutch, TestAuxiliaryElectricTransmissionTransitionFromDToN )
{
    AuxiliaryElectricTransmission transmission;
    AuxiliaryElectricTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Drive };
    AuxiliaryElectricTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::On };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Same as EngageToD
    {
        feedback.Quantity = NominalRPM.JetRPMBipolar();
        (void)transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                   AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
        EXPECT_TRUE( transmission.IsEngaged() );
    }

    // Stays in Drive with the Aux Clutch engaged, drops to the DisengageRPM first, but stays Engaged the whole time
    AuxiliaryElectricTransmission::Output expected{ AuxiliaryClutchDisengageRPMMaximum, GearboxState::Drive, Discrete::On };
    feedback.Quantity = NominalRPM.JetRPMBipolar();
    demand.ShaftEngagement = GearboxState::Neutral;

    AuxiliaryElectricTransmission::Output output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                                               AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Once the Feedback matches the Disengage RPM, it will disengage the Aux Clutch:
    feedback.Quantity = AuxiliaryClutchDisengageRPMMaximum;
    expected.AuxiliaryClutch = Discrete::Off;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Once the Auxiliary Clutch is disengaged, the shift to Neutral is complete.
    // The Electric Motor will be turned off, but as it's no longer connected to the shaft,
    // it doesn't need to be stopped for N to be achieved.
    feedback.AuxiliaryClutch = Discrete::Off;
    expected.RPM = Zero<RPMBipolar>;
    expected.ShaftEngagement = GearboxState::Neutral;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestAuxiliaryElectricTransmissionWithAuxClutch, TestAuxiliaryElectricTransmissionTransitionFromBToN )
{
    AuxiliaryElectricTransmission transmission;
    AuxiliaryElectricTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Backflush };
    AuxiliaryElectricTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::On };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Same as EngageToB
    {
        feedback.Quantity = NominalRPM.JetRPMBipolar( true );
        (void)transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                   AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
        EXPECT_TRUE( transmission.IsEngaged() );
    }

    // Stays in Drive with the Aux Clutch engaged, drops to the DisengageRPM first, but stays Engaged the whole time
    AuxiliaryElectricTransmission::Output expected{ AuxiliaryClutchDisengageRPMBackflush, GearboxState::Backflush, Discrete::On };
    feedback.Quantity = NominalRPM.JetRPMBipolar( true );
    demand.ShaftEngagement = GearboxState::Neutral;

    AuxiliaryElectricTransmission::Output output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                                               AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Once the Feedback matches the Disengage RPM, it will disengage the Aux Clutch:
    feedback.Quantity = AuxiliaryClutchDisengageRPMBackflush;
    expected.AuxiliaryClutch = Discrete::Off;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Once the Auxiliary Clutch is disengaged, the shift to Neutral is complete.
    // The Electric Motor will be turned off, but as it's no longer connected to the shaft,
    // it doesn't need to be stopped for N to be achieved.
    feedback.AuxiliaryClutch = Discrete::Off;
    expected.RPM = Zero<RPMBipolar>;
    expected.ShaftEngagement = GearboxState::Neutral;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestAuxiliaryElectricTransmissionWithAuxClutch, TestAuxiliaryElectricTransmissionTransitionFromDToB )
{
    // Shouldn't be possible to happen without going via N, but just covering bases
    AuxiliaryElectricTransmission transmission;
    AuxiliaryElectricTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Drive };
    AuxiliaryElectricTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::On };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Same as EngageToD
    {
        (void)transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                   AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
        feedback.Quantity = NominalRPM.JetRPMBipolar();
        (void)transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                   AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
        EXPECT_TRUE( transmission.IsEngaged() );
    }

    AuxiliaryElectricTransmission::Output expected{ NominalRPM.JetRPMBipolar( true ), GearboxState::Neutral, Discrete::On };
    demand.ShaftEngagement = GearboxState::Backflush;
    AuxiliaryElectricTransmission::Output output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                                               AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    feedback.Quantity = InGearThreshold.JetRPMBipolar( true );
    expected.ShaftEngagement = GearboxState::Backflush;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestAuxiliaryElectricTransmissionWithAuxClutch, TestAuxiliaryElectricTransmissionTransitionFromBToD )
{
    // Shouldn't be possible to happen without going via N, but just covering bases
    AuxiliaryElectricTransmission transmission;
    AuxiliaryElectricTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Backflush };
    AuxiliaryElectricTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::On };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Same as EngageToB
    {
        feedback.Quantity = NominalRPM.JetRPMBipolar( true );
        (void)transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                   AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
        EXPECT_TRUE( transmission.IsEngaged() );
    }

    AuxiliaryElectricTransmission::Output expected{ NominalRPM.JetRPMBipolar(), GearboxState::Neutral, Discrete::On };
    demand.ShaftEngagement = GearboxState::Drive;
    AuxiliaryElectricTransmission::Output output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                                               AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    feedback.Quantity = InGearThreshold.JetRPMBipolar();
    expected.ShaftEngagement = GearboxState::Drive;

    output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                  AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );
}

TEST_F( TestAuxiliaryElectricTransmissionWithAuxClutch, TestAuxiliaryElectricTransmissionDisengageFromD )
{
    AuxiliaryElectricTransmission transmission;
    AuxiliaryElectricTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Drive };
    AuxiliaryElectricTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::On };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Same as EngageToD
    {
        feedback.Quantity = NominalRPM.JetRPMBipolar();
        (void)transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                   AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
        EXPECT_TRUE( transmission.IsEngaged() );
    }

    // Keep the RPM Feedback Out of Bounds, and it won't try to disengage the Aux Clutch:
    AuxiliaryElectricTransmission::Output expected{ AuxiliaryClutchDisengageRPMMaximum, GearboxState::Drive, Discrete::On };
    AuxiliaryElectricTransmission::Output output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Drop the RPM Feedback to within the tolerance, and it will:
    feedback.Quantity = AuxiliaryClutchDisengageRPMMaximum;
    expected.AuxiliaryClutch = Discrete::Off;
    output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // The Auxiliary Clutch is disengaged, therefore so is the Electric Transmission.
    // It will now drive Zero RPM. It does not need to wait for the Electric Machine RPM Feedback, as it is now
    // disconnected completely from the shaft.
    feedback.AuxiliaryClutch = Discrete::Off;
    expected.RPM = Zero<RPMBipolar>;

    output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );

    // Remains disengaged if called again, however now turns the RPM off and returns the physical gearbox feedback
    expected.RPM = RPMBipolar::Error;
    expected.ShaftEngagement = GearboxState::Neutral;

    output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );

    // Disengage shouldn't really be called once Disengaged and back in Diesel, but if it does it keeps the EM off.
    feedback.PhysicalGearbox = GearboxState::Drive;
    expected.ShaftEngagement = GearboxState::Drive;
    feedback.Quantity = NominalRPM.JetRPMBipolar();
    expected.RPM = RPMBipolar::Error;

    output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );
}

TEST_F( TestAuxiliaryElectricTransmissionWithAuxClutch, TestAuxiliaryElectricTransmissionDisengageFromN )
{
    AuxiliaryElectricTransmission transmission;
    AuxiliaryElectricTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Neutral };
    AuxiliaryElectricTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::On };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Same as EngageToN
    {
        AuxiliaryElectricTransmission::Output output = transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                                                   AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
        EXPECT_TRUE( transmission.IsEngaged() );
    }

    // Fake spinning with the auxiliary clutch engaged to cause it to not Disengage
    feedback.AuxiliaryClutch = Discrete::On;
    feedback.Quantity = NominalRPM.JetRPMBipolar();
    AuxiliaryElectricTransmission::Output expected{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::On };

    AuxiliaryElectricTransmission::Output output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Drop the RPM Feedback to within the tolerance, and it will:
    feedback.Quantity = AuxiliaryClutchDisengageRPMMaximum;
    expected.AuxiliaryClutch = Discrete::Off;
    output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // The Auxiliary Clutch is disengaged, therefore so is the Electric Transmission.
    // It will now drive Zero RPM. It does not need to wait for the Electric Machine RPM Feedback, as it is now
    // disconnected completely from the shaft.
    feedback.AuxiliaryClutch = Discrete::Off;
    expected.RPM = Zero<RPMBipolar>;

    output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );

    // Remains disengaged if called again, however now turns the RPM off and returns the physical gearbox feedback
    expected.RPM = RPMBipolar::Error;

    output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );

    // Disengage shouldn't really be called once Disengaged and back in Diesel, but if it does it keeps the EM off.
    feedback.PhysicalGearbox = GearboxState::Drive;
    expected.ShaftEngagement = GearboxState::Drive;
    feedback.Quantity = NominalRPM.JetRPMBipolar();
    expected.RPM = RPMBipolar::Error;

    output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );
}

TEST_F( TestAuxiliaryElectricTransmissionWithAuxClutch, TestAuxiliaryElectricTransmissionDisengageFromB )
{
    AuxiliaryElectricTransmission transmission;
    AuxiliaryElectricTransmission::Demand demand{ NominalRPM.JetRPM, GearboxState::Backflush };
    AuxiliaryElectricTransmission::Feedback feedback{ Zero<RPMBipolar>, GearboxState::Neutral, Discrete::On };
    ElectricMachineMode mode = ElectricMachineMode::RPM;

    // Same as EngageToB
    {
        feedback.Quantity = NominalRPM.JetRPMBipolar( true );
        (void)transmission.Engage( demand, feedback, mode, InGearThreshold.JetRPM,
                                   AuxiliaryClutchEngageRPM, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );
        EXPECT_TRUE( transmission.IsEngaged() );
    }

    // Keep the RPM Feedback Out of Bounds, and it won't try to disengage the Aux Clutch:
    AuxiliaryElectricTransmission::Output expected{ AdditiveInverse( AuxiliaryClutchDisengageRPMMaximum ), GearboxState::Backflush, Discrete::On };
    AuxiliaryElectricTransmission::Output output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // Drop the RPM Feedback to within the tolerance, and it will:
    feedback.Quantity = AdditiveInverse( AuxiliaryClutchDisengageRPMMaximum );
    expected.AuxiliaryClutch = Discrete::Off;
    output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_TRUE( transmission.IsEngaged() );

    // The Auxiliary Clutch is disengaged, therefore so is the Electric Transmission.
    // It will now drive Zero RPM. It does not need to wait for the Electric Machine RPM Feedback, as it is now
    // disconnected completely from the shaft.
    feedback.AuxiliaryClutch = Discrete::Off;
    expected.RPM = Zero<RPMBipolar>;

    output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );

    // Remains disengaged if called again, however now turns the RPM off and returns the physical gearbox feedback
    expected.RPM = RPMBipolar::Error;
    expected.ShaftEngagement = GearboxState::Neutral;

    output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );

    // Disengage shouldn't really be called once Disengaged and back in Diesel, but if it does it keeps the EM off.
    feedback.PhysicalGearbox = GearboxState::Drive;
    expected.ShaftEngagement = GearboxState::Drive;
    feedback.Quantity = NominalRPM.JetRPMBipolar();
    expected.RPM = RPMBipolar::Error;

    output = transmission.Disengage( demand, feedback, ElectricMachineStoppedThreshold, AuxiliaryClutchDisengageRPM, ZTESHasNotBeenActiveRecently );

    EXPECT_EQ( expected, output );
    EXPECT_FALSE( transmission.IsEngaged() );
}
