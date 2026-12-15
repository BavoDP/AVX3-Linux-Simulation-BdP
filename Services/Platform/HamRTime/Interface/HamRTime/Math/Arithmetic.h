/// Provides constants and static methods for common arithmetic functions.
///

#pragma once

// Includes
#include <stdint.h>
#include <cmath>


// Defines

// Types

namespace HamJet {
namespace RTE {
namespace Math
{

    /// Returns the maximum of two values.
    ///
    /// Note that constant values may have to be cast to match the template
    /// type. This is deliberate as the annoyance of adding the cast is better
    /// than the accidental usage of a type-unsafe version.
    ///
    /// For example, use uint16_t a = Math::Max(b, uint16_t (MY_CONSTANT))
    ///
    template<typename T>
    static T Max( T left, T right ) { return (left >= right) ? left : right; }

    /// Three parameter version of max
    template<typename T>
    static T Max( T a, T b, T c ) { return Max( a, Max( b, c ) ); }

    /// Four parameter version of max
    template<typename T>
    static T Max( T a, T b, T c, T d ) { return Max( a, b, Max( c, d ) ); }

    /// Return the index of the largest array item
    /// In the case of duplicate largest entries, returns the index of the first occurrence
    template<typename T, uint32_t Size>
    static uint32_t MaxIndex( T (&items)[Size] )
    {
        T max = items[0];
        uint32_t maxIndex = 0;
        for ( uint32_t i = 1; i < Size; i++ )
        {
            if ( items[i] > max )
            {
                max = items[i];
                maxIndex = i;
            }
        }
        return maxIndex;
    }

    /// Returns the minimum of two values
    ///
    /// @see Max
    ///
    template<typename T>
    static T Min( T left, T right ) { return (left < right) ? left : right; }

    /// Three parameter version of min
    template<typename T>
    static T Min( T a, T b, T c ) { return Min( a, Min( b, c ) ); }

    /// Four parameter version of min
    template<typename T>
    static T Min( T a, T b, T c, T d ) { return Min( a, b, Min( c, d ) ); }

    /// Limit a value to between min and max
    template<typename T>
    static T Limit( T val, T min, T max ) { return Max(min, Min(val, max)); }

    /// Limit a value to between +/-range
    template<typename T>
    static T LimitBipolar( T val, T range ) { return Limit<T>(val, -range, range); }

    /// Returns the absolute value
    template<typename T>
    static T Abs( T value )
    {
        if (value >= 0)
        {
            return value;
        }
        return T( T(-1) * value );
    }

    /// Tests for equality between two values, up to a given delta.
    /// If two values differ by exactly the delta, they are considered equal.
    /// Note that this implementation protects against cases where the difference is greater than the
    /// maximum size of the type T (possible with signed types). Something to be careful of with templates!
    ///
    template<typename T>
    static bool Equals( T valueA, T valueB, T delta )
    {
        // If the delta is negative, treat it as positive to make our overflow checking work
        T absDelta = Abs( delta );
        if ( valueA > valueB )
        {
            T limit = valueB + absDelta;
            // if the limit has overflowed it must be greater than valueA
            return ( ( limit < valueB ) || ( limit >= valueA ) );
        }
        else if ( valueA < valueB )
        {
            T limit = valueB - absDelta;
            // if the limit has underflowed it must be less than valueA
            return ( ( limit > valueB ) || ( limit <= valueA ) );
        }
        else
        {
            return true;
        }
    }

