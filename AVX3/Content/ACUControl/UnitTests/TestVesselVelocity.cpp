/// Test the VesselKinematicsMonitor
///
/// @file   TestVesselKinematicsMonitor.cpp
/// @date   13/02/18
///

// Includes
#include "gtest/gtest.h"

#include "Dummies/MockGPSDriver.h"
#include "Dummies/MockVRUDriver.h"
#include "Dummies/MockACUControlParameters.h"
#include "VesselKinematicsMonitor.h"
#include "Utilities.h"
#include "HamRTime/Math/Math.h"

#include "VesselVelocity.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Drivers;

class TestVesselVelocity : public testing::Test
{
    void SetUp() override
    {
        MockGPSDriver::HDOP = 0;
        MockGPSDriver::SatelliteCount = 3;

        // This depends on the VesselKinematicsMonitor doing its job,
        // but we don't want to test it here so get rid of Pitch/Roll Compensation
        // by not calling HandleNewNodeRecordLoaded,
        // and set the position to something constant to start with
        VesselKinematicsMonitor::Init();
        VesselKinematicsMonitor::HandleExternalKinematicsInterfaceChanged( &_mockGPS, &_mockVRU );

        SetGPSPosition( 15.0, 45.0 );
        SetGPSVelocity( 0.0f, 0.0f );
        SetGPSHeading( 0.0f );
        SetGPSRateOfTurn( 0.0f );
        SetVRUDisplacement( 0.0f, 0.0f, 0.0f );
        SetVRUAngularVelocity( 0.0f, 0.0f, 0.0f );
    }

protected:
    GPSDriver _mockGPS;
    MockVRUDriver _mockVRU;

    void SetGPSPosition( double latitude, double longitude )
    {
        MockGPSDriver::Latitude = latitude;
        MockGPSDriver::Longitude = longitude;
        VesselKinematicsMonitor::Update();
    }

    void SetGPSVelocity( float mPerSecN, float mPerSecE )
    {
        MockGPSDriver::VelocityNorth = mPerSecN;
        MockGPSDriver::VelocityEast = mPerSecE;
        VesselKinematicsMonitor::Update();
    }

    void SetGPSHeading( float rads )
    {
        MockGPSDriver::Heading = rads;
        VesselKinematicsMonitor::Update();
    }

    void SetGPSRateOfTurn( float radsPerSec )
    {
        MockGPSDriver::RateOfTurn = radsPerSec;
        VesselKinematicsMonitor::Update();
    }

    void SetVRUDisplacement( float roll, float pitch, float yaw )
    {
        _mockVRU._displacement.Roll = roll;
        _mockVRU._displacement.Pitch = pitch;
        _mockVRU._displacement.Yaw = yaw;
        _mockVRU._displacement.Singularity = false;
        VesselKinematicsMonitor::Update();
    }

    void SetVRUAngularVelocity( float roll, float pitch, float yaw )
    {
        _mockVRU._velocity.Roll = roll;
        _mockVRU._velocity.Pitch = pitch;
        _mockVRU._velocity.Yaw = yaw;
        VesselKinematicsMonitor::Update();
    }
};

TEST_F( TestVesselVelocity, TestInitialState )
{
    VesselVelocity velocity;

    EXPECT_EQ( false, velocity.IsValid() );
    EXPECT_EQ( false, HamJet::RTE::Math::IsFinite( velocity.Surge() ) );
    EXPECT_EQ( false, HamJet::RTE::Math::IsFinite( velocity.Sway() ) );
    EXPECT_EQ( false, HamJet::RTE::Math::IsFinite( velocity.Yaw() ) );

    velocity.Update();
    EXPECT_EQ( true, velocity.IsValid() );
    EXPECT_EQ( 0.0f, velocity.Surge() );
    EXPECT_EQ( 0.0f, velocity.Sway() );
    EXPECT_EQ( 0.0f, velocity.Yaw() );
}

TEST_F( TestVesselVelocity, TestSurge )
{
    VesselVelocity velocity;
    // Face North and move North
    SetGPSHeading( 0.0f );
    SetGPSVelocity( 1.0f, 0.0f );
    velocity.Update();
    EXPECT_EQ( true, velocity.IsValid() );
    EXPECT_EQ( 1.0f, velocity.Surge() );
    EXPECT_NEAR( 0.0f, velocity.Sway(), 0.00001 );
    EXPECT_NEAR( 0.0f, velocity.Yaw(), 0.00001 );

    // Turn 90 degrees clockwise and move East
    SetGPSHeading( static_cast<float>( MATH_PI ) / 2.0f );
    SetGPSVelocity( 0.0f, 1.0f );
    velocity.Update();
    EXPECT_EQ( true, velocity.IsValid() );
    EXPECT_EQ( 1.0f, velocity.Surge() );
    EXPECT_NEAR( 0.0f, velocity.Sway(), 0.00001 );
    EXPECT_NEAR( 0.0f, velocity.Yaw(), 0.00001 );

    // Turn 90 degrees anti-clockwise and move East (going backwards)
    SetGPSHeading( -1.0f * static_cast<float>( MATH_PI ) / 2.0f );
    SetGPSVelocity( 0.0f, 1.0f );
    velocity.Update();
    EXPECT_EQ( true, velocity.IsValid() );
    EXPECT_EQ( -1.0f, velocity.Surge() );
    EXPECT_NEAR( 0.0f, velocity.Sway(), 0.00001 );
    EXPECT_NEAR( 0.0f, velocity.Yaw(), 0.00001 );

    // Turn 180 degrees and move South
    SetGPSHeading( static_cast<float>( MATH_PI ) );
    SetGPSVelocity( -1.0f, 0.0f );
    velocity.Update();
    EXPECT_EQ( true, velocity.IsValid() );
    EXPECT_EQ( 1.0f, velocity.Surge() );
    EXPECT_NEAR( 0.0f, velocity.Sway(), 0.00001 );
    EXPECT_NEAR( 0.0f, velocity.Yaw(), 0.00001 );

    // Turn 180 degrees anti-clockwise (the same as clockwise) and move North (going backwards)
    SetGPSHeading( -1.0f * static_cast<float>( MATH_PI ) );
    SetGPSVelocity( 1.0f, 0.0f );
    velocity.Update();
    EXPECT_EQ( true, velocity.IsValid() );
    EXPECT_EQ( -1.0f, velocity.Surge() );
    EXPECT_NEAR( 0.0f, velocity.Sway(), 0.00001 );
    EXPECT_NEAR( 0.0f, velocity.Yaw(), 0.00001 );
}

