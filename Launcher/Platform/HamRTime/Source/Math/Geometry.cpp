/// Provides constants and static methods for common geometry functions.
///

// Includes
#include "HamRTime/Math/Geometry.h"

namespace HamJet {
namespace RTE {
namespace Math
{

// Wrap an arbitrary angle into the corresponding -180 to +179.9999.
// Everything in radians of course (-PI to +PI)...
//
float Wrap( float value )
{
    static const float _Max = (float)(MATH_PI);
    static const float _Min = (float)(-MATH_PI);

    return (fmodf( value - _Min, _Max - _Min ) + ((value - _Min) < 0 ? (_Max - _Min) : 0)) + _Min;
}

// Wrap an arbitrary angle into the corresponding -180 to +179.9999.
// Everything in radians of course (-PI to +PI)...
//
double Wrap( double value )
{
    static const double _Max = MATH_PI;
    static const double _Min = -MATH_PI;

    return (fmod( value - _Min, _Max - _Min ) + ((value - _Min) < 0 ? (_Max - _Min) : 0)) + _Min;
}

float ShortestAngularDistance( float from, float to )
{
    static constexpr float fullCircle = static_cast<float>( 2 * MATH_PI );
    // There are three ways around the circle:
    // No wrap, wrap clockwise, or wrap counter clockwise
    // Code is in radians but examples are in degrees for clarity:
    // Eg: 100 degrees to 120 degrees: 20 degrees is shortest
    float noWrap = ( to - from );
    // Eg: 100 degrees to -120 degrees: ( -220 + 360 ) = 140 degrees is shortest
    float clockwiseWrap = ( to - from + fullCircle );
    // Eg: 120 degrees to -100 degrees = ( 220 - 360 ) = -140 degrees is shortest
    float counterClockwiseWrap = ( to - from - fullCircle );

    // Return the signed value with the lowest absolute magnitude
    if ( Abs( noWrap ) < Abs( clockwiseWrap ) )
    {
        return ( Abs( noWrap ) < Abs( counterClockwiseWrap ) ) ? noWrap
                                                               : counterClockwiseWrap;
    }
    else if ( Abs( clockwiseWrap ) < Abs( counterClockwiseWrap ) )
    {
        return clockwiseWrap;
    }
    else
    {
        return counterClockwiseWrap;
    }
}

}
}
}
