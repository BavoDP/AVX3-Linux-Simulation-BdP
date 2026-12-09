/// Vessel Kinematics Monitor
///
/// Kinematics is a branch of classical mechanics that describes the motion of points, bodies (objects),
/// and systems of bodies (groups of objects) without considering the mass of each or the forces that
/// caused the motion - that would be Dynamics.
///
/// Vessels have a total of six degrees of freedom of motion, three linear and three rotational, over three axes.
///
/// The axes are defined as:
///  * X-Axis (Surge) runs from stern-to-bow (or aft-to-forward)
///  * Y-Axis (Sway) runs from port-to-starboard (or side-to-side)
///  * Z-Axis (Heave) runs up-to-down
/// All three axes run though the vessels origin and X and Y axes run parallel to the waterline while the Z-Axis
/// runs perpendicular.
///
/// Rotational motion consists of:
///  * Roll (port/starboard up/down or rotation about the X-Axis)
///  * Pitch (bow/stern up/down or rotation about the Y-Axis)
///  * Yaw (bow/stern left/right or rotation about the Z-Axis)
///
/// Vessel Kinematics Monitor provides an interface to a number of vessel positions and motions
/// over a number of axes and time domains.
/// It provides filtering and compensation via sensor fusion for improved accuracy.
///

#pragma once

// Includes
#include "HJHAL/HAL.h"
#include "HJTypes/Types.h"
#include "AVX3Types/Types.h"

#include "HamRTime/Utilities/FirstOrderFilter.h"
#include "HamRTime/Utilities/DelayLine.h"
#include "HamRTime/Utilities/WrapFilter.h"
#include "HamRTime/Utilities/JumpFilter.h"

#include "ACUControlParameters.h"

// Types

namespace AVX3
{
    class VesselKinematicsMonitor
    {
    public:

        /// IMPORTANT: Keep aligned with Update() periodic
        static constexpr float ControlTimeStep = ( 100.0f / 1000.0f );

        static void Init();

        /// Trigger the VRU updates
        ///
        /// Important, this should match the sample rate expected by the VRU filters (100Hz)
        /// @attribute Handler(CommandTick, 10)
        ///
        static void UpdateVRU();

        /// Update the Vessel Kinematics from the VRU and the GPS.
        ///
        /// IMPORTANT: Keep the periodic time aligned with ControlTimeStep
        /// @attribute Handler(CommandTick, 100)
        ///
        static void Update();

        /// Updates the pre-calculated values for the local Eastings-Northings tangent plane.
        /// This should only be called while no SetPoints are active as this can cause jumps and
        /// distortions.
        ///
        static bool UpdateEastingsNorthingsPlane();

        /// Invalidate the values for the local Eastings-Northings tangent plane.
        /// Until UpdateEastingsNorthingsPlane is called again, all Eastings and Northings (raw and diagnostic)
        /// will return 0
        ///
        static void InvalidateEastingsNorthingsPlane();

        // World Axes Positions
        static HamJet::Types::HJTypes::AngleDegreesBipolarLong Latitude();
        static HamJet::Types::HJTypes::AngleDegreesBipolarLong Longitude();

        // Orientations
        static float RawRoll();
        static float RawPitch();
        static float RawHeading();
        static float RawContiguousHeading();

        // The raw Rotational Velocities in radians per second
        static HamJet::Types::HJTypes::AngularVelocityBipolar RollVelocity();
        static HamJet::Types::HJTypes::AngularVelocityBipolar PitchVelocity();
        static float RawYawVelocity();

        // The raw Body-Frame Velocities in metres per second
        static float RawSurgeVelocity();
        static float RawSwayVelocity();
        static float RawHeaveVelocity();

        // The raw Eastings and Northings in metres from the Prime Meridian and the Equator, respectively.
        // Must be doubles to provide enough precision globally.
        // These are not the same as UTM as this is not broken up into zones.
        static double RawNorthings();
        static double RawEastings();

