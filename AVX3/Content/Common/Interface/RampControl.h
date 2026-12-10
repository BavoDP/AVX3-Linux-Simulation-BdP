/// Common criteria and state tracking for remote or local (the general concept, not the AVX Group) ramping
///

#pragma once

#include "HamRTime/Math/Arithmetic.h"
#include "HJDataUtilities/Convert.h"
#include "HJDataUtilities/Utilities.h"

namespace AVX3
{
    /// The given T must be a Percentage type (i.e. one where Convert::ConstantTo<PercentageT>( 1 ) represents 1%)
    /// For other types the thresholds may not be appropriate.
    template<typename PercentageT>
    class RampControl
    {
    public:
        RampControl() = default;

        bool IsRamping() const { return _isRamping; }

        void StartRamp( PercentageT initialTarget )
        {
            _isRamping = true;
            _initialTarget = initialTarget;
        }

        void Update( PercentageT rampedValue, PercentageT target )
        {
            static constexpr auto atTargetThreshold = HamJet::Data::Utilities::Convert::ConstantTo<PercentageT>( 3 );
            static constexpr auto targetChangedThreshold = HamJet::Data::Utilities::Convert::ConstantTo<PercentageT>( 5 );
            if ( HamJet::Data:: Utilities::IsWithinTolerance( rampedValue, target, atTargetThreshold ) ||
                 !HamJet::Data::Utilities::IsWithinTolerance( target, _initialTarget, targetChangedThreshold ) )
            {
                Cancel();
            }
        }

        void Cancel()
        {
            _isRamping = false;
            _initialTarget = PercentageT::Error;
        }

    private:
        bool _isRamping = false;
        PercentageT _initialTarget = PercentageT::Error;
    };
}
