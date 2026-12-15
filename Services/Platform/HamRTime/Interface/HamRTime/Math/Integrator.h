/// Numerically integrates the input value using the trapezoidal rule.
///

#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/Math/Arithmetic.h"

// Defines

// Types

/// Numerically integrates the input value using the trapezoidal
/// rule.  Note that the integrator is 'timeless' and doesn't know how
/// often it is called.  The caller should factor in the timestep by
/// multiplying the result by dt.
///
namespace HamJet {
namespace RTE {
namespace Math
{
    class Integrator
    {
    public:
        Integrator();

        ///
        /// @param initial     the initial integral value
        /// @param start       the starting value to start the integration from
        ///
        Integrator(float initial, float start = 0.0f);

        /// Step the integrator.  Takes the new input, accumulates it, and returns
        /// the integral value.
        ///
        /// @param value           the new input to be integrated
        /// @param positiveLimit   the positive limit the integrator is permitted to accumulate to
        /// @param negativeLimit   the negative limit the integrator is permitted to accumulate to
        ///
        /// @return the integral value
        ///
        float Step(float value, float positiveLimit = NAN, float negativeLimit = NAN );

        /// Gets the latest integral value.
        ///
        /// @return the integral value
        ///
        float Get() const { return _integral; }

        /// Resets the integrator
        void Reset();

    private:
        float _integral;
        float _previousValue;
    };

}
}
}

// Global data

// Macros

// Functions
