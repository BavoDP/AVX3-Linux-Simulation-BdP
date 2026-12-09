/// Test the VesselModel class.
///
/// @file   TestVesselModel.cpp
/// @date   21/02/2018
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJThrustModels/VesselModel.h"
#include "HamRTime/Macros.h"
#include "HamRTime/ErrorNo.h"
#include "HJTypes/Types.h"

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

using namespace HamJet::Models::Control;
using namespace HamJet::Types::HJTypes;

namespace
{

}

class TestVesselModel : public testing::Test
{
    virtual void SetUp()
    {
        VesselModel::Reset();

        _jetThrustEnvelope.Set( 10.0f, 10.0f, 10.0f );

        for ( uint_fast8_t i = 0; i < _JetCount; i++ )
        {
            _jetThrusters[i].Init( -1.0f, -1.0f, _jetThrustEnvelope );
        }
    }
protected:

    void TestCalculateVesselThrusts( JetThrustNewtons jetThrusts[2], VesselThrustNewtons expectedVesselThrust )
    {
        VesselThrustNewtons vesselThrust;
        ASSERT_EQ( ErrorOK, VesselModel::CalculateVesselThrust( jetThrusts, 2, vesselThrust ) );
        EXPECT_NEAR( expectedVesselThrust.Surge, vesselThrust.Surge, _Tolerance );
        EXPECT_NEAR( expectedVesselThrust.Sway, vesselThrust.Sway, _Tolerance );
        EXPECT_NEAR( expectedVesselThrust.Yaw, vesselThrust.Yaw, _Tolerance );
    }

    void TestCalculateVesselThrusts( const ControlAllocationMethod allocationMethod, JetThrustPercent jetThrusts[2], VesselThrustPercent expectedVesselThrust )
    {
        VesselThrustPercent vesselThrust;
        ASSERT_EQ( ErrorOK, VesselModel::CalculateVesselThrust( allocationMethod, jetThrusts, 2, vesselThrust ) );
        EXPECT_NEAR( expectedVesselThrust.Surge, vesselThrust.Surge, _Tolerance );
        EXPECT_NEAR( expectedVesselThrust.Sway, vesselThrust.Sway, _Tolerance );
        EXPECT_NEAR( expectedVesselThrust.Yaw, vesselThrust.Yaw, _Tolerance );
    }

    static const uint32_t _JetCount = VesselModel::MaxJetCount;
    JetThruster _jetThrusters[_JetCount];
    JetThrustEnvelope _jetThrustEnvelope;

    const float _Tolerance = 1e-4f;
};
HJ_CONTAINS_DEATH( TestVesselModel );

TEST_F( TestVesselModel, TestInit )
{
    VesselModel::Reset();
    ASSERT_EQ( VesselModel::Status, ErrorNotInitialised );

    VesselModel::Init( _jetThrusters, _JetCount );

    ASSERT_EQ( VesselModel::Status, ErrorOK );
}

TEST_F( TestVesselModel, TestInitSingleJet )
{
    ASSERT_EQ( ErrorNotInitialised, VesselModel::Status );

    VesselModel::Init( _jetThrusters, 1 );

    ASSERT_EQ( VesselModel::Status, ErrorOK );
}

TEST_F( TestVesselModel, TestInitTwinJet )
{
    ASSERT_EQ( ErrorNotInitialised, VesselModel::Status );

    VesselModel::Init( _jetThrusters, 2 );

    ASSERT_EQ( VesselModel::Status, ErrorOK );
}

TEST_F( TestVesselModel, TestInitTripleJet )
{
    ASSERT_EQ( ErrorNotInitialised, VesselModel::Status );

    VesselModel::Init( _jetThrusters, 3 );

    ASSERT_EQ( VesselModel::Status, ErrorOK );
}

TEST_F( TestVesselModel, TestInitQuadJet )
{
    ASSERT_EQ( ErrorNotInitialised, VesselModel::Status );

    VesselModel::Init( _jetThrusters, 4 );

    ASSERT_EQ( VesselModel::Status, ErrorOK );
}

HJ_DEATH_TEST_F( TestVesselModel, TestInitQuinJet )
{
    ASSERT_EQ( ErrorNotInitialised, VesselModel::Status );

    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( ErrorNotSupported, VesselModel::Init( _jetThrusters, 5 ) );
}

HJ_DEATH_TEST_F( TestVesselModel, TestInitSexJet )
{
    ASSERT_EQ( ErrorNotInitialised, VesselModel::Status );

    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( ErrorNotSupported, VesselModel::Init( _jetThrusters, 6 ) );
}

HJ_DEATH_TEST_F( TestVesselModel, TestInitNullEnvelopes )
{
    ASSERT_EQ( ErrorNotInitialised, VesselModel::Status );

    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( ErrorInvalid, VesselModel::Init( nullptr, _JetCount ) );
}

HJ_DEATH_TEST_F( TestVesselModel, TestInitZeroOffsets )
{
    ASSERT_EQ( ErrorNotInitialised, VesselModel::Status );

    for ( uint_fast8_t i = 0; i < _JetCount; i++ )
    {
        _jetThrusters[i].Init( 0.0f, 0.0f, _jetThrustEnvelope );
    }

    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( ErrorInvalid, VesselModel::Init( _jetThrusters, _JetCount ) );
}

HJ_DEATH_TEST_F( TestVesselModel, TestInitZeroXOffset )
{
    ASSERT_EQ( ErrorNotInitialised, VesselModel::Status );

    for ( uint_fast8_t i = 0; i < _JetCount; i++ )
    {
        _jetThrusters[i].Init( 0.0f, -1.0f, _jetThrustEnvelope );
    }

    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( ErrorInvalid, VesselModel::Init( _jetThrusters, _JetCount ) );
}

HJ_DEATH_TEST_F( TestVesselModel, TestInitPositiveYOffset )
{
    ASSERT_EQ( ErrorNotInitialised, VesselModel::Status );

    for ( uint_fast8_t i = 0; i < _JetCount; i++ )
    {
        _jetThrusters[i].Init( 1.0f, 0.0f, _jetThrustEnvelope );
    }

    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( ErrorInvalid, VesselModel::Init( _jetThrusters, _JetCount ) );
}

HJ_DEATH_TEST_F( TestVesselModel, TestInitPositiveXOffset )
{
    ASSERT_EQ( ErrorNotInitialised, VesselModel::Status );

    for ( uint_fast8_t i = 0; i < _JetCount; i++ )
    {
        _jetThrusters[i].Init( 0.0f, 1.0f, _jetThrustEnvelope );
    }

    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( ErrorInvalid, VesselModel::Init( _jetThrusters, _JetCount ) );
}

TEST_F( TestVesselModel, TestAllocateThrustsNewtonsNotInitialised )
{
    ASSERT_EQ( ErrorNotInitialised, VesselModel::Status );

    VesselThrustNewtons vesselThrust;
    JetThrustNewtons jetThrusts[_JetCount];

    ASSERT_EQ( ErrorNotInitialised, VesselModel::AllocateJetThrusts( ControlAllocationMethod::Reverse, {1, 1, 1}, nullptr, jetThrusts, nullptr, _JetCount, vesselThrust ) );
}

