/// A procedural filter that tracks a value and removes any jumps of more than a configured
/// size. Acts similar to a slew rate limiter.
///
/// Imported from CTL JumpFilter
///
#pragma once

// Includes
#include <stdint.h>
#include "HamRTime/Math/Arithmetic.h"

// Defines

// Types

namespace HamJet::RTE::Utilities
{
template <typename T>
class JumpFilter
{
public:
    /// Create a new filter that will take the first valid value as the reference
    ///
    JumpFilter()
        : _last( 0 ), _limit( 0 ), _count( -1 )
    { }

    /// Set the filter jump limit. Set to NAN for no limit.
    ///
    /// @param limit  the maximum amount the input is allowed to change by
    ///
    void Limit( T limit )
    {
        if ( !HamJet::RTE::Math::IsFinite( limit ) )
        {
            _limit = NAN;
        }
        else
        {
            _limit = HamJet::RTE::Math::Abs( limit );
        }
    }

    /// Step the filter.
    /// In the short term the value is allowed to change at most by the limit supplied at
    /// creation. If the jump persists for ten calls then the value is taken as the new
    /// reference.
    ///
    /// The 'valid' flag may be used to initialise the filter when a sensor becomes
    /// invalid. If valid is false then the first value after the sensor becomes valid
    /// again will be the new reference.
    ///
    /// @param value  the value to filter
    /// @param valid  set if the value is valid
    ///
    T Step( T value, bool valid = true )
    {
        if ( valid )
        {
            bool isFirstValidValue = ( _count < 0 );
            T delta = value - _last;
            // Use lazy evaluation to avoid doing comparisons on non-finite limits.
            // If the limit is non-finite, all values are within the limit.
            bool deltaIsWithinLimit = ( !HamJet::RTE::Math::IsFinite( _limit ) || ( delta >= -_limit && delta <= _limit ) );
            bool jumpHasPersisted = ( _count >= _ResetCount );
            if ( isFirstValidValue || deltaIsWithinLimit || jumpHasPersisted )
            {
                _last = value;
                _count = 0;
            }
            else
            {
                _count++;

                if ( value >= _last )
                {
                    _last += _limit;
                }
                else
                {
                    _last -= _limit;
                }
            }
        }
        else
        {
            // Invalid - Record as such
            _count = -1;
        }

        return _last;
    }

    /// Get the current value of the filter
    ///
    T Value() const { return _last; }

    /// Resets the filter back to an invalid state. The next valid value will be used as
    /// the reference.
    ///
    void Reset()
    {
        _last = 0;
        _count = -1;
    }

    /// Return true if the filter is currently limiting the change in value
    //
    bool Limiting() const { return _count > 0; };

protected:
    /// Number of times a large change persists before being taken as real
    static const uint8_t _ResetCount = 10;

private:
    /// Last value of the jump filter
    T _last;
    /// The jump filter limit
    T _limit;
    /// Number of times this has limited. -1 for invalid.
    int8_t _count;
};

}
