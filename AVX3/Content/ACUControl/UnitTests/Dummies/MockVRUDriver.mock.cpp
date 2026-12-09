/// A mock implementation of a VRUDriver for use in ACUControl Unit Tests.
///
/// @file   MockVRUDriver.cpp
/// @date   13/02/2018
///

#include "MockVRUDriver.h"

#include <cmath>


using namespace HamJet::Drivers;

// VRUDriver mock implementation
MockVRUDriver::MockVRUDriver() :
    VRUDriver()
{
    _orientation.Qw = NAN;
    _orientation.Qx = NAN;
    _orientation.Qy = NAN;
    _orientation.Qz = NAN;

    _displacement.Roll = NAN;
    _displacement.Pitch = NAN;
    _displacement.Yaw = NAN;
    _displacement.Singularity = false;
    _velocity.Roll = NAN;
    _velocity.Pitch = NAN;
    _velocity.Yaw = NAN;
    _velocity.Singularity = false;
    _acceleration.X = NAN;
    _acceleration.Y = NAN;
    _acceleration.Z = NAN;
}

bool MockVRUDriver::ReadAngularDisplacement( EulerAngles& displacement )
{
    if ( isnan( _displacement.Roll )
        || isnan( _displacement.Pitch )
        || isnan( _displacement.Yaw ) )
    {
        return false;
    }
    displacement = _displacement;
    return true;
}

void MockVRUDriver::SetOrientation( const HamJet::RTE::Math::Quaternion& orientation )
{
    _orientation = orientation;
}

bool MockVRUDriver::ReadAngularVelocity( EulerAngles& velocity )
{
    if ( isnan( _velocity.Roll )
        || isnan( _velocity.Pitch )
        || isnan( _velocity.Yaw ) )
    {
        return false;
    }
    velocity = _velocity;
    return true;
}

bool MockVRUDriver::ReadAcceleration( VesselAxes& acceleration )
{
    if ( isnan( _acceleration.X )
        || isnan( _acceleration.Y )
        || isnan( _acceleration.Z ) )
    {
        return false;
    }
    acceleration = _acceleration;
    return true;
}

ErrorNo MockVRUDriver::Status() const
{
    if ( isnan( _displacement.Roll ) ||
         isnan( _displacement.Pitch ) ||
         isnan( _displacement.Yaw ) || 
         isnan( _velocity.Roll ) ||
         isnan( _velocity.Pitch ) ||
         isnan( _velocity.Yaw ) || 
         isnan( _acceleration.X ) ||
         isnan( _acceleration.Y ) ||
         isnan( _acceleration.Z ) )
    {
        return ErrorNo::ErrorInvalidDevice;
    }
    else
    {
        return ErrorNo::ErrorOK;
    }
}