TEST_F( TestVesselModel, TestAllocateThrustsPercentNotInitialised )
{
    ASSERT_EQ( ErrorNotInitialised, VesselModel::Status );

    JetThrustPercent jetThrusts[_JetCount];
    float thrustScalingFactor;

    ASSERT_EQ( ErrorNotInitialised, VesselModel::AllocateJetThrusts( ControlAllocationMethod::Reverse, {1, 1, 1}, nullptr, jetThrusts, nullptr, _JetCount, thrustScalingFactor ) );
}

HJ_DEATH_TEST_F( TestVesselModel, TestAllocateThrustsNewtonsNullJetThrusts )
{
    VesselModel::Init( _jetThrusters, _JetCount );
    ASSERT_EQ( ErrorOK, VesselModel::Status );

    VesselThrustNewtons vesselThrust;
    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( ErrorInvalid, VesselModel::AllocateJetThrusts( ControlAllocationMethod::Reverse, {1, 1, 1}, nullptr, nullptr, nullptr,_JetCount, vesselThrust ) );
}

HJ_DEATH_TEST_F( TestVesselModel, TestAllocateThrustsPercentsNullJetThrusts )
{
    VesselModel::Init( _jetThrusters, _JetCount );
    ASSERT_EQ( ErrorOK, VesselModel::Status );

    float thrustScalingFactor;
    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( ErrorInvalid, VesselModel::AllocateJetThrusts( ControlAllocationMethod::Reverse, {1, 1, 1}, nullptr, nullptr, nullptr,_JetCount, thrustScalingFactor ) );
}

HJ_DEATH_TEST_F( TestVesselModel, TestAllocateThrustsNewtonsWrongSizeJetThrusts )
{
    VesselModel::Init( _jetThrusters, _JetCount );
    ASSERT_EQ( ErrorOK, VesselModel::Status );

    VesselThrustNewtons vesselThrust;
    JetThrustNewtons jetThrusts[1];

    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( ErrorInvalid, VesselModel::AllocateJetThrusts( ControlAllocationMethod::Reverse, {1, 1, 1}, nullptr, jetThrusts, nullptr, 1, vesselThrust ) );
}

HJ_DEATH_TEST_F( TestVesselModel, TestAllocateThrustsPercentWrongSizeJetThrusts )
{
    VesselModel::Init( _jetThrusters, _JetCount );
    ASSERT_EQ( ErrorOK, VesselModel::Status );

    float thrustScalingFactor;
    JetThrustPercent jetThrusts[1];

    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( ErrorInvalid, VesselModel::AllocateJetThrusts( ControlAllocationMethod::Reverse, {1, 1, 1}, nullptr, jetThrusts, nullptr, 1, thrustScalingFactor ) );
}

TEST_F( TestVesselModel, TestAllocateThrustsNewtonsBasic )
{
    const uint_fast8_t testJetCount = 2;

    VesselModel::Init( _jetThrusters, testJetCount );
    ASSERT_EQ( ErrorOK, VesselModel::Status );

    VesselThrustNewtons vesselThrust;
    JetThrustNewtons jetThrusts[testJetCount];

    ErrorNo status = VesselModel::AllocateJetThrusts( ControlAllocationMethod::Reverse, {1, 1, 1}, nullptr, jetThrusts, nullptr, testJetCount, vesselThrust );

    ASSERT_EQ( ErrorOK, status );
    ASSERT_EQ(  1.5, jetThrusts[0].XThrust );
    ASSERT_EQ(  0.5, jetThrusts[0].YThrust );
    ASSERT_EQ( -0.5, jetThrusts[1].XThrust );
    ASSERT_EQ(  0.5, jetThrusts[1].YThrust );
}

