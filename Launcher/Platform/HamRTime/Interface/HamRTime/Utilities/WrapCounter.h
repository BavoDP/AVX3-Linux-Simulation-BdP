/// A counter that wraps after it hits the maximum.
///
///

#pragma once

// Includes
#include <stdint.h>

// Defines

// Types

namespace HamJet::RTE::Utilities
{
    template<typename T>
    class WrapCounter
    {
    public:
        /// Create a wrap counter with a set maximum value.
        /// The next call to Increment after achieving the maximum
        /// will wrap back to zero.
        ///
        explicit WrapCounter( T maximum, T initial = { 0 } ) :
            _Maximum( maximum ),
            _value( initial )
        {}

        /// Increment by one, which will wrap if it would exceed the Maximum.
        ///
        void Increment() { _value = ( _value < _Maximum ) ? ( _value + T{ 1 } ) : T{ 0 }; }

        /// Decrement by one, UNLESS it would exceed the Maximum (i.e. - by wrapping).
        ///
        void Decrement() { _value = ( (T)( _value - T{ 1 } ) < _Maximum ) ? ( _value - T{ 1 } ) : _value; }
        // PENDING: NOTE that the above relies on everyone doing -ve numbers with 2's complement so we can detect the 'wrap' on decrement.
        // It would be preferable to use `numeric_limits<T>::min()` to detect the inability to decrement any further, but we don't have
        // that option available...

        /// Explicitly set to a certain value.
        /// If the value is greater than the maximum value, it will set to 0
        ///
        void Set( T value ) { _value = ( value <= _Maximum ) ? ( value ) : T{ 0 }; }

        /// Set back to 0
        ///
        void Reset() { _value = 0; }

        /// Get the value
        ///
        T Value() const { return _value; }

        /// Get the maximum value
        ///
        const T Maximum() const { return _Maximum; }

    private:
        const T _Maximum;
        T _value;
    };

}


// Global data

// Macros

// Functions
