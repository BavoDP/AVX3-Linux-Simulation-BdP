/// A class that stores the last value and filters Updates such that only edges are detected.
/// Further updates with the same value will return the NoneValue.
/// If the NoneValue is handled as a "do-nothing" condition, this has the effect of allowing the consuming code to only act once per change.
/// Intended for use with enumerations with 3 valid states (eg Up/Down/None), but any enumeration with similar semantics is supported.
///

#pragma once

namespace HamJet::RTE::Utilities
{
    template<typename T, T NoneValue>
    class EdgeDetector
    {
    public:
        /// Construct with the value as the NoneValue.
        ///
        EdgeDetector() = default;

        /// Update the Detector with a new value.
        /// If this value represents an edge, ie if it is not equal to the last value, it will return it unmodified.
        /// Otherwise, if this value is the same as the last one, it will return the NoneValue.
        ///
        T Update( T value )
        {
            const T result = ( value == _lastValue ) ? NoneValue : value;
            _lastValue = value;
            return result;
        }

        /// Get the last value passed in via Update
        ///
        T Value() const { return _lastValue; }

    private:
        T _lastValue = NoneValue;
    };
}
