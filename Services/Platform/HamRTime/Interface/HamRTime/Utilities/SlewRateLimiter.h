/// A simple Slew-Rate-Limiter / filter that limits the maximum step-change of a value.
/// Can also be used with a dead-band that defines a range of free movement.
///

#pragma once

// Includes
#include "HamRTime/Math/Math.h"


// Types

namespace HamJet::RTE::Utilities
{
    /// A simple Slew-Rate-Limiter / filter that limits the maximum step-change of a value.
    ///
    template<typename T>
    class SlewRateLimiter
    {
    public:
        SlewRateLimiter() :
            _lastValue( 0 )
        {}

        explicit SlewRateLimiter( T initialValue ) :
            _lastValue( initialValue )
        {}

        // Read the current value (last one that was updated to)
        //
        T Value() const
        {
            return _lastValue;
        }

        // Update with the slew limit turned off, so that when it is turned on it starts from the right place.
        //
        T Update( T value )
        {
            _lastValue = value;
            return value;
        }

        // Return `value` as a slew-rate limited change from the last value.
        //
        T Update( T value, T slewLimit )
        {
            // Just in case someone tries to be clever...
            slewLimit = HamJet::RTE::Math::Abs( slewLimit );

            // Don't rely on Abs() here - it doesn't work if 'T' is unsigned...
            T delta = ( value > _lastValue ) ? value - _lastValue
                                             : _lastValue - value;
            if ( delta > slewLimit )
            {
                value = ( value > _lastValue ) ? _lastValue + slewLimit
                                               : _lastValue - slewLimit;
            }
            // else -  `value` remains as-is

            _lastValue = value;
            return value;
        }

        // Return `value` as a slew-rate limited change from the last value, with free-range movement allowed below a dead-band.
        // If the last value was below the dead-band and the new value is above; the returned value will jump to the dead-band level.
        // NOTE: that when transitioning back into the dead-band, an extra 'step' will be required to get within the dead-band before jumping to
        // the final value.
        // I.e. - going to '0' will require one extra step inside the dead-band.
        //
        T Update( T value, T slewLimit, T deadbandLimit)
        {
            // Just in case someone tries to be clever...
            slewLimit = HamJet::RTE::Math::Abs( slewLimit );

            // Don't rely on Abs() here - it doesn't work if 'T' is unsigned...
            T delta = ( value > _lastValue ) ? value - _lastValue
                                             : _lastValue - value;
            if ( delta > slewLimit )
            {
                if ( _lastValue < deadbandLimit )
                {
                    // Last value was below our dead-band...
                    if ( deadbandLimit <= value )
                    {
                        // ... and we're going up - Allow a jump to the end of the dead-band
                        value = deadbandLimit;
                    }
                    else
                    {
                        // `value` is also below the dead-band - allow it to remain as-is
                    }
                }
                else
                {
                    value = ( value > _lastValue ) ? _lastValue + slewLimit
                                                   : _lastValue - slewLimit;
                }
            }
            // else -  `value` remains unchanged

            _lastValue = value;
            return value;
        }

        // Return `value` as a slew-rate limited change from the last value, with free-range movement allowed within a dead-band.
        // If the last value was within the dead-band and the new value is outside; the returned value will jump to the appropriate dead-band level.
        // NOTE: that when transitioning back through the dead-band, an extra 'step' will be required to get within the dead-band before jumping to
        // the final value or to the other end of the dead-band.
        // I.e. - going to '0' or to the opposite end will require one extra step inside the dead-band.
        //
        T Update( T value, T slewLimit, T deadbandLow, T deadbandHigh)
        {
            // Just in case someone tries to be clever...
            slewLimit = HamJet::RTE::Math::Abs( slewLimit );

            // Don't rely on Abs() here - it doesn't work if 'T' is unsigned...
            T delta = ( value > _lastValue ) ? value - _lastValue
                                             : _lastValue - value;
            if ( delta > slewLimit )
            {
                if ( (deadbandLow < _lastValue) && (_lastValue < deadbandHigh) )
                {
                    // Last value was within our dead-band...
                    if ( value <= deadbandLow )
                    {
                        // .. and we're going down - Allow a jump to the LOW end of the dead-band
                        value = deadbandLow;
                    }
                    else if ( deadbandHigh <= value )
                    {
                        // ... and we're going up - Allow a jump to the HIGH end of the dead-band
                        value = deadbandHigh;
                    }
                    else
                    {
                        // `value` is also within the dead-band - allow it to remain as-is
                    }
                }
                else
                {
                    value = ( value > _lastValue ) ? _lastValue + slewLimit
                                                   : _lastValue - slewLimit;
                }
            }
            // else -  `value` remains unchanged

            _lastValue = value;
            return value;
        }

    private:
        T _lastValue;
    };

}
// namespace HamJet::RTE::Utilities
