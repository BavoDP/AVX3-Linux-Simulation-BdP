/// Helper macros & functions for working with data.
///
/// NOTE: This file should be kept free of any templates that depend on HamJet::Types - put those in 'Utilities.h' or 'Convert.h'.
/// The intention is for this file to be usable ANYWHERE...
///

#pragma once

// Includes
#include <stdint.h>
#include <cstring>
#include "HamRTime/Architecture.h"


// Defines & Macros

/// Computes the number of elements of an array
#define NUM_ELEMS(a)    ((uint32_t )(sizeof(a) / sizeof(a[0])))
/// Returns the size in bytes of the given field within a structure of the given type
#define SIZE_OF(_type, _field)  ((uint32_t )(sizeof(((_type*)0)->_field)))

/// Returns the given value aligned to the specified boundary.
/// E.g. ALIGN(3, 8) returns 8; ALIGN(15, 4) returns 16
/// ALIGN(0, boundary) always returns 0, 'boundary' cannot be '0'
#define ALIGN(x, boundary)      ((((x) + (boundary) - 1) / (boundary)) * (boundary))


#if ARCHITECTURE_BYTE_ORDER == BYTE_ORDER_LITTLE_ENDIAN

/// Convert a big endian network order sixteen bit integer into host order.
///
constexpr uint16_t NetworkToHostOrderShort( uint16_t value ) { return ((uint8_t)(value >> 8) | ((value << 8) & 0xFF00)); }

/// Convert a host order sixteen bit integer into big endian network order.
/// For 16-bit integers this is actually the same as the inverse
///
constexpr uint16_t HostToNetworkOrderShort( uint16_t value ) { return NetworkToHostOrderShort(value); }

#else
constexpr uint16_t NetworkToHostOrderShort( uint16_t value ) { return value; }
constexpr uint16_t HostToNetworkOrderShort( uint16_t value ) { return value; }
#endif


// Types
namespace HamJet::Data::Utilities
{

    // ======================================== Max / Min Helpers ========================================

    /// Implementation of the trivial case for Maximum
    /// Necessary to allow use of MaximumSizeOf with one argument,
    /// which allows SingleBuilder to use the Builder implementation
    ///
    template <typename T>
    static constexpr T Maximum( T a )
    {
        return a;
    }

    /// The base for the variadic templated Maximum, to find the
    /// maximum of a pair of values.
    ///
    template <typename T>
    static constexpr T Maximum( T a, T b )
    {
        return ( a > b ) ? a : b;
    }

    /// The variadic template implementation to find the maximum of
    /// an arbitrary number of values.
    ///
    template <typename T, typename ... Ts>
    static constexpr T Maximum( T a, Ts... bs )
    {
        return Maximum( a, Maximum( bs... ) );
    }

    /// Get the Maximum Size of a set of Types.
    /// Useful for determining the required memory allocation
    /// for using the placement new operator.
    ///
    template <typename ... Ts>
    static constexpr uint32_t MaximumSizeOf()
    {
        return Maximum( sizeof( Ts )... );
    }

    /// The base for the variadic templated Minimum, to find the
    /// minimum of a pair of values.
    ///
    template <typename T>
    static constexpr T Minimum( T a, T b )
    {
        return ( a < b ) ? a : b;
    }

    /// The variadic template implementation to find the minimum of
    /// an arbitrary number of values.
    ///
    template <typename T, typename ... Ts>
    static constexpr T Minimum( T a, Ts... bs )
    {
        return Minimum( a, Minimum( bs... ) );
    }


    // ======================================== Array Helpers ========================================

    /// Get the index of the first occurrence of b in array a within count (limited to N).
    /// Returns UINT32_MAX if no occurrences are found.
    template <typename T, uint32_t N>
    static uint32_t IndexInArray( const T (&a)[N], const T b, const uint32_t count = N )
    {
        uint32_t last = Minimum( count, N );

        for ( uint32_t i = 0; i < last; i++ )
        {
            if ( a[i] == b )
            {
                return i;
            }
        }
        return UINT32_MAX;
    }

    template <typename T, uint32_t N>
    static void CopyArray( T (&destination)[N], const T (&source)[N] )
    {
        uint32_t itemSize = sizeof( T );
        (void)memmove( destination, source, itemSize * N );
    }

    template <typename T, uint32_t N>
    static bool RemoveIndexFromArray( T (&a)[N], const uint32_t index, const T fill )
    {
        if ( index == ( N - 1 ) )
        {
            // index is the last item
            a[index] = fill;
        }
        else if ( index < ( N - 1 ) )
        {
            // index is valid
            uint32_t itemSize = sizeof( T );
            uint8_t* plocal = reinterpret_cast<uint8_t*>( a ) + ( itemSize * index );

            // Remove by shifting all the others down and filling the end
            (void)memmove( plocal, plocal + itemSize, itemSize * ( N - index ) );
            a[N - 1] = fill;
        }
        else
        {
            // index is invalid
            return false;
        }
        return true;
    }

}
// namespace HamJet::Data::Utilities
