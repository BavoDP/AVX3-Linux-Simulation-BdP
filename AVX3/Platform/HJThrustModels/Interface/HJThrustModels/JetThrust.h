/// JetThrust
///
/// @file   JetThrust.h
/// @date   01/02/2018

#ifndef __JET_THRUST_H__
#define __JET_THRUST_H__

// Includes

// Types

namespace HamJet {
namespace Models {
namespace Control
{
    /// Jet thrust in Newtons
    ///
    struct JetThrustNewtons
    {
        float XThrust;
        float YThrust;
    };

    /// Jet thrust expressed in percentage of the jet thrust envelope.
    /// Note that these are NOT absolute thrusts but are only relative to the envelope.
    /// The envelope NOT symmetric Ahead-Astern, so +100% X corresponds to a
    /// different absolute thrust (in Newtons) to -100% X.
    /// Similarly 100% X and 100% Y correspond to different Newton thrust values.
    ///
    struct JetThrustPercent
    {
        float XThrust;
        float YThrust;
    };
} // namespace Control
} // namespace Models
} // namespace HamJet
#endif
