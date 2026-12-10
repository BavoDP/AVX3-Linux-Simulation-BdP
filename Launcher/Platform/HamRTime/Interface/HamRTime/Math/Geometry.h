/// Provides constants and static methods for common geometry functions.
///

#pragma once

// Includes
#include <stdint.h>
#include <cmath>
#include "Arithmetic.h"


// Defines
#define MATH_PI   3.14159265358979323846
#define MATH_2PI  6.28318530717958647692

// Types

namespace HamJet {
namespace RTE {
namespace Math
{
    template<typename T>
    constexpr T Pi = static_cast<T>( MATH_PI );

    template<typename T>
    constexpr T TwoPi = static_cast<T>( MATH_2PI );

    template<typename T>
    constexpr T RadiansToDegreesScale{ T{180} / Pi<T> };

    template<typename T>
    constexpr T DegreesToRadiansScale{ Pi<T> / T{180} };

    template<typename T>
    static T RadiansToDegrees( T radians )
    {
        // Note: This will be as truncated as T is, so it's recommended to use floating point T.
        return (T)( radians * RadiansToDegreesScale<T> );
    }

    template<typename T>
    static T DegreesToRadians( T degrees )
    {
        // Note: This will be as truncated as T is, so it's recommended to use floating point T.
        return (T)( degrees * DegreesToRadiansScale<T> );
    }

    /// Wrap an arbitrary angle into the corresponding -180 to +179.9999.
    /// Everything in radians of course (-PI to +PI)...
    ///
    float Wrap( float value );

    /// Wrap an arbitrary angle into the corresponding -180 to +179.9999.
    /// Everything in radians of course (-PI to +PI)...
    ///
    double Wrap( double value );

    /// Get the shortest distance between two angles, from -180 to +180,
    /// Everything in radians of course (-PI to +PI)...
    ///
    float ShortestAngularDistance( float from, float to );

    inline float Sin( float value )
    {
        return sinf( value );
    }

    inline double Sin( double value )
    {
        return sin( value );
    }

    inline float Cos( float value )
    {
        return cosf( value );
    }

    inline double Cos( double value )
    {
        return cos( value );
    }

    inline float Tan( float value )
    {
        return tanf( value );
    }

    inline double Tan( double value )
    {
        return tan( value );
    }

    inline static float ACos( float value )
    {
        return acosf( value );
    }

    inline static double ACos( double value )
    {
        return acos( value );
    }

    inline static float ATan2( float Y, float X )
    {
        // Avoid potential library differences by handling X=0,Y=0 explicitly here
        // For example, the Crossworks C Library returns HUGE_VALF
        return ( X == 0.0f && Y == 0.0f ) ? 0.0f : atan2f( Y, X );
    }

    inline static double ATan2( double Y, double X )
    {
        // Avoid potential library differences by handling X=0,Y=0 explicitly here
        // For example, the Crossworks C Library returns HUGE_VALF
        return ( X == 0.0 && Y == 0.0 ) ? 0.0 : atan2( Y, X );
    }

    template<typename T>
    static T Magnitude(T x, T y)
    {
        return SquareRoot(Square(x) + Square(y));
    }

}
}
}
