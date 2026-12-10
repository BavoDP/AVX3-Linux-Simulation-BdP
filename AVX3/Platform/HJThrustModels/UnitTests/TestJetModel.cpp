/// Test the JetModel class.
///
/// @file   TestJetModel.cpp
/// @date   2/3/2018
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJThrustModels/JetModel.h"
#include "HamRTime/ErrorNo.h"
#include "HJThrustModels/ManufacturedJetParameters.h"
#include "HJDataUtilities/Convert.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE::Math;
using namespace HamJet::Models::Control;
using namespace HamJet::Data::Utilities;

// Defines

// Types

// External data

// Local data

namespace
{
    // Test 213 Data
    constexpr SteeringLookup::Point HJ213Steering[]
    {
        { AngleDegreesBipolar::FromConstant( -23.5f ), PercentageBipolar::FromConstant( -100.0f ) },
        { AngleDegreesBipolar::FromConstant( 0.0f ), PercentageBipolar::FromConstant( 0.0f ) },
        { AngleDegreesBipolar::FromConstant( 22.4f ), PercentageBipolar::FromConstant( 100.0f ) }
    };

    constexpr ReverseLookup::Point HJ213Reverse[]
    {
        { LengthLow::FromConstant( 0.006f ),  PercentageBipolar::FromConstant( 100.0f ) },
        { LengthLow::FromConstant( 0.1062 ),  PercentageBipolar::FromConstant( 0.0f ) },
        { LengthLow::FromConstant( 0.142f ), PercentageBipolar::FromConstant( -100.0f )}
    };

    // Test 461 Data
    constexpr SteeringLookup::Point HM461Steering[] =
    {
        { AngleDegreesBipolar::FromConstant( -25.35f ), PercentageBipolar::FromConstant( -100.0f ) },
        { AngleDegreesBipolar::FromConstant( 0.0f ), PercentageBipolar::FromConstant( 0.0f ) },
        { AngleDegreesBipolar::FromConstant( 25.37f ), PercentageBipolar::FromConstant( 100.0f ) }
    };

    constexpr ReverseLookup::Point HM461Reverse[] =
    {
        { LengthLow::FromConstant( 0.00870f ), PercentageBipolar::FromConstant( 100.0f ) },
        { LengthLow::FromConstant( 0.18115f ),  PercentageBipolar::FromConstant( 0.0f ) },
        { LengthLow::FromConstant( 0.27580f ), PercentageBipolar::FromConstant( -100.0f ) }
    };
}

// Constant data

// Global data

// Macros

// External Functions

// Local Functions


TEST( TestJetModelInit, IncompleteInitialisation )
{
    JetModel jetModel;
    _213parameters  jetParameters;

    SteeringLookup steeringLookup( HJ213Steering );
    ReverseLookup reverseLookup( HJ213Reverse );

    EXPECT_TRUE( steeringLookup.IsValid() );
    EXPECT_TRUE( reverseLookup.IsValid() );

    SteeringLookup steeringUninitialised;
    ReverseLookup reverseUninitialised;

    {
        jetModel.Init( jetParameters, _213ShaftSpeedMin, _213ShaftSpeedMax, DegreesToRadians( -15.0f ),
                       steeringUninitialised, reverseLookup );
        const auto [status, envelope] = jetModel.GetThrustEnvelope();
        EXPECT_EQ( ErrorNotInitialised, status );
    }

    {
        jetModel.Init( jetParameters, _213ShaftSpeedMin, _213ShaftSpeedMax, DegreesToRadians( -15.0f ),
                       steeringLookup, reverseUninitialised );
        const auto [status, envelope] = jetModel.GetThrustEnvelope();
        EXPECT_EQ( ErrorNotInitialised, status );
    }
}

