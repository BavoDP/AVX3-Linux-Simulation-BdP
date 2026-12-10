/// A re-usable Error type, consisting of an ErrorNo and an optional Diagnostic.
///

#pragma once

#include "HamRTime/ErrorNo.h"

namespace HamJet::RTE::Diagnostics
{
    struct Error
    {
    public:
        /// Default constructor: Everything OK
        ///
        constexpr Error() :
            _value( ErrorNo::ErrorOK ),
            _pwhat( nullptr )
        {}

        /// Explicit constructor from ErrorNo: Default ErrorNo string will be used as the "What".
        /// As this is explicit, there is no risk of accidental assignment when comparing with ErrorNo
        ///
        constexpr explicit Error( ErrorNo error ) :
            _value( error ),
            _pwhat( nullptr )
        {}

        /// Full constructor: ErrorNo + "What".
        /// If the string given is nullptr, the default ErrorNo string will be used.
        /// The Diagnostic must outlive the Error (ideally, be a string literal).
        /// A buffer may be used for formatted strings, however managing lifetimes correctly is left up to the user.
        ///
        constexpr Error( ErrorNo error, const char* pwhat ) :
            _value( error ),
            _pwhat( pwhat )
        {}

        /// Get the ErrorNo.
        /// For comparisons, recommend using the operator overloads.
        /// For comparisons with ErrorOK, recommend using IsOK() or IsError().
        ///
        constexpr ErrorNo Value() const { return _value; }

        /// Get an explanatory string. This may be a reason, a recommendation, or any other user-centric explanation.
        /// This can be relied upon to never be nullptr, in the default case it will return the ErrorNo's "Friendly" name as a string.
        ///
        const char* What() const
        {
            if ( _pwhat == nullptr )
            {
                return ToFriendlyString( _value );
            }

            return _pwhat;
        }

        /// Checks for the basic class of Error condition: OK or Error
        constexpr bool IsOK() const { return ( _value == ErrorNo::ErrorOK ); }
        constexpr bool IsError() const { return !IsOK(); }

        /// Comparisons with ErrorNo.
        /// For comparisons with ErrorOK, recommend using IsOK() or IsError().
        constexpr bool operator==( const ErrorNo& error ) const
        {
            return error == _value;
        }

        constexpr bool operator!=( const ErrorNo& error ) const
        {
            return error != _value;
        }

        /// Forbid comparing Errors directly (should an Error with the same ErrorNo but a different what be considered equal?)
        /// These wouldn't exist even without the =delete, but this is an explicit choice to not implement.
        constexpr bool operator==( const Error& other ) const = delete;
        constexpr bool operator!=( const Error& other ) const = delete;

    private:
        ErrorNo _value = ErrorNo::ErrorOK;
        const char* _pwhat = nullptr;
    };
}