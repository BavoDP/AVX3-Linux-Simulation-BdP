#pragma once

#include "HamRTime/Utilities/SlewRateLimiter.h"
#include "JetMechanics.h"

namespace AVX3::PropulsionControl
{
    template<typename T>
    class SlewRateLimited
    {
    public:
        SlewRateLimited() :
            _value( T::Error ),
            _slewRateLimit( T::Error )
        {}


        SlewRateLimited( HamJet::Types::HJTypes::TimeInterval rampTime,
                         HamJet::Types::HJTypes::TimeInterval updatePeriod,
                         T min, T max ) :
            SlewRateLimited()
        {
            SetMaxRampTime( rampTime, updatePeriod, min, max );
        }

        T Value() const
        {
            return _value;
        }

        /// Update and return the slew rate and Protected<T> limited output based on a target output.
        ///
        /// @param output           the target output that will be slew rate limited if appropriate.
        /// @param limitSlewRate    update with slew rate limit
        /// @return                 the resulting output, taking into account both the slew rate limit and the
        ///                         the Protected<T> Limits.
        ///
        T Update( Protected<T> output, bool limitSlewRate )
        {
            // Only actually use the slew limit if it's InRange, the SlewRateLimiter is not "type aware" and won't handle it.
            // Additionally, never slew to or from OOR values, the SlewRateLimiter will naively slew all the way through the unnamed
            // OOR territory between Error and Maximum if you let it.
            if ( limitSlewRate &&
                 HamJet::Types::IsInRange( _slewRateLimit ) &&
                 HamJet::Types::IsInRange( _value.Value() ) &&
                 HamJet::Types::IsInRange( output.Ideal ) )
            {
                // We're slewing, but we have to both obey the limit IMMEDIATELY if required, and also feed it back into our SlewRateLimiter.
                // So, do a slew Update off the Ideal value first, then treat that as the input for a second simple update off the Limited value.
                // As we've taken the Output by copy, we can re-use it like this without affecting the caller.
                // If the Slewed Ideal Output is below the Limit anyway, the second Update will just have no effect.
                output.Ideal = _value.Update( output.Ideal, _slewRateLimit );
            }
            // else we're not slewing, and the final simple update honouring the Limit is all we need...

            return _value.Update( output.Limited() );
        }

        void SetMaxRampTime( HamJet::Types::HJTypes::TimeInterval rampTime, HamJet::Types::HJTypes::TimeInterval updatePeriod, T min, T max )
        {
            if ( HamJet::Types::IsInRange( rampTime ) &&
                 HamJet::Types::IsInRange( min ) &&
                 HamJet::Types::IsInRange( max ) )
            {
                const float span = HamJet::Data::Utilities::Convert::ToFloat( max ) -
                    HamJet::Data::Utilities::Convert::ToFloat( min );
                // e.g. 100ms ramp, 1000ms ramp time = 0.1 (10%) of the ramp each update
                const float fractionOfRampCompletedPerUpdate = HamJet::Data::Utilities::Convert::ToFloat( updatePeriod ) /
                    HamJet::Data::Utilities::Convert::ToFloat( rampTime );

                _slewRateLimit = HamJet::Data::Utilities::Convert::FloatTo<T>( span * fractionOfRampCompletedPerUpdate );

            }
            else
            {
                _slewRateLimit = T::NotFitted;
            }
        }

    private:
        HamJet::RTE::Utilities::SlewRateLimiter<T> _value;
        T _slewRateLimit;
    };
}
