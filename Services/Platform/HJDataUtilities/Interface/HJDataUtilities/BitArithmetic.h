/// Helper functions for bit arithmetic.
/// (Note that <bit> is acceptable/HLDM approved)

#pragma  once

// Includes
#include <stdint.h>
#include <limits>
#include <type_traits>


// Defines & Macros

#define BIT_POSN2( x )  (x & 0x1 ? 0 : 1)
#define BIT_POSN4( x )  (x & 0x3 ? BIT_POSN2( x ) : 2 + BIT_POSN2( x >> 2 ))
#define BIT_POSN8( x )  (x & 0xF ? BIT_POSN4( x ) : 4 + BIT_POSN4( x >> 4 ))
#define BIT_POSN16( x ) (x & 0xFF ? BIT_POSN8( x ) : 8 + BIT_POSN8( x >> 8 ))
#define BIT_POSN32( x ) (x & 0xFFFF ? BIT_POSN16( x ) : 16 + BIT_POSN16( x >> 16 ))

/// Determine the position of the first set Bit
/// ONLY TO BE USED FOR COMPILE-TIME CONSTANTS!!! YOU HAVE BEEN WARNED!!!
template <typename T>
constexpr uint32_t BIT_POSN( T x )
{
    // Needs to be dependent on the template argument to not fire immediately on some compilers.
    // But all instantiations that are not explicitly specialised will fail to compile.
    static_assert( sizeof(T) == 0, "Could not deduce type from T." );
    return UINT32_MAX;
}

// Smallest to biggest ordering so that the compiler chooses the correct specialisation:
template<>
constexpr uint32_t BIT_POSN( uint8_t x ) { return x == 0 ? UINT32_MAX : BIT_POSN8( x ); }

template<>
constexpr uint32_t BIT_POSN( int8_t x ) { return x == 0 ? UINT32_MAX : BIT_POSN8( x ); }

template<>
constexpr uint32_t BIT_POSN( uint16_t x ) { return x == 0 ? UINT32_MAX : BIT_POSN16( x ); }

template<>
constexpr uint32_t BIT_POSN( int16_t x ) { return x == 0 ? UINT32_MAX : BIT_POSN16( x ); }

template<>
constexpr uint32_t BIT_POSN( uint32_t x ) { return x == 0 ? UINT32_MAX : BIT_POSN32( x ); }

template<>
constexpr uint32_t BIT_POSN( int32_t x ) { return x == 0 ? UINT32_MAX : BIT_POSN32( x ); }

#if !defined(__INT32_IS_LONG)
// 08/Mar/2021 TS2020 AX: in the latest RowleySTM32CPUSupport vendor drop, all register bit
// mask definitions have changed to be unsigned long. However, stdint from Rowley Crossworks
// does not have a type definition for unsigned/signed long. Here we explicitly define
// unsigned/signed long parameter for this function to keep the compiler happy.
//
template<>
constexpr uint32_t BIT_POSN( unsigned long x ) { return x == 0 ? UINT32_MAX : BIT_POSN32( x ); }

template<>
constexpr uint32_t BIT_POSN( signed long x ) { return x == 0 ? UINT32_MAX : BIT_POSN32( x ); }
#endif

// Check whether the bit(s) specified by mask are set
#define BIT_IS_SET(x, mask) ( (x & mask) == mask )

// Return the bits specified by mask shifted so that the LSB of mask is the LSB of the returned integer
#define READ_REGISTER(x, mask) ( (x & mask) >> BIT_POSN(mask) )

/// Write a masked set of bits to a specific value, keeping the other bits at their original values
// NOTE - does NOT shift anything
#define WRITE_BITS(x, mask, value) ((x & ~mask) | (value & mask))

// Shift value to the position specified by mask, and set the bits specified by mask
// keeping the other bits at their original values
#define WRITE_BITS_SHIFT(x, mask, value) WRITE_BITS(x, mask, (value << BIT_POSN(mask)))

// Shift value to the position specified by mask and apply the mask
#define SHIFT_AND_MASK(value, mask) ((value << BIT_POSN(mask)) & mask)

// Extract a value from the bits of flag defined by mask
#define EXTRACT_FROM_FLAG(flag, mask) ((flag & mask) >> BIT_POSN(mask))

#define BIT_ID_VALUE(i) (1 << i)
#define BIT_ID_VALUE_UNSIGNED(i) (1u << i)

#if !defined SIGN_EXTEND_INT32
/// Sign-extend a value to 32-bits.
///
/// @param x    value to be sign extended
/// @param n    bit position of sign bit (1 to 32)
///
#define SIGN_EXTEND_INT32(x, n) (int32_t)((x ^ (1UL << (n - 1))) - (1UL << (n - 1)))

/// Sign-extend a value to 64 bits.
///
/// @param x    value to be sign extended
/// @param n    bit position of sign bit (1 to 64)
///
#define SIGN_EXTEND_INT64(x, n) (int64_t)((x ^ (1ULL << (n - 1))) - (1ULL << (n - 1)))

#endif

#define SIGN_TRUNCATE_INT32(x, n) ((int32_t)((x) & ((1U << n) - 1)))
#define SIGN_TRUNCATE_INT64(x, n) ((int64_t)((x) & ((1U << n) - 1)))

namespace HamJet::Data::Utilities
{
    // Width must be equal to or less than sizeof(T)*8, when used in a constexpr context the compiler will catch this.
    template<typename T>
    constexpr T MinimumValueForWidth( uint32_t width )
    {
        if ( width == 0 )
        {
            return 0;
        }

        // Avoid over-shifting by using the numeric_limits when we can:
        if ( width == sizeof( T ) * 8 )
        {
            // PENDING: Due to include ordering, HJHAL-Win32 and Common errors here due to conflict with Win32 min macro.
            // This is poor form on Win32's part, temporary fix is to use extra parentheses here.
            return ( std::numeric_limits<T>::min )( );
        }

        if constexpr ( std::is_signed_v<T> )
        {
            return -1 * ( ( T{ 1 } << ( width - 1 ) ) );
        }
        else
        {
            return 0;
        }
    }

    // Width must be equal to or less than sizeof(T)*8, when used in a constexpr context the compiler will catch this.
    template<typename T>
    constexpr T MaximumValueForWidth( uint32_t width )
    {
        if ( width == 0 )
        {
            return 0;
        }

        // Avoid over-shifting by using the numeric_limits when we can:
        if ( width == sizeof( T ) * 8 )
        {
            // PENDING: Due to include ordering, HJHAL-Win32 and Common errors here due to conflict with Win32 max macro.
            // This is poor form on Win32's part, temporary fix is to use extra parentheses here.
            return ( std::numeric_limits<T>::max )( );
        }

        if constexpr ( std::is_signed_v<T> )
        {
            return ( T{ 1 } << ( width - 1 ) ) - 1;
        }
        else
        {
            return ( T{ 1 } << width ) - 1;
        }
    }
}

// Types

// Global data

// Functions
