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
#include "Dummies/MockGPSLocations.h"
#include "VesselKinematicsMonitor.h"
#include "Utilities.h"

#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/Convert.h"

#include "VesselSetPoint.h"

using namespace AVX3;
using namespace HamJet::RTE;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::Types::HJTypes;
using namespace MockGPSLocations;
using namespace HamJet::RTE;

class TestVesselSetPoint : public testing::Test
{
    void SetUp() override
    {
        MockGPSDriver::HDOP = 0;
        MockGPSDriver::SatelliteCount = 3;

        VesselKinematicsMonitor::Init();
        VesselKinematicsMonitor::HandleExternalKinematicsInterfaceChanged( &_mockGPS, &_mockVRU );
        ACUControlParameters::Init();
        VesselKinematicsMonitor::HandleMeasurementsUpdated();

        SetGPSPosition( { 0.0, 0.0 } );
        SetGPSVelocity( 0.0f, 0.0f );
        SetGPSHeading( 0.0f );
        SetGPSRateOfTurn( 0.0f );
        SetVRUDisplacement( 0.0f, 0.0f, 0.0f );
        SetVRUAngularVelocity( 0.0f, 0.0f, 0.0f );
    }

protected:
    GPSDriver _mockGPS;
    MockVRUDriver _mockVRU;

