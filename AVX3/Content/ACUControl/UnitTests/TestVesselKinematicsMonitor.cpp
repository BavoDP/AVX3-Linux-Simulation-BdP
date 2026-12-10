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

#include "HJDataUtilities/Convert.h"
#include "HamRTime/Math/Math.h"
#include "VesselKinematicsMonitor.h"

using namespace HamJet::RTE;
using namespace HamJet::Drivers;
using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;

class TestVesselKinematicsMonitor : public testing::Test
{
public:
    void SetUp() override
    {
        MockGPSDriver::HDOP = 0;
        MockGPSDriver::SatelliteCount = 3 ;
        VesselKinematicsMonitor::Init();

        SetGPSPosition( 0.0, 0.0 );
        SetGPSVelocity( 0.0f, 0.0f );
        SetGPSHeading( 0.0f );
        SetGPSRateOfTurn( 0.0f );
        SetVRUDisplacement( 0.0f, 0.0f, 0.0f );
        SetVRUAngularVelocity( 0.0f, 0.0f, 0.0f );

        VesselKinematicsMonitor::HandleExternalKinematicsInterfaceChanged( &_mockGPS, &_mockVRU );
        ACUControlParameters::Init();
        VesselKinematicsMonitor::HandleMeasurementsUpdated();
    }

protected:
    GPSDriver _mockGPS;
    MockVRUDriver _mockVRU;

    void SetGPSPosition( double latitude, double longitude )
    {
        MockGPSDriver::Latitude = latitude;
        MockGPSDriver::Longitude = longitude ;
    }

    void SetGPSVelocity( float mPerSecN, float mPerSecE )
    {
        MockGPSDriver::VelocityNorth = mPerSecN ;
        MockGPSDriver::VelocityEast = mPerSecE ;
    }

    void SetGPSHeading( float rads )
    {
        MockGPSDriver::Heading = rads;
    }

    void SetGPSRateOfTurn( float radsPerSec )
    {
        MockGPSDriver::RateOfTurn = radsPerSec ;
    }

    void SetVRUDisplacement( float roll, float pitch, float yaw )
    {
        _mockVRU._displacement.Roll = roll;
        _mockVRU._displacement.Pitch = pitch;
        _mockVRU._displacement.Yaw = yaw;
        _mockVRU._displacement.Singularity = false;
    }

    void SetVRUAngularVelocity( float roll, float pitch, float yaw )
    {
        _mockVRU._velocity.Roll = roll;
        _mockVRU._velocity.Pitch = pitch;
        _mockVRU._velocity.Yaw = yaw;
    }

};

TEST_F( TestVesselKinematicsMonitor, TestInit )
{
    // Init is done on test setup
    EXPECT_EQ( VesselKinematicsMonitor::Status, ErrorDefaulted );
    VesselKinematicsMonitor::Update();
    EXPECT_EQ( VesselKinematicsMonitor::Status, ErrorOK );
}

TEST_F( TestVesselKinematicsMonitor, TestBasic )
{
    SetGPSPosition( 15.0, 45.0 );

    VesselKinematicsMonitor::Update();
    EXPECT_EQ( VesselKinematicsMonitor::Status, ErrorOK );
    EXPECT_EQ( VesselKinematicsMonitor::Latitude(), AngleDegreesBipolarLong::FromConstant( 15.0 ) );
    EXPECT_EQ( VesselKinematicsMonitor::Longitude(), AngleDegreesBipolarLong::FromConstant( 45.0 ) );
}

TEST_F( TestVesselKinematicsMonitor, TestVelocity )
{
    SetGPSPosition( 15.0, 45.0 );

    VesselKinematicsMonitor::Update();
    EXPECT_EQ( VesselKinematicsMonitor::Status, ErrorOK );
    EXPECT_EQ( VesselKinematicsMonitor::Latitude(), AngleDegreesBipolarLong::FromConstant( 15.0 ) );
    EXPECT_EQ( VesselKinematicsMonitor::Longitude(), AngleDegreesBipolarLong::FromConstant( 45.0 ) );

    SetGPSVelocity( 10.0f, 0.0f );

    VesselKinematicsMonitor::Update();
    EXPECT_EQ( VesselKinematicsMonitor::Status, ErrorOK );
    EXPECT_NEAR( VesselKinematicsMonitor::RawSurgeVelocity(), 10.0f, 0.00001 );
    EXPECT_NEAR( VesselKinematicsMonitor::RawSwayVelocity(), 0.0f, 0.00001 );

    // Turn 90 degrees but keep heading north
    SetGPSHeading( (float)MATH_PI / 2.0f );
    VesselKinematicsMonitor::Update();
    EXPECT_EQ( VesselKinematicsMonitor::Status, ErrorOK );
    EXPECT_NEAR( VesselKinematicsMonitor::RawSurgeVelocity(), 0.0f, 0.00001 );
    EXPECT_NEAR( VesselKinematicsMonitor::RawSwayVelocity(), -10.0f, 0.00001 );
}

TEST_F( TestVesselKinematicsMonitor, TestPitchAndRollCompensation )
{
    constexpr auto zeroMeters = Convert::ConstantTo<DistanceSuperHighBipolarLong>( 0 );

    VesselKinematicsMonitor::Update();
    EXPECT_EQ( VesselKinematicsMonitor::Status, ErrorOK );
    EXPECT_EQ( VesselKinematicsMonitor::Northings(), zeroMeters );
    EXPECT_EQ( VesselKinematicsMonitor::NorthingsError(), zeroMeters );
    EXPECT_EQ( VesselKinematicsMonitor::Eastings(), zeroMeters );
    EXPECT_EQ( VesselKinematicsMonitor::EastingsError(), zeroMeters );

    VesselKinematicsMonitor::UpdateEastingsNorthingsPlane();

    // Roll 20 degrees, facing North so should give an Eastings error of 20m * sin(20deg) = 6.84m
    const float errorAngle = Math::DegreesToRadians( 20.0f );
    // There is also usually a little bit of pitch and yaw too as noise
    const float noiseAngle = Math::DegreesToRadians( 0.13f );
    constexpr auto expectedError = Convert::ConstantTo<DistanceSuperHighBipolarLong>( 6.84 );
    SetVRUDisplacement( errorAngle, noiseAngle, noiseAngle );
    VesselKinematicsMonitor::UpdateVRU();

    VesselKinematicsMonitor::Update();
    EXPECT_EQ( VesselKinematicsMonitor::Status, ErrorOK );

    EXPECT_EQ( VesselKinematicsMonitor::Northings(), zeroMeters );
    EXPECT_EQ( VesselKinematicsMonitor::NorthingsError(), zeroMeters );
    EXPECT_EQ( VesselKinematicsMonitor::Eastings(), -expectedError );
    EXPECT_EQ( VesselKinematicsMonitor::EastingsError(), expectedError );

    // Now pitch backwards
    SetVRUDisplacement( noiseAngle, errorAngle, noiseAngle );
    VesselKinematicsMonitor::Update();
    EXPECT_EQ( VesselKinematicsMonitor::Status, ErrorOK );

    EXPECT_EQ( VesselKinematicsMonitor::Northings(), expectedError );
    EXPECT_EQ( VesselKinematicsMonitor::NorthingsError(), -expectedError );
    EXPECT_EQ( VesselKinematicsMonitor::Eastings(), zeroMeters );
    EXPECT_EQ( VesselKinematicsMonitor::EastingsError(), zeroMeters );


}
