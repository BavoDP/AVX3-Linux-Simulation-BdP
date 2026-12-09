/// Describe the bounds for a value, between a minimum and a maximum.
///

#pragma once

#include "HamRTime/Math/Arithmetic.h"
#include "HJTypes/Types.h"

namespace AVX3::PropulsionControl
{
    template<typename T>
    class Bounds
    {
    public:
        static bool AreValid( T minimum, T maximum )
        {
            if ( HamJet::Types::IsInRange( minimum ) &&
                 HamJet::Types::IsInRange( maximum ) )
            {
                // It is valid to have both bounds the same, but not the Min > Max.
                return ( minimum <= maximum );
            }
            // It is valid to have one or both bounds Out Of Range, these will simply be treated as "no bound"
            return true;
        }

        Bounds() = default;

        Bounds( T minimum, T maximum, T inBoundsTolerance ) :
            _minimum( minimum ),
            _maximum( maximum ),
            _inBoundsTolerance( inBoundsTolerance )
        {
            if ( !AreValid( minimum, maximum ) )
            {
                // We can't use these values as-is. We could default to NotFitted, but that could also be unsafe.
                // Parameter checking (using AreValid pre-construction) should prevent this, but just as a final step of defence in depth,
                // assume that otherwise valid limits have been swapped.
                _minimum = maximum;
                _maximum = minimum;
            }
        }

        [[nodiscard]]
        T Minimum() const
        {
            return _minimum;
        }

        [[nodiscard]]
        T Maximum() const
        {
            return _maximum;
        }

        [[nodiscard]]
        T InBoundsTolerance() const
        {
            return _inBoundsTolerance;
        }

        [[nodiscard]]
        T Apply( T value ) const
        {
            if ( !HamJet::Types::IsInRange( value ) )
            {
                return value;
            }

            T result = value;
            if ( HamJet::Types::IsInRange( _minimum ) )
            {
                result = HamJet::RTE::Math::Max( result, _minimum );
            }

            if ( HamJet::Types::IsInRange( _maximum ) )
            {
                result = HamJet::RTE::Math::Min( result, _maximum );
            }
            return result;
        };

        [[nodiscard]]
        bool IsBounded( T value ) const
        {
            if ( !HamJet::Types::IsInRange( value ) )
            {
                // OOR is never in bounds
                return false;
            }
            if ( !HamJet::Types::IsInRange( _inBoundsTolerance ) )
            {
                // No tolerance means "I don't care", all In Range values are in bounds
                return true;
            }

            const bool isAboveMinimum = ( !HamJet::Types::IsInRange( _minimum ) || ( value >= _minimum ) );
            const bool isBelowMaximum = ( !HamJet::Types::IsInRange( _maximum ) || ( value <= _maximum ) );

            return ( ( isAboveMinimum || HamJet::RTE::Math::Equals( value, _minimum, _inBoundsTolerance ) ) &&
                     ( isBelowMaximum || HamJet::RTE::Math::Equals( value, _maximum, _inBoundsTolerance ) ) );
        }

    private:
        T _minimum = T::NotFitted;
        T _maximum = T::NotFitted;
        T _inBoundsTolerance = T::NotFitted;
    };
}

