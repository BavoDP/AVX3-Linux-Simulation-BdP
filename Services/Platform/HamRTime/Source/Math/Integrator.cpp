/// Numerically integrates the input value using the trapezoidal rule.
///

// Includes
#include "HamRTime/Math/Integrator.h"

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

namespace HamJet {
namespace RTE {
namespace Math
{

    Integrator::Integrator()
        : _integral(0.0f), _previousValue(0.0f)
    {
    }

    Integrator::Integrator(float initial, float start)
        : _integral(initial), _previousValue(start)
    {
    }

    void Integrator::Reset()
    {
        _previousValue = 0.0f;
        _integral = 0.0f;
    }

    float Integrator::Step(float value, float positiveLimit, float negativeLimit)
    {
        // Assumes a fixed step
        float integral = _integral + ( value + _previousValue ) * 0.5f;
        _integral = ( IsFinite(positiveLimit) && (positiveLimit >= 0.0f) && IsFinite(negativeLimit) && (negativeLimit <= 0.0f) ) ? Limit<float>(integral, negativeLimit, positiveLimit) : integral;
        _previousValue = value;

        return _integral;
    }

}
}
}
