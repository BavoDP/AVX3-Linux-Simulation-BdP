/// A collection of utilities to deal with constant string data.
/// Differs from HamRTime/Utilities/StringHelper as that deals with higher level dynamic string manipulation.
///

#pragma once

#include <stdint.h>
#include "HJDataUtilities/DataHelpers.h"

namespace HamJet {
namespace Data {
namespace Utilities {
namespace String
{
    /// Get the length (not including the null terminator) of the given string literal.
    /// It is recommended to only use this with string literals in a constexpr context,
    /// as it eschews the safety, efficiency and readibility of HamJet::RTE::Utilities::StringHelper
    /// for the benefit of being able to be run at compile time.
    ///
    static constexpr uint32_t Length( const char* pstring )
    {
        return ( ( *pstring != '\0' ) ) ? 1 + Length( pstring + 1 )
                                        : 0;
    }

    /// The base overload of MaximumLength, for when only one string remains.
    /// There is no utility in calling this directly, it is meant to be used
    /// automatically by the templated version.
    ///
    static constexpr uint32_t MaximumLength( const char* pstring )
    {
        return Length( pstring );
    }

    /// Get the maximum length of a set of string literals.
    /// Implemented as a variadic template function.
    /// While this doesn't enforce any type on its own, Ts... need to all be const char*
    /// As with Length, care should be taken to ensure this is called in a constexpr context.
    ///
    /// Example Usage:
    /// // +1 for null terminator
    /// constexpr uint32_t _HTTPRequestBufferSize = 1 +
    ///     MaximumLength( "CONNECT", "DELETE", "GET", "HEAD", "OPTIONS", "PATCH", "POST", "PUT", "TRACE" );
    /// // = 1 + 7;
    ///
    ///
    template<typename... Ts>
    static constexpr uint32_t MaximumLength( const char* pstring, Ts... others )
    {
        return Maximum( Length( pstring ), MaximumLength( others... )  );
    }
}
}
}
}
