/// Win32 VRU Driver
/// Currently always returns flat and steady.
///

// Includes
#include "HJHAL/Extensions/Win32VRUDriver.h"
#include "IPCProtocol/Protocol.h"
#include "HJDataUtilities/Convert.h"
#include "HJTypes/Types.h"
#include "HamRTime/Math/Math.h"

using namespace HamJet::RTE::Math;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::Protocols::IPCProtocol;
using namespace HamJet::Types::HJTypes;


// Local Functions

Win32VRUDriver::Win32VRUDriver( uint16_t port, Win32VRUDataHandler& dataHandler ) :
    VRUDriver(),
    _port( port ),
    _dataHandler( dataHandler )
{
    _orientationRoll = AngleRadiansBipolar::NotFitted;
    _orientationPitch = AngleRadiansBipolar::NotFitted;
    _orientationYaw = AngleRadiansBipolar::NotFitted;

    _velocityRoll = AngularVelocityBipolar::NotFitted;
    _velocityPitch = AngularVelocityBipolar::NotFitted;
    _velocityYaw = AngularVelocityBipolar::NotFitted;

    _accelerationX = AccelerationBipolar::NotFitted;
    _accelerationY = AccelerationBipolar::NotFitted;
    _accelerationZ = AccelerationBipolar::NotFitted;
}

bool Win32VRUDriver::ReadAngularDisplacement( EulerAngles& displacement )
{
    bool read = false;
    AngleRadiansBipolar orientationRoll;
    AngleRadiansBipolar orientationPitch;
    AngleRadiansBipolar orientationYaw;
    if ( _dataHandler.AngularOrientation( _port, orientationRoll, orientationPitch, orientationYaw ) )
    {
        displacement.Roll = Convert::ToFloat( orientationRoll );
        displacement.Pitch = Convert::ToFloat( orientationPitch );
        displacement.Yaw = Convert::ToFloat( orientationYaw );
        displacement.Singularity = false;

        _orientationRoll = Convert::FloatTo<AngleDegreesBipolar>( RadiansToDegrees( displacement.Roll ) );
        _orientationPitch = Convert::FloatTo<AngleDegreesBipolar>( RadiansToDegrees( displacement.Pitch ) );
        _orientationYaw = Convert::FloatTo<AngleDegreesBipolar>( RadiansToDegrees( displacement.Yaw ) );
        read = true;
    }
    return read;
}

bool Win32VRUDriver::ReadAngularVelocity( EulerAngles& velocity )
{
    bool read = false;
    AngularVelocityBipolar velocityRoll;
    AngularVelocityBipolar velocityPitch;
    AngularVelocityBipolar velocityYaw;
    if ( _dataHandler.AngularVelocity( _port, velocityRoll, velocityPitch, velocityYaw ) )
    {
        _velocityRoll = velocityRoll;
        _velocityPitch = velocityPitch;
        _velocityYaw = velocityYaw;

        velocity.Roll = Convert::ToFloat( velocityRoll );
        velocity.Pitch = Convert::ToFloat( velocityPitch );
        velocity.Yaw = Convert::ToFloat( velocityYaw );
        velocity.Singularity = false;
        read = true;
    }
    return read;
}

bool Win32VRUDriver::ReadAcceleration( VesselAxes& acceleration )
{
    bool read = false;
    AccelerationBipolar accelerationX;
    AccelerationBipolar accelerationY;
    AccelerationBipolar accelerationZ;
    if ( _dataHandler.Acceleration( _port, accelerationX, accelerationY, accelerationZ ) )
    {
        _accelerationX = accelerationX;
        _accelerationY = accelerationY;
        _accelerationZ = accelerationZ;

        acceleration.X = Convert::ToFloat( accelerationX );
        acceleration.Y = Convert::ToFloat( accelerationY );
        acceleration.Z = Convert::ToFloat( accelerationZ );
        read = true;
    }
    return read;
}

