/// VesselThrust
///
/// @file   VesselThrust.h
/// @date   01/02/2018

#ifndef __VESSEL_THRUST_H__
#define __VESSEL_THRUST_H__

// Types

namespace HamJet {
namespace Models {
namespace Control
{
    /// Vessel thrust expressed in Newtons
    ///
    struct VesselThrustNewtons
    {
        float Surge;
        float Sway;
        float Yaw;
    };

    /// Vessel thrust expressed in percentage of a vessel thrust
    /// allocation envelope. Note that these are NOT absolute
    /// thrusts but are only relative to the envelope.
    /// Since the maximum thrust is not the same for Surge/Sway/Yaw,
    /// 100% Surge, 100% Sway and 100% Yaw will generally all
    /// correspond to different Newton thrust values.
    ///
    struct VesselThrustPercent
    {
        float Surge;
        float Sway;
        float Yaw;
    };
} // namespace Control
} // namespace Models
} // namespace HamJet
#endif