    /// Tests for equality between two values, up to a given delta.
    /// If two values differ by exactly the delta, they are considered unequal (hence, exclusive).
    /// Note that this implementation protects against cases where the difference is greater than the
    /// maximum size of the type T (possible with signed types). Something to be careful of with templates!
    ///
    template<typename T>
    static bool EqualsExclusive( T valueA, T valueB, T delta )
    {
        // If the delta is negative, treat it as positive to make our overflow checking work
        T absDelta = Abs( delta );
        if ( valueA > valueB )
        {
            T limit = valueB + absDelta;
            // if the limit has overflowed it must be greater than valueA
            return ( ( limit < valueB ) || ( limit > valueA ) );
        }
        else if ( valueA < valueB )
        {
            T limit = valueB - absDelta;
            // if the limit has underflowed it must be less than valueA
            return ( ( limit > valueB ) || ( limit < valueA ) );
        }
        else
        {
            return true;
        }
    }

    /// Returns the sign of a value
    template<typename T>
    static int8_t Sign ( T value )
    {
        if ( value > 0 )
        {
            return 1;
        }
        if ( value < 0 )
        {
            return -1;
        }
        return 0;
    }

    /// Subtract b from a, however if the result would cross zero, saturate at zero instead.
    /// Works for both signed and unsigned types.
    ///
    /// In the unsigned case this is actually a general saturating subtraction, as it always prevents underflow, and you can't overflow
    /// from subtracting two unsigned numbers.
    /// In the signed case, it is still possible to overflow at the max and min numeric limits of T, for signed T,
    /// and going past zero is not underflow, so it is not a saturating subtraction in the same sense as it is for unsigned T.
    /// However it can still be useful to model processes where an action hits a stop at 0, from either the positive or negative direction.
    ///
    template<typename T>
    T SubtractOnlyToZero( T a, T b )
    {
        // Note that with a signed number, Sign can be 1, 0, or -1. That means we have 3^2 => 9 scenarios to take into account:
        // {0, 1}, {1, 1}, {-1, -1}: need to be limited to avoid crossing 0.
        // {0, -1}, {1, -1} {-1, 1}: will always result in a value further away from 0.
        // {0, 0}, {-1, 0} and {1, 0} require no intervention
        // For an unsigned number, Sign can be 0 or 1, so we have only 4 scenarios:
        // {0, 0}, {0, 1}, {1, 0}, {1, 1}: All with identical handling as signed values.
        // So, doing the logic to account for all signed cases will also handle unsigned.
        // It is left as an exercise for the compiler to optimise the unsigned case (which a quick check in Godbolt shows that it does,
        // to some extent).
        const auto sign = Sign( b );
        if ( ( a == 0 ) && ( sign != -1 ) )
        {
            // {0, 0}: No intervention required, effectively a no-op
            // {0, 1}: Would cross zero if b is not limited to zero
            b = 0;
        }
        else if ( sign == Sign( a ) )
        {
            // {1, 1} or {-1, -1}: Could cross zero, preserve the sign but limit the magnitude to at most the magnitude of a
            // Cannot use Abs here as Abs(INT32_MIN) will overflow!
            if ( sign == -1 )
            {
                b = Max( a, b );
            }
            else
            {
                // sign == 1, sign cannot be 0 here
                b = Min( a, b );
            }
        }
        else
        {
            // {0, -1}, {1, -1} or {-1, 1}: Will be further away from 0
            // {-1, 0} and {1, 0}: No intervention required
        }
        return a - b;
    }

    inline float Mod( float x, float y )
    {
        return fmodf( x, y );
    }

    float Modf( float value, float& integer );


    inline bool IsFinite( float value )
    {
        // NOTE: This is a sanctioned use of the std namespace (WLF, NE).
        // It is considered low risk, and depending on your Standard Library implementation, it
        // may even be available in the global namespace (but not for all implementations).
        return std::isfinite(value);
    }

    inline bool IsFinite( double value )
    {
        // NOTE: This is a sanctioned use of the std namespace (WLF, NE).
        // It is considered low risk, and depending on your Standard Library implementation, it
        // may even be available in the global namespace (but not for all implementations).
        return std::isfinite( value );
    }

    inline float FiniteOrElse( float value, float otherwise )
    {
        return ( IsFinite( value ) ? value : otherwise );
    }

