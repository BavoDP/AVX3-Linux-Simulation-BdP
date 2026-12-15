/// A first order time stepped filter.
///

#pragma once

// Includes
#include <stdint.h>

// Defines

// Types

/// A first order time stepped filter.
///
namespace HamJet {
namespace RTE {
namespace Utilities
{
    class FirstOrderFilter
    {
    public:
        /// Creates a new filter.  The default has an infinite time
        /// constant - i.e. all values pass through immediately.
        ///
        explicit FirstOrderFilter(float initial = 0.0f);

        /// Initialise the filter with the time constant and sample time.
        ///
        /// @param timeConstant   the time constant in s
        /// @param sampleTime     the time between calling Step() in s
        ///
        void Init(float timeConstant, float sampleTime);

        /// Returns the enabled/disabled state of the filter
        ///
        /// @return true if the filter is filtering, false if disabled - i.e. each
        ///         Get() is returning the previous Step() value
        ///
        bool Enabled();

        /// Step the filter.  Takes the new input, filters it, and returns
        /// the filtered value.
        ///
        /// @param value          the new input to be filtered
        ///
        /// @return the filtered value
        ///
        float Step(float value);

        /// Step the filter with an angle between -PI and +PI.
        /// Takes the new input, filters it, and returns
        /// the filtered value, always stepping the filter in the direction
        /// of the shortest distance to account for the fact that angles wrap.
        ///
        /// @param value          the new input to be filtered
        ///
        /// @return the filtered value
        ///
        float StepAngle( float value );

        /// Gets the most recent output of the filter
        ///
        /// @return the filtered value
        ///
        float Get() const { return _filteredValue; }

        /// Gets the maximum output of the filter since last ResetMaximum event
        ///
        /// @return the maximum filtered value
        ///
        float GetMaximum() const { return _maxFilteredValue; }

        /// Resets the filtered value
        void Reset() { _filteredValue = 0.0f; }

        /// Resets the maximum filtered value
        void ResetMaximum() { _maxFilteredValue = 0.0f; }

    private:
        float _filteredValue;
        float _maxFilteredValue;

        float _k;

    };
}
}
}
