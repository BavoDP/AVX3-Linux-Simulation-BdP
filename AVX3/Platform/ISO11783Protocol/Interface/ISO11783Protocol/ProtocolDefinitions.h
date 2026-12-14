///
/// Defines ISO11783 CAN Address and priority.
///

#pragma once

// Includes
#include <stdint.h>
// Include required Types
#include "ISO11783Types/Types.h"


// Types
namespace HamJet::Protocols::ISO11783Protocol
{
    // PENDING:(WLF:) Make these "enum class"??? And remove the prefixes???
    // I.E. - Address::Global; Priority::P3; etc

    // PENDING: Migrate to ISO11783Types::Address once the SWIG communications boundary supports generated types.
    // Keep this enum/API for existing managed clients; see http://hamctl-reviewboard/reviews/r/5533/.
    /// ISO11783 CAN Address
    enum Address : uint8_t
    {
        /// The first usable address
        AddressFirst = 0,
        /// The last usable address (0xFB)
        AddressLast = 251,

        /// Reserved addresses for system use (252 - 255 [0xFC - 0xFF] = 4 addresses)
        /// Reserved (0xFC)
        AddressReserved = 252,
        /// Reserved2 (0xFD)
        AddressReserved2 = 253,
        /// Null address (0xFE)
        AddressNull = 254,
        /// Global address (0xFF)
        AddressGlobal = 255,

        /// Invalid address for internal use
        AddressInvalid = AddressReserved2
    };
    static const uint16_t AddressNumber = (uint16_t)AddressGlobal + 1u;

    /// ISO11783 CAN priority
    enum Priority : uint8_t
    {
        Priority0,
        PriorityHighest = 0,
        Priority1,
        Priority2,
        Priority3,
        Priority4,
        Priority5,
        Priority6,
        PriorityDefault = 6,
        Priority7,
        PriorityLowest = 7
    };

    // Global data

    // Macros

    // Functions

}

// Required to use these Types with generic code that expects a Code-Gen Enum type.
// Before changes to these functions, the implicit conversion to uint8_t was being silently used.
namespace HamJet::Types
{
    // PENDING: This is the legacy behaviour, should we make this actually check for !Invalid?
    template<>
    inline constexpr bool IsValid( HamJet::Protocols::ISO11783Protocol::Address value ) { return true; }
}
