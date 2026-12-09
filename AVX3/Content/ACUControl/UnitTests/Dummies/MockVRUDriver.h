/// A mock implementation of a VRUDriver for use in ACUControl Unit Tests.
///

#pragma once

#include "HJHAL/VRUDriver.h"
#include "HamRTime/Collections/List.h"
#include "HamRTime/Math/Math.h"

namespace HamJet {
namespace Drivers
{
class MockVRUDriver : public VRUDriver
{
public:
    /// VRUDriver mock implementation
    ///
    MockVRUDriver();

    bool HasData() const override { return true; }

    void UpdateAll() override { }

    void UpdateAngularDisplacement() override { }

    /// Get the angular displacement (Roll, Pitch, Yaw) measured by the VRU, using the North East Down (NED) convention.
    /// +Roll to Starboard, +Pitch to Bow Down, and Yaw being radians with 0 at North and Clockwise positive direction.
    bool ReadAngularDisplacement( EulerAngles& displacement ) override;

    /// Sets up the driver to transform the data from the IMU with the Orientation given.
    void SetOrientation( const HamJet::RTE::Math::Quaternion& orientation ) override;

    void UpdateAngularVelocity() override { }
    /// Get the angular velocity reported by the IMU (f'(Roll), f'(Pitch), f'(Yaw))
    /// Relative to the vessel axes, with +Roll being to Starboard, +Pitch being Bow Down, +Yaw being to Starboard
    /// Units are rad/s
    bool ReadAngularVelocity( EulerAngles& velocity ) override;

    void UpdateAcceleration() override { }
    /// Get the acceleration reported by the IMU (f"(X), f"(Y), f"(Z))
    /// Relative to the vessel axes, with +X (Surge) being Ahead, +Y (Sway) being Starboard, +Z (Heave) being Down.
    /// Units are m/s^2
    bool ReadAcceleration( VesselAxes& acceleration ) override;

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

    ErrorNo Status() const override;

    // Give unit tests unrestricted access to usually private member variables
    HamJet::RTE::Math::Quaternion _orientation;
    EulerAngles _displacement;
    EulerAngles _velocity;
    VesselAxes _acceleration;
};

}
}
// namespace HamJet::Drivers