/// Diagnostics interface for IMU Driver.
///

#pragma once
// Includes
#include "HJTypes/Types.h"
#include "HamRTime/ErrorNo.h"


// Defines

// Types

namespace HamJet::Drivers
{
class IMUDriverDiagnostics
{
public:

    IMUDriverDiagnostics()
    { }

    // Diagnostic Attributes

    /// The Acceleration X,Y,Z reported by the IMU device
    ///
    virtual Types::HJTypes::AccelerationBipolar AccelerationX() const
        { return Types::HJTypes::AccelerationBipolar::NotFitted; }

    virtual Types::HJTypes::AccelerationBipolar AccelerationY() const
        { return Types::HJTypes::AccelerationBipolar::NotFitted; }

    virtual Types::HJTypes::AccelerationBipolar AccelerationZ() const
        { return Types::HJTypes::AccelerationBipolar::NotFitted; }

    /// Rotational Velocities
    ///
    virtual Types::HJTypes::AngularVelocityBipolar RollVelocity() const
        { return Types::HJTypes::AngularVelocityBipolar::NotFitted; }

    virtual Types::HJTypes::AngularVelocityBipolar PitchVelocity() const
        { return Types::HJTypes::AngularVelocityBipolar::NotFitted; }

    virtual Types::HJTypes::AngularVelocityBipolar YawVelocity() const
        { return Types::HJTypes::AngularVelocityBipolar::NotFitted; }

    /// Rotational Angles
    ///
    virtual Types::HJTypes::AngleDegreesBipolar RollAngle() const
        { return Types::HJTypes::AngleDegreesBipolar::NotFitted; }

    virtual Types::HJTypes::AngleDegreesBipolar PitchAngle() const
        { return Types::HJTypes::AngleDegreesBipolar::NotFitted; }

    virtual Types::HJTypes::AngleDegreesBipolar YawAngle() const
        { return Types::HJTypes::AngleDegreesBipolar::NotFitted; }

    /// Driver Status
    ///
    virtual ErrorNo Status() const
        { return ErrorNo::ErrorUnknown; }

    virtual uint32_t UpdatesPerSecond() const
    { return 0; }

};

}
