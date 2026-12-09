#pragma once

namespace HamJet::RTE::Physics
{
    /// Calculate torque (Nm) given RPM and power (W)
    ///
    /// @param rpm - Revolutions per minute
    /// @param power - Power in Watts
    /// @return Torque in Nm
    ///
    float ToTorque( float rpm, float power );

    /// Calculate jet power at a given RPM, given an impeller rating.
    ///
    /// @param rpm - Shaft speed in RPM
    /// @param impellerRatingAt1000 - The impeller rating in Watts
    /// @return - Calculated power (Watts)
    ///
    float JetPowerAtRPM( float rpm, float impellerRatingAt1000 );

}