        // The raw accelerations
        static HamJet::Types::HJTypes::AccelerationBipolar SurgeAcceleration();
        static HamJet::Types::HJTypes::AccelerationBipolar SwayAcceleration();
        static HamJet::Types::HJTypes::AccelerationBipolar HeaveAcceleration();

        // Eastings-Northings Axes displacement from the Equator/Prime Meridian.
        static HamJet::Types::HJTypes::DistanceSuperHighBipolarLong Northings();
        static HamJet::Types::HJTypes::DistanceSuperHighBipolarLong Eastings();

        // World Axes Linear Velocities
        static HamJet::Types::HJTypes::VelocityBipolar NorthVelocity();
        static HamJet::Types::HJTypes::VelocityBipolar EastVelocity();

        // Rotational Velocities
        static HamJet::Types::HJTypes::AngularVelocityCoarse NetVRURotationalVelocity();

        // Body-Frame Linear Velocities
        static HamJet::Types::HJTypes::VelocityBipolar SurgeVelocity();
        static HamJet::Types::HJTypes::VelocityBipolar SwayVelocity();
        static HamJet::Types::HJTypes::VelocityBipolar HeaveVelocity();

        // Pitch and Roll Compensation
        static HamJet::Types::HJTypes::DistanceSuperHighBipolarLong NorthingsError();
        static HamJet::Types::HJTypes::DistanceSuperHighBipolarLong EastingsError();
        static HamJet::Types::HJTypes::VelocityBipolar SurgeVelocityError();
        static HamJet::Types::HJTypes::VelocityBipolar SwayVelocityError();
        static HamJet::Types::HJTypes::VelocityBipolar HeaveVelocityError();

        // GPS Antenna Offset
        static HamJet::Types::HJTypes::LengthBipolar AntennaOffsetX();
        static HamJet::Types::HJTypes::LengthBipolar AntennaOffsetY();
        static HamJet::Types::HJTypes::LengthBipolar AntennaOffsetZ();

        // Status Interface

        static ErrorNo Status;
        static bool NorthingsJumped() { return _northingsJumpFilter.Limiting(); }
        static bool EastingsJumped() { return _eastingsJumpFilter.Limiting(); }
        static bool YawJumped() { return _yawJumpFilter.Limiting(); }
        static float RollBias() { return _rollBiasFilter.Get(); }
        static float PitchBias() { return _pitchBiasFilter.Get(); }

        static bool GetVelocityFeedback( HamJet::Types::AVX3Types::FrameReference reference,
                                         HamJet::Types::HJTypes::VelocityBipolar& surge,
                                         HamJet::Types::HJTypes::VelocityBipolar& sway );


        /// Re-initialise all internal variables from the current Parameters
        ///
        /// @attribute Handler(NewParametersLoaded, Function)
        ///
        static void HandleNewParametersLoaded();

        /// @attribute Handler(MeasurementsUpdated, Function)
        ///
        static void HandleMeasurementsUpdated();

        /// Connect to a GPS Driver Port and VRU Driver Port
        ///
        /// @attribute Handler(ExternalKinematicsInterfaceChanged, Function)
        ///
        static void HandleExternalKinematicsInterfaceChanged( HamJet::Drivers::GPSDriver* pgpsDriver, HamJet::Drivers::VRUDriver* pvruDriver );

    private:
        /// Private constructor as this is a static class
        VesselKinematicsMonitor() = delete;

        // Sanity check values for Latitude Metres/Degree
        static const double _LatitudeMetresPerDegreeMinimum;
        static const double _LatitudeMetresPerDegreeMaximum;
        // Default values for Latitude & Longitude Metres/Degree
        static const double _LatitudeMetresPerDegreeDefault;
        static const double _LongitudeMetresPerDegreeDefault;

        // Reset all the internal state & reading variables
        static void Reset();

        /// Notify other classes that the Vessel Kinematics has been updated
        ///
        /// @attribute Trigger(VesselKinematicsUpdated, Function)
        ///
        static void VesselKinematicsUpdated();

