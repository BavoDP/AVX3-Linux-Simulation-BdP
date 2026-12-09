/// A commanded thrust vector.
///
/// @file CommandedThrust.h
/// @date 27/07/2018
///

#ifndef __COMMANDEDTHRUST_H__
#define __COMMANDEDTHRUST_H__

// Includes
#include "HJDataUtilities/Convert.h"
#include "HJTypes/Types.h"

namespace AVX3
{
    struct CommandedThrust
    {
    public:
        /// Construct a commanded thrust with zero thrust in all directions.
        ///
        CommandedThrust()
        {
            Clear();
        }

        HamJet::Types::HJTypes::PercentageBipolar SurgeThrust;

        HamJet::Types::HJTypes::PercentageBipolar SwayThrust;

        HamJet::Types::HJTypes::PercentageBipolar YawThrust;

        /// Check whether the stored values are valid.
        ///
        bool IsValid() const
        {
            // The command is invalid if any of the values are not in range:
            return ( HamJet::Types::IsInRange( SurgeThrust ) &&
                     HamJet::Types::IsInRange( SwayThrust ) &&
                     HamJet::Types::IsInRange( YawThrust ) );
        }

        /// Clear the commanded thrust
        ///
        void Clear()
        {
            static const auto _ZeroThrust = HamJet::Data::Utilities::Convert::IntegerTo<HamJet::Types::HJTypes::PercentageBipolar>( 0 );
            SurgeThrust = _ZeroThrust;
            SwayThrust = _ZeroThrust;
            YawThrust = _ZeroThrust;
        }
    };
}

#endif // __COMMANDEDTHRUST_H__