TEST( TestJetModelInit, NoInitialisation )
{
    JetModel jetModel;

    {
        const auto [status, envelope] = jetModel.GetThrustEnvelope();
        EXPECT_EQ( ErrorNotInitialised, status );
    }
    {
        const auto [status, output] = jetModel.CalculateJetVariables( JetThrustInNewtons::Cartesian{ 1.0f, 1.0f }, 1.0f );
        EXPECT_EQ( ErrorNotInitialised, status );
    }
    {
        auto [status, thrust] = jetModel.CalculateThrusts( JetSurfaceVariables{}, 1.0f );
        EXPECT_EQ( ErrorNotInitialised, status );
    }
    {
        const auto [status, output] = jetModel.CalculateJetSurfaceVariables( JetThrustInNewtons::Cartesian{ 1.0f, 1.0f }, 1.0f );
        EXPECT_EQ( ErrorNotInitialised, status );
    }
    {
        auto [status, thrust] = jetModel.CalculateThrusts( JetVariables{}, 1.0f );
        EXPECT_EQ( ErrorNotInitialised, status );
    }
    {
        const auto [status, output] = jetModel.CalculateJetVariables( JetThrustInNewtons::Polar{ 0.0f, 1.0f }, 1.0f );
        EXPECT_EQ( ErrorNotInitialised, status );
    }
    {
        const auto [status, thrust] = jetModel.CalculateDeadAheadThrust( 1.0f, 1.0f );
        EXPECT_EQ( ErrorNotInitialised, status );
    }
    {
        const auto [status, flowProportions] = jetModel.CalculateFlowProportions( 1.0f, 1.0f );
        EXPECT_EQ( ErrorNotInitialised, status );
    }
    {
        const auto [status, shaftSpeed] = jetModel.CalculateShaftSpeed( 1.0f, 1.0f );
        EXPECT_EQ( ErrorNotInitialised, status );
    }
}


TEST( TestJetModelInit, Initialisation )
{
    JetModel jetModel;
    _213parameters  jetParameters;

    SteeringLookup steeringLookup( HJ213Steering );
    ReverseLookup reverseLookup( HJ213Reverse );

    EXPECT_TRUE( steeringLookup.IsValid() );
    EXPECT_TRUE( reverseLookup.IsValid() );
    jetModel.Init( jetParameters, _213ShaftSpeedMin, _213ShaftSpeedMax, DegreesToRadians( -16.0f ),
                   steeringLookup, reverseLookup );
    EXPECT_TRUE( jetModel.IsInitialised() );
}

TEST( TestJetModelInit, TooLargeDeadriseInitialisation )
{

    _213parameters  jetParameters;

    SteeringLookup steeringLookup( HJ213Steering );
    ReverseLookup reverseLookup( HJ213Reverse );

    EXPECT_TRUE( steeringLookup.IsValid() );
    EXPECT_TRUE( reverseLookup.IsValid() );
    {
        JetModel jetModel;
        jetModel.Init( jetParameters, _213ShaftSpeedMin, _213ShaftSpeedMax, DegreesToRadians( -45.1f ), steeringLookup, reverseLookup );
        EXPECT_FALSE( jetModel.IsInitialised() );
    }
    {
        JetModel jetModel;
        jetModel.Init( jetParameters, _213ShaftSpeedMin, _213ShaftSpeedMax, DegreesToRadians( 45.1f ), steeringLookup, reverseLookup );
        EXPECT_FALSE( jetModel.IsInitialised() );
    }
    {
        JetModel jetModel;
        jetModel.Init( jetParameters, _213ShaftSpeedMin, _213ShaftSpeedMax, DegreesToRadians( -45.0f ), steeringLookup, reverseLookup );
        EXPECT_TRUE( jetModel.IsInitialised() );
    }
    {
        JetModel jetModel;
        jetModel.Init( jetParameters, _213ShaftSpeedMin, _213ShaftSpeedMax, DegreesToRadians( 45.0f ), steeringLookup, reverseLookup );
        EXPECT_TRUE( jetModel.IsInitialised() );
    }
}

