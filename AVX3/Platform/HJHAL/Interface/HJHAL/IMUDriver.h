/// Base class definition for an Inertial Measurement Unit (IMU) Driver.
///
/// @file   IMUDriver.h
/// @date   03/08/2017
///

#ifndef __IMUDRIVER_H__
#define __IMUDRIVER_H__

// Includes
#include "HamRTime/Math/Math.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Math/Math.h"
#include "IMUDriverDiagnostics.h"

// Defines

// Types

namespace HamJet {
namespace Drivers
{
    /// Generic IMU driver interface. The actual implementation is made
    /// available elsewhere.
    ///
    class IMUDriver : public IMUDriverDiagnostics
    {
    public:
        /// The three Euler Rotational Axes
        /// The singularity flag will be set true when a singularity is detected (Gimbal Lock)
        /// PENDING: This could be pushed down somewhere more generic
        ///
        struct EulerAngles
        {
        public:
            float Roll;
            float Pitch;
            float Yaw;
            bool Singularity;
        };

        static bool IsValid( EulerAngles MyEulerAngles ) { return HamJet::RTE::Math::IsFinite( MyEulerAngles.Roll ) &&
                                                                  HamJet::RTE::Math::IsFinite( MyEulerAngles.Pitch ) &&
                                                                  HamJet::RTE::Math::IsFinite( MyEulerAngles.Yaw ); }

        /// The three Translational Axes of a Vessel.
        /// PENDING: This could be pushed down somewhere more generic
        ///
        struct VesselAxes
        {
        public:
            float X; // Surge
            float Y; // Sway
            float Z; // Heave
        };

        static bool IsValid( VesselAxes MyVesselAxes ) { return HamJet::RTE::Math::IsFinite( MyVesselAxes.X ) &&
                                                                HamJet::RTE::Math::IsFinite( MyVesselAxes.Y ) &&
                                                                HamJet::RTE::Math::IsFinite( MyVesselAxes.Z ); }

        /// Specify the orientation of the IMU with respect to the Vessel.
        /// This sets up the driver to provide measurements relative to the vessel axes.
        /// May be supported by the device or the driver.
        ///
        /// @param orientation     Quaternion to rotate the vessel axes to the IMU sensor's
        ///                        native body axes.
        ///
        virtual void SetOrientation( const HamJet::RTE::Math::Quaternion& orientation ) = 0;

        /// Check whether the driver has data available.
        /// This is not a guarantee that the Data is valid.
        /// It is not required to check this before accessing data.
        ///
        virtual bool HasData() const = 0;

        /// Send a request to the IMU to report the latest data.
        ///
        virtual void UpdateAll() = 0;

        /// Send a request to the IMU to report the latest angular velocity data.
        ///
        virtual void UpdateAngularVelocity() = 0;

        /// Get the angular velocity reported by the IMU (f'(Roll), f'(Pitch), f'(Yaw))
        /// Relative to the vessel axes, with +Roll being to Starboard, +Pitch being Bow Down, +Yaw being to Starboard
        /// Units are rad/s
        /// Returns true if the angular velocity was set correctly, false otherwise.
        /// If it returns false, the velocity will not be modified.
        ///
        /// PENDING: Check sign conventions we want to use
        ///
        virtual bool ReadAngularVelocity( EulerAngles& velocity ) = 0;

        /// Send a request to the IMU to report the latest acceleration data.
        ///
        virtual void UpdateAcceleration() = 0;

        /// Get the acceleration reported by the IMU (f"(X), f"(Y), f"(Z))
        /// Relative to the vessel axes, with +X (Surge) being Ahead, +Y (Sway) being Starboard, +Z (Heave) being Down.
        /// Units are m/s^2
        /// Returns true if the acceleration was set correctly, false otherwise.
        /// If it returns false, the acceleration will not be modified.
        ///
        virtual bool ReadAcceleration( VesselAxes& acceleration ) = 0;

        /// PENDING: Magnetometer readings (VesselAxes, Gauss) could be added to this interface
        /// PENDING: Quaternion readings of the Angular Velocity could also be added
    };

}   // namespace Drivers
}   // namespace HamJet


#endif // __IMUDRIVER_H__