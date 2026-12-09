/// A commanded thrust vector with a yaw velocity instead of a yaw thrust.
///
/// @file CommandedThrustAndYawVelocity.h
/// @date 27/07/2018
///

#ifndef __COMMANDEDTHRUSTANDYAWVELOCITY_H__
#define __COMMANDEDTHRUSTANDYAWVELOCITY_H__

// Includes
#include "HJDataUtilities/Convert.h"
#include "HJTypes/Types.h"

namespace AVX3
{
    struct CommandedThrustAndYawVelocity
    {
    public:
        /// Construct a commanded thrust and yaw velocity with zero thrust in both directions,
        /// and zero yaw velocity.
        ///
        CommandedThrustAndYawVelocity()
        {
            Clear();
        }

        HamJet::Types::HJTypes::PercentageBipolar SurgeThrust;

        HamJet::Types::HJTypes::PercentageBipolar SwayThrust;

        HamJet::Types::HJTypes::AngularVelocityBipolar YawVelocity;

        /// Check whether the commanded values are valid.
        ///
        bool IsValid() const
        {
            // The command is invalid if any of the values are not in range:
            return ( HamJet::Types::IsInRange( SurgeThrust ) &&
                     HamJet::Types::IsInRange( SwayThrust ) &&
                     HamJet::Types::IsInRange( YawVelocity ) );
        }

        /// Clear the commanded thrust and rate of turn
        ///
        void Clear()
        {
            static const auto _ZeroThrust = HamJet::Data::Utilities::Convert::IntegerTo<HamJet::Types::HJTypes::PercentageBipolar>( 0 );
            static const auto _ZeroYawVelocity = HamJet::Data::Utilities::Convert::IntegerTo<HamJet::Types::HJTypes::AngularVelocityBipolar>( 0 );

            SurgeThrust = _ZeroThrust;
            SwayThrust = _ZeroThrust;
            YawVelocity = _ZeroYawVelocity;
        }
    };
}

#endif // __COMMANDEDTHRUSTANDYAWVELOCITY_H__
