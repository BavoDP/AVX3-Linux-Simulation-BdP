/// A vocabulary wrapper similar to std::optional, with the distinction that a value may not be present because either
/// it may be in an Error state or Not Fitted. Most Code-Gen HJ Types have T::Error and T::NotFitted values to represent
/// this unreliability, so this allows the same semantics on types without this feature built-in.
///

#pragma once

#include "HJDataUtilities/BaseTypes.h"
#include "HJDataUtilities/Convert.h"

namespace HamJet::Data::Utilities
{
    // Empty sentinel types for construction of Discretionary objects in an unpopulated state:
    constexpr struct NotFittedT {} NotFitted;
    constexpr struct ErrorT {} Error;

    template<typename T>
    class Discretionary
    {
    public:
        // Allow HamJet::Data::Utilities::NotFitted or Discretionary<T>::NotFitted (the latter is useful in generic code)
        static constexpr auto NotFitted = HamJet::Data::Utilities::NotFitted;
        static constexpr auto Error = HamJet::Data::Utilities::Error;

        // Default constructible: results in being populated with the Default<T>
        constexpr Discretionary() = default;

        // Implicit conversions are desired here, we want to be able to write `return T{};` or `return HamJet::Data::Utilities::NotFitted;`
        // in the same way we can write `return std::nullopt;` for any optional<T>:
        constexpr Discretionary( T value ) : _value( value ) {}
        constexpr Discretionary( NotFittedT ) : _status( Status::IsNotFitted ) {}
        constexpr Discretionary( ErrorT ) : _status( Status::IsError ) {}

        // Status inspection:
        [[nodiscard]] constexpr bool IsNotFitted() const { return _status == Status::IsNotFitted; }
        [[nodiscard]] constexpr bool IsError() const { return _status == Status::IsError; }
        [[nodiscard]] constexpr bool HasValue() const { return _status == Status::IsOK; }

        // Value access:
        // It is recommended to check HasValue() before accessing Value(), in the same way as std::optional<T>.
        // However if this is ignored, will return Default<T> rather than aborting.
        //
        [[nodiscard]] constexpr T Value() const { return _value; }

        // Same as std::optional::value_or
        [[nodiscard]] constexpr T ValueOr( T fallback ) const { return HasValue() ? Value() : fallback; }

        // Same as std::optional::operator ==
        [[nodiscard]] constexpr bool Equals( T value ) const { return HasValue() && ( Value() == value ); }

        // Same as std::optional::operator !=
        [[nodiscard]] constexpr bool NotEquals( T value ) const { return HasValue() && ( Value() != value ); }

        // Convert this Discretionary object to another Type that has NotFitted and Error semantics.
        // This will usually be an HJ Type with Error and NotFitted sentinel values.
        // Converting between Discretionary<T> and Discretionary<U> is not implemented yet.
        // Returns T::NotFitted when IsNotFitted, T::Error when IsError, or the converted type otherwise.
        template<typename OutT>
        [[nodiscard]] OutT ValueAs() const
        {
            if ( IsNotFitted() )
            {
                return OutT::NotFitted;
            }
            if ( IsError() )
            {
                return OutT::Error;
            }

            // We have a value, so convert it to the Output type
            if constexpr ( std::is_floating_point_v<T> )
            {
                return Convert::FloatTo<OutT>( _value );
            }
            else if constexpr ( std::is_integral_v<T> )
            {
                return Convert::IntegerTo<OutT>( _value );
            }
            else
            {
                // Otherwise assume the source T is a HamJet Numeric Type (or compatible)
                return Convert::TypeToWithSpecialValues<OutT>( _value );
            }
        }

        template<typename OutT>
        [[nodiscard]] OutT ValueAs( OutT fallback ) const { return HasValue() ? ValueAs<OutT>() : fallback; }

    private:
        enum class Status : uint8_t
        {
            IsOK,
            IsNotFitted,
            IsError
        };
        T _value = HamJet::Types::Default<T>();
        Status _status = Status::IsOK;
    };
}