// Test 213 with 0 Deadrise
class TestJetModel213_0 : public testing::Test
{
    void SetUp() override
    {
        _213parameters  jetParameters;

        SteeringLookup steeringLookup( HJ213Steering );
        ReverseLookup reverseLookup( HJ213Reverse );

        EXPECT_TRUE( steeringLookup.IsValid() );
        EXPECT_TRUE( reverseLookup.IsValid() );

        _deadAhead = steeringLookup.Get( AngleDegreesBipolar::FromConstant( 0 ) );
        _zeroSpeed = reverseLookup.Get( Convert::FloatTo<LengthLow>( jetParameters.DefaultZeroSpeedBucketCylinderExtension / 1000.0f ) );

        _jetModel.Init( jetParameters, _213ShaftSpeedMin, _213ShaftSpeedMax, DegreesToRadians( 0.0f ),
                        steeringLookup, reverseLookup );
    }

protected:
    PercentageBipolar _deadAhead;
    PercentageBipolar _zeroSpeed;
    JetModel _jetModel;

};

TEST_F( TestJetModel213_0, GetThrustEnvelope )
{
    const auto [status, envelope] = _jetModel.GetThrustEnvelope();

    EXPECT_EQ( ErrorOK, status );

    EXPECT_NEAR( envelope.XAheadMax(), 1976.20f, 0.01f );
    EXPECT_NEAR( envelope.XAsternMax(), 1157.66f, 0.01f );
    EXPECT_NEAR( envelope.YMax(), 726.64f, 0.01f );
}