TEST_F( TestVesselModel, TestAllocateThrustsPercentBasic )
{
    const uint_fast8_t testJetCount = 2;

    VesselModel::Init( _jetThrusters, testJetCount );
    ASSERT_EQ( ErrorOK, VesselModel::Status );

    float thrustScalingFactor;
    JetThrustPercent jetThrusts[testJetCount];

    ErrorNo status = VesselModel::AllocateJetThrusts( ControlAllocationMethod::Reverse, {5.0f, 5.0f, 5.0f}, nullptr, jetThrusts, nullptr, testJetCount, thrustScalingFactor );

    ASSERT_EQ( ErrorOK, status );
    EXPECT_NEAR( 15.0, jetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  5.0, jetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( -5.0, jetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  5.0, jetThrusts[1].YThrust, _Tolerance );
}

TEST_F( TestVesselModel, TestCalculateVesselThrustNewtonsNotInitialised )
{
    const uint_fast8_t testJetCount = 2;

    ASSERT_EQ( ErrorNotInitialised, VesselModel::Status );

    VesselThrustNewtons vesselThrust;
    JetThrustNewtons jetThrusts[testJetCount];

    ASSERT_EQ( ErrorNotInitialised, VesselModel::CalculateVesselThrust( jetThrusts, testJetCount, vesselThrust ) );
}

TEST_F( TestVesselModel, TestCalculateVesselThrustPercentNotInitialised )
{
    const uint_fast8_t testJetCount = 2;

    ASSERT_EQ( ErrorNotInitialised, VesselModel::Status );

    VesselThrustPercent vesselThrust;
    JetThrustPercent jetThrusts[testJetCount];

    ASSERT_EQ( ErrorNotInitialised, VesselModel::CalculateVesselThrust( ControlAllocationMethod::Both, jetThrusts, testJetCount, vesselThrust ) );
}

HJ_DEATH_TEST_F( TestVesselModel, TestCalculateVesselThrustNewtonsNullJetThrusts )
{
    const uint_fast8_t testJetCount = 2;

    VesselModel::Init( _jetThrusters, testJetCount );
    ASSERT_EQ( ErrorOK, VesselModel::Status );

    VesselThrustNewtons vesselThrust;

    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( ErrorInvalid, VesselModel::CalculateVesselThrust( nullptr, testJetCount, vesselThrust ) );
}

HJ_DEATH_TEST_F( TestVesselModel, TestCalculateVesselThrustPercentNullJetThrusts )
{
    const uint_fast8_t testJetCount = 2;

    VesselModel::Init( _jetThrusters, testJetCount );
    ASSERT_EQ( ErrorOK, VesselModel::Status );

    VesselThrustPercent vesselThrust;

    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( ErrorInvalid, VesselModel::CalculateVesselThrust( ControlAllocationMethod::Both, nullptr, testJetCount, vesselThrust ) );
}

HJ_DEATH_TEST_F( TestVesselModel, TestCalculateVesselThrustNewtonsWrongSizeJetThrusts )
{
    VesselModel::Init( _jetThrusters, _JetCount );
    ASSERT_EQ( ErrorOK, VesselModel::Status );

    VesselThrustNewtons vesselThrust;
    JetThrustNewtons jetThrusts[1];

    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( ErrorInvalid, VesselModel::CalculateVesselThrust( jetThrusts, 1, vesselThrust ) );
}

HJ_DEATH_TEST_F( TestVesselModel, TestCalculateVesselThrustPercentWrongSizeJetThrusts )
{
    VesselModel::Init( _jetThrusters, _JetCount );
    ASSERT_EQ( ErrorOK, VesselModel::Status );

    VesselThrustPercent vesselThrust;
    JetThrustPercent jetThrusts[1];

    ASSERT_HJ_DEBUG_ASSERTS_OR_EQ( ErrorInvalid, VesselModel::CalculateVesselThrust( ControlAllocationMethod::Both, jetThrusts, 1, vesselThrust ) );
}

TEST_F( TestVesselModel, TestCalculateVesselThrustNewtons )
{
    const uint_fast8_t testJetCount = 2;

    for ( uint_fast8_t i = 0; i < testJetCount; i++ )
    {
        _jetThrusters[i].Init( -5.0f, -1.0f, _jetThrustEnvelope );
    }

    VesselModel::Init( _jetThrusters, testJetCount );
    ASSERT_EQ( ErrorOK, VesselModel::Status );

    JetThrustNewtons jetThrusts[2];
    VesselThrustNewtons expectedVesselThrust;

    jetThrusts[0] = { 1, 0 };
    jetThrusts[1] = { 1, 0 };
    expectedVesselThrust = { 2, 0, 0 };
    TestCalculateVesselThrusts( jetThrusts, expectedVesselThrust );

    jetThrusts[0] = { 0, 1 };
    jetThrusts[1] = { 0, 1 };
    expectedVesselThrust = { 0, 2, -10 };
    TestCalculateVesselThrusts( jetThrusts, expectedVesselThrust );

    jetThrusts[0] = { 1, 1 };
    jetThrusts[1] = { -1, -1 };
    expectedVesselThrust = { 0, 0, 2 };
    TestCalculateVesselThrusts( jetThrusts, expectedVesselThrust );

    jetThrusts[0] = { -1, 0 };
    jetThrusts[1] = { -1, 0 };
    expectedVesselThrust = { -2, 0, 0 };
    TestCalculateVesselThrusts( jetThrusts, expectedVesselThrust );

    jetThrusts[0] = { -1, 0 };
    jetThrusts[1] = { 1, 0 };
    expectedVesselThrust = { 0, 0, -2 };
    TestCalculateVesselThrusts( jetThrusts, expectedVesselThrust );

    jetThrusts[0] = { 0, 1 };
    jetThrusts[1] = { 0, -1 };
    expectedVesselThrust = { 0, 0, 0 };
    TestCalculateVesselThrusts( jetThrusts, expectedVesselThrust );

    jetThrusts[0] = { 1, 0 };
    jetThrusts[1] = { 0, 0 };
    expectedVesselThrust = { 1, 0, 1 };
    TestCalculateVesselThrusts( jetThrusts, expectedVesselThrust );

    jetThrusts[0] = { 0, 0 };
    jetThrusts[1] = { 1, 0 };
    expectedVesselThrust = { 1, 0, -1 };
    TestCalculateVesselThrusts( jetThrusts, expectedVesselThrust );

    jetThrusts[0] = { 0, 1 };
    jetThrusts[1] = { 0, 0 };
    expectedVesselThrust = { 0, 1, -5 };
    TestCalculateVesselThrusts( jetThrusts, expectedVesselThrust );

    jetThrusts[0] = { 0, 0 };
    jetThrusts[1] = { 0, 1 };
    expectedVesselThrust = { 0, 1, -5 };
    TestCalculateVesselThrusts( jetThrusts, expectedVesselThrust );

    jetThrusts[0] = { 0.1f, 99.3f };
    jetThrusts[1] = { 100.5f, 6.6f };
    expectedVesselThrust = { 100.6f, 105.9f, -629.9f };
    TestCalculateVesselThrusts( jetThrusts, expectedVesselThrust );
}

TEST_F( TestVesselModel, TestCalculateVesselThrustPercent )
{
    const uint_fast8_t testJetCount = 2;

    for ( uint_fast8_t i = 0; i < testJetCount; i++ )
    {
        _jetThrusters[i].Init( -5.0f, -1.0f, _jetThrustEnvelope );
    }

    VesselModel::Init( _jetThrusters, testJetCount );
    ASSERT_EQ( ErrorOK, VesselModel::Status );

    JetThrustPercent jetThrusts[2];
    VesselThrustPercent expectedVesselThrust;

    jetThrusts[0] = { 10.0, 0 };
    jetThrusts[1] = { 10.0, 0 };
    expectedVesselThrust = { 10.0, 0, 0 };
    TestCalculateVesselThrusts( ControlAllocationMethod::Both, jetThrusts, expectedVesselThrust );

    jetThrusts[0] = { 0, 10.0 };
    jetThrusts[1] = { 0, 10.0 };
    expectedVesselThrust = { 0, 50.0, -10.0 };
    TestCalculateVesselThrusts( ControlAllocationMethod::Both, jetThrusts, expectedVesselThrust );

    jetThrusts[0] = { 10.0, 10.0 };
    jetThrusts[1] = { -10.0, -10.0 };
    expectedVesselThrust = { 0, 0, 2.0 };
    TestCalculateVesselThrusts( ControlAllocationMethod::Both, jetThrusts, expectedVesselThrust );

    jetThrusts[0] = { -10.0, 0 };
    jetThrusts[1] = { -10.0, 0 };
    expectedVesselThrust = { -10.0, 0, 0 };
    TestCalculateVesselThrusts( ControlAllocationMethod::Both, jetThrusts, expectedVesselThrust );

    jetThrusts[0] = { -100.0, 0 };
    jetThrusts[1] = { 100.0, 0 };
    expectedVesselThrust = { 0, 0, -20.0 };
    TestCalculateVesselThrusts( ControlAllocationMethod::Both, jetThrusts, expectedVesselThrust );

    jetThrusts[0] = { 0, 100.0 };
    jetThrusts[1] = { 0, -100.0 };
    expectedVesselThrust = { 0, 0, 0 };
    TestCalculateVesselThrusts( ControlAllocationMethod::Both, jetThrusts, expectedVesselThrust );

    jetThrusts[0] = { 100.0, 0 };
    jetThrusts[1] = { 0, 0 };
    expectedVesselThrust = { 50.0, 0, 10.0 };
    TestCalculateVesselThrusts( ControlAllocationMethod::Both, jetThrusts, expectedVesselThrust );

    jetThrusts[0] = { 0, 0 };
    jetThrusts[1] = { 100.0, 0 };
    expectedVesselThrust = { 50.0, 0, -10.0 };
    TestCalculateVesselThrusts( ControlAllocationMethod::Both, jetThrusts, expectedVesselThrust );

    jetThrusts[0] = { 0, 10.0 };
    jetThrusts[1] = { 0, 0 };
    expectedVesselThrust = { 0, 25.0, -5.0 };
    TestCalculateVesselThrusts( ControlAllocationMethod::Both, jetThrusts, expectedVesselThrust );

    jetThrusts[0] = { 0, 0 };
    jetThrusts[1] = { 0, 10.0 };
    expectedVesselThrust = { 0, 25.0, -5.0 };
    TestCalculateVesselThrusts( ControlAllocationMethod::Both, jetThrusts, expectedVesselThrust );

    jetThrusts[0] = { 0.1f, 99.3f };
    jetThrusts[1] = { 100.5f, 6.6f };
    expectedVesselThrust = { 100.6f, 105.9f, -629.9f };

    jetThrusts[0] = { 1.0, 993.0f };
    jetThrusts[1] = { 1005.0f, 66.0f };
    expectedVesselThrust = { 503.0f, 2647.5f, -629.9f };
    TestCalculateVesselThrusts( ControlAllocationMethod::Both, jetThrusts, expectedVesselThrust );
}

TEST_F( TestVesselModel, TestAllocationNewtonsBoth )
{
    const uint_fast8_t testJetCount = 2;
    const JetThrustEnvelope testThrustEnvelopes[testJetCount] = {
        { 5.1f, 4.4f, 3.1f },
        { 5.2f, 5.1f, 2.9f }
    };

    for ( uint_fast8_t i = 0; i < testJetCount; i++ )
    {
        _jetThrusters[i].Init( -6.0f, -2.0f, testThrustEnvelopes[i] );
    }

    VesselModel::Init( _jetThrusters, testJetCount );
    ASSERT_EQ( ErrorOK, VesselModel::Status );

    JetThrustNewtons allocatedJetThrusts[2];
    VesselThrustNewtons demandedVesselThrust;
    VesselThrustNewtons scaledVesselThrust;

    demandedVesselThrust = { 1.0f, 0.0f, 0.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Both, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, 2, scaledVesselThrust );
    EXPECT_NEAR( 0.50000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR( 0.00000f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( 0.50000f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR( 0.00000f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( 1.00000f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR( 0.00000f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR( 0.00000f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { 0.0f, 1.0f, 0.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Both, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, 2, scaledVesselThrust );
    EXPECT_NEAR(  1.50000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  0.50000f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( -1.50000f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  0.50000f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( 0.00000f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR( 1.00000f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR( 0.00000f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { 0.0f, 0.0f, 1.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Both, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, 2, scaledVesselThrust );
    EXPECT_NEAR(  0.03750f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR( -0.07083f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( -0.03750f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR( -0.07083f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( 0.00000f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR( 0.00000f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR( 1.00000f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { 1.0f, 1.0f, 0.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Both, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, 2, scaledVesselThrust );
    EXPECT_NEAR(  2.00000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  0.50000f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( -1.00000f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  0.50000f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( 1.00000f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR( 1.00000f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR( 0.00000f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { 1.0f, 1.0f, 1.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Both, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, 2, scaledVesselThrust );
    EXPECT_NEAR(  2.03750f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  0.42917f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( -1.03750f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  0.42917f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( 1.00000f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR( 1.00000f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR( 1.00000f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { -1.0f, -1.0f, -1.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Both, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, 2, scaledVesselThrust );
    EXPECT_NEAR( -2.03750f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR( -0.42917f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR(  1.03750f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR( -0.42917f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( -1.00000f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR( -1.00000f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR( -1.00000f, scaledVesselThrust.Yaw, _Tolerance );
}

TEST_F( TestVesselModel, TestAllocationPercentBoth )
{
    const uint_fast8_t testJetCount = 2;
    const JetThrustEnvelope testThrustEnvelopes[testJetCount] = {
        { 2169, 1830, 790 },
        { 2798, 1865, 720 }
    };

    for ( uint_fast8_t i = 0; i < testJetCount; i++ )
    {
        _jetThrusters[i].Init( -9.5f, -1.4f, testThrustEnvelopes[i] );
    }

    VesselModel::Init( _jetThrusters, testJetCount );
    ASSERT_EQ( ErrorOK, VesselModel::Status );

    JetThrustPercent allocatedJetThrusts[testJetCount];
    VesselThrustPercent demandedVesselThrust;
    float thrustScalingFactor;

    demandedVesselThrust = { 10.0f, 0.0f, 0.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Both, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, thrustScalingFactor );
    EXPECT_NEAR(  10.0000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  0.00000f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR(  7.75197f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  0.00000f, allocatedJetThrusts[1].YThrust, _Tolerance );
    EXPECT_NEAR(  1.00000f, thrustScalingFactor, _Tolerance );

    demandedVesselThrust = { 0.0f, 10.0f, 0.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Both, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, thrustScalingFactor );
    EXPECT_NEAR(   8.59843f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(   3.47901f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( -10.00000f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(   3.81725f, allocatedJetThrusts[1].YThrust, _Tolerance );
    EXPECT_NEAR(   1.00000f, thrustScalingFactor, _Tolerance );

    demandedVesselThrust = { 0.0f, 0.0f, 10.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Both, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, thrustScalingFactor );
    EXPECT_NEAR(   3.97503f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  -9.11392f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR(  -4.62298, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR( -10.00000f, allocatedJetThrusts[1].YThrust, _Tolerance );
    EXPECT_NEAR(   1.00000f, thrustScalingFactor, _Tolerance );

    demandedVesselThrust = { 10.0f, 10.0f, 0.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Both, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, thrustScalingFactor );
    EXPECT_NEAR( 18.59843f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  3.47901f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR(  1.08649f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  3.81725f, allocatedJetThrusts[1].YThrust, _Tolerance );
    EXPECT_NEAR(  1.00000f, thrustScalingFactor, _Tolerance );

    demandedVesselThrust = { 10.0f, 10.0f, 10.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Both, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, thrustScalingFactor );
    EXPECT_NEAR( 22.57346f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR( -5.63490f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( -2.99294f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR( -6.18275f, allocatedJetThrusts[1].YThrust, _Tolerance );
    EXPECT_NEAR(  1.00000f, thrustScalingFactor, _Tolerance );

    demandedVesselThrust = { -10.0f, -10.0f, -10.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Both, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, thrustScalingFactor );
    EXPECT_NEAR( -24.90264f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(   5.63491f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR(   3.20652f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(   6.18275f, allocatedJetThrusts[1].YThrust, _Tolerance );
    EXPECT_NEAR(   1.00000f, thrustScalingFactor, _Tolerance );
}

TEST_F( TestVesselModel, TestAllocationNewtonsBothOutOfEnvelope )
{
    const uint_fast8_t testJetCount = 2;
    const JetThrustEnvelope testThrustEnvelopes[testJetCount] = {
        { 5.1f, 4.4f, 3.1f },
        { 5.2f, 5.1f, 2.9f }
    };

    for ( uint_fast8_t i = 0; i < testJetCount; i++ )
    {
        _jetThrusters[i].Init( -6.0f, -2.0f, testThrustEnvelopes[i] );
    }

    VesselModel::Init( _jetThrusters, testJetCount );
    ASSERT_EQ( ErrorOK, VesselModel::Status );

    JetThrustNewtons allocatedJetThrusts[testJetCount];
    VesselThrustNewtons demandedVesselThrust;
    VesselThrustNewtons scaledVesselThrust;

    demandedVesselThrust = { 10.0f, 0.0f, 0.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Both, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR( 5.00000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR( 0.00000f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( 5.00000f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR( 0.00000f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( 10.00000f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR(  0.00000f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR(  0.00000f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { 0.0f, 10.0f, 0.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Both, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR(  5.10000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  1.70000f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( -5.10000f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  1.70000f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( 0.00000f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR( 3.40000f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR( 0.00000f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { 0.0f, 0.0f, 10.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Both, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR(  0.37500f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR( -0.70833f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( -0.37500f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR( -0.70833f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR(  0.00000f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR(  0.00000f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR( 10.00000f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { 10.0f, 10.0f, 0.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Both, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR(  5.10000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  0.85842f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( -0.05050f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  0.85842f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( 5.04950f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR( 1.71683f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR( 0.00000f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { 10.0f, 10.0f, 10.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Both, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR(  5.10000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  0.48282f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( -0.23126f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  0.48282f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( 4.86873f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR( 1.65537f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR( 4.86874f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { -10.0f, -10.0f, -10.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Both, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR( -4.40000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR( -0.44186f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR(  0.47899f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR( -0.44186f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( -3.92101f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR( -1.51493f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR( -4.45570f, scaledVesselThrust.Yaw, _Tolerance );
}

TEST_F( TestVesselModel, TestAllocationPercentBothOutOfEnvelope )
{
    const uint_fast8_t testJetCount = 2;
    const JetThrustEnvelope testThrustEnvelopes[testJetCount] = {
        { 2169, 1830, 790 },
        { 2798, 1865, 720 }
    };

    for ( uint_fast8_t i = 0; i < testJetCount; i++ )
    {
        _jetThrusters[i].Init( -9.5f, -1.4f, testThrustEnvelopes[i] );
    }

    VesselModel::Init( _jetThrusters, testJetCount );
    ASSERT_EQ( ErrorOK, VesselModel::Status );

    JetThrustPercent allocatedJetThrusts[testJetCount];
    VesselThrustPercent demandedVesselThrust;
    float thrustScalingFactor;

    demandedVesselThrust = { 129.0f, 0.0f, 0.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Both, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, thrustScalingFactor );
    EXPECT_NEAR( 100.00000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(   0.00000f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR(  77.51966f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(   0.00000f, allocatedJetThrusts[1].YThrust, _Tolerance );
    EXPECT_NEAR(   1.00000f, thrustScalingFactor, _Tolerance );

    demandedVesselThrust = { 0.0f, 128.0f, 0.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Both, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, thrustScalingFactor );
    EXPECT_NEAR(   85.98433f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(   34.79014f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( -100.00000f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(   38.17252f, allocatedJetThrusts[1].YThrust, _Tolerance );
    EXPECT_NEAR(    1.00000f, thrustScalingFactor, _Tolerance );

    demandedVesselThrust = { 0.0f, 0.0f, 8087.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Both, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, thrustScalingFactor );
    EXPECT_NEAR(   39.75033f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  -91.13924f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR(  -46.22974f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR( -100.00000f, allocatedJetThrusts[1].YThrust, _Tolerance );
    EXPECT_NEAR(    1.00000f, thrustScalingFactor, _Tolerance );

    demandedVesselThrust = { -101.0f, -176.0f, 0.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Both, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, thrustScalingFactor );
    EXPECT_NEAR( -100.00000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  -17.23030f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR(    0.61952f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  -18.90547f, allocatedJetThrusts[1].YThrust, _Tolerance );
    EXPECT_NEAR(    0.49526f, thrustScalingFactor, _Tolerance );

    demandedVesselThrust = { -787.0f, -977.0f, 10.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Both, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, thrustScalingFactor );
    EXPECT_NEAR( -100.00000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  -22.26359f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR(   -1.39263f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  -24.42811f, allocatedJetThrusts[1].YThrust, _Tolerance );
    EXPECT_NEAR(    0.50710f, thrustScalingFactor, _Tolerance );

    demandedVesselThrust = { -100.0f, -100.1f, -123.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Both, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, thrustScalingFactor );
    EXPECT_NEAR( -100.00000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(    22.6278f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR(   12.87622f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(    24.8277f, allocatedJetThrusts[1].YThrust, _Tolerance );
    EXPECT_NEAR(    0.40156f, thrustScalingFactor, _Tolerance );

}

TEST_F( TestVesselModel, TestAllocationNewtonsReverse )
{
    const uint_fast8_t testJetCount = 2;
    const JetThrustEnvelope testThrustEnvelopes[testJetCount] = {
        { 0.6f, 0.9f, 0.8f },
        { 0.7f, 0.8f, 0.7f }
    };

    for ( uint_fast8_t i = 0; i < testJetCount; i++ )
    {
        _jetThrusters[i].Init( -2.0f, -1.0f, testThrustEnvelopes[i] );
    }

    VesselModel::Init( _jetThrusters, testJetCount );
    ASSERT_EQ( ErrorOK, VesselModel::Status );

    JetThrustNewtons allocatedJetThrusts[testJetCount];
    VesselThrustNewtons demandedVesselThrust;
    VesselThrustNewtons scaledVesselThrust;


    demandedVesselThrust = { 0.1f, 0.0f, 0.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Reverse, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR( 0.05000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR( 0.00000f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( 0.05000f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR( 0.00000f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( 0.10000f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR( 0.00000f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR( 0.00000f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { 0.0f, 0.1f, 0.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Reverse, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR(  0.10000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  0.05000f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( -0.10000f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  0.05000f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( 0.00000f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR( 0.10000f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR( 0.00000f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { 0.0f, 0.0f, 0.1f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Reverse, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR(  0.05000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  0.00000f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( -0.05000f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  0.00000f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( 0.00000f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR( 0.00000f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR( 0.10000f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { 0.1f, 0.1f, 0.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Reverse, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR(  0.15000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  0.05000f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( -0.05000f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  0.05000f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( 0.10000f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR( 0.10000f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR( 0.00000f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { 0.1f, 0.1f, 0.1f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Reverse, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR(  0.20000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  0.05000f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( -0.10000f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  0.05000f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( 0.10000f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR( 0.10000f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR( 0.10000f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { -0.1f, -0.1f, -0.1f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Reverse, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR( -0.20000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR( -0.05000f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR(  0.10000f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR( -0.05000f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( -0.10000f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR( -0.10000f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR( -0.10000f, scaledVesselThrust.Yaw, _Tolerance );
}

TEST_F( TestVesselModel, TestAllocationPercentReverse )
{
    const uint_fast8_t testJetCount = 2;
    const JetThrustEnvelope testThrustEnvelopes[testJetCount] = {
        { 2169, 1830, 790 },
        { 2798, 1865, 720 }
    };

    for ( uint_fast8_t i = 0; i < testJetCount; i++ )
    {
        _jetThrusters[i].Init( -9.5f, -1.4f, testThrustEnvelopes[i] );
    }

    VesselModel::Init( _jetThrusters, testJetCount );
    ASSERT_EQ( ErrorOK, VesselModel::Status );

    JetThrustPercent allocatedJetThrusts[testJetCount];
    VesselThrustPercent demandedVesselThrust;
    float thrustScalingFactor;

    demandedVesselThrust = { 10.0f, 0.0f, 0.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Reverse, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, thrustScalingFactor );
    EXPECT_NEAR( 10.00000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  0.00000f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR(  7.75197f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  0.00000f, allocatedJetThrusts[1].YThrust, _Tolerance );
    EXPECT_NEAR(  1.00000f, thrustScalingFactor, _Tolerance );

    demandedVesselThrust = { 0.0f, 10.0f, 0.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Reverse, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, thrustScalingFactor );
    EXPECT_NEAR(   8.59846f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(   3.47901f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( -10.00000f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(   3.81725f, allocatedJetThrusts[1].YThrust, _Tolerance );
    EXPECT_NEAR(   1.00000f, thrustScalingFactor, _Tolerance );

    demandedVesselThrust = { 0.0f, 0.0f, 10.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Reverse, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, thrustScalingFactor );
    EXPECT_NEAR(   8.59843f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(   0.00000f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( -10.00000f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(   0.00000f, allocatedJetThrusts[1].YThrust, _Tolerance );
    EXPECT_NEAR(   1.00000f, thrustScalingFactor, _Tolerance );

    demandedVesselThrust = { 10.0f, 10.0f, 0.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Reverse, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, thrustScalingFactor );
    EXPECT_NEAR( 18.59843f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  3.47901f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR(  1.08649f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  3.81725f, allocatedJetThrusts[1].YThrust, _Tolerance );
    EXPECT_NEAR(  1.00000f, thrustScalingFactor, _Tolerance );

    demandedVesselThrust = { 10.0f, 10.0f, 10.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Reverse, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, thrustScalingFactor );
    EXPECT_NEAR( 27.19687f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  3.47901f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( -8.36997f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  3.81725f, allocatedJetThrusts[1].YThrust, _Tolerance );
    EXPECT_NEAR(  1.00000f, thrustScalingFactor, _Tolerance );

    demandedVesselThrust = { -10.0f, -10.0f, -10.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Reverse, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, thrustScalingFactor );
    EXPECT_NEAR( -30.38251f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  -3.47901f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR(   6.79057f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  -3.81725f, allocatedJetThrusts[1].YThrust, _Tolerance );
    EXPECT_NEAR(   1.00000f, thrustScalingFactor, _Tolerance );
}

TEST_F( TestVesselModel, TestAllocationNewtonsReverseOutOfEnvelope )
{
    const uint_fast8_t testJetCount = 2;
    const JetThrustEnvelope testThrustEnvelopes[testJetCount] = {
        { 0.6f, 0.9f, 0.8f },
        { 0.7f, 0.8f, 0.7f }
    };

    for ( uint_fast8_t i = 0; i < testJetCount; i++ )
    {
        _jetThrusters[i].Init( -2.0f, -2.0f, testThrustEnvelopes[i] );
    }

    VesselModel::Init( _jetThrusters, testJetCount );
    ASSERT_EQ( ErrorOK, VesselModel::Status );

    JetThrustNewtons allocatedJetThrusts[testJetCount];
    VesselThrustNewtons demandedVesselThrust;
    VesselThrustNewtons scaledVesselThrust;

    demandedVesselThrust = { 2.0f, 0.0f, 0.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Reverse, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR( 0.60000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR( 0.00000f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( 0.60000f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR( 0.00000f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( 1.20000f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR( 0.00000f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR( 0.00000f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { 0.0f, 2.0f, 0.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Reverse, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR(  0.60000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  0.60000f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( -0.60000f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  0.60000f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( 0.00000f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR( 1.20000f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR( 0.00000f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { 0.0f, 0.0f, 2.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Reverse, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR(  0.50000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  0.00000f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( -0.50000f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  0.00000f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( 0.00000f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR( 0.00000f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR( 2.00000f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { 2.1f, 1.1f, 0.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Reverse, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR( 0.60000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR( 0.28696f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( 0.02609f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR( 0.28696f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( 0.62609f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR( 0.57391f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR( 0.00000f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { 1.1f, 5.1f, 0.3f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Reverse, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR(  0.60000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  0.30588f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( -0.08235f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  0.30588f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( 0.517647f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR( 0.611765f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR( 0.141176f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { 0.8f, 0.2f, 1.5f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Reverse, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR(  0.60000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  0.06857f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( -0.05143f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  0.06857f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( 0.54857f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR( 0.13714f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR( 1.02857f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { -0.8f, -0.2f, -1.5f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Reverse, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR( -0.87500f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR( -0.10000f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR(  0.07500f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR( -0.10000f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( -0.80000f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR( -0.20000f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR( -1.50000f, scaledVesselThrust.Yaw, _Tolerance );
}

TEST_F( TestVesselModel, TestAllocationPercentReverseOutOfEnvelope )
{
    const uint_fast8_t testJetCount = 2;
    const JetThrustEnvelope testThrustEnvelopes[testJetCount] = {
        { 2169, 1830, 790 },
        { 2798, 1865, 720 }
    };

    for ( uint_fast8_t i = 0; i < testJetCount; i++ )
    {
        _jetThrusters[i].Init( -9.5f, -1.4f, testThrustEnvelopes[i] );
    }

    VesselModel::Init( _jetThrusters, testJetCount );
    ASSERT_EQ( ErrorOK, VesselModel::Status );

    JetThrustPercent allocatedJetThrusts[testJetCount];
    VesselThrustPercent demandedVesselThrust;
    float thrustScalingFactor;

    demandedVesselThrust = { 129.0f, 0.0f, 0.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Reverse, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, thrustScalingFactor );
    EXPECT_NEAR( 100.00000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(   0.00000f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR(  77.51966f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(   0.00000f, allocatedJetThrusts[1].YThrust, _Tolerance );
    EXPECT_NEAR(   1.00000f, thrustScalingFactor, _Tolerance );

    demandedVesselThrust = { 0.0f, 128.0f, 0.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Reverse, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, thrustScalingFactor );
    EXPECT_NEAR(   85.98433f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(   34.79014f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( -100.00000f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(   38.17252f, allocatedJetThrusts[1].YThrust, _Tolerance );
    EXPECT_NEAR(    1.00000f, thrustScalingFactor, _Tolerance );

    demandedVesselThrust = { 0.0f, 0.0f, 8087.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Reverse, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, thrustScalingFactor );
    EXPECT_NEAR(   85.98433f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(    0.00000f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( -100.00000f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(    0.00000f, allocatedJetThrusts[1].YThrust, _Tolerance );
    EXPECT_NEAR(    1.000000f, thrustScalingFactor, _Tolerance );

    demandedVesselThrust = { -101.0f, -176.0f, 0.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Reverse, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, thrustScalingFactor );
    EXPECT_NEAR( -100.00000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  -17.23030f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR(    0.61952f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  -18.90547f, allocatedJetThrusts[1].YThrust, _Tolerance );
    EXPECT_NEAR(    0.49526f, thrustScalingFactor, _Tolerance );

    demandedVesselThrust = { -787.0f, -977.0f, 10.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Reverse, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, thrustScalingFactor );
    EXPECT_NEAR( -100.00000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  -18.14620f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR(   -4.23704f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  -19.91042f, allocatedJetThrusts[1].YThrust, _Tolerance );
    EXPECT_NEAR(    0.52159f, thrustScalingFactor, _Tolerance );

    demandedVesselThrust = { -100.0f, -100.1f, -123.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Reverse, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, 2, thrustScalingFactor );
    EXPECT_NEAR( -100.00000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  -11.45071f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR(   22.35024f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  -12.56398f, allocatedJetThrusts[1].YThrust, _Tolerance );
    EXPECT_NEAR(    0.32914f, thrustScalingFactor, _Tolerance );
}

TEST_F( TestVesselModel, TestAllocationNewtonsSteering )
{
    const uint_fast8_t testJetCount = 2;
    const JetThrustEnvelope testThrustEnvelopes[testJetCount] = {
        { 115.0f, 86.0f, 35.0f },
        { 120.0f, 90.0f, 41.0f }
    };

    for ( uint_fast8_t i = 0; i < testJetCount; i++ )
    {
        _jetThrusters[i].Init( -1.5f, -2.2f, testThrustEnvelopes[i] );
    }

    VesselModel::Init( _jetThrusters, testJetCount );
    ASSERT_EQ( ErrorOK, VesselModel::Status );

    JetThrustNewtons allocatedJetThrusts[testJetCount];
    VesselThrustNewtons demandedVesselThrust;
    VesselThrustNewtons scaledVesselThrust;

    demandedVesselThrust = { 21.0f, 0.0f, 0.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Steering, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR( 10.50000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  0.00000f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( 10.50000f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  0.00000f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( 21.00000f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR(  0.00000f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR(  0.00000f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { 0.0f, 13.0f, 0.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Steering, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR(  4.43182f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  6.50000f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( -4.43182f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  6.50000f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR(  0.00000f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR( 13.00000f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR(  0.00000f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { 0.0f, 0.0f, 56.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Steering, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR(   0.00000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR( -18.66667f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR(   0.00000f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR( -18.66667f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR(  0.00000f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR(  0.00000f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR( 56.00000f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { 13.0f, 45.0f, 0.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Steering, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR( 21.84091f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR( 22.50000f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( -8.84091f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR( 22.50000f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( 13.00000f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR( 45.00000f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR(  0.00000f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { 3.0f, 4.0f, 5.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Steering, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR( 2.86364f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR( 0.33333f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( 0.13636f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR( 0.33333f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( 3.00000f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR( 4.00000f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR( 5.00000f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { -3.0f, 4.0f, 5.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Steering, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR( -0.13636f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  0.33333f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( -2.86364f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  0.33333f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( -3.00000f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR(  4.00000f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR(  5.00000f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { 3.0f, -4.0f, 5.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Steering, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR(  0.13636f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR( -3.66667f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR(  2.86364f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR( -3.66667f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR(  3.00000f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR( -4.00000f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR(  5.00000f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { 3.0f, -4.0f, -5.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Steering, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR(  0.13636f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR( -0.33333f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR(  2.86364f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR( -0.33333f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR(  3.00000f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR( -4.00000f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR( -5.00000f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { -3.0f, -4.0f, -5.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Steering, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR( -2.86364f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR( -0.33333f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( -0.13636f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR( -0.33333f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( -3.00000f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR( -4.00000f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR( -5.00000f, scaledVesselThrust.Yaw, _Tolerance );
}

TEST_F( TestVesselModel, TestAllocationPercentSteering )
{
    const uint_fast8_t testJetCount = 2;
    const JetThrustEnvelope testThrustEnvelopes[testJetCount] = {
        { 2169, 1830, 790 },
        { 2798, 1865, 720 }
    };

    for ( uint_fast8_t i = 0; i < testJetCount; i++ )
    {
        _jetThrusters[i].Init( -9.5f, -1.4f, testThrustEnvelopes[i] );
    }

    VesselModel::Init( _jetThrusters, testJetCount );
    ASSERT_EQ( ErrorOK, VesselModel::Status );

    JetThrustPercent allocatedJetThrusts[testJetCount];
    VesselThrustPercent demandedVesselThrust;
    float thrustScalingFactor;

    demandedVesselThrust = { 10.0f, 0.0f, 0.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Steering, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, thrustScalingFactor );
    EXPECT_NEAR( 10.00000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  0.00000f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR(  7.75197f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  0.00000f, allocatedJetThrusts[1].YThrust, _Tolerance );
    EXPECT_NEAR(  1.00000f, thrustScalingFactor, _Tolerance );

    demandedVesselThrust = { 0.0f, 10.0f, 0.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Steering, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, thrustScalingFactor );
    EXPECT_NEAR(   8.59843f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(   3.47901f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( -10.00000f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(   3.81725f, allocatedJetThrusts[1].YThrust, _Tolerance );
    EXPECT_NEAR(   1.00000f, thrustScalingFactor, _Tolerance );

    demandedVesselThrust = { 0.0f, 0.0f, 10.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Steering, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, thrustScalingFactor );
    EXPECT_NEAR(   0.00000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  -9.11392f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR(   0.00000f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR( -10.00000f, allocatedJetThrusts[1].YThrust, _Tolerance );
    EXPECT_NEAR(   1.00000f, thrustScalingFactor, _Tolerance );

    demandedVesselThrust = { 10.0f, 10.0f, 0.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Steering, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, thrustScalingFactor );
    EXPECT_NEAR( 18.59843f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  3.47901f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR(  1.08649f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  3.81725f, allocatedJetThrusts[1].YThrust, _Tolerance );
    EXPECT_NEAR(  1.00000f, thrustScalingFactor, _Tolerance );

    demandedVesselThrust = { 10.0f, 10.0f, 10.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Steering, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, thrustScalingFactor );
    EXPECT_NEAR( 18.59843f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR( -5.63491f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR(  1.08649f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR( -6.18275f, allocatedJetThrusts[1].YThrust, _Tolerance );
    EXPECT_NEAR(  1.00000f, thrustScalingFactor, _Tolerance );

    demandedVesselThrust = { -10.0f, -10.0f, -10.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Steering, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, thrustScalingFactor );
    EXPECT_NEAR( -20.19126f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(   5.63491f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR(   0.12509f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(   6.18275f, allocatedJetThrusts[1].YThrust, _Tolerance );
    EXPECT_NEAR(   1.00000f, thrustScalingFactor, _Tolerance );
}

TEST_F( TestVesselModel, TestAllocationSteeringOutOfEnvelope )
{
    const uint_fast8_t testJetCount = 2;
    const JetThrustEnvelope testThrustEnvelopes[testJetCount] = {
        { 115.0f, 86.0f, 35.0f },
        { 120.0f, 90.0f, 41.0f }
    };

    for ( uint_fast8_t i = 0; i < testJetCount; i++ )
    {
        _jetThrusters[i].Init( -1.5f, -2.2f, testThrustEnvelopes[i] );
    }

    VesselModel::Init( _jetThrusters, testJetCount );
    ASSERT_EQ( ErrorOK, VesselModel::Status );

    JetThrustNewtons allocatedJetThrusts[testJetCount];
    VesselThrustNewtons demandedVesselThrust;
    VesselThrustNewtons scaledVesselThrust;


    demandedVesselThrust = { 300.0f, 0.0f, 0.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Steering, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR( 115.00000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(   0.00000f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( 115.00000f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(   0.00000f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( 230.00000f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR(   0.00000f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR(   0.00000f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { 0.0f, 999.0f, 0.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Steering, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR(  23.86364f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  35.00000f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( -23.86364f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  35.00000f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR(  0.00000f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR( 70.00000f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR(  0.00000f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { 0.0f, 0.0f, 342.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Steering, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR(   0.00000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR( -35.00000f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR(   0.00000f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR( -35.00000f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR(   0.00000f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR(   0.00000f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR( 105.00000f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { 64.0f, 882.0f, 134.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Steering, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR( 55.86364f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  0.00000f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR(  8.13636f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  0.00000f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR(  64.00000f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR(  70.00000f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR( 105.00000f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { 1000.0f, 1242.0f, 5531.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Steering, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR( 115.00000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(   0.00000f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR(  75.47464f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(   0.00000f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( 190.47464f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR(  57.97054f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR(  86.95580f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { 983.0f, 12.0f, 12.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Steering, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR( 115.00000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(   1.93130f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( 107.09923f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(   1.93130f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( 222.09923f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR(  11.58779f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR(  11.58779f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { -983.0f, 12.0f, 12.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Steering, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR( -81.82644f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(   1.99798f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( -90.00000f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(   1.99798f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( -171.82644f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR(   11.98789f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR(   11.98789f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { 983.0f, -12.0f, 12.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Steering, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR( 110.90909f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR( -10.00000f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( 119.09091f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR( -10.00000f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( 230.00000f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR( -12.00000f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR(  12.00000f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { 983.0f, 12.0f, -12.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Steering, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR( 115.00000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(   9.65649f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( 107.09922f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(   9.65649f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( 222.09923f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR(  11.58779f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR( -11.58779f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { -983.0f, -12.0f, 12.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Steering, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR( -86.00000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  -9.54591f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( -78.18971f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  -9.54591f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( -164.18971f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR(  -11.45510f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR(   11.45510f, scaledVesselThrust.Yaw, _Tolerance );

    demandedVesselThrust = { -983.0f, -12.0f, -12.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Steering, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, scaledVesselThrust );
    EXPECT_NEAR( -86.00000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  -1.90918f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( -78.18971f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  -1.90918f, allocatedJetThrusts[1].YThrust, _Tolerance );

    EXPECT_NEAR( -164.18971f, scaledVesselThrust.Surge, _Tolerance );
    EXPECT_NEAR(  -11.45510f, scaledVesselThrust.Sway, _Tolerance );
    EXPECT_NEAR(  -11.45510f, scaledVesselThrust.Yaw, _Tolerance );
}

TEST_F( TestVesselModel, TestAllocationPercentSteeringOutOfEnvelope )
{
    const uint_fast8_t testJetCount = 2;
    const JetThrustEnvelope testThrustEnvelopes[testJetCount] = {
        { 2169, 1830, 790 },
        { 2798, 1865, 720 }
    };

    for ( uint_fast8_t i = 0; i < testJetCount; i++ )
    {
        _jetThrusters[i].Init( -9.5f, -1.4f, testThrustEnvelopes[i] );
    }

    VesselModel::Init( _jetThrusters, testJetCount );
    ASSERT_EQ( ErrorOK, VesselModel::Status );

    JetThrustPercent allocatedJetThrusts[testJetCount];
    VesselThrustPercent demandedVesselThrust;
    float thrustScalingFactor;

    demandedVesselThrust = { 129.0f, 0.0f, 0.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Steering, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, thrustScalingFactor );
    EXPECT_NEAR( 100.00000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(   0.00000f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR(  77.51966f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(   0.00000f, allocatedJetThrusts[1].YThrust, _Tolerance );
    EXPECT_NEAR(   1.00000f, thrustScalingFactor, _Tolerance );

    demandedVesselThrust = { 0.0f, 128.0f, 0.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Steering, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, thrustScalingFactor );
    EXPECT_NEAR(   85.98433f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(   34.79014f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR( -100.00000f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(   38.17252f, allocatedJetThrusts[1].YThrust, _Tolerance );
    EXPECT_NEAR(    1.00000f, thrustScalingFactor, _Tolerance );

    demandedVesselThrust = { 0.0f, 0.0f, 8087.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Steering, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, thrustScalingFactor );
    EXPECT_NEAR(    0.00000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  -91.13924f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR(    0.00000f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR( -100.00000f, allocatedJetThrusts[1].YThrust, _Tolerance );
    EXPECT_NEAR(    1.00000f, thrustScalingFactor, _Tolerance );

    demandedVesselThrust = { -101.0f, -176.0f, 0.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Steering, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, thrustScalingFactor );
    EXPECT_NEAR( -100.00000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  -17.23030f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR(    0.61952f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  -18.90547f, allocatedJetThrusts[1].YThrust, _Tolerance );
    EXPECT_NEAR(    0.49526f, thrustScalingFactor, _Tolerance );

    demandedVesselThrust = { -787.0f, -977.0f, 10.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Steering, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, thrustScalingFactor );
    EXPECT_NEAR( -100.00000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(  -21.74410f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR(    0.61952f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(  -23.85811f, allocatedJetThrusts[1].YThrust, _Tolerance );
    EXPECT_NEAR(    0.49526f, thrustScalingFactor, _Tolerance );

    demandedVesselThrust = { -100.0f, -100.1f, -123.0f };
    VesselModel::AllocateJetThrusts( ControlAllocationMethod::Steering, demandedVesselThrust, nullptr, allocatedJetThrusts, nullptr, testJetCount, thrustScalingFactor );
    EXPECT_NEAR( -100.00000f, allocatedJetThrusts[0].XThrust, _Tolerance );
    EXPECT_NEAR(   27.90767f, allocatedJetThrusts[0].YThrust, _Tolerance );
    EXPECT_NEAR(    0.61952f, allocatedJetThrusts[1].XThrust, _Tolerance );
    EXPECT_NEAR(   30.62092f, allocatedJetThrusts[1].YThrust, _Tolerance );
    EXPECT_NEAR(    0.49526f, thrustScalingFactor, _Tolerance );
}
