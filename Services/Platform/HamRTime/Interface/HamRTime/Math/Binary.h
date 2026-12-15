/// Provides constants and static methods for common binary functions.
///

#pragma once

// Includes
#include <stdint.h>

// Defines

// Types

namespace HamJet::RTE::Math
{

    /// Get the count of set bits in x
    /// Most efficient when most bits are 0
    ///
    template<typename T>
    constexpr T CountSetBits( T x )
    {
        // ( x &= x - 1) will set to zero the least significant non-zero bit,
        // so count the times it takes to reduce x to 0 and that's our number!
        T count = 0;
        while ( x != 0 )
        {
            x &= x - 1;
            count++;
        }
        return count;
    }

    /// Get the index of the least set bit in x,
    /// ie LeastSetBit( 1 << N ) = N
    /// Returns sizeof(T) * 8 when none are set.
    ///
    template<typename T>
    uint8_t LeastSetBit( T x )
    {
        static constexpr uint8_t bitCount = sizeof( T ) * 8;
        T count = 0;
        while ( ( count < bitCount ) &&
                ( ( x & 1 ) != 1 ) )
        {
            x = ( x >> 1 );
            count++;
        }
        return count;
    }

    /// Reverse the bits of x.
    ///
    template<typename T>
    constexpr T ReverseBits( T x )
    {
        constexpr uint8_t bitCount = sizeof( T ) * 8;
        T result = 0;
        for ( uint_fast8_t i = 0; i < bitCount; i++ )
        {
            result = ( result << 1 ) | ( x & 1 );
            x >>= 1;
        }
        return result;
    }

    /// Round the given number of bits up to the next byte boundary (multiple of 8).
    /// If the number of bits is already a multiple of 8, this does nothing.
    /// If the number of bits is 0, this also does nothing (0 is a multiple of 8).
    /// This can be used to calculate the bit-width of byte-aligned serialised fields.
    ///
    constexpr uint32_t RoundBitsToByteBoundary( uint32_t bitCount )
    {
        // Add 7 to guarantee an overshoot to the next byte, then chop off the last 3 bits (the overshoot).
        // There is no real need for the implementation to be so bit-twiddly, but it matches the style in the rest of this file.
        return ( bitCount + 7 ) & ~7;
    }

}