    inline double FiniteOrElse( double value, double otherwise )
    {
        return ( IsFinite( value ) ? value : otherwise );
    }

    template<typename T>
    constexpr static T Square( T x )
    {
        // WARNING: no overflow prevention
        return x * x;
    }

    uint16_t SquareRoot( uint32_t x );

    inline static float SquareRoot( float x )
    {
        return sqrtf( x );
    }

    inline static double SquareRoot( double x )
    {
        return sqrt( x );
    }

    inline static float CubeRoot( float x )
    {
        return cbrtf( x );
    }

    inline static double CubeRoot( double x )
    {
        return cbrt( x );
    }

    template<typename T>
    static T Cube(T x)
    {
        // WARNING: no overflow prevention
        return x * x * x;
    }

    template<typename T>
    static bool IsPowerOf2( T x )
    {
        return (x && !(x & (x - 1)));
    }

    inline static float Power( float x, float y )
    {
        return powf( x, y );
    }

    inline static float Log( float x )
    {
        return logf( x );
    }

    inline static float Exp( float x )
    {
        return expf( x );
    }

    template<typename T>
    static T LogBase2( T x )
    {
        T v = 0;
        while (x >>= 1) v++;
        return v;
    }

    template<typename T>
    static T Ceil( T num, T div )
    {
        if ( div == 0 )
        {
            return 0;
        }
        else
        {
            return num / div + ( num % div != 0 );
        }
    }

    template<typename T>
    static T Round( T num, T div )
    {
        if ( div == 0 )
        {
            return 0;
        }
        else
        {
            // ( ( ( num % div ) * 2 ) / div) is equivalent to ( remainder/div >= 0.5 ) ? 1 : 0
            return num / div + ( ( ( num % div ) * 2 ) / div );
        }
    }

    /// Divide one number by another.
    /// Rounds to the nearest integer if the type requires it.
    /// May seem strange at first glance but it's useful in templated classes that need
    /// to deal with both integers and floats and want to round integer division
    /// but not floating point.
    ///
    template<typename T>
    T Divide( T num, T div )
    {
        return Round( num, div );
    }

    /// Explicit specialisation to not round floating point numbers
    /// to the nearest integer when dividing.
    ///
    template<>
    inline float Divide( float num, float div )
    {
        return ( div == 0 ) ? 0 : ( num / div );
    }

    /// Explicit specialisation to not round double precision floating point numbers
    /// to the nearest integer when dividing.
    ///
    template<>
    inline double Divide( double num, double div )
    {
        return ( div == 0 ) ? 0 : ( num / div );
    }

    inline int32_t RoundToInt32( float value )
    {
        if ( !IsFinite( value ) )
        {
            return INT32_MAX;
        }
        else if ( value >= INT32_MAX )
        {
            return INT32_MAX;
        }
        else if ( value <= INT32_MIN )
        {
            return INT32_MIN;
        }
        else
        {
            return static_cast<int32_t>( round( value ) );
        }
    }

    /// Test whether two numbers are equal.
    ///
    template<typename T>
    static constexpr bool AreEqual( T a, T b )
    {
        return ( a == b );
    }

    /// Test whether an arbitrary number of numbers are equal.
    ///
    template<typename T, typename ...Ts>
    static constexpr bool AreEqual( T a, T b, Ts... bs )
    {
        // Check whether the first is equal to the second, and the first to the third and onward,
        // recursively until reaching the two argument case.
        // ie : AreEqual( 1, 2, 3 ); => AreEqual( 1 , 2 ) && AreEqual( 1, 3 );
        //    : AreEqual( 1, 2, 3, 4 ); => AreEqual( 1, 2 ) && AreEqual( 1, 3, 4 ); =>
        //      AreEqual( 1, 2 ) && AreEqual( 1 , 3 ) && AreEqual( 1, 4 );
        // ... and so on and so forth...
        return ( AreEqual( a, b ) && AreEqual( a, bs... ) );
    }

}
}
}
