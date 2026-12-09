/// Test the Gearbox Mechanics utility classes
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HamRTime/Physics/Physics.h"
#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"
#include "GearboxMechanics.h"
#include "Dummies/MockPropulsionControlParameters.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE;
using namespace AVX3;

namespace
{
    struct RPMScenario
    {
        const char* pDescription;
        struct EngineRPM EngineRPM;
        struct AuxiliaryShaftRPMBipolar AuxiliaryShaftRPM;
        struct JetShaftRPM JetShaftRPM;
        struct JetShaftRPMBipolar JetShaftRPMBipolar;
    };

    struct TorqueScenario
    {
        TorqueScenario( const char* pdescription, float jetShaftRPM, float auxShaftRPM, float impellerRating ) :
            pDescription( pdescription ),
            Watts( Physics::JetPowerAtRPM( jetShaftRPM, impellerRating ) ),
            JetShaftTorque( Convert::FloatTo<TorqueBipolar>( Physics::ToTorque( jetShaftRPM, Watts ) ) ),
            AuxiliaryShaftTorque( Convert::FloatTo<TorqueBipolar>( Physics::ToTorque( auxShaftRPM, Watts ) ) )
        {}

        const char* pDescription;
        float Watts;
        TorqueBipolar JetShaftTorque;
        TorqueBipolar AuxiliaryShaftTorque;
    };

    // F2422 Ratios:
    static constexpr auto DriveRatio = 2.48;
    static constexpr auto AuxRatio = 1.8;

    // F2422 RPMs: You will note that some of these calculations will have rounding errors.
    // In cases where this happens, you'll see EXPECT_NEAR rather than EXPECT_EQ.
    // There's not much we can do about this without using a higher precision type for our RPM/Torque.
    static constexpr auto MaximumElectricMachineRPM = 1350;
    static constexpr auto IdleDieselRPM = 700;
    static constexpr auto MaximumDieselRPM = 1700;

    static constexpr RPMScenario ZeroRPM
    {
        "At Zero RPM",
        EngineRPM::FromConstant( 0 ),
        AuxiliaryShaftRPMBipolar::FromConstant( 0 ),
        JetShaftRPM::FromConstant( 0 ),
        JetShaftRPMBipolar::FromConstant( 0 )
    };

    static constexpr RPMScenario IdlePrimeMoverRPM
    {
        "At Idle Engine RPM",
        EngineRPM::FromConstant( IdleDieselRPM ),
        AuxiliaryShaftRPMBipolar::FromConstant( IdleDieselRPM * AuxRatio ),
        JetShaftRPM::FromConstant( IdleDieselRPM / DriveRatio ),
        JetShaftRPMBipolar::FromConstant( IdleDieselRPM / DriveRatio )
    };

    // Yes, this is correct. Jet Shaft RPM at Idle is 282RPM, equivalent to 700 Engine RPM.
    // At Maximum Electric with the EM spinning at 1350, the Jet Shaft RPM is only 302, equivalent to 750 Engine RPM.
    static constexpr RPMScenario MaximumElectricRPM
    {
        "At Maximum Electric RPM",
        EngineRPM::FromConstant( MaximumElectricMachineRPM / AuxRatio ),
        AuxiliaryShaftRPMBipolar::FromConstant( MaximumElectricMachineRPM ),
        JetShaftRPM::FromConstant( MaximumElectricMachineRPM / AuxRatio / DriveRatio ),
        JetShaftRPMBipolar::FromConstant( MaximumElectricMachineRPM / AuxRatio / DriveRatio )
    };

    static constexpr RPMScenario MaximumPrimeMoverRPM
    {
        "At Maximum Engine RPM",
        EngineRPM::FromConstant( MaximumDieselRPM ),
        AuxiliaryShaftRPMBipolar::FromConstant( MaximumDieselRPM * AuxRatio ),
        JetShaftRPM::FromConstant( MaximumDieselRPM / DriveRatio ),
        JetShaftRPMBipolar::FromConstant( MaximumDieselRPM / DriveRatio )
    };

    constexpr RPMScenario AllRPMScenarios[]
    {
        ZeroRPM,
        IdlePrimeMoverRPM,
        MaximumElectricRPM,
        MaximumPrimeMoverRPM
    };

    // We have a bit of a problem here, in that the actual impeller is a T9000 (9MW @1000RPM).
    // This results in 2.89MW @ 685 JetShaftRPM (Maximum Diesel RPM), which is ~40kN.m.
    // Our TorqueBipolar type can only handle up to 32.5kN.m, so using the actual impeller rating
    // will fail (this test, and in the real world!).
    // When we need a large impeller and Torque control (Full EHX Parallel (non-Aux Clutch) Hybrid)
    // we will need to switch over to a larger type.
    static constexpr float ImpellerWattsAt1000RPM = 7'200'000.0f;

