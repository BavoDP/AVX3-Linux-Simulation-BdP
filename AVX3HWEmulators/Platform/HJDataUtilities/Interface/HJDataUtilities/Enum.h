/// A set of functions for dealing with enum classes in cases
/// where type safety, explicit scoping, and explicit size is desirable,
/// but a less cumbersome way of treating them as integers is also required.
///

#pragma once

#include <stdint.h>
#include <type_traits>

namespace HamJet::Data::Utilities::Enum
{
    /// Cast an enum value to its underlying integral value.
    ///
    template<typename T>
    constexpr auto Value( T enumValue )
    {
        return static_cast<std::underlying_type_t<T>>( enumValue );
    }

    /// Increment a value of an enum class by one.
    ///
    template<typename T>
    void Increment( T& value )
    {
        value = static_cast<T>( Value( value ) + 1 );
    }

    /// Get a mask of type MaskT with the bit specified by the given enum value set.
    ///
    template<typename MaskT, typename T>
    constexpr MaskT BitMask( T value )
    {
        // Worst case for a 64 bit number is a bitshift of 63.
        // If used in a constexpr context, the compiler can catch too large values!
        return ( static_cast<MaskT>( 1 ) << Value( value ) );
    }

    /// Get the 64 bit mask with the bit specified by the given enum value set.
    ///
    template<typename T>
    constexpr uint64_t BitMask64( T value )
    {
        // Worst case for a 64 bit number is a bitshift of 63.
        // If used in a constexpr context, the compiler can catch too large values!
        return BitMask<uint64_t, T>( value );
    }

    /// Get the 16 bit mask with the bit specified by the given enum value set.
    ///
    template<typename T>
    constexpr uint16_t BitMask16( T value )
    {
        // Worst case for a 64 bit number is a bitshift of 15.
        // If used in a constexpr context, the compiler can catch too large values!
        return BitMask<uint16_t, T>( value );
    }
}

