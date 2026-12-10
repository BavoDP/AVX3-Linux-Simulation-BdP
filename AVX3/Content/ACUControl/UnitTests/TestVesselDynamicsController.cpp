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

#include "HJDataUtilities/Convert.h"

#include "VesselDynamicsController.h"

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::Types::HJTypes;
using namespace MockGPSLocations;
using HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet;
using HamJet::Models::SystemModels::AVX3::SourceEvents;
using HamJet::Models::SystemModels::AVX3::GroupedAutoSource;
using HamJet::Protocols::AVX3Protocol::AdvancedControlSetupVelocityInputParameterPairs;

class TestVesselDynamicsController : public testing::Test
{
    void SetUp() override
    {
        MockGPSDriver::HDOP =  0;
        MockGPSDriver::SatelliteCount = 3;

        _maxThrust.SurgeAheadMax = ThrustTremendouslyHighLonger::FromConstant( 100 );
        _maxThrust.SurgeAsternMax = ThrustTremendouslyHighLonger::FromConstant( 100 );
        _maxThrust.SwayMax = ThrustTremendouslyHighLonger::FromConstant( 100 );
        _maxThrust.YawMax = TorqueTremendouslyHighLonger::FromConstant( 100 );

        // These numbers taken as approximating what vShip does.
        // Surge: 30 kts = 15.4333m/s
        // Sway: 2 kts = 1.02889m/s
        // Yaw: 8 seconds per rotation = 45 deg/s = 0.7854 rad/s
        _maxVelocity.SurgeAhead = Convert::FloatTo<Velocity>( 15.4333f );
        _maxVelocity.SurgeAstern = Convert::FloatTo<Velocity>( 15.4333f );
        _maxVelocity.Sway = Convert::FloatTo<Velocity>( 1.02889f );
        _maxVelocity.Yaw = Convert::FloatTo<Velocity>( 0.7854f );

        // This depends on the VesselKinematicsMonitor doing its job,
        // but we don't want to test it here so get rid of Pitch/Roll Compensation
        // by not calling HandleNewNodeRecordLoaded,
        // and set the position to something constant to start with
        VesselKinematicsMonitor::Init();
        VesselKinematicsMonitor::HandleNewParametersLoaded();
        VesselKinematicsMonitor::HandleMeasurementsUpdated();
        VesselKinematicsMonitor::HandleExternalKinematicsInterfaceChanged( &_mockGPS, &_mockVRU );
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
    ThreeAxisControlSet _mockMouseboat;
    AdvancedControlSetupVelocityInputParameterPairs _mockVelocityInput;
    VesselThrustAllocationEnvelope _maxThrust;
    MaximumVesselVelocity _maxVelocity;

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

    void SetMouseboatPosition( float surge, float sway, float yaw )
    {
        SourceEvents dummy;
        // We need to cheat to be able to manually update the Sources, but that's OK 'cos Unit Tests are allowed to cheat...
        auto* pautoSource = static_cast<GroupedAutoSource<SignalBipolar>*>(&_mockMouseboat.SurgeInput());
        pautoSource->Update( Convert::FloatTo<SignalBipolar>( surge ), 0, dummy );
        pautoSource = static_cast<GroupedAutoSource<SignalBipolar>*>(&_mockMouseboat.SwayInput());
        pautoSource->Update( Convert::FloatTo<SignalBipolar>( sway ), 0, dummy );
        pautoSource = static_cast<GroupedAutoSource<SignalBipolar>*>(&_mockMouseboat.YawInput());
        pautoSource->Update( Convert::FloatTo<SignalBipolar>( yaw ), 0, dummy );
    }

    void SetVelocityInputCommand( float surge, float sway, float yaw )
    {
        _mockVelocityInput.SurgeVelocity.SetValue( Convert::FloatTo<PercentageBipolar>( surge ) );
        _mockVelocityInput.SwayVelocity.SetValue( Convert::FloatTo<PercentageBipolar>( sway ) );
        _mockVelocityInput.YawVelocity.SetValue( Convert::FloatTo<PercentageBipolar>( yaw ) );
    }

    void SetupProcessorGains( VesselDynamicsController& controller )
    {
        // Set up the gains for P control only for ease of unit testing
        // With positionKp = 20.0f, a 1m position error will result in a 20N Thrust
        // As the max thrust is set up to be 100N, this means a 5m error will saturate
        float positionKp = 20.0f;
        // As the maximum surge velocity is ~15m/s, setting rateKp to ceiling( 100, 15),
        // a velocity error of ~15m/s will saturate
        float rateKp = 7.0f;
        controller.SetSurgeGains( positionKp, rateKp, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f );
        controller.SetSwayGains( positionKp, rateKp, 0.0f, 0.0f, 0.0f );
        controller.SetYawGains( positionKp, rateKp, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f );
        controller.SetAntiSwayGains( 1.0f );
    }
};

TEST_F( TestVesselDynamicsController, TestDeactivate )
{
    // Construct a controller
    // Expect the Thrusts to be Unknown
    // Step Zero Thrus Control
    // Expect the Thrusts to be 0
    // Deactivate the controller
    // Expect the Thrusts to be Unknown.
    VesselDynamicsController controller;

    EXPECT_EQ( PercentageBipolar::NotFitted, controller.SurgeThrust() );
    EXPECT_EQ( PercentageBipolar::NotFitted, controller.SwayThrust() );
    EXPECT_EQ( PercentageBipolar::NotFitted, controller.YawThrust() );

    controller.StepZeroThrustControl( _maxThrust );

    EXPECT_EQ( PercentageBipolar::FromConstant( 0 ), controller.SurgeThrust() );
    EXPECT_EQ( PercentageBipolar::FromConstant( 0 ), controller.SwayThrust() );
    EXPECT_EQ( PercentageBipolar::FromConstant( 0 ), controller.YawThrust() );

    controller.Deactivate();

    EXPECT_EQ( PercentageBipolar::NotFitted, controller.SurgeThrust() );
    EXPECT_EQ( PercentageBipolar::NotFitted, controller.SwayThrust() );
    EXPECT_EQ( PercentageBipolar::NotFitted, controller.YawThrust() );
}

TEST_F( TestVesselDynamicsController, TestVelocityControl )
{
    // Construct the required classes for Velocity Control
    // Setup the processor
    // Hold the vessel stationary
    // Set the mouseboat to the centre
    // Expect zero thrust
    // Set the mouseboat to 100% surge
    // Step Velocity Control
    // Expect 100% surge thrust, all else zero
    // Reset the controller to get rid of residuals from the surge thrust
    // Set the mouseboat to 100% sway
    // Step Velocity Control
    // Expect 100% sway thrust, all else zero
    // Reset the controller to get rid of residuals from the sway thrust
    // Set the mouseboat to 100% yaw
    // Step Velocity Control
    // Expect 100% yaw thrust, all else zero
    VesselVelocity vesselVelocity;
    ManoeuvringInput input;
    VesselDynamicsController controller;
    SetupProcessorGains( controller );

    SetGPSVelocity( 0.0f, 0.0f );
    vesselVelocity.Update();

    SetMouseboatPosition( 0.0f, 0.0f, 0.0f );
    input.Update( &_mockMouseboat );

    controller.StepVelocityControl( input, vesselVelocity, 1.0f, _maxThrust, _maxThrust, _maxVelocity );

    EXPECT_EQ( PercentageBipolar::FromConstant( 0 ), controller.SurgeThrust() );
    EXPECT_EQ( PercentageBipolar::FromConstant( 0 ), controller.SwayThrust() );
    EXPECT_EQ( PercentageBipolar::FromConstant( 0 ), controller.YawThrust() );

    SetMouseboatPosition( 100.0f, 0.0f, 0.0f );
    input.Update( &_mockMouseboat );

    controller.StepVelocityControl( input, vesselVelocity, 1.0f, _maxThrust, _maxThrust, _maxVelocity );

    EXPECT_EQ( PercentageBipolar::FromConstant( 100 ), controller.SurgeThrust() );
    EXPECT_EQ( PercentageBipolar::FromConstant( 0 ), controller.SwayThrust() );
    EXPECT_EQ( PercentageBipolar::FromConstant( 0 ), controller.YawThrust() );

    // Clear the controller values and try with another input
    controller.Deactivate();
    SetMouseboatPosition( 0.0f, 100.0f, 0.0f );
    input.Update( &_mockMouseboat );

    controller.StepVelocityControl( input, vesselVelocity, 1.0f, _maxThrust, _maxThrust, _maxVelocity );

    EXPECT_EQ( PercentageBipolar::FromConstant( 0 ), controller.SurgeThrust() );
    EXPECT_EQ( PercentageBipolar::FromConstant( 100 ), controller.SwayThrust() );
    EXPECT_EQ( PercentageBipolar::FromConstant( 0 ), controller.YawThrust() );
    // Clear the controller values and try with another input
    controller.Deactivate();
    SetMouseboatPosition( 0.0f, 0.0f, 100.0f );
    input.Update( &_mockMouseboat );

    controller.StepVelocityControl( input, vesselVelocity, 1.0f, _maxThrust, _maxThrust, _maxVelocity );

    EXPECT_EQ( PercentageBipolar::FromConstant( 0 ), controller.SurgeThrust() );
    EXPECT_EQ( PercentageBipolar::FromConstant( 0 ), controller.SwayThrust() );
    EXPECT_EQ( PercentageBipolar::FromConstant( 100 ), controller.YawThrust() );
}

TEST_F( TestVesselDynamicsController, TestVelocityHold )
{
    // Construct the required classes for Velocity Control
    // Setup the processor
    // Hold the vessel stationary
    // Set the mouseboat to the centre
    // Expect zero thrust
    // Set the mouseboat to 100% surge
    // Step Velocity Control
    // Expect 100% surge thrust, all else zero
    // Reset the controller to get rid of residuals from the surge thrust
    // Set the input to hold
    // Set the mouseboat to 100% sway
    // Step Velocity Control
    // Expect 100% surge thrust (not sway), all else zero
    // Reset the controller to get rid of residuals from the surge thrust
    // Set the input to not hold
    // Set the mouseboat to 100% yaw
    // Step Velocity Control
    // Expect 100% yaw thrust, all else zero
    VesselVelocity vesselVelocity;
    ManoeuvringInput input;
    VesselDynamicsController controller;
    SetupProcessorGains( controller );

    SetMouseboatPosition( 0.0f, 0.0f, 0.0f );
    input.Update( &_mockMouseboat );

    SetGPSVelocity( 0.0f, 0.0f );
    vesselVelocity.Update();

    controller.StepVelocityControl( input, vesselVelocity, 1.0f, _maxThrust, _maxThrust, _maxVelocity );

    EXPECT_EQ( 0 * PercentageBipolar::Scale, controller.SurgeThrust() );
    EXPECT_EQ( 0 * PercentageBipolar::Scale, controller.SwayThrust() );
    EXPECT_EQ( 0 * PercentageBipolar::Scale, controller.YawThrust() );

    SetMouseboatPosition( 100.0f, 0.0f, 0.0f );
    input.Update( &_mockMouseboat );

    controller.StepVelocityControl( input, vesselVelocity, 1.0f, _maxThrust, _maxThrust, _maxVelocity );

    EXPECT_EQ( 100 * PercentageBipolar::Scale, controller.SurgeThrust() );
    EXPECT_EQ( 0 * PercentageBipolar::Scale, controller.SwayThrust() );
    EXPECT_EQ( 0 * PercentageBipolar::Scale, controller.YawThrust() );

    // Clear the controller values and try with a held input: The thrusts should be the same
    // even though the current state of the mouseboat has changed.
    controller.Deactivate();
    input.SetHold( true );
    SetMouseboatPosition( 0.0f, 100.0f, 0.0f );
    input.Update( &_mockMouseboat );

    controller.StepVelocityControl( input, vesselVelocity, 1.0f, _maxThrust, _maxThrust, _maxVelocity );

    EXPECT_EQ( 100 * PercentageBipolar::Scale, controller.SurgeThrust() );
    EXPECT_EQ( 0 * PercentageBipolar::Scale, controller.SwayThrust() );
    EXPECT_EQ( 0 * PercentageBipolar::Scale, controller.YawThrust() );

    // Clear the controller values and try with another input, clearing the hold so the new
    // mouseboat state will be used.
    controller.Deactivate();
    SetMouseboatPosition( 0.0f, 0.0f, 100.0f );
    input.SetHold( false );
    input.Update( &_mockMouseboat );

    controller.StepVelocityControl( input, vesselVelocity, 1.0f, _maxThrust, _maxThrust, _maxVelocity );

    EXPECT_EQ( 0 * PercentageBipolar::Scale, controller.SurgeThrust() );
    EXPECT_EQ( 0 * PercentageBipolar::Scale, controller.SwayThrust() );
    EXPECT_EQ( 100 * PercentageBipolar::Scale, controller.YawThrust() );
}

TEST_F( TestVesselDynamicsController, TestInvalidVelocityControl )
{
    // Construct the required classes for Velocity Control
    // Setup the processor
    // Hold the vessel stationary
    // Set the mouseboat to the centre
    // Expect zero thrust
    // Set the mouseboat to 100% surge
    // Step Velocity Control
    // Expect 100% surge thrust, all else zero
    // Expire the Mouseboat Sources
    // Expect Unknown surge, sway and yaw thrust
    VesselVelocity vesselVelocity;
    ManoeuvringInput input;
    VesselDynamicsController controller;
    SetupProcessorGains( controller );

    SetGPSVelocity( 0.0f, 0.0f );
    vesselVelocity.Update();

    SetMouseboatPosition( 0.0f, 0.0f, 0.0f );
    input.Update( &_mockMouseboat );

    controller.StepVelocityControl( input, vesselVelocity, 1.0f, _maxThrust, _maxThrust, _maxVelocity );

    EXPECT_EQ( PercentageBipolar::FromConstant( 0 ), controller.SurgeThrust() );
    EXPECT_EQ( PercentageBipolar::FromConstant( 0 ), controller.SwayThrust() );
    EXPECT_EQ( PercentageBipolar::FromConstant( 0 ), controller.YawThrust() );

    SetMouseboatPosition( 100.0f, 0.0f, 0.0f );
    input.Update( &_mockMouseboat );

    controller.StepVelocityControl( input, vesselVelocity, 1.0f, _maxThrust, _maxThrust, _maxVelocity );

    EXPECT_EQ( PercentageBipolar::FromConstant( 100 ), controller.SurgeThrust() );
    EXPECT_EQ( PercentageBipolar::FromConstant( 0 ), controller.SwayThrust() );
    EXPECT_EQ( PercentageBipolar::FromConstant( 0 ), controller.YawThrust() );

    // Clear the controller values and make the Mouseboat invalid
    controller.Deactivate();
    SetMouseboatPosition( 1000.0f, 100.0f, 0.0f );
    input.Update( &_mockMouseboat );

    controller.StepVelocityControl( input, vesselVelocity, 1.0f, _maxThrust, _maxThrust, _maxVelocity );

    EXPECT_EQ( PercentageBipolar::NotFitted, controller.SurgeThrust() );
    EXPECT_EQ( PercentageBipolar::NotFitted, controller.SwayThrust() );
    EXPECT_EQ( PercentageBipolar::NotFitted, controller.YawThrust() );
}

TEST_F( TestVesselDynamicsController, TestMooringControl )
{
    // Construct the required classes for Mooring Control
    // Setup the processor
    // Capture a set point
    // Move the vessel position
    // Set the vessel velocity to zero
    // Step Mooring Control
    // Expect some values out of the controller
    VesselSetPoint vesselSetPoint;
    VesselVelocity vesselVelocity;
    VesselDynamicsController controller;
    SetupProcessorGains( controller );

    SetGPSPosition( RapakiBay );
    SetGPSHeading( 0.0f );
    vesselSetPoint.Capture( SetpointType::Mooring );

    SetGPSPosition( RapakiBay5mEast );
    vesselSetPoint.UpdateError();

    SetGPSVelocity( 0.0f, 0.0f );
    vesselVelocity.Update();

    controller.StepMooringControl( vesselSetPoint, vesselVelocity, 1.0f, _maxThrust, _maxThrust, _maxVelocity );

    // Moving ~5m East while facing north, in Mooring Mode, should result in
    // a moderate yaw thrust anticlockwise, and a strong surge thrust, and no sway thrust
    EXPECT_EQ( 100.0f * PercentageBipolar::Scale, controller.SurgeThrust() );
    EXPECT_EQ( 0.0f * PercentageBipolar::Scale, controller.SwayThrust() );
    EXPECT_EQ( -44.41f * PercentageBipolar::Scale, controller.YawThrust() );
}

TEST_F( TestVesselDynamicsController, TestPositionAndHeadingControl )
{
    // Construct the required classes for Position and Heading Control
    // Setup the processor
    // Capture a set point
    // Move the vessel position
    // Set the vessel velocity to zero
    // Step Position and Heading Control
    // Expect some slightly different values out of the controller
    VesselSetPoint vesselSetPoint;
    VesselVelocity vesselVelocity;
    VesselDynamicsController controller;
    SetupProcessorGains( controller );

    SetGPSPosition( RapakiBay );
    SetGPSHeading( 0.0f );
    vesselSetPoint.Capture( SetpointType::PositionAndHeading );

    SetGPSPosition( RapakiBay5mEast );
    vesselSetPoint.UpdateError();

    SetGPSVelocity( 0.0f, 0.0f );
    vesselVelocity.Update();

    controller.StepPositionAndHeadingControl( vesselSetPoint, vesselVelocity, 1.0f, _maxThrust, _maxThrust, _maxVelocity );

    // Moving 5m East while facing north when in Position and Heading mode should result in
    // a strong sway thrust and nothing else
    EXPECT_EQ( 0.0f * PercentageBipolar::Scale, controller.SurgeThrust() );
    EXPECT_EQ( -100.0f * PercentageBipolar::Scale, controller.SwayThrust() );
    EXPECT_EQ( 0.0f  * PercentageBipolar::Scale, controller.YawThrust() );
}

TEST_F( TestVesselDynamicsController, TestVelocityCommandControl )
{
    // Test steps are the same as TestVelocityControl
    // Except this test uses velocity command instead of manoeuvring input.
    VesselVelocity vesselVelocity;
    ManoeuvringInput input;
    VesselDynamicsController controller;
    SetupProcessorGains( controller );

    SetGPSVelocity( 0.0f, 0.0f );
    vesselVelocity.Update();

    SetVelocityInputCommand( 0.0f, 0.0f, 0.0f );
    input.Update( _mockVelocityInput );

    controller.StepVelocityControl( input, vesselVelocity, 1.0f, _maxThrust, _maxThrust, _maxVelocity );

    EXPECT_EQ( 0 * PercentageBipolar::Scale, controller.SurgeThrust() );
    EXPECT_EQ( 0 * PercentageBipolar::Scale, controller.SwayThrust() );
    EXPECT_EQ( 0 * PercentageBipolar::Scale, controller.YawThrust() );

    SetVelocityInputCommand( 100.0f, 0.0f, 0.0f );
    input.Update( _mockVelocityInput );

    controller.StepVelocityControl( input, vesselVelocity, 1.0f, _maxThrust, _maxThrust, _maxVelocity );

    EXPECT_EQ( 100 * PercentageBipolar::Scale, controller.SurgeThrust() );
    EXPECT_EQ( 0 * PercentageBipolar::Scale, controller.SwayThrust() );
    EXPECT_EQ( 0 * PercentageBipolar::Scale, controller.YawThrust() );

    // Clear the controller values and try with another input
    controller.Deactivate();
    SetVelocityInputCommand( 0.0f, 100.0f, 0.0f );
    input.Update( _mockVelocityInput );

    controller.StepVelocityControl( input, vesselVelocity, 1.0f, _maxThrust, _maxThrust, _maxVelocity );

    EXPECT_EQ( 0 * PercentageBipolar::Scale, controller.SurgeThrust() );
    EXPECT_EQ( 100 * PercentageBipolar::Scale, controller.SwayThrust() );
    EXPECT_EQ( 0 * PercentageBipolar::Scale, controller.YawThrust() );
    // Clear the controller values and try with another input
    controller.Deactivate();
    SetVelocityInputCommand( 0.0f, 0.0f, 100.0f );
    input.Update( _mockVelocityInput );

    controller.StepVelocityControl( input, vesselVelocity, 1.0f, _maxThrust, _maxThrust, _maxVelocity );

    EXPECT_EQ( 0 * PercentageBipolar::Scale, controller.SurgeThrust() );
    EXPECT_EQ( 0 * PercentageBipolar::Scale, controller.SwayThrust() );
    EXPECT_EQ( 100 * PercentageBipolar::Scale, controller.YawThrust() );
}

TEST_F( TestVesselDynamicsController, TestPositionCommandControl )
{
    // Set GPS location to RapakiBay5mEast, heading north
    // Receive a position command for a set point offset of 5m west, heading north (RapakiBay)
    // Expect strong thrust to west / port and nothing else.
    VesselSetPoint vesselSetPoint;
    VesselVelocity vesselVelocity;
    VesselDynamicsController controller;
    SetupProcessorGains( controller );

    SetGPSPosition( RapakiBay5mEast );
    SetGPSHeading( 0.0f );

    // Received a position command to RapakiBay (5m west of the current location)
    vesselSetPoint.Capture( SetpointType::PositionAndHeading );
    double surgeOffset = 0;
    double swayOffset = -5;
    float headingOffset = 0;

    vesselSetPoint.Move( surgeOffset, swayOffset, headingOffset );

    vesselSetPoint.UpdateError();

    SetGPSVelocity( 0.0f, 0.0f );
    vesselVelocity.Update();

    controller.StepPositionAndHeadingControl( vesselSetPoint, vesselVelocity, 1.0f, _maxThrust, _maxThrust, _maxVelocity );

    EXPECT_EQ( 0.0f * PercentageBipolar::Scale, controller.SurgeThrust() );
    EXPECT_EQ( -100.0f * PercentageBipolar::Scale, controller.SwayThrust() );
    EXPECT_EQ( 0.0f  * PercentageBipolar::Scale, controller.YawThrust() );
}

TEST_F( TestVesselDynamicsController, TestThrustControl )
{
    VesselDynamicsController controller;
    CommandedThrust command;

    command.SurgeThrust = Convert::FloatTo<PercentageBipolar>( 100.0f );
    command.SwayThrust = Convert::FloatTo<PercentageBipolar>( 30.0f );
    command.YawThrust = Convert::FloatTo<PercentageBipolar>( 7.5f );

    controller.StepThrustControl( command, _maxThrust, _maxThrust );

    EXPECT_EQ( command.SurgeThrust, controller.SurgeThrust() );
    EXPECT_EQ( command.SwayThrust, controller.SwayThrust() );
    EXPECT_EQ( command.YawThrust, controller.YawThrust() );
}

TEST_F( TestVesselDynamicsController, TestInvalidCommandedThrust )
{
    VesselDynamicsController controller;
    CommandedThrust command;

    // Invalid surge
    command.SurgeThrust = PercentageBipolar::Error;
    command.SwayThrust = Convert::FloatTo<PercentageBipolar>( 10.0f );
    command.YawThrust = Convert::FloatTo<PercentageBipolar>( 7.0f );

    controller.StepThrustControl( command, _maxThrust, _maxThrust );

    EXPECT_EQ( PercentageBipolar::NotFitted, controller.SurgeThrust() );
    EXPECT_EQ( PercentageBipolar::NotFitted, controller.SwayThrust() );
    EXPECT_EQ( PercentageBipolar::NotFitted, controller.YawThrust() );

    // Invalid sway
    command.SurgeThrust = Convert::FloatTo<PercentageBipolar>( 100.0f );
    command.SwayThrust = PercentageBipolar::Error;
    command.YawThrust = Convert::FloatTo<PercentageBipolar>( 7.0f );

    controller.StepThrustControl( command, _maxThrust, _maxThrust );

    EXPECT_EQ( PercentageBipolar::NotFitted, controller.SurgeThrust() );
    EXPECT_EQ( PercentageBipolar::NotFitted, controller.SwayThrust() );
    EXPECT_EQ( PercentageBipolar::NotFitted, controller.YawThrust() );

    // Invalid yaw
    command.SurgeThrust = Convert::FloatTo<PercentageBipolar>( 100.0f );
    command.SwayThrust = Convert::FloatTo<PercentageBipolar>( 10.0f );
    command.YawThrust = PercentageBipolar::Error;

    controller.StepThrustControl( command, _maxThrust, _maxThrust );

    EXPECT_EQ( PercentageBipolar::NotFitted, controller.SurgeThrust() );
    EXPECT_EQ( PercentageBipolar::NotFitted, controller.SwayThrust() );
    EXPECT_EQ( PercentageBipolar::NotFitted, controller.YawThrust() );
}

TEST_F( TestVesselDynamicsController, TestOutOfRangeCommandedThrust )
{
    VesselDynamicsController controller;
    CommandedThrust command;

    // Out of range surge
    command.SurgeThrust = PercentageBipolar::NotFitted;
    command.SwayThrust = Convert::FloatTo<PercentageBipolar>( 10.0f );
    command.YawThrust = Convert::FloatTo<PercentageBipolar>( 7.0f );

    controller.StepThrustControl( command, _maxThrust, _maxThrust );

    EXPECT_EQ( PercentageBipolar::NotFitted, controller.SurgeThrust() );
    EXPECT_EQ( PercentageBipolar::NotFitted, controller.SwayThrust() );
    EXPECT_EQ( PercentageBipolar::NotFitted, controller.YawThrust() );

    // Out of range sway
    command.SurgeThrust = Convert::FloatTo<PercentageBipolar>( 100.0f );
    command.SwayThrust = PercentageBipolar::NotFitted;
    command.YawThrust = Convert::FloatTo<PercentageBipolar>( 7.0f );

    controller.StepThrustControl( command, _maxThrust, _maxThrust );

    EXPECT_EQ( PercentageBipolar::NotFitted, controller.SurgeThrust() );
    EXPECT_EQ( PercentageBipolar::NotFitted, controller.SwayThrust() );
    EXPECT_EQ( PercentageBipolar::NotFitted, controller.YawThrust() );

    // Out of range yaw
    command.SurgeThrust = Convert::FloatTo<PercentageBipolar>( 100.0f );
    command.SwayThrust = Convert::FloatTo<PercentageBipolar>( 10.0f );
    command.YawThrust = PercentageBipolar::NotFitted;

    controller.StepThrustControl( command, _maxThrust, _maxThrust );

    EXPECT_EQ( PercentageBipolar::NotFitted, controller.SurgeThrust() );
    EXPECT_EQ( PercentageBipolar::NotFitted, controller.SwayThrust() );
    EXPECT_EQ( PercentageBipolar::NotFitted, controller.YawThrust() );
}

TEST_F( TestVesselDynamicsController, TestThrustAndYawVelocityControl )
{
    VesselVelocity vesselVelocity;
    VesselDynamicsController controller;
    SetupProcessorGains( controller );

    CommandedThrustAndYawVelocity command;
    command.SurgeThrust = Convert::FloatTo<PercentageBipolar>( 100.0f );
    command.SwayThrust = Convert::FloatTo<PercentageBipolar>( 30.0f );
    command.YawVelocity = Convert::FloatTo<AngularVelocityBipolar>( 0.0f );

    SetGPSVelocity( 0.0f, 0.0f );
    SetVRUAngularVelocity( 0.0f, 0.0f, 0.0f );
    SetGPSRateOfTurn( 0.0f );
    vesselVelocity.Update();

    controller.StepThrustAndYawVelocityControl( command, vesselVelocity, 1.0f, _maxThrust, _maxThrust, _maxVelocity );

    EXPECT_EQ( command.SurgeThrust, controller.SurgeThrust() );
    EXPECT_EQ( command.SwayThrust, controller.SwayThrust() );
    EXPECT_EQ( Convert::FloatTo<PercentageBipolar>( 0.0f ), controller.YawThrust() );

    // Start to deviate...
    SetGPSVelocity( 1.0f, 3.0f );
    SetGPSRateOfTurn( 2.0f * (float)MATH_PI );
    vesselVelocity.Update();

    controller.StepThrustAndYawVelocityControl( command, vesselVelocity, 1.0f, _maxThrust, _maxThrust, _maxVelocity );

    EXPECT_EQ( command.SurgeThrust, controller.SurgeThrust() );
    EXPECT_EQ( command.SwayThrust, controller.SwayThrust() );
    EXPECT_EQ( Convert::FloatTo<PercentageBipolar>( -43.98f ), controller.YawThrust() );

    // Spin the other way
    SetGPSVelocity( 1.0f, 3.0f );
    SetGPSRateOfTurn( -2.0f * (float)MATH_PI );
    vesselVelocity.Update();

    controller.StepThrustAndYawVelocityControl( command, vesselVelocity, 1.0f, _maxThrust, _maxThrust, _maxVelocity );

    EXPECT_EQ( command.SurgeThrust, controller.SurgeThrust() );
    EXPECT_EQ( command.SwayThrust, controller.SwayThrust() );
    EXPECT_EQ( Convert::FloatTo<PercentageBipolar>( 43.98f ), controller.YawThrust() );

    // Slow down the spin
    SetGPSVelocity( 1.0f, 3.0f );
    SetGPSRateOfTurn( -0.5f * (float)MATH_PI );
    vesselVelocity.Update();

    controller.StepThrustAndYawVelocityControl( command, vesselVelocity, 1.0f, _maxThrust, _maxThrust, _maxVelocity );

    EXPECT_EQ( command.SurgeThrust, controller.SurgeThrust() );
    EXPECT_EQ( command.SwayThrust, controller.SwayThrust() );
    EXPECT_EQ( Convert::FloatTo<PercentageBipolar>( 10.995f ), controller.YawThrust() );
}

TEST_F( TestVesselDynamicsController, TestInvalidCommandedThrustAndYawVelocity )
{
    VesselVelocity vesselVelocity;
    VesselDynamicsController controller;
    SetupProcessorGains( controller );

    CommandedThrustAndYawVelocity command;

    // Invalid surge
    command.SurgeThrust = PercentageBipolar::Error;
    command.SwayThrust = Convert::FloatTo<PercentageBipolar>( 30.0f );
    command.YawVelocity = Convert::FloatTo<AngularVelocityBipolar>( 0.0f );

    SetGPSVelocity( 0.0f, 0.0f );
    SetVRUAngularVelocity( 0.0f, 0.0f, 0.0f );
    SetGPSRateOfTurn( 0.0f );
    vesselVelocity.Update();

    controller.StepThrustAndYawVelocityControl( command, vesselVelocity, 1.0f, _maxThrust, _maxThrust, _maxVelocity );

    EXPECT_EQ( PercentageBipolar::NotFitted, controller.SurgeThrust() );
    EXPECT_EQ( PercentageBipolar::NotFitted, controller.SwayThrust() );
    EXPECT_EQ( PercentageBipolar::NotFitted, controller.YawThrust() );

    // Invalid Sway
    command.SurgeThrust = Convert::FloatTo<PercentageBipolar>( 100.0f );
    command.SwayThrust = PercentageBipolar::Error;
    command.YawVelocity = Convert::FloatTo<AngularVelocityBipolar>( 0.0f );

    SetGPSVelocity( 0.0f, 0.0f );
    SetVRUAngularVelocity( 0.0f, 0.0f, 0.0f );
    SetGPSRateOfTurn( 0.0f );
    vesselVelocity.Update();

    controller.StepThrustAndYawVelocityControl( command, vesselVelocity, 1.0f, _maxThrust, _maxThrust, _maxVelocity );

    EXPECT_EQ( PercentageBipolar::NotFitted, controller.SurgeThrust() );
    EXPECT_EQ( PercentageBipolar::NotFitted, controller.SwayThrust() );
    EXPECT_EQ( PercentageBipolar::NotFitted, controller.YawThrust() );

    // Invalid Yaw
    command.SurgeThrust = Convert::FloatTo<PercentageBipolar>( 100.0f );
    command.SwayThrust = Convert::FloatTo<PercentageBipolar>( 30.0f );
    command.YawVelocity = AngularVelocityBipolar::Error;

    SetGPSVelocity( 0.0f, 0.0f );
    SetVRUAngularVelocity( 0.0f, 0.0f, 0.0f );
    SetGPSRateOfTurn( 0.0f );
    vesselVelocity.Update();

    controller.StepThrustAndYawVelocityControl( command, vesselVelocity, 1.0f, _maxThrust, _maxThrust, _maxVelocity );

    EXPECT_EQ( PercentageBipolar::NotFitted, controller.SurgeThrust() );
    EXPECT_EQ( PercentageBipolar::NotFitted, controller.SwayThrust() );
    EXPECT_EQ( PercentageBipolar::NotFitted, controller.YawThrust() );
}

TEST_F( TestVesselDynamicsController, TestOutOfRangeCommandedThrustAndYawVelocity )
{
    VesselVelocity vesselVelocity;
    VesselDynamicsController controller;
    SetupProcessorGains( controller );

    CommandedThrustAndYawVelocity command;

    // Out of range surge
    command.SurgeThrust = PercentageBipolar::NotFitted;
    command.SwayThrust = Convert::FloatTo<PercentageBipolar>( 30.0f );
    command.YawVelocity = Convert::FloatTo<AngularVelocityBipolar>( 0.0f );

    SetGPSVelocity( 0.0f, 0.0f );
    SetVRUAngularVelocity( 0.0f, 0.0f, 0.0f );
    SetGPSRateOfTurn( 0.0f );
    vesselVelocity.Update();

    controller.StepThrustAndYawVelocityControl( command, vesselVelocity, 1.0f, _maxThrust, _maxThrust, _maxVelocity );

    EXPECT_EQ( PercentageBipolar::NotFitted, controller.SurgeThrust() );
    EXPECT_EQ( PercentageBipolar::NotFitted, controller.SwayThrust() );
    EXPECT_EQ( PercentageBipolar::NotFitted, controller.YawThrust() );

    // Out of range Sway
    command.SurgeThrust = Convert::FloatTo<PercentageBipolar>( 100.0f );
    command.SwayThrust = PercentageBipolar::NotFitted;
    command.YawVelocity = Convert::FloatTo<AngularVelocityBipolar>( 0.0f );

    SetGPSVelocity( 0.0f, 0.0f );
    SetVRUAngularVelocity( 0.0f, 0.0f, 0.0f );
    SetGPSRateOfTurn( 0.0f );
    vesselVelocity.Update();

    controller.StepThrustAndYawVelocityControl( command, vesselVelocity, 1.0f, _maxThrust, _maxThrust, _maxVelocity );

    EXPECT_EQ( PercentageBipolar::NotFitted, controller.SurgeThrust() );
    EXPECT_EQ( PercentageBipolar::NotFitted, controller.SwayThrust() );
    EXPECT_EQ( PercentageBipolar::NotFitted, controller.YawThrust() );

    // Out of range Yaw
    command.SurgeThrust = Convert::FloatTo<PercentageBipolar>( 100.0f );
    command.SwayThrust = Convert::FloatTo<PercentageBipolar>( 30.0f );
    command.YawVelocity = AngularVelocityBipolar::NotFitted;

    SetGPSVelocity( 0.0f, 0.0f );
    SetVRUAngularVelocity( 0.0f, 0.0f, 0.0f );
    SetGPSRateOfTurn( 0.0f );
    vesselVelocity.Update();

    controller.StepThrustAndYawVelocityControl( command, vesselVelocity, 1.0f, _maxThrust, _maxThrust, _maxVelocity );

    EXPECT_EQ( PercentageBipolar::NotFitted, controller.SurgeThrust() );
    EXPECT_EQ( PercentageBipolar::NotFitted, controller.SwayThrust() );
    EXPECT_EQ( PercentageBipolar::NotFitted, controller.YawThrust() );
}