        /// Notify other classes that the GPS Status has been updated
        ///
        /// @attribute Trigger(LocalGPSStatusUpdated, Function)
        ///
        static void LocalGPSStatusUpdated( HamJet::Types::HJTypes::PositionFixStatus positionFixStatus,
                                           HamJet::Types::HJTypes::CountShorter satellites,
                                           HamJet::Types::HJTypes::PercentageLowShort hdop,
                                           HamJet::Types::HJTypes::TimeIntervalUltraHigh fixStatusTime,
                                           HamJet::Types::HJTypes::HeadingMode headingMode );

        static bool UpdateGPSStatus();
        static bool UpdateGeographicPosition();
        static bool UpdateCartesianPosition( bool resetBeforeUpdate = false );
        static bool UpdateOrientation();
        static bool UpdateLinearVelocity();
        static bool UpdateRotationalVelocity();
        static bool UpdateAcceleration();

        /// Update Eastings and Northings position and the body-frame velocities from the current filtered
        /// Latitude/Longitude and North/East/Up Velocities, taking into account the orientation of the vessel.
        ///
        static bool ApplyAntennaOffsetCompensation();

        // Pointers to GPS and VRU Drivers
        static HamJet::Drivers::GPSDriver* _pgps;
        static HamJet::Drivers::VRUDriver* _pvru;

        // Eastings-Northings Plane
        struct EastingNorthingsPlane
        {
            static double LatitudeMetresPerDegree;
            static double LongitudeMetresPerDegree;
        };

        // Position
        static HamJet::RTE::Utilities::DelayLineDouble _latitudeDelay;
        static HamJet::RTE::Utilities::DelayLineDouble _longitudeDelay;
        static HamJet::RTE::Utilities::WrapFilter _latitude;
        static HamJet::RTE::Utilities::WrapFilter _longitude;

        static HamJet::RTE::Utilities::JumpFilter<double> _northingsJumpFilter;
        static HamJet::RTE::Utilities::JumpFilter<double> _eastingsJumpFilter;

        // Orientation
        static HamJet::RTE::Utilities::DelayLine _rollDelay;
        static HamJet::RTE::Utilities::DelayLine _pitchDelay;
        static HamJet::RTE::Utilities::FirstOrderFilter _rollFilter;
        static HamJet::RTE::Utilities::FirstOrderFilter _pitchFilter;

        static HamJet::RTE::Utilities::DelayLine _yawDelay;
        static HamJet::RTE::Utilities::WrapFilter _yawWrapFilter;
        static HamJet::RTE::Utilities::JumpFilter<float> _yawJumpFilter;
        static float _rawHeading;

        static HamJet::RTE::Utilities::FirstOrderFilter _rollBiasFilter;
        static HamJet::RTE::Utilities::FirstOrderFilter _pitchBiasFilter;
        static const uint8_t _BiasTimeConstant = 5;
        static const uint8_t _VelocityBiasTimeConstant = 35;

        // Rotational Velocity
        static HamJet::RTE::Utilities::DelayLine _rollVelocityDelay;
        static HamJet::RTE::Utilities::DelayLine _pitchVelocityDelay;
        static HamJet::RTE::Utilities::DelayLine _yawVelocityDelay;
        static HamJet::RTE::Utilities::FirstOrderFilter _rollVelocityFilter;
        static HamJet::RTE::Utilities::FirstOrderFilter _rollVelocityBiasFilter;
        static HamJet::RTE::Utilities::FirstOrderFilter _pitchVelocityFilter;
        static HamJet::RTE::Utilities::FirstOrderFilter _pitchVelocityBiasFilter;
        static HamJet::RTE::Utilities::FirstOrderFilter _netVRURotationalVelocity;
        static const uint8_t _NetVRURotationalVelocityTimeConstant = 3;

        // Linear Velocity
        static HamJet::RTE::Utilities::DelayLine _northVelocityDelay;
        static HamJet::RTE::Utilities::DelayLine _eastVelocityDelay;
        static HamJet::RTE::Utilities::FirstOrderFilter _northVelocityFilter;
        static HamJet::RTE::Utilities::FirstOrderFilter _eastVelocityFilter;
    };

}
