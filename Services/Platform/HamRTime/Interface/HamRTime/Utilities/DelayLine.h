/// A Digital Delay Line.
///


#pragma once

// Includes
#include <stdint.h>

// Defines
// Types

namespace HamJet::RTE::Utilities
{
    template<uint_fast8_t MaxDelay, typename T>
    class ConfigurableDelayLine
    {
    public:
        /// Creates a new Delay line filter.
        /// Configures the delay line for no delay
        ///
        ConfigurableDelayLine()
        {
            _requiredDelay = 0;
            Reset();
        }

        /// Sets the duration the DelayLine will hold samples for
        ///
        /// @param requiredDelay          the number of sample-times each value will be delayed for
        ///
        /// @returns false - when called with a requiredDelay that is not supported by the instance.
        ///                  The Delay line will be configured for MaxDelay instead.
        ///
        bool SetDelay( uint_fast8_t  requiredDelay )
        {
            Reset();
            if ( requiredDelay > MaxDelay )
            {
                _requiredDelay = MaxDelay;
                return false;
            }
            _requiredDelay = requiredDelay;
            return true;
        }

        /// Stores the new input for later retrieval
        ///
        /// @param value          the new input to be delayed
        ///
        void Put( T value )
        {
            _history[_nextIndex++] = value;
            if ( _nextIndex > _requiredDelay )
            {
                _nextIndex = 0;
            }
        }

        /// Gets the most recent output of the delay line
        ///
        /// @return the delayed value
        ///
        T Get() const
        {
            // Our delayed sample is in the next-index position
            // (i.e. the oldest value, that is about to be overwritten)
            return _history[_nextIndex];
        }

        /// Stores the new input and returns a delayed value
        /// This is semantically equivalent to the filter step functions
        ///
        /// @param value          the new input to be delayed
        ///
        /// @return the delayed value
        ///
        T Step( T value )
        {
            Put( value );
            return Get();
        }

        /// Resets the filtered value
        void Reset()
        {
            for ( uint_fast8_t i = 0; i < MaxDelay + 1; ++i )
            {
                _history[i] = 0;
            }
            _nextIndex = 0;
        }
    private:
        // In order to delay a value by X ticks we need to store X + 1 values
        T _history[MaxDelay + 1];
        uint8_t _nextIndex;
        uint8_t _requiredDelay;
    };
    // This is primarily used by the vessel Kinematics calculations which are all done in float
    // hence the default value type.
    using DelayLine = HamJet::RTE::Utilities::ConfigurableDelayLine<15, float>;
    using DelayLineDouble = HamJet::RTE::Utilities::ConfigurableDelayLine<15, double>;
}