TEST_F( TestJetModel213_0, JetVariables )
{
    const _213parameters  jetParameters;

    {
        const auto [status, jetVariables] = _jetModel.CalculateJetVariables( JetThrustInNewtons::Cartesian{ 0.0f, 0.0f }, 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( jetVariables.NozzleAngle, 0.0f, 0.1f );
        EXPECT_NEAR( jetVariables.BucketCylinderStroke, jetParameters.DefaultZeroSpeedBucketCylinderExtension, 0.1f );
        EXPECT_NEAR( jetVariables.ShaftSpeed, 750.0f, 1.0f );
    }

    {
        const auto [status, output] = _jetModel.CalculateJetSurfaceVariables( JetThrustInNewtons::Cartesian{ 0.0f, 0.0f }, 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( output.Steering, _deadAhead, PercentageUnipolar::FromConstant( 1 ) );
        EXPECT_NEAR( output.Reverse, _zeroSpeed, PercentageUnipolar::FromConstant( 1 ) );
        EXPECT_NEAR( output.ShaftSpeed, 750.0f, 1.0f );
    }

    {
        const auto [status, jetVariables] = _jetModel.CalculateJetVariables( JetThrustInNewtons::Polar{ DegreesToRadians( 20.0f ), 400.0f }, 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( jetVariables.NozzleAngle, 0.3f, 0.1f );
        EXPECT_NEAR( jetVariables.BucketCylinderStroke, 53.0f, 0.1f );
        EXPECT_NEAR( jetVariables.ShaftSpeed, 1003.9f, 1.0f );
    }

    {
        const auto [status, jetVariables] = _jetModel.CalculateJetVariables( JetThrustInNewtons::Polar{ DegreesToRadians( 90.0f ), 400.0f }, 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( jetVariables.NozzleAngle, 0.4f, 0.1f );
        EXPECT_NEAR( jetVariables.BucketCylinderStroke, 105.1f, 0.1f );
        EXPECT_NEAR( jetVariables.ShaftSpeed, 1688.0f, 1.0f );
    }

    {
        const auto [status, jetVariables] = _jetModel.CalculateJetVariables( JetThrustInNewtons::Polar{ DegreesToRadians( 103.0f ), 400.0f }, 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( jetVariables.NozzleAngle, 0.4f, 0.1f );
        EXPECT_NEAR( jetVariables.BucketCylinderStroke, 108.6f, 0.1f );
        EXPECT_NEAR( jetVariables.ShaftSpeed, 1663.1f, 1.0f );
    }

    // Keep jetVariables from here for the next test
    JetVariables variablesForNextTest{};
    {
        const auto [status, jetVariables] = _jetModel.CalculateJetVariables( JetThrustInNewtons::Cartesian{ 0.0f, 400.0f }, 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( jetVariables.NozzleAngle, 0.4f, 0.1f );
        EXPECT_NEAR( jetVariables.BucketCylinderStroke, 105.1f, 0.1f );
        EXPECT_NEAR( jetVariables.ShaftSpeed, 1688.0f, 1.0f );

        variablesForNextTest = jetVariables;
    }

    {
        auto [status, thrust] = _jetModel.CalculateThrusts( variablesForNextTest, 1.0f );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( thrust.X(), 0.0f, 0.1f );
        EXPECT_NEAR( thrust.Y(), 400.0f, 20.0f );
    }
}

TEST_F( TestJetModel213_0, JetSurfaceVariables )
{

    JetSurfaceVariables feedback
    {
        _deadAhead,
        _zeroSpeed,
        RPM::FromConstant( 500 )
    };

    {
        auto [status, thrust] = _jetModel.CalculateThrusts( feedback, 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( thrust.X(), 0.0f, 1.0f );
        EXPECT_NEAR( thrust.Y(), 0.0f, 1.0f );
    }

    {
        feedback.ShaftSpeed = RPM::FromConstant( 3000.0f );

        auto [status, thrust] = _jetModel.CalculateThrusts( feedback, 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( thrust.X(), 0.0f, 10.0f );
        EXPECT_NEAR( thrust.Y(), 0.0f, 1.0f );
    }

    {
        const auto [status1, output] = _jetModel.CalculateJetSurfaceVariables( JetThrustInNewtons::Cartesian{ 100.0f, 100.0f }, 0 );
        EXPECT_EQ( ErrorOK, status1 );

        auto [status2, thrust] = _jetModel.CalculateThrusts( output, 0 );
        EXPECT_EQ( ErrorOK, status2 );
        EXPECT_NEAR( thrust.X(), 100.0f, 0.2f );
        EXPECT_NEAR( thrust.Y(), 100.0f, 0.2f );
    }
}

TEST_F( TestJetModel213_0, DeadAheadThrust )
{
    {
        const auto [status, thrust] = _jetModel.CalculateDeadAheadThrust( 1000, 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( thrust, 408.3f, 0.1f );
    }
    {
        const auto [status, thrust] = _jetModel.CalculateDeadAheadThrust( 2000, 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( thrust, 1633.2f, 0.1f );
    }
    {
        const auto [status, thrust] = _jetModel.CalculateDeadAheadThrust( 3000, 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( thrust, 3674.8, 0.1f );
    }
}

TEST_F( TestJetModel213_0, FlowProportions )
{

    {
        const auto [status, flowProportions] = _jetModel.CalculateFlowProportions( DegreesToRadians( 20.0f ), 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( flowProportions.X, 0.91, 0.01f );
        EXPECT_NEAR( flowProportions.Y, 0.33, 0.01f );
    }

    {
        const auto [status, flowProportions] = _jetModel.CalculateFlowProportions( DegreesToRadians( 10.0f ), 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( flowProportions.X, 0.98, 0.01f );
        EXPECT_NEAR( flowProportions.Y, 0.17, 0.01f );
    }

    {
        const auto [status, flowProportions] = _jetModel.CalculateFlowProportions( DegreesToRadians( -10.0f ), 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( flowProportions.X, 0.98, 0.01f );
        EXPECT_NEAR( flowProportions.Y, -0.17, 0.01f );
    }

    {
        const auto [status, flowProportions] = _jetModel.CalculateFlowProportions( DegreesToRadians( -20.0f ), 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( flowProportions.X, 0.91, 0.01f );
        EXPECT_NEAR( flowProportions.Y, -0.33, 0.01f );
    }

}


TEST_F( TestJetModel213_0, ShaftSpeed )
{
    // 1000 N
    {
        const auto [status, shaftSpeed] = _jetModel.CalculateShaftSpeed( 1000, 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( shaftSpeed, 1565.0, 0.1f );
    }

    // 1500 N
    {
        const auto [status, shaftSpeed] = _jetModel.CalculateShaftSpeed( 1500, 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( shaftSpeed, 1916.7, 0.1f );
    }
}

TEST_F( TestJetModel213_0, JetVariablesZeroThrust )
{
    JetVariables  jetVariables;
    _213parameters  jetParameters;

    jetVariables.NozzleAngle = 0.014f;
    jetVariables.BucketCylinderStroke = 51.9f;
    jetVariables.ShaftSpeed = 0.0f;

    // Vessel speed above the threshold for using the bollard pull equation
    const float vesselSpeed = 0.11f;

    // Keep jetVariables from above for this test
    auto [status, thrust] = _jetModel.CalculateThrusts( jetVariables, vesselSpeed );
    EXPECT_EQ( ErrorOK, status );
    EXPECT_EQ( thrust.X(), 0.0f );
    EXPECT_EQ( thrust.Y(), 0.0f );
}

TEST_F( TestJetModel213_0, JetVariablesLowThrust )
{
    JetVariables  jetVariables;
    _213parameters  jetParameters;

    jetVariables.NozzleAngle = 0.014f;
    jetVariables.BucketCylinderStroke = 51.9f;
    jetVariables.ShaftSpeed = 1.0f;

    // Vessel speed above the threshold for using the bollard pull equation
    const float vesselSpeed = 0.11f;

    // Keep jetVariables from above for this test
    auto [status, thrust] = _jetModel.CalculateThrusts( jetVariables, vesselSpeed );
    EXPECT_EQ( ErrorOK, status );
    EXPECT_EQ( thrust.X(), 0.0f );
    EXPECT_EQ( thrust.Y(), 0.0f );
}


// Test 213 with 15 Deadrise
class TestJetModel213_15 : public testing::Test
{
    void SetUp() override
    {
        _213parameters  jetParameters;

        SteeringLookup steeringLookup( HJ213Steering );
        ReverseLookup reverseLookup( HJ213Reverse );

        EXPECT_TRUE( steeringLookup.IsValid() );
        EXPECT_TRUE( reverseLookup.IsValid() );

        _deadAhead = steeringLookup.Get( AngleDegreesBipolar::FromConstant( 0 ) );
        _zeroSpeed = reverseLookup.Get( Convert::FloatTo<LengthLow>( jetParameters.DefaultZeroSpeedBucketCylinderExtension / 1000.0f ) );

        _jetModel.Init( jetParameters, _213ShaftSpeedMin, _213ShaftSpeedMax, DegreesToRadians( 15.0f ),
                        steeringLookup, reverseLookup );
    }

protected:
    PercentageBipolar _deadAhead;
    PercentageBipolar _zeroSpeed;
    JetModel _jetModel;
};

TEST_F( TestJetModel213_15, GetThrustEnvelope )
{
    const auto [status, envelope] = _jetModel.GetThrustEnvelope();
    EXPECT_EQ( ErrorOK, status );

    EXPECT_NEAR( envelope.XAheadMax(), 1976.20f, 0.01f );
    EXPECT_NEAR( envelope.XAsternMax(), 1157.66f, 0.01f );
    EXPECT_NEAR( envelope.YMax(), 836.92f, 0.01f );
}

TEST_F( TestJetModel213_15, JetVariables )
{
    {
        const auto [status, jetVariables] = _jetModel.CalculateJetVariables( JetThrustInNewtons::Polar{ DegreesToRadians( 20.0f ), 400.0f }, 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( jetVariables.NozzleAngle, 0.4f, 0.1f );
        EXPECT_NEAR( jetVariables.BucketCylinderStroke, 53.0f, 0.1f );
        EXPECT_NEAR( jetVariables.ShaftSpeed, 1006.9f, 1.0f );
    }

    {
        const auto [status, jetVariables] = _jetModel.CalculateJetVariables( JetThrustInNewtons::Polar{ DegreesToRadians( 90.0f ), 400.0f }, 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( jetVariables.NozzleAngle, 0.4f, 0.1f );
        EXPECT_NEAR( jetVariables.BucketCylinderStroke, 105.1f, 0.1f );
        EXPECT_NEAR( jetVariables.ShaftSpeed, 1574.7f, 2.0f );
    }

    {
        const auto [status, jetVariables] = _jetModel.CalculateJetVariables( JetThrustInNewtons::Polar{ DegreesToRadians( 103.0f ), 400.0f }, 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( jetVariables.NozzleAngle, 0.4f, 0.1f );
        EXPECT_NEAR( jetVariables.BucketCylinderStroke, 109.2f, 0.2f );
        EXPECT_NEAR( jetVariables.ShaftSpeed, 1543.2f, 1.0f );
    }

    // Keep jetVariables from here for the next test
    JetVariables variablesForNextTest{};
    {
        const auto [status, jetVariables] = _jetModel.CalculateJetVariables( JetThrustInNewtons::Cartesian{ 0.0f, 400.0f }, 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( jetVariables.NozzleAngle, 0.4f, 0.1f );
        EXPECT_NEAR( jetVariables.BucketCylinderStroke, 105.1f, 0.1f );
        EXPECT_NEAR( jetVariables.ShaftSpeed, 1574.7f, 2.0f );

        variablesForNextTest = jetVariables;
    }

    {
        auto [status, thrust] = _jetModel.CalculateThrusts( variablesForNextTest, 1.0f );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( thrust.X(), 0.0f, 0.1f );
        EXPECT_NEAR( thrust.Y(), 400.0f, 20.0f );
    }
}

TEST_F( TestJetModel213_15, JetSurfaceVariables )
{
    JetSurfaceVariables feedback
    {
        _deadAhead,
        _zeroSpeed,
        RPM::FromConstant( 500 )
    };

    {
        auto [status, thrust] = _jetModel.CalculateThrusts( feedback, 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( thrust.X(), 0.0f, 1.0f );
        EXPECT_NEAR( thrust.Y(), 6.8f, 1.0f );
    }

    feedback.ShaftSpeed = RPM::FromConstant( 3000 );
    {
        auto [status, thrust] = _jetModel.CalculateThrusts( feedback, 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( thrust.X(), 0.0f, 10.0f );
        EXPECT_NEAR( thrust.Y(), 245.0f, 1.0f );
    }

    {
        const auto [status1, output] = _jetModel.CalculateJetSurfaceVariables( JetThrustInNewtons::Cartesian{ 100.0f, 100.0f }, 0 );
        EXPECT_EQ( ErrorOK, status1 );

        auto [status2, thrust] = _jetModel.CalculateThrusts( output, 0 );
        EXPECT_EQ( ErrorOK, status2 );
        EXPECT_NEAR( thrust.X(), 100.0f, 0.2f );
        EXPECT_NEAR( thrust.Y(), 100.0f, 0.2f );
    }
}

TEST_F( TestJetModel213_15, DeadAheadThrust )
{
    {
        const auto [status, thrust] = _jetModel.CalculateDeadAheadThrust( 1000, 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( thrust, 408.3f, 0.1f );
    }

    {
        const auto [status, thrust] = _jetModel.CalculateDeadAheadThrust( 2000, 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( thrust, 1633.2f, 0.1f );
    }

    {
        const auto [status, thrust] = _jetModel.CalculateDeadAheadThrust( 3000, 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( thrust, 3674.8, 0.1f );
    }
}

TEST_F( TestJetModel213_15, FlowProportions )
{
    {
        const auto [status, flowProportions] = _jetModel.CalculateFlowProportions( DegreesToRadians( 20.0f ), 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( flowProportions.X, 0.91, 0.01f );
        EXPECT_NEAR( flowProportions.Y, 0.32, 0.01f );
    }

    {
        const auto [status, flowProportions] = _jetModel.CalculateFlowProportions( DegreesToRadians( 10.0f ), 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( flowProportions.X, 0.98, 0.01f );
        EXPECT_NEAR( flowProportions.Y, 0.17, 0.01f );
    }

    {
        const auto [status, flowProportions] = _jetModel.CalculateFlowProportions( DegreesToRadians( -10.0f ), 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( flowProportions.X, 0.98, 0.01f );
        EXPECT_NEAR( flowProportions.Y, -0.17, 0.01f );
    }

    {
        const auto [status, flowProportions] = _jetModel.CalculateFlowProportions( DegreesToRadians( -20.0f ), 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( flowProportions.X, 0.91, 0.01f );
        EXPECT_NEAR( flowProportions.Y, -0.32, 0.01f );
    }
}


TEST_F( TestJetModel213_15, ShaftSpeed )
{
    // 1000 N
    {
        const auto [status, shaftSpeed] = _jetModel.CalculateShaftSpeed( 1000, 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( shaftSpeed, 1565.0, 0.1f );
    }

    // 1500 N
    {
        const auto [status, shaftSpeed] = _jetModel.CalculateShaftSpeed( 1500, 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( shaftSpeed, 1916.7, 0.1f );
    }
}

// Test 461 with 0 Deadrise
class TestJetModel461_0 : public testing::Test
{
    void SetUp() override
    {
        _461parameters  jetParameters;

        SteeringLookup steeringLookup( HM461Steering );
        ReverseLookup reverseLookup( HM461Reverse );

        EXPECT_TRUE( steeringLookup.IsValid() );
        EXPECT_TRUE( reverseLookup.IsValid() );

        _deadAhead = steeringLookup.Get( AngleDegreesBipolar::FromConstant( 0 ) );
        _zeroSpeed = reverseLookup.Get( Convert::FloatTo<LengthLow>( jetParameters.DefaultZeroSpeedBucketCylinderExtension / 1000.0f ) );

        _jetModel.Init( jetParameters, _461ShaftSpeedMin, _461ShaftSpeedMax, DegreesToRadians( 0.0f ),
                        steeringLookup, reverseLookup );
    }

protected:
    PercentageBipolar _deadAhead;
    PercentageBipolar _zeroSpeed;
    JetModel _jetModel;

};

TEST_F( TestJetModel461_0, GetThrustEnvelope )
{
    const auto [status, envelope] = _jetModel.GetThrustEnvelope();

    EXPECT_EQ( ErrorOK, status );

    EXPECT_NEAR( envelope.XAheadMax(), 63845.14, 0.1f );
    EXPECT_NEAR( envelope.XAsternMax(), 37400.43f, 0.1f );
    EXPECT_NEAR( envelope.YMax(), 24945.5f, 10.0f );
}

TEST_F( TestJetModel461_0, JetVariables )
{
    {
        const auto [status, jetVariables] = _jetModel.CalculateJetVariables( JetThrustInNewtons::Polar{ DegreesToRadians( 20.0f ), 400.0f }, 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( jetVariables.NozzleAngle, 0.0f, 0.1f );
        EXPECT_NEAR( jetVariables.BucketCylinderStroke, 174.8f, 1.0f );
        EXPECT_NEAR( jetVariables.ShaftSpeed, 600.1f, 1.0f );
    }

    {
        const auto [status, jetVariables] = _jetModel.CalculateJetVariables( JetThrustInNewtons::Polar{ DegreesToRadians( 90.0f ), 400.0f }, 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( jetVariables.NozzleAngle, 0.1f, 0.1f );
        EXPECT_NEAR( jetVariables.BucketCylinderStroke, 181.1f, 0.1f );
        EXPECT_NEAR( jetVariables.ShaftSpeed, 600.1f, 1.0f );
    }

    {
        const auto [status, jetVariables] = _jetModel.CalculateJetVariables( JetThrustInNewtons::Polar{ DegreesToRadians( 103.0f ), 400.0f }, 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( jetVariables.NozzleAngle, 0.1f, 0.1f );
        EXPECT_NEAR( jetVariables.BucketCylinderStroke, 181.1f, 2.0f );
        EXPECT_NEAR( jetVariables.ShaftSpeed, 600.1f, 1.0f );
    }

    // Keep jetVariables from here for the next test
    JetVariables variablesForNextTest{};
    {
        const auto [status, jetVariables] = _jetModel.CalculateJetVariables( JetThrustInNewtons::Cartesian{ 0.0f, 400.0f }, 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( jetVariables.NozzleAngle, 0.1f, 0.1f );
        EXPECT_NEAR( jetVariables.BucketCylinderStroke, 181.1f, 0.1f );
        EXPECT_NEAR( jetVariables.ShaftSpeed, 600.1f, 1.0f );

        variablesForNextTest = jetVariables;
    }

    {
        auto [status, thrust] = _jetModel.CalculateThrusts( variablesForNextTest, 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( thrust.X(), 0.0f, 0.1f );
        EXPECT_NEAR( thrust.Y(), 400.0f, 1.0f );
    }
}

TEST_F( TestJetModel461_0, JetSurfaceVariables )
{
    JetSurfaceVariables feedback
    {
        _deadAhead,
        _zeroSpeed,
        RPM::FromConstant( 500 )
    };

    {
        auto [status, thrust] = _jetModel.CalculateThrusts( feedback, 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( thrust.X(), 5.5f, 1.0f );
        EXPECT_NEAR( thrust.Y(), 0.0f, 1.0f );
    }

    feedback.ShaftSpeed = RPM::FromConstant( 3000.0f );
    {
        auto [status, thrust] = _jetModel.CalculateThrusts( feedback, 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( thrust.X(), 199.6f, 1.0f );
        EXPECT_NEAR( thrust.Y(), 0.0f, 1.0f );
    }

    {
        const auto [status1, output] = _jetModel.CalculateJetSurfaceVariables( JetThrustInNewtons::Cartesian{ 100.0f, 100.0f }, 0 );
        EXPECT_EQ( ErrorOK, status1 );

        auto [status2, thrust] = _jetModel.CalculateThrusts( output, 0 );
        EXPECT_EQ( ErrorOK, status2 );
        EXPECT_NEAR( thrust.X(), 100.0f, 3.0f );
        EXPECT_NEAR( thrust.Y(), 100.0f, 0.2f );
    }
}

TEST_F( TestJetModel461_0, DeadAheadThrust )
{
    {
        const auto [status, thrust] = _jetModel.CalculateDeadAheadThrust( 1000, 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( thrust, 15961.3f, 0.1f );
    }

    {
        const auto [status, thrust] = _jetModel.CalculateDeadAheadThrust( 2000, 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( thrust, 63845.1f, 0.1f );
    }

    {
        const auto [status, thrust] = _jetModel.CalculateDeadAheadThrust( 3000, 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( thrust, 143651.6, 0.1f );
    }

}

TEST_F( TestJetModel461_0, FlowProportions )
{
    {
        const auto [status, flowProportions] = _jetModel.CalculateFlowProportions( DegreesToRadians( 20.0f ), 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( flowProportions.X, 0.91, 0.01f );
        EXPECT_NEAR( flowProportions.Y, 0.33, 0.01f );
    }

    {
        const auto [status, flowProportions] = _jetModel.CalculateFlowProportions( DegreesToRadians( 10.0f ), 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( flowProportions.X, 0.98, 0.01f );
        EXPECT_NEAR( flowProportions.Y, 0.17, 0.01f );
    }

    {
        const auto [status, flowProportions] = _jetModel.CalculateFlowProportions( DegreesToRadians( -10.0f ), 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( flowProportions.X, 0.98, 0.01f );
        EXPECT_NEAR( flowProportions.Y, -0.17, 0.01f );
    }

    {
        const auto [status, flowProportions] = _jetModel.CalculateFlowProportions( DegreesToRadians( -20.0f ), 0 );
        EXPECT_EQ( ErrorOK, status );
        EXPECT_NEAR( flowProportions.X, 0.91, 0.01f );
        EXPECT_NEAR( flowProportions.Y, -0.33, 0.01f );
    }
}


TEST_F( TestJetModel461_0, ShaftSpeed )
{
    // 1500 N
    const auto [status, shaftSpeed] = _jetModel.CalculateShaftSpeed( 1500, 0 );
    EXPECT_EQ( ErrorOK, status );
    EXPECT_NEAR( shaftSpeed, 600.1, 0.1f );
}
