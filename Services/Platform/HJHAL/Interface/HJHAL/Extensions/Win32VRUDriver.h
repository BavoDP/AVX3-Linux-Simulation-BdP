/// Win32 VRU Driver
/// Currently always returns flat and steady.
///

#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/VRUDriver.h"
#include "HJHAL/Extensions/Win32VRUDataHandler.h"

// Defines

// Types

namespace HamJet {
namespace Drivers
{
    class Win32VRUDriver : public VRUDriver
    {
    public:

        /// Construct and Initialise the Win32VRU driver.
        Win32VRUDriver( uint16_t port, Win32VRUDataHandler& dataHandler );

        /// @see IMUDriver::HasData
        ///
        bool HasData() const override { return true; }

        /// @see IMUDriver::SetOrientation
        /// Has no effect in this driver - we always report flat and steady
        ///
        void SetOrientation( const HamJet::RTE::Math::Quaternion& orientation ) override { };

        /// @see IMUDriver::UpdateAll
        /// Has no effect in this driver
        ///
        void UpdateAll() override {};

        /// @see VRUDriver::UpdateAngularDisplacement
        /// Has no effect in this driver
        ///
        void UpdateAngularDisplacement() override {};

        /// @see VRUDriver::ReadAngularDisplacement
        /// Always returns zero for Roll, Pitch and Yaw, and false for Singularity
        ///
        bool ReadAngularDisplacement( EulerAngles& displacement ) override;

        /// @see IMUDriver::UpdateAngularVelocity
        /// Has no effect in this driver
        ///
        void UpdateAngularVelocity() override {};

        /// @see VRUDriver::UpdateSoftwareVersion
        /// Has no true effect in this driver
        ///
        bool UpdateSoftwareVersion() override
        {
            _softwareVersion.Major = 6;
            _softwareVersion.Minor = 6;
            _softwareVersion.Revision = 6;
            _softwareVersion.BuildNumber = 4;
            _softwareVersion.SvnRevision = 2;

            return true;
        };

        /// @see IMUDriver::ReadAngularVelocity
        /// Always returns zero for Roll, Pitch and Yaw, and false for Singularity
        ///
        bool ReadAngularVelocity( EulerAngles& velocity ) override;

        /// @see IMUDriver::UpdateAcceleration
        /// Has no effect in this driver
        ///
        void UpdateAcceleration() override {};

        /// @see IMUDriver::ReadAcceleration
        /// Always returns 0 for X and Y and 9.81 for Z
        ///
        bool ReadAcceleration( VesselAxes& acceleration ) override;

        /// @see IMUDriverDiagnostics::Status
        ///
        ErrorNo Status() const override { return ErrorNo::ErrorOK; }


        /// Diagnostics override: The Acceleration X,Y,Z reported by the IMU device
        ///
        HamJet::Types::HJTypes::AccelerationBipolar AccelerationX() const override { return _accelerationX; }

        HamJet::Types::HJTypes::AccelerationBipolar AccelerationY() const override { return _accelerationY; }

        HamJet::Types::HJTypes::AccelerationBipolar AccelerationZ() const override { return _accelerationZ; }


        /// Diagnostics override: Rotational Velocities
        ///
        HamJet::Types::HJTypes::AngularVelocityBipolar RollVelocity() const override { return _velocityRoll; }

        HamJet::Types::HJTypes::AngularVelocityBipolar PitchVelocity() const override { return _velocityPitch; }

        HamJet::Types::HJTypes::AngularVelocityBipolar YawVelocity() const override { return _velocityYaw; }


        /// Diagnostics override: Rotational Angles
        ///
        HamJet::Types::HJTypes::AngleDegreesBipolar RollAngle() const override { return _orientationRoll; }

        HamJet::Types::HJTypes::AngleDegreesBipolar PitchAngle() const override { return _orientationPitch;  }

        HamJet::Types::HJTypes::AngleDegreesBipolar YawAngle() const override { return _orientationYaw; }


    private:
        uint16_t _port;
        Win32VRUDataHandler& _dataHandler;

        // Private members for Diagnostics access
        HamJet::Types::HJTypes::AngleDegreesBipolar _orientationRoll;
        HamJet::Types::HJTypes::AngleDegreesBipolar _orientationPitch;
        HamJet::Types::HJTypes::AngleDegreesBipolar _orientationYaw;

        HamJet::Types::HJTypes::AngularVelocityBipolar _velocityRoll;
        HamJet::Types::HJTypes::AngularVelocityBipolar _velocityPitch;
        HamJet::Types::HJTypes::AngularVelocityBipolar _velocityYaw;

        HamJet::Types::HJTypes::AccelerationBipolar _accelerationX;
        HamJet::Types::HJTypes::AccelerationBipolar _accelerationY;
        HamJet::Types::HJTypes::AccelerationBipolar _accelerationZ;
    };

}
}
// namespace HamJet::Drivers