    void SetGPSPosition( ReferencePoint point )
    {
        MockGPSDriver::Latitude = point.Latitude;
        MockGPSDriver::Longitude = point.Longitude;
        // Counteract the jump filter by updating a bunch of times
        for ( uint32_t i = 0; i < 20; i++ )
        {
            VesselKinematicsMonitor::Update();
        }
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
        // Counteract the jump filter by updating a bunch of times
        for ( uint32_t i = 0; i < 20; i++ )
        {
            VesselKinematicsMonitor::Update();
        }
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

TEST_F( TestVesselSetPoint, TestInitialState )
{
    VesselSetPoint setPoint;

    EXPECT_EQ( false, setPoint.IsValid() );
    EXPECT_EQ( false, Math::IsFinite( setPoint.HeadingError() ) );
    EXPECT_EQ( false, Math::IsFinite( setPoint.SurgeError() ) );
    EXPECT_EQ( false, Math::IsFinite( setPoint.SwayError() ) );

    setPoint.UpdateError();

    EXPECT_EQ( false, setPoint.IsValid() );
    EXPECT_EQ( false, Math::IsFinite( setPoint.HeadingError() ) );
    EXPECT_EQ( false, Math::IsFinite( setPoint.SurgeError() ) );
    EXPECT_EQ( false, Math::IsFinite( setPoint.SwayError() ) );

}

TEST_F( TestVesselSetPoint, TestCapturePositionAndHeading )
{
    VesselSetPoint setPoint;

    EXPECT_EQ( false, setPoint.IsValid() );
    EXPECT_EQ( false, Math::IsFinite( setPoint.HeadingError() ) );
    EXPECT_EQ( false, Math::IsFinite( setPoint.SurgeError() ) );
    EXPECT_EQ( false, Math::IsFinite( setPoint.SwayError() ) );

    setPoint.Capture( SetpointType::PositionAndHeading );

    EXPECT_EQ( true, setPoint.IsValid() );
    EXPECT_EQ( 0.0f, setPoint.HeadingError() );
    EXPECT_EQ( 0.0f, setPoint.SurgeError() );
    EXPECT_EQ( 0.0f, setPoint.SwayError() );

    setPoint.UpdateError();

    EXPECT_EQ( true, setPoint.IsValid() );
    EXPECT_EQ( 0.0f, setPoint.HeadingError() );
    EXPECT_EQ( 0.0f, setPoint.SurgeError() );
    EXPECT_EQ( 0.0f, setPoint.SwayError() );
}

TEST_F( TestVesselSetPoint, TestRotatePositionAndHeading )
{
    VesselSetPoint setPoint;

    EXPECT_EQ( false, setPoint.IsValid() );
    EXPECT_EQ( false, Math::IsFinite( setPoint.HeadingError() ) );
    EXPECT_EQ( false, Math::IsFinite( setPoint.SurgeError() ) );
    EXPECT_EQ( false, Math::IsFinite( setPoint.SwayError() ) );

    setPoint.Capture( SetpointType::PositionAndHeading );
    setPoint.UpdateError();
    EXPECT_EQ( true, setPoint.IsValid() );
    EXPECT_EQ( 0.0f, setPoint.HeadingError() );
    EXPECT_EQ( 0.0f, setPoint.SurgeError() );
    EXPECT_EQ( 0.0f, setPoint.SwayError() );

    // Rotate 90 degrees
    float quarterTurnInRadians = Math::DegreesToRadians( 90.0f );
    SetGPSHeading( quarterTurnInRadians );
    setPoint.UpdateError();
    EXPECT_EQ( true, setPoint.IsValid() );
    EXPECT_FLOAT_EQ( -1 * quarterTurnInRadians, setPoint.HeadingError() );
    EXPECT_EQ( 0.0f, setPoint.SurgeError() );
    EXPECT_EQ( 0.0f, setPoint.SwayError() );

    // Rotate 90 degrees the other way
    SetGPSHeading( -1.0f * quarterTurnInRadians );
    setPoint.UpdateError();
    EXPECT_EQ( true, setPoint.IsValid() );
    EXPECT_FLOAT_EQ( 1 * quarterTurnInRadians, setPoint.HeadingError() );
    EXPECT_EQ( 0.0f, setPoint.SurgeError() );
    EXPECT_EQ( 0.0f, setPoint.SwayError() );

    // Rotate 180 degrees clockwise
    float halfTurnInRadians = Math::DegreesToRadians( 180.0f );
    SetGPSHeading( halfTurnInRadians );
    setPoint.UpdateError();
    EXPECT_EQ( true, setPoint.IsValid() );
    EXPECT_FLOAT_EQ( -1.0f * halfTurnInRadians, setPoint.HeadingError() );
    EXPECT_EQ( 0.0f, setPoint.SurgeError() );
    EXPECT_EQ( 0.0f, setPoint.SwayError() );

    // Rotate 179 degrees counter clockwise
    float almostHalfTurnInRadians = Math::DegreesToRadians( 179.0f );
    SetGPSHeading( -1.0f * almostHalfTurnInRadians );
    setPoint.UpdateError();
    EXPECT_EQ( true, setPoint.IsValid() );
    EXPECT_FLOAT_EQ( almostHalfTurnInRadians, setPoint.HeadingError() );
    EXPECT_EQ( 0.0f, setPoint.SurgeError() );
    EXPECT_EQ( 0.0f, setPoint.SwayError() );

    // Rotate 180 degrees counter clockwise
    SetGPSHeading( -1.0f * halfTurnInRadians );
    setPoint.UpdateError();
    EXPECT_EQ( true, setPoint.IsValid() );
    EXPECT_FLOAT_EQ( -1.0f * halfTurnInRadians, setPoint.HeadingError() );
    EXPECT_EQ( 0.0f, setPoint.SurgeError() );
    EXPECT_EQ( 0.0f, setPoint.SwayError() );

    // Rotate 270 degrees counter clockwise (should give same result as 90 degrees clockwise)
    float threeQuarterTurnInRadians = Math::DegreesToRadians( 270.0f );
    SetGPSHeading( -1.0f * threeQuarterTurnInRadians );
    setPoint.UpdateError();
    EXPECT_EQ( true, setPoint.IsValid() );
    EXPECT_FLOAT_EQ( -1.0f * quarterTurnInRadians, setPoint.HeadingError() );
    EXPECT_EQ( 0.0f, setPoint.SurgeError() );
    EXPECT_EQ( 0.0f, setPoint.SwayError() );
}

TEST_F( TestVesselSetPoint, TestSurgePositionAndHeading )
{
    VesselSetPoint setPoint;

    EXPECT_EQ( false, setPoint.IsValid() );
    EXPECT_EQ( false, Math::IsFinite( setPoint.HeadingError() ) );
    EXPECT_EQ( false, Math::IsFinite( setPoint.SurgeError() ) );
    EXPECT_EQ( false, Math::IsFinite( setPoint.SwayError() ) );

    SetGPSPosition( RoadsidePool );
    // Rotate 90 degrees to face East
    float quarterTurnInRadians = Math::DegreesToRadians( 90.0f );
    SetGPSHeading( quarterTurnInRadians );

    setPoint.Capture( SetpointType::PositionAndHeading );
    setPoint.UpdateError();
    EXPECT_EQ( true, setPoint.IsValid() );
    EXPECT_EQ( 0.0f, setPoint.HeadingError() );
    EXPECT_EQ( 0.0f, setPoint.SurgeError() );
    EXPECT_EQ( 0.0f, setPoint.SwayError() );

    // The other pool closer to us (approx 164m West)
    SetGPSPosition( TechServicesPool );
    setPoint.UpdateError();
    EXPECT_EQ( true, setPoint.IsValid() );
    EXPECT_EQ( 0.0f, setPoint.HeadingError() );
    EXPECT_EQ( 164.39137f, setPoint.SurgeError() );
    EXPECT_NEAR( 0.0f, setPoint.SwayError(), 0.001 );
}

TEST_F( TestVesselSetPoint, TestSurgeMooring )
{
    VesselSetPoint setPoint;

    EXPECT_EQ( false, setPoint.IsValid() );
    EXPECT_EQ( false, Math::IsFinite( setPoint.HeadingError() ) );
    EXPECT_EQ( false, Math::IsFinite( setPoint.SurgeError() ) );
    EXPECT_EQ( false, Math::IsFinite( setPoint.SwayError() ) );

    SetGPSPosition( RoadsidePool );
    // Rotate 90 degrees to face East
    float quarterTurnInRadians = Math::DegreesToRadians( 90.0f );
    SetGPSHeading( quarterTurnInRadians );

    setPoint.Capture( SetpointType::Mooring );
    setPoint.UpdateError();
    EXPECT_EQ( true, setPoint.IsValid() );
    EXPECT_EQ( 0.0f, setPoint.HeadingError() );
    EXPECT_EQ( 0.0f, setPoint.SurgeError() );
    EXPECT_EQ( 0.0f, setPoint.SwayError() );

    SetGPSPosition( TechServicesPool );
    setPoint.UpdateError();
    EXPECT_EQ( true, setPoint.IsValid() );
    EXPECT_EQ( 0.0f, setPoint.HeadingError() );
    EXPECT_EQ( 164.39137f, setPoint.SurgeError() );
    EXPECT_FLOAT_EQ( 0.0f, setPoint.SwayError() );
}

TEST_F( TestVesselSetPoint, TestSwayPositionAndHeading )
{
    VesselSetPoint setPoint;

    EXPECT_EQ( false, setPoint.IsValid() );
    EXPECT_EQ( false, Math::IsFinite( setPoint.HeadingError() ) );
    EXPECT_EQ( false, Math::IsFinite( setPoint.SurgeError() ) );
    EXPECT_EQ( false, Math::IsFinite( setPoint.SwayError() ) );

    SetGPSPosition( RoadsidePool );
    // Face North
    SetGPSHeading( 0.0f );

    setPoint.Capture( SetpointType::PositionAndHeading );
    setPoint.UpdateError();
    EXPECT_EQ( true, setPoint.IsValid() );
    EXPECT_EQ( 0.0f, setPoint.HeadingError() );
    EXPECT_EQ( 0.0f, setPoint.SurgeError() );
    EXPECT_EQ( 0.0f, setPoint.SwayError() );

    // The other pool closer to us (approx 164m West)
    SetGPSPosition( TechServicesPool );
    setPoint.UpdateError();
    EXPECT_EQ( true, setPoint.IsValid() );
    EXPECT_EQ( 0.0f, setPoint.HeadingError() );
    EXPECT_EQ( 0.0f, setPoint.SurgeError() );
    EXPECT_EQ( 164.39137f, setPoint.SwayError() );
}

TEST_F( TestVesselSetPoint, TestSwayMooring )
{
    VesselSetPoint setPoint;

    EXPECT_EQ( false, setPoint.IsValid() );
    EXPECT_EQ( false, Math::IsFinite( setPoint.HeadingError() ) );
    EXPECT_EQ( false, Math::IsFinite( setPoint.SurgeError() ) );
    EXPECT_EQ( false, Math::IsFinite( setPoint.SwayError() ) );

    SetGPSPosition( RoadsidePool );
    // Face North
    SetGPSHeading( 0.0f );

    setPoint.Capture( SetpointType::Mooring );
    setPoint.UpdateError();
    EXPECT_EQ( true, setPoint.IsValid() );
    EXPECT_EQ( 0.0f, setPoint.HeadingError() );
    EXPECT_EQ( 0.0f, setPoint.SurgeError() );
    EXPECT_EQ( 0.0f, setPoint.SwayError() );

    // When Mooring the Heading will change to point us 15m north of the roadside pool (just under 90 degrees)
    // And the surge error will be the actual change minus 15m for the anchor
    SetGPSPosition( TechServicesPool );
    setPoint.UpdateError();
    const float mooringLength = 15.0f + ( Convert::ToFloat( ACUControlParameters::WaterlineLength() ) / 2 );
    const float expectedSurgeError = Math::Magnitude( 164.39137f, mooringLength ) - mooringLength;
    const float expectedHeadingError = 1.4497302f;
    EXPECT_EQ( true, setPoint.IsValid() );
    EXPECT_FLOAT_EQ( expectedHeadingError, setPoint.HeadingError() );
    EXPECT_EQ( expectedSurgeError, setPoint.SurgeError() );
    EXPECT_EQ( 0.0f, setPoint.SwayError() );
}

TEST_F( TestVesselSetPoint, TestYawPositionAndHeading )
{
    VesselSetPoint setPoint;

    EXPECT_EQ( false, setPoint.IsValid() );
    EXPECT_EQ( false, Math::IsFinite( setPoint.HeadingError() ) );
    EXPECT_EQ( false, Math::IsFinite( setPoint.SurgeError() ) );
    EXPECT_EQ( false, Math::IsFinite( setPoint.SwayError() ) );

    SetGPSPosition( RoadsidePool );
    // Face North
    SetGPSHeading( 0.0f );

    setPoint.Capture( SetpointType::PositionAndHeading );
    setPoint.UpdateError();
    EXPECT_EQ( true, setPoint.IsValid() );
    EXPECT_EQ( 0.0f, setPoint.HeadingError() );
    EXPECT_EQ( 0.0f, setPoint.SurgeError() );
    EXPECT_EQ( 0.0f, setPoint.SwayError() );

    // The other pool closer to us (approx 164m West)
    // Rotate 90 degrees to face East
    float quarterTurnInRadians = Math::DegreesToRadians( 90.0f );
    SetGPSHeading( quarterTurnInRadians );

    for ( uint32_t i = 0; i < 360; i++ )
    {
        float radians = Math::DegreesToRadians( static_cast<float>( i ) );
        SetGPSHeading( radians );
        setPoint.UpdateError();
        EXPECT_EQ( true, setPoint.IsValid() );
        EXPECT_NEAR( Math::Wrap( -1.0f * radians ), setPoint.HeadingError(), 0.000001 );
        EXPECT_EQ( 0.0f, setPoint.SurgeError() );
        EXPECT_EQ( 0.0f, setPoint.SwayError() );
    }
}

TEST_F( TestVesselSetPoint, TestWalkAlongTestPathway )
{
    VesselSetPoint setPoint;

    EXPECT_EQ( false, setPoint.IsValid() );
    EXPECT_EQ( false, Math::IsFinite( setPoint.HeadingError() ) );
    EXPECT_EQ( false, Math::IsFinite( setPoint.SurgeError() ) );
    EXPECT_EQ( false, Math::IsFinite( setPoint.SwayError() ) );

    SetGPSPosition( TestPathway[0] );
    // Face along the path
    SetGPSHeading( TestPathwayHeading );

    setPoint.Capture( SetpointType::PositionAndHeading );
    setPoint.UpdateError();
    EXPECT_EQ( true, setPoint.IsValid() );
    EXPECT_EQ( 0.0f, setPoint.HeadingError() );
    EXPECT_EQ( 0.0f, setPoint.SurgeError() );
    EXPECT_EQ( 0.0f, setPoint.SwayError() );

    SetGPSPosition( TestPathway[1] );
    setPoint.UpdateError();

    EXPECT_EQ( true, setPoint.IsValid() );
    EXPECT_NEAR( 0.0f, setPoint.HeadingError(), 0.0001f );
    EXPECT_NEAR( -2.335f, setPoint.SurgeError(), 0.001f );
    EXPECT_NEAR( 0.0f, setPoint.SwayError(), 0.001f );
}

TEST_F( TestVesselSetPoint, TestPitchAndRollCompensation )
{
    VesselSetPoint setPoint;

    EXPECT_EQ( false, setPoint.IsValid() );
    EXPECT_EQ( false, Math::IsFinite( setPoint.HeadingError() ) );
    EXPECT_EQ( false, Math::IsFinite( setPoint.SurgeError() ) );
    EXPECT_EQ( false, Math::IsFinite( setPoint.SwayError() ) );

    SetGPSPosition( NorthPole );
    // Face North
    SetGPSHeading( 0.0f );

    setPoint.Capture( SetpointType::PositionAndHeading );
    setPoint.UpdateError();
    EXPECT_EQ( true, setPoint.IsValid() );
    EXPECT_EQ( 0.0f, setPoint.HeadingError() );
    EXPECT_EQ( 0.0f, setPoint.SurgeError() );
    EXPECT_EQ( 0.0f, setPoint.SwayError() );


    // Roll 20 degrees, facing North so should give an Eastings error of 20m * sin(20deg) = ~6.84m
    // Note: http://hamctl/trac/ticket/6334 this results in a Sway Error of 6.84m * cos(20deg) = ~6.43m
    const float errorAngle = Math::DegreesToRadians( 20.0f );
    SetVRUDisplacement( errorAngle, 0.0f, 0.0f );

    setPoint.UpdateError();
    EXPECT_EQ( true, setPoint.IsValid() );
    EXPECT_FLOAT_EQ( 0.0f, setPoint.HeadingError() );
    EXPECT_NEAR( 0.0f, setPoint.SurgeError(), 0.0001 );
    EXPECT_FLOAT_EQ( 6.4278746f, setPoint.SwayError() );
}