TEST_F( TestVesselVelocity, TestSway )
{
    VesselVelocity velocity;
    // Face North and move East
    SetGPSHeading( 0.0f );
    SetGPSVelocity( 0.0f, 1.0f );
    velocity.Update();
    EXPECT_EQ( true, velocity.IsValid() );
    EXPECT_NEAR( 0.0f, velocity.Surge(), 0.00001 );
    EXPECT_EQ( 1.0f, velocity.Sway() );
    EXPECT_NEAR( 0.0f, velocity.Yaw(), 0.00001 );

    // Turn 90 degrees clockwise and move South (sway to starboard)
    SetGPSHeading( static_cast<float>( MATH_PI ) / 2.0f );
    SetGPSVelocity( -1.0f, 0.0f );
    velocity.Update();
    EXPECT_EQ( true, velocity.IsValid() );
    EXPECT_NEAR( 0.0f, velocity.Surge(), 0.00001 );
    EXPECT_EQ( 1.0f, velocity.Sway() );
    EXPECT_EQ( 0.0f, velocity.Yaw() );

    // Turn 90 degrees clockwise and move North (sway to port)
    SetGPSHeading( static_cast<float>( MATH_PI ) / 2.0f );
    SetGPSVelocity( 1.0f, 0.0f );
    velocity.Update();
    EXPECT_EQ( true, velocity.IsValid() );
    EXPECT_NEAR( 0.0f, velocity.Surge(), 0.00001 );
    EXPECT_EQ( -1.0f, velocity.Sway() );
    EXPECT_NEAR( 0.0f, velocity.Yaw(), 0.00001 );

    // Turn 180 degrees and move West (sway to starboard)
    SetGPSHeading( static_cast<float>( MATH_PI ) );
    SetGPSVelocity( 0.0f, -1.0f );
    velocity.Update();
    EXPECT_EQ( true, velocity.IsValid() );
    EXPECT_NEAR( 0.0f, velocity.Surge(), 0.00001 );
    EXPECT_EQ( 1.0f, velocity.Sway() );
    EXPECT_NEAR( 0.0f, velocity.Yaw(), 0.00001 );

    // Turn 180 degrees anti-clockwise (the same as clockwise) and move East (sway to port)
    SetGPSHeading( -1.0f * static_cast<float>( MATH_PI ) );
    SetGPSVelocity( 0.0f, 1.0f );
    velocity.Update();
    EXPECT_EQ( true, velocity.IsValid() );
    EXPECT_NEAR( 0.0f, velocity.Surge(), 0.00001 );
    EXPECT_EQ( -1.0f, velocity.Sway() );
    EXPECT_EQ( 0.0f, velocity.Yaw() );
}

TEST_F( TestVesselVelocity, TestYaw )
{
    VesselVelocity velocity;
    // Face North
    SetGPSHeading( 0.0f );
    // Spin at 1 rad/s
    SetGPSRateOfTurn( 1.0f );
    velocity.Update();
    EXPECT_EQ( true, velocity.IsValid() );
    EXPECT_EQ( 0.0f, velocity.Surge() );
    EXPECT_EQ( 0.0f, velocity.Sway() );
    EXPECT_EQ( 1.0f, velocity.Yaw() );

    // Turn 90 degrees clockwise and keep spinning at 1 rad/s
    SetGPSHeading( static_cast<float>( MATH_PI ) / 2.0f );
    velocity.Update();
    EXPECT_EQ( true, velocity.IsValid() );
    EXPECT_EQ( 0.0f, velocity.Surge() );
    EXPECT_EQ( 0.0f, velocity.Sway() );
    EXPECT_EQ( 1.0f, velocity.Yaw() );

    // Turn 90 degrees counter clockwise and start spinning at -1 rad/s
    SetGPSHeading( -1.0f * static_cast<float>( MATH_PI ) / 2.0f );
    // Spin at -1 rad/s
    SetGPSRateOfTurn( -1.0f );
    velocity.Update();
    EXPECT_EQ( true, velocity.IsValid() );
    EXPECT_EQ( 0.0f, velocity.Surge() );
    EXPECT_EQ( 0.0f, velocity.Sway() );
    EXPECT_EQ( -1.0f, velocity.Yaw() );
}