    const TorqueScenario ZeroTorque
    {
        "Zero Torque", 0.0f, 0.0f, ImpellerWattsAt1000RPM
    };

    const TorqueScenario TorqueAtIdlePrimeMoverRPM
    {
        IdlePrimeMoverRPM.pDescription,
        Convert::ToFloat( IdlePrimeMoverRPM.JetShaftRPM.Value ),
        Convert::ToFloat( IdlePrimeMoverRPM.AuxiliaryShaftRPM.Value ),
        ImpellerWattsAt1000RPM
    };

    const TorqueScenario TorqueAtMaximumElectricRPM
    {
        MaximumElectricRPM.pDescription,
        Convert::ToFloat( MaximumElectricRPM.JetShaftRPM.Value ),
        Convert::ToFloat( MaximumElectricRPM.AuxiliaryShaftRPM.Value ),
        ImpellerWattsAt1000RPM
    };

    const TorqueScenario TorqueAtMaximumPrimeMoverRPM
    {
        MaximumPrimeMoverRPM.pDescription,
        Convert::ToFloat( MaximumPrimeMoverRPM.JetShaftRPM.Value ),
        Convert::ToFloat( MaximumPrimeMoverRPM.AuxiliaryShaftRPM.Value ),
        ImpellerWattsAt1000RPM
    };

    const TorqueScenario AllTorqueScenarios[]
    {
        ZeroTorque,
        TorqueAtIdlePrimeMoverRPM,
        TorqueAtMaximumElectricRPM,
        TorqueAtMaximumPrimeMoverRPM
    };
}

class TestGearboxMechanics : public testing::Test
{
public:
    void SetUp() override
    {
        MockParameters::GearboxDriveRatioParam = RatioHigh::FromConstant( DriveRatio );
        MockParameters::GearboxBackflushRatioParam = RatioHigh::NotFitted;
        MockParameters::GearboxAuxiliaryRatioParam = RatioHigh::FromConstant( AuxRatio );
    }
};

TEST_F( TestGearboxMechanics, EngineFromJetShaftRPM )
{
    for ( const auto scenario : AllRPMScenarios )
    {
        const auto result = GearboxMechanics::InputShaftFromJetShaftRPM( scenario.JetShaftRPM, GearboxState::Drive );
        EXPECT_NEAR( scenario.EngineRPM.Value, result.Value, EngineRPM::FromConstant( 1.0 ).Value ) << scenario.pDescription;
    }
}

TEST_F( TestGearboxMechanics, JetShaftFromPrimeMoverRPM )
{
    for ( const auto scenario : AllRPMScenarios )
    {
        const auto result = GearboxMechanics::JetShaftFromInputShaftRPM( scenario.EngineRPM, GearboxState::Drive );
        EXPECT_EQ( scenario.JetShaftRPM, result ) << result.Value << scenario.pDescription;
    }
}

TEST_F( TestGearboxMechanics, JetShaftFromAuxiliaryShaftRPM )
{
    for ( const auto scenario : AllRPMScenarios )
    {
        const auto result = GearboxMechanics::JetShaftFromAuxiliaryShaftRPM( scenario.AuxiliaryShaftRPM, GearboxState::Drive );
        EXPECT_EQ( scenario.JetShaftRPMBipolar, result ) << result.Value << scenario.pDescription;
    }
}

TEST_F( TestGearboxMechanics, AuxiliaryShaftFromJetShaftRPM )
{
    for ( const auto scenario : AllRPMScenarios )
    {
        const auto result = GearboxMechanics::AuxiliaryShaftFromJetShaftRPM( scenario.JetShaftRPMBipolar, GearboxState::Drive );
        EXPECT_NEAR( scenario.AuxiliaryShaftRPM.Value, result.Value, AuxiliaryShaftRPMBipolar::FromConstant( 2.0 ).Value ) << scenario.pDescription;
    }
}

TEST_F( TestGearboxMechanics, JetShaftFromAuxiliaryShaftTorque )
{
    for ( const auto& scenario : AllTorqueScenarios )
    {
        const auto result = GearboxMechanics::JetShaftFromAuxiliaryShaftTorque( scenario.AuxiliaryShaftTorque, GearboxState::Drive );
        EXPECT_NEAR( scenario.JetShaftTorque, result, TorqueBipolar::FromConstant( 23.0 ) ) << scenario.pDescription;
    }
}

TEST_F( TestGearboxMechanics, AuxiliaryShaftFromJetShaftTorque )
{
    for ( const auto& scenario : { TorqueAtMaximumPrimeMoverRPM } )
    {
        const auto result = GearboxMechanics::AuxiliaryShaftFromJetShaftTorque( scenario.JetShaftTorque, GearboxState::Drive );
        EXPECT_NEAR( scenario.AuxiliaryShaftTorque, result, TorqueBipolar::FromConstant( 5.0 ) ) << scenario.pDescription;
    }
}