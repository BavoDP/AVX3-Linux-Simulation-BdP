/// A collection of common conversion functions for Numeric Types
///

#pragma once

// Includes
#include "HamRTime/Math/Arithmetic.h"
#include "HamRTime/Utilities/CheckedFixed.h"
#include "HamRTime/Utilities/StringHelper.h"
#include "HamRTime/Collections/Blob.h"
#include "HamRTime/Compatibility.h"
#include "HJDataUtilities/BaseTypes.h"
#include "HJDataUtilities/Utilities.h"
#include "HJDataUtilities/Enum.h"
#include <optional>


namespace HamJet::Data::Utilities::Convert
{
    // Types

    // Local Functions

    // Global Functions

    // ======================================== "HJ" Type Conversions ========================================

    /// 'Working' functions for conversion operations. It is recommended to not use these directly (hence the namespace)!!!
    ///
    namespace Internal
    {
        /// Rescale a value of one HamJet::Types type to another with all of the right scaling factors and offsets.
        /// Returns true on a successful rescale.
        ///
        /// If clampToRange is true and the magnitude of the value after rescaling is outside the range of ToType, it will set
        /// the result to ToType::Minimum or ToType::Maximum, and will return true.
        /// If clampToRange is false and the magnitude of the value after rescaling is outside the range of ToType, it will set
        /// the result to ToType::Error, and will return false; *UNLESS* ToType does not have an Error value, in which case
        /// result will remain unchanged.
        ///
        /// It is recommended to not use this directly (hence the namespace).
        ///
        template<typename ToType, typename FromType>
        bool RescaleType( FromType value, ToType& result, bool clampToRange )
        {
            using HamJet::RTE::Math::Round;
            bool success = false;
            int64_t scaledValue = Round<int64_t>( ( ( static_cast<int64_t>( value ) + FromType::Offset ) * ( FromType::ScaleDiv * ToType::ScaleMul ) ),
                                                  ( FromType::ScaleMul * ToType::ScaleDiv ) ) - ToType::Offset;
            ToType fallback = result;
            if constexpr ( HasError<ToType>::value )
            {
                fallback = ToType::Error;
            }
            if ( scaledValue > ToType::Maximum )
            {
                result = ( clampToRange ) ? ToType::Maximum : fallback;
                success = clampToRange;
            }
            else if ( scaledValue < ToType::Minimum )
            {
                result = ( clampToRange ) ? ToType::Minimum : fallback;
                success = clampToRange;
            }
            else
            {
                result = ToType{ static_cast<typename ToType::BaseT>( scaledValue ) };
                success = true;
            }
            return success;
        }
    }
    // namespace Internal

    /// Convert a constant (of any Literal Type) to a HamJet::Types type.
    /// It doesn't matter which type (Integer, Float, Double) is used when in
    /// a constant expression because it will all be done at compile time!
    ///
    /// Does not check for finite or out of range of T as:
    /// a) It is difficult to check for isfinite in a constant expression without affecting the normal operation,
    ///    (std::isfinite is usually an optimised built-in)
    /// b) It should be pretty easy to ensure this criteria at the call site anyway, and
    /// c) with C++11 we can only have a single return statement and no variable declarations,
    /// d) and we can't have static asserts either (which would be really nice)!
    ///
    /// If the value is not finite or in range for T, you'll get what you deserve.
    ///
    /// Therefore it is recommended to only use this in constant expressions, and to choose another converter
    /// for use with arbitrary run-time values.
    ///
    /// Example usage:
    /// constexpr Percentage percent = Convert::ConstantTo<Percentage>( 100.0 );
    /// returns 20000
    ///
    template<typename ToType, typename FromType>
    constexpr ToType ConstantTo( FromType value )
    {
        return ToType::FromConstant( value );
    }

    /// Convert an integer to a HamJet::Types type.
    /// If clampToRange is false and the magnitude of the value after scaling is outside the range of T, it will return T::Error.
    /// If clampToRange is true and the magnitude of the value after scaling is outside the range of T, it will return T::Minimum or T::Maximum.
    ///
    /// Example usage:
    /// Percentage percent = Convert::IntegerTo<Percentage>( 100 );
    /// returns 20000
    ///
    template<typename T, typename T::BaseT errorValue = T::Error>
    T IntegerTo( int64_t value, bool clampToRange = false )
    {
        int64_t scaledValue = HamJet::RTE::Math::Round<int64_t>( ( value * T::ScaleMul ), T::ScaleDiv ) - T::Offset;
        if ( scaledValue > T::Maximum )
        {
            // Out of Range High
            return (clampToRange) ? T( T::Maximum ) : T( errorValue );
        }
        else if ( scaledValue < T::Minimum )
        {
            // Out of Range Low
            return (clampToRange) ? T( T::Minimum ) : T( errorValue );
        }
        else
        {
            return T( static_cast<typename T::BaseT>( scaledValue ) );
        }
        return T( errorValue );
    }

    /// Convert a value of one of a HamJet::Types type to an integer of the given integer type with an optional scale.
    /// If the value is not InRange, returns 0.
    /// Note this will likely result in a loss of precision, but can be avoided by specifying an appropriate scale.
    /// If the integer type and/or scale specified is not suitable, this may overflow.
    /// It is the user's responsibility to check that the return type specified will handle all values.
    ///
    /// Example usage:
    /// uint8_t percent = Convert::ToInteger<uint8_t>( Percentage::Maximum );
    /// returns 100
    ///
    /// uint32_t milliseconds = Convert::ToInteger<uint32_t>( Convert::IntegerTo<TimeInterval>( 10 ), 1000 );
    /// returns 10000
    ///
    template<typename ToType, typename FromType>
    ToType ToInteger( FromType value, ToType scale = 1 )
    {
        int64_t returnValue = 0;
        if ( HamJet::Types::IsInRange( value ) )
        {
            returnValue = HamJet::RTE::Math::Round<int64_t>( ( ( value + FromType::Offset ) *  FromType::ScaleDiv * scale ),
                                                             FromType::ScaleMul );
        }
        return static_cast<ToType>( returnValue );
    }

    /// Convert an integer division to a HamJet::Types type.
    /// Useful when the HamJet::Types type has a higher precision than the integer (which is usual) and you don't want to do a float division.
    /// If clampToRange is false and the magnitude of the value after scaling is outside the range of T, it will return T::Error.
    /// If clampToRange is true and the magnitude of the value after scaling is outside the range of T, it will return T::Minimum or T::Maximum.
    ///
    /// Example usage:
    /// Percentage percent = Convert::FractionTo<Percentage>( 100, 2 );
    /// returns 10000
    ///
    template<typename T>
    T FractionTo( int64_t numerator, int64_t divisor, bool clampToRange = false )
    {
        T returnValue = T::Error;
        if ( divisor != 0 )
        {
            int64_t scaledValue = HamJet::RTE::Math::Round<int64_t>( ( numerator * T::ScaleMul ), ( divisor * T::ScaleDiv ) ) - T::Offset;
            if ( scaledValue > T::Maximum )
            {
                // Out of Range High
                returnValue = ( clampToRange ) ? T::Maximum : T::Error;
            }
            else if ( scaledValue < T::Minimum )
            {
                // Out of Range Low
                returnValue = ( clampToRange ) ? T::Minimum : T::Error;
            }
            else
            {
                returnValue = T( static_cast<typename T::BaseT>( scaledValue ) );
            }
        }
        return returnValue;
    }

    /// Convert one HamJet::Types Instance type into another, preserving ::None values. We static_assert that the ToType
    /// is smaller than the FromType to prevent possible loss of information. We return ::None if the passed value is out of range.
    ///
    template<typename ToType, typename FromType>
    ToType InstanceTo( FromType value )
    {
        static_assert( ( ToType::Minimum == 0 ) && ( FromType::Minimum == 0 ) );
        static_assert( static_cast<uint32_t>( ToType::Maximum ) >= static_cast<uint32_t>( FromType::Maximum ) );
        static_assert( ToType::Scale == FromType::Scale );
        static_assert( ( ToType::Offset == 0 ) && ( FromType::Offset == 0 ) );

        if ( value == FromType::None || !value.IsInRange() )
        {
            return ToType::None;
        }
        else
        {
            return ToType( static_cast<typename ToType::BaseT>( value.BaseValue() ) );
        }
    }

    /// Convert one HamJet::Types type into another.
    /// If clampToRange is true (default) and the magnitude of the value after scaling is outside the range of ToType, it will return
    /// ToType::Minimum or ToType::Maximum.
    /// If clampToRange is false and the magnitude of the value after scaling is outside the range of ToType, it will return ToType::Error.
    /// If the FromType value is Out of Range, it will return ToType::Error.
    ///
    /// Example usage:
    /// Signal asSignal = 100 * Signal::Scale;
    /// Percentage asPercent = Convert::TypeTo<Percentage>( asSignal );
    /// returns Percentage::Maximum
    ///
    template<typename ToType, typename FromType>
    ToType TypeTo( FromType value, bool clampToRange = true )
    {
        ToType returnValue = ToType::Error;
        if ( HamJet::Types::IsInRange( value ) )
        {
            (void)Internal::RescaleType<ToType, FromType>( value, returnValue, clampToRange );
        }
        return returnValue;
    }

    /// Convert one HamJet::Types type into another, preserving "Out Of Range" values - both types must have these
    /// If clampToRange is true (default) and the magnitude of the value after scaling is outside the range of ToType, it will return
    /// ToType::Minimum or ToType::Maximum.
    /// If clampToRange is false and the magnitude of the value after scaling is outside the range of ToType, it will return ToType::Error.
    /// If the FromType value is Out of Range, it will return ToType::Error.
    ///
    /// Example usage:
    /// Signal asSignal = 100 * Signal::Scale;
    /// Percentage asPercent = Convert::TypeTo<Percentage>( asSignal );
    /// returns Percentage::Maximum
    ///
    /// PENDING - This could be merged into the regular TypeTo using compile-time conditions to detect what
    ///           special values ToType and FromType have - see http://hamctl-reviewboard/reviews/r/4215/
    /// PENDING: AX: The compile-time conditions are now in HamJet::Data::Utilities. But to merge this into the
    ///          regular TypeTo, we need to make sure the ones have OOR wants OOR conversion.
    ///
    template<typename ToType, typename FromType>
    ToType TypeToWithOutOfRange( FromType value, bool clampToRange = true )
    {
        namespace Utils = HamJet::Data::Utilities;

        // Handle special range values first

        if constexpr ( Utils::HasOutOfRange<FromType>::value && Utils::HasOutOfRange<ToType>::value )
        {
            if ( value == FromType::OutOfRange )
            {
                return ToType::OutOfRange;
            }
        }

        if constexpr ( Utils::HasOutOfRangeLow<FromType>::value && Utils::HasOutOfRangeLow<ToType>::value )
        {
            if ( value == FromType::OutOfRangeLow )
            {
                return ToType::OutOfRangeLow;
            }
        }

        if constexpr ( Utils::HasOutOfRangeHigh<FromType>::value && Utils::HasOutOfRangeHigh<ToType>::value )
        {
            if ( value == FromType::OutOfRangeHigh )
            {
                return ToType::OutOfRangeHigh;
            }
        }

        if constexpr ( Utils::HasInvalidCalibration<FromType>::value && Utils::HasInvalidCalibration<ToType>::value )
        {
            if ( value == FromType::InvalidCalibration )
            {
                return ToType::InvalidCalibration;
            }
        }
        // Handle normal range values
        ToType returnValue = ToType::Error;
        if ( HamJet::Types::IsInRange( value ) )
        {
            (void)Internal::RescaleType<ToType, FromType>( value, returnValue, clampToRange );
        }
        return returnValue;
    }

    /// Convert one HamJet::Types type into another - where ToType doesn't have an Error value
    /// Behaves the same as the regular TypeTo, except that the result is returned by reference
    /// and the return value indicates if the conversion is valid
    ///
    template<typename ToType, typename FromType>
    bool TypeTo( FromType value, ToType& returnValue, bool clampToRange = true )
    {
        bool success = false;
        if ( HamJet::Types::IsInRange( value ) )
        {
            success = Internal::RescaleType( value, returnValue, clampToRange );
        }
        return success;
    }

    /// Convert one HamJet::Types type into another - with a fall-back value to use if the conversion fails
    ///
    /// If clampToRange is true (default) and the magnitude of the value after scaling is outside the range of ToType, it will return
    /// ToType::Minimum or ToType::Maximum.
    /// If clampToRange is false and the magnitude of the value after scaling is outside the range of ToType, it will return the fall-back.
    /// If the FromType value is Out of Range, it will return the fall-back.
    ///
    template<typename ToType, typename FromType>
    ToType TypeToWithFallback( FromType value, ToType fallback, bool clampToRange = true )
    {
        ToType returnValue = fallback;
        if ( HamJet::Types::IsInRange( value ) )
        {
            (void)Internal::RescaleType<ToType, FromType>( value, returnValue, clampToRange );
        }
        return returnValue;
    }


    /// Convert a value of HamJet::Types FromT into a HamJet::Types ToT,
    /// while maintaining the IsValid and IsInRange properties.
    ///
    template<typename ToT, typename FromT>
    ToT TypeToWithSpecialValues( FromT value )
    {
        ToT output = ToT::Error;
        if ( !HamJet::Types::IsValid( value ) )
        {
            output = ToT::Error;
        }
        else if ( !HamJet::Types::IsInRange( value ) )
        {
            output = ToT::NotFitted;
        }
        else
        {
            output = TypeTo<ToT>( value );
        }
        return output;
    }

// PENDING: HLDM #1196: We need to sharpen our Linux GCC makefiles to C++20, but before that this is required to keep it building under C++17.
// The SDU doesn't currently use this function anyway.
#ifndef TOOLCHAIN_LINUX_GCC
    /// Convert a value of type T to its "base type", i.e. some fundamental representation.
    /// For HamJet::Types types (or any other type that has a BaseValue() function), this is obtained via calling BaseValue().
    /// For Flags types (or any other type that has a Value() function), this is obtained via calling Value().
    /// For enums, this is obtained via Enum::Value().
    /// For types with a BaseT typedef (but no BaseValue() function), this is obtained via static_cast<BaseT>(value).
    /// For everything else, this is a no-op. That means native integer and floating point types will just be returned as they are,
    /// which is likely what you want as they are already sufficiently "base".
    /// However, structs and classes that don't contain a BaseValue/Value function or BaseT typedef will also be returned as they are,
    /// so take care with those (and implement something if you find a use case).
    ///
    template<typename T>
    constexpr typename HamJet::Data::Utilities::BaseType<T>::type ToBaseType( T value )
    {
        if constexpr ( HamJet::Data::Utilities::HasBaseValueMethod<T> )
        {
            return value.BaseValue();
        }
        else if constexpr ( HamJet::Data::Utilities::HasValueMethod<T> )
        {
            return value.Value();
        }
        else if constexpr ( HamJet::Data::Utilities::IsEnum<T> )
        {
            return Enum::Value( value );
        }
        else if constexpr ( HamJet::Data::Utilities::HasBaseT<T> )
        {
            return static_cast<typename T::BaseT>( value );
        }
        else
        {
            // No-op:
            return value;
        }
    }
#endif

    // ======================================== Fixed-Point Conversions ========================================

    /// Convert a CheckedFixed32 to a HamJet::Types type.
    /// Will keep error values and will clamp to the Nominal Limits.
    ///
    /// Example usage:
    /// CheckFixed32 value( 50, 100);
    /// Signal input = Convert::CheckedFixed32To<Signal>( value );
    /// returns 10000
    ///
    template<typename T>
    T CheckedFixed32To( HamJet::RTE::Utilities::CheckedFixed32 value )
    {
        T returnValue;
        if ( value.Flags() != HamJet::RTE::Utilities::CheckedFixed32::StatusFlags::Valid )
        {
            returnValue = T::Error;
        }
        else
        {
            returnValue = T( value.AsInt32( T::NominalMaximum ) );
        }
        return returnValue;
    }

    /// Convert a value of a HamJet::Types type to a CheckFixed32. Will keep error values.
    /// It attempts to use the Nominal Limits as the base, which means that it only works with
    /// types based on Percentages.
    ///
    /// Example usage:
    /// CheckFixed32 value = Convert::ToCheckFixed32( Signal::Maximum );
    /// returns CheckFixed32( 24000, 20000 )
    ///
    template<typename T>
    HamJet::RTE::Utilities::CheckedFixed32 ToCheckedFixed32( T value )
    {
        T nominalMaximum = T::NominalMaximum;
        HamJet::RTE::Utilities::CheckedFixed32 output( 0, nominalMaximum );
        if ( HamJet::Types::IsInRange( value ) )
        {
            output = HamJet::RTE::Utilities::CheckedFixed32( value, nominalMaximum );
        }
        else
        {
            output.SetFlags( HamJet::RTE::Utilities::CheckedFixed32::StatusFlags::Error );
        }
        return output;
    }


    // ======================================== Floating-Point Conversions ========================================

    /// 'Working' functions for conversion operations. It is recommended to not use these directly (hence the namespace)!!!
    ///
    namespace Internal
    {
        /// Convert a value of one of a HamJet::Types type to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        /// It is recommended to not use this directly (hence the namespace).
        ///
        template<typename FloatT, typename T>
        FloatT ToFloatingPoint( T value, FloatT fallback )
        {
            FloatT returnValue = fallback;
            if ( HamJet::Types::IsInRange( value ) )
            {
                returnValue = ( ( static_cast<FloatT>( value ) + static_cast<FloatT>( T::Offset ) ) * static_cast<FloatT>( T::ScaleDiv ) /
                    static_cast<FloatT>( T::ScaleMul ) );
            }
            return returnValue;
        }

        template<typename T, typename FloatT>
        std::optional<T> FloatingPointTo( FloatT value, bool clampToRange )
        {
            if ( !HamJet::RTE::Math::IsFinite( value ) )
            {
                return std::nullopt;
            }

            FloatT scaledValue = ( ( value * T::ScaleMul ) / T::ScaleDiv ) - T::Offset;
            if ( scaledValue > (FloatT)T::Maximum )
            {
                // Out of Range High
                return ( clampToRange ) ? T{ T::Maximum } : std::optional<T>{};
            }
            else if ( scaledValue < (FloatT)T::Minimum )
            {
                // Out of Range Low
                return( clampToRange ) ? T{ T::Minimum } : std::optional<T>{};
            }
            else
            {
                return T( static_cast<typename T::BaseT>( scaledValue >= 0 ? scaledValue + 0.5f : scaledValue - 0.5f ) );
            }
        }
    }
    // namespace Internal

    /// Convert a float to a HamJet::Types type.
    /// If clampToRange is false and the magnitude of the value after scaling is outside the range of T, it will return T::Error.
    /// If clampToRange is true and the magnitude of the value after scaling is outside the range of T, it will return T::Minimum or T::Maximum.
    /// If the value is not finite, it will return T::Error.
    ///
    /// Example usage:
    /// Percentage percent = Convert::FloatTo<Percentage>( 100.0f );
    /// returns 20000
    ///
    template<typename T>
    T FloatTo( float value, bool clampToRange=false, T fallback=T::Error )
    {
        return Internal::FloatingPointTo<T>( value, clampToRange ).value_or( fallback );
    }

    /// Convert a value of one of a HamJet::Types type to float.
    /// If the value is not InRange, returns NAN.
    ///
    /// Example usage:
    /// float percent = Convert::ToFloat( Percentage::Maximum );
    /// returns 100.0f
    ///
    template<typename T>
    float ToFloat( T value, float fallback=NAN ) { return Internal::ToFloatingPoint<float, T>( value, fallback ); }

    /// Convert a value of one of a HamJet::Types type to double.
    /// If the value is not InRange, returns HUGE_VAL.
    ///
    /// Example usage:
    /// double percent = Convert::ToDouble( Percentage::Maximum );
    /// returns 100.0
    ///
    template<typename T>
    double ToDouble( T value, double fallback=HUGE_VAL ) { return Internal::ToFloatingPoint<double, T>( value, fallback ); }

    /// Convert a double to a HamJet::Types type.
    /// If clampToRange is false and the magnitude of the value after scaling is outside the range of T, it will return T::Error.
    /// If clampToRange is true and the magnitude of the value after scaling is outside the range of T, it will return T::Minimum or T::Maximum.
    /// If the value is not finite, it will return T::Error.
    ///
    /// Example usage:
    /// Percentage percent = Convert::DoubleTo<Percentage>( 100.0 );
    /// returns 20000
    ///
    template<typename T>
    T DoubleTo( double value, bool clampToRange=false, T fallback=T::Error )
    {
        return Internal::FloatingPointTo<T>( value, clampToRange ).value_or( fallback );
    }


    // ======================================== Scaled Conversions ========================================

    /// 'Working' functions for conversion operations. It is recommended to not use these directly (hence the namespace)!!!
    ///
    namespace Internal
    {
        /// Intended for internal use by the ScaleTo<>() functions.
        /// This is just the raw mathematics of the scale operation. Done in int64_t to avoid overflow.
        ///
        /// It is recommended to not use this directly (hence the namespace).
        ///
        template<typename ToT, typename FromT>
        int64_t ScaleOperation( FromT value, FromT fromLowPoint, FromT fromHighPoint, ToT toLowPoint, ToT toHighPoint )
        {
            using HamJet::RTE::Math::Divide;
            // Use int64_t as a precaution to avoid overflow
            int64_t workingValue = value;
            int64_t fromSpan = ( fromHighPoint - fromLowPoint );
            int64_t toSpan = ( toHighPoint - toLowPoint );
            workingValue -= fromLowPoint;
            workingValue *= toSpan;
            workingValue = Divide<int64_t>( workingValue, fromSpan );
            workingValue += toLowPoint;

            return workingValue;
        }

        /// Get the value that will result in the Minimum value of the "to" type, given the low and high points for both types.
        /// Clamping to this value before scaling will guarantee an In-Range result.
        /// Only works with HamJet Types ToT.
        ///
        /// It is recommended to not use this directly (hence the namespace).
        ///
        template<typename ToT, typename FromT>
        int64_t PreScaleLowerLimit( FromT fromLowPoint, FromT fromHighPoint, ToT toLowPoint, ToT toHighPoint )
        {
            // Note the swapping of FromT and ToT in the template arguments.
            // We are trying to find which value of FromT that corresponds to ToT::Minimum
            // with the given scale.
            return ScaleOperation<FromT, ToT>( ToT::Minimum,
                toLowPoint, toHighPoint,
                fromLowPoint, fromHighPoint );
        }

        /// Get the value that will result in the Maximum value of the "to" type, given the low and high points for both types.
        /// Clamping to this value before scaling will guarantee an In-Range result.
        /// Only works with HamJet Types ToT.
        ///
        /// It is recommended to not use this directly (hence the namespace).
        ///
        template<typename ToT, typename FromT>
        int64_t PreScaleUpperLimit( FromT fromLowPoint, FromT fromHighPoint, ToT toLowPoint, ToT toHighPoint )
        {
            // Note the swapping of FromT and ToT in the template arguments.
            // We are trying to find which value of FromT that corresponds to ToT::Maximum
            // with the given scale.
            return ScaleOperation<FromT, ToT>( ToT::Maximum,
                toLowPoint, toHighPoint,
                fromLowPoint, fromHighPoint );
        }

        /// Perform a scaling operation on two HamJet types.
        /// The result is guaranteed to be In-Range if the value given is In-Range.
        /// Works correctly with over-saturated types, and will clamp if the value is too large for the total range of ToT.
        /// Only works with HamJet Types ToT AND FromT.
        ///
        /// It is recommended to not use this directly (hence the namespace).
        ///
        template<typename ToT, typename FromT>
        ToT ScaleTypeTo( FromT value, FromT fromLowPoint, FromT fromHighPoint, ToT toLowPoint, ToT toHighPoint )
        {
            // Figure out the limits to guarantee an In-Range result.
            int64_t lowerLimit = Internal::PreScaleLowerLimit<ToT, FromT>( fromLowPoint, fromHighPoint,
                toLowPoint, toHighPoint );
            int64_t upperLimit = Internal::PreScaleUpperLimit<ToT, FromT>( fromLowPoint, fromHighPoint,
                toLowPoint, toHighPoint );

            // These casts are guaranteed to be safe as long as the value was in range for FromT.
            if ( value < lowerLimit )
            {
                value = FromT( static_cast<typename FromT::BaseT>( lowerLimit ) );
            }
            else if ( value > upperLimit )
            {
                value = FromT( static_cast<typename FromT::BaseT>( upperLimit ) );
            }
            else
            {
                // The value is already fine
            }
            // Clamping to range above means the result should be In-Range of ToT.
            return ToT( static_cast<typename ToT::BaseT>( ScaleOperation<ToT, FromT>( value,
                fromLowPoint, fromHighPoint,
                toLowPoint, toHighPoint ) ) );
        }

        // PENDING: AX: NOTE that I didn't add the OOR High/Low handling in the ScaleTypeTo function above.
        //              Changing that needs to go over all the usages to make sure the ones can have OOR handling
        //              wants OOR handling.
        template<typename ToT, typename FromT>
        ToT ScaleTypeToWithOutOfRangeHighLow( FromT value, FromT fromLowPoint, FromT fromHighPoint, ToT toLowPoint, ToT toHighPoint )
        {
            // Figure out the limits
            int64_t lowerLimit = Internal::PreScaleLowerLimit<ToT, FromT>( fromLowPoint, fromHighPoint,
                                                                           toLowPoint, toHighPoint );
            int64_t upperLimit = Internal::PreScaleUpperLimit<ToT, FromT>( fromLowPoint, fromHighPoint,
                                                                           toLowPoint, toHighPoint );

            // Set OOR High/Low if outside of the limit
            if ( value < lowerLimit )
            {
                return ToT::OutOfRangeLow;
            }
            else if ( value > upperLimit )
            {
                return ToT::OutOfRangeHigh;
            }
            else
            {
                // Clamping to range above means the result should be In-Range of ToT.
                return ToT( static_cast<typename ToT::BaseT>( ScaleOperation<ToT, FromT>( value,
                                                                                          fromLowPoint, fromHighPoint,
                                                                                          toLowPoint, toHighPoint ) ) );
            }
        }
    }
    // namespace Internal

    /// Scale a value in one type to an integer, with explicit low and high points for both the "from" type and
    /// the integer result.
    /// Sets Error values to the given low point of the integer result
    /// and will clamp where an In-Range value would result in an Out-Of-Range result.
    ///
    /// ToT must be an integer type, while FromT must be a HamJet type.
    ///
    /// E.g.: uint16_t dacValue = Utilities::ScaleToInteger<uint16_t, Voltage>( 500, 0, 5000, 0, 0xFFFF );
    /// returns 409 (which will be the DAC value to achieve 500mV on a 0-5V DAC)
    ///
    template<typename ToT, typename FromT>
    ToT ScaleToInteger( FromT value, FromT fromLowPoint, FromT fromHighPoint, ToT toLowPoint, ToT toHighPoint )
    {
        if ( !HamJet::Types::IsInRange( value ) )
        {
            return toLowPoint;
        }

        // ClampToRange before scaling to avoid overflow from too high or low value.
        // Don't allow over-saturation of Integers as the limits may very well be the numeric limits
        // of the type.
        value = ClampToRange( value, fromLowPoint, fromHighPoint );
        // Just use the raw numerical scale operation here.
        return static_cast<ToT>( Internal::ScaleOperation<ToT, FromT>( value,
                                                                       fromLowPoint, fromHighPoint,
                                                                       toLowPoint, toHighPoint ) );
    }

    /// Scale a value in one type to another, with explicit low and high points for both the "from" type and
    /// the "to" type.
    /// Preserves/Escalates Out-Of-Range values to Error and will clamp where an In-Range value
    /// would result in an Out-Of-Range result.
    ///
    /// Both ToT and FromT must be HamJet Types.
    ///
    /// E.g.: TemperatureBipolarShortish temperature = Utilities::ScaleTo<TemperatureBipolarShortish, Voltage>( 500, 0, 1000, 0, 100 );
    /// returns TemperatureBipolarShortish(50)
    ///
    template<typename ToT, typename FromT>
    ToT ScaleTo( FromT value, FromT fromLowPoint, FromT fromHighPoint, ToT toLowPoint, ToT toHighPoint )
    {
        // Preserve/Escalate Out-Of-Range values to Error
        if ( !HamJet::Types::IsInRange( value ) )
        {
            return ToT::Error;
        }

        // ClampToRange before scaling to avoid overflow from too high or low value.
        // Don't allow over-saturation of Integers as the limits may very well be the numeric limits
        // of the type.
        value = ClampToRange( value, fromLowPoint, fromHighPoint );
        // Just use the raw numerical scale operation here.
        return Internal::ScaleTypeTo<ToT, FromT>( value,
                                                  fromLowPoint, fromHighPoint,
                                                  toLowPoint, toHighPoint );
    }

    /// Scale a value in one type to another, with explicit low and high points for the "from" type.
    /// Preserves/Escalates Out-Of-Range values to Error and will clamp where an In-Range value
    /// would result in an Out-Of-Range result.
    ///
    /// This overload is a short-cut for when the desired range of the "to" type is just its Nominal range.
    /// Both ToT and FromT must be HamJet Types.
    ///
    /// This can be used to convert from a value with a context specific range different to its
    /// nominal range (e.g, a Voltage between 0.5 and 4.5V), to a value that is usually defined by
    /// its nominal range (e.g, Signal).
    ///
    /// E.g.: ScaleTo<Signal, Voltage>( 4500, 500, 4500 );
    /// Returns Signal(20000) (100%)
    ///
    template<typename ToT, typename FromT>
    ToT ScaleTo( FromT value, FromT fromLowPoint, FromT fromHighPoint )
    {
        // Preserve/Escalate Out-Of-Range values to Error
        if ( !HamJet::Types::IsInRange( value ) )
        {
            return ToT::Error;
        }
        return Internal::ScaleTypeTo<ToT, FromT>( value,
                                                  fromLowPoint, fromHighPoint,
                                                  ToT::NominalMinimum, ToT::NominalMaximum );
    }

    /// Scale a value in one type to another, with explicit high and low points for the "to" type.
    /// Preserves/Escalates Out-Of-Range values to Error and will clamp where an In-Range value
    /// would result in an Out-Of-Range result.
    ///
    /// This overload is a short-cut for when the desired range of the "from" type is just its Nominal range.
    /// Both ToT and FromT must be HamJet Types.
    ///
    /// This can be used to convert from a value that is usually defined by its nominal range (e.g, Signal)
    /// to a value with a range different to its nominal range (e.g, Voltage).
    ///
    /// E.g.: Utilities::ScaleTo<Voltage, Signal>( 20000, 500, 4500 );
    /// Returns Voltage(4500) (4.5V)
    ///
    template<typename ToT, typename FromT>
    ToT ScaleTo( FromT value, ToT toLowPoint, ToT toHighPoint )
    {
        // Preserve/Escalate Out-Of-Range values to Error
        if ( !HamJet::Types::IsInRange( value ) )
        {
            return ToT::Error;
        }
        return Internal::ScaleTypeTo<ToT, FromT>( value,
                                                  FromT::NominalMinimum, FromT::NominalMaximum,
                                                  toLowPoint, toHighPoint );
    }

    /// Scale a value in one type to another, with ALL low and high points as Nominal Maximum.
    /// Preserves/Escalates Out-Of-Range values to Error and will clamp where an In-Range value
    /// would result in an Out-Of-Range result.
    ///
    /// This overload is a short-cut for when the desired range of BOTH the "to" and "from" types are just the Nominal range.
    /// Both ToT and FromT must be HamJet Types.
    ///
    /// E.g.: ScaleTo<Voltage, Signal>( 10000 );
    /// Returns Voltage(32750) (32.75 V = 50% of Maximum 65.5 V)
    ///
    template<typename ToT, typename FromT>
    ToT ScaleTo( FromT value )
    {
        // Preserve/Escalate Out-Of-Range values to Error
        if ( !HamJet::Types::IsInRange( value ) )
        {
            return ToT::Error;
        }
        return Internal::ScaleTypeTo<ToT, FromT>( value,
                                                  FromT::NominalMinimum, FromT::NominalMaximum,
                                                  ToT::NominalMinimum, ToT::NominalMaximum );
    }

    /// Scale a value to another of the same type,
    /// but with reduced range given by a low and a high point.
    /// Preserves Error values.
    /// T must be a HamJet Type.
    ///
    /// E.g.: Percentage output = ScaleToReducedRange<Percentage>( 10000, 250, 750 );
    /// returns 500 (halfway between 250 and 750)
    ///
    template<typename T>
    T ScaleToReducedRange( T value, T lowPoint, T highPoint )
    {
        // Preserve Error values
        if ( !HamJet::Types::IsInRange( value ) )
        {
            return value;
        }

        return Internal::ScaleTypeTo<T, T>( value,
                                            T::NominalMinimum, T::NominalMaximum,
                                            lowPoint, highPoint );
    }

    /// ScaleToReducedRange but it can handle the inversion by itself.
    ///
    /// E.g.: Percentage output = ScaleToReducedRange<Percentage>( 2000, 10000, 0 );
    /// returns 9000 (10% from 10000 to 0)
    ///
    template<typename T>
    T ScaleToReducedRangeWithAutoInversion( T value, T lowPoint, T highPoint, T defaultValue )
    {
        // Cannot scale. Return default.
        if ( !HamJet::Types::IsInRange( value ) ||
             !HamJet::Types::IsInRange( lowPoint ) ||
             !HamJet::Types::IsInRange( highPoint ) )
        {
            return defaultValue;
        }

        bool isInverted = lowPoint > highPoint;
        return isInverted ? Internal::ScaleTypeTo<T, T>( static_cast<T>( (T::NominalMinimum + T::NominalMaximum ) - value ), T::NominalMinimum, T::NominalMaximum, highPoint, lowPoint )
                          : Internal::ScaleTypeTo<T, T>( value, T::NominalMinimum, T::NominalMaximum, lowPoint, highPoint );
    }

    /// Scale a value in a reduced range to the full nominal range of the type,
    /// from a value scaled between the low and high points.
    /// Preserves Error values.
    /// T must be a HamJet Type.
    ///
    /// E.g.: Percentage output = ScaleToNominalRange<Percentage>( 500, 250, 750 );
    /// returns 10000 (50%)
    ///
    template<typename T>
    T ScaleToNominalRange( T value, T lowPoint, T highPoint )
    {
        // Preserve Error values
        if ( !HamJet::Types::IsInRange( value ) )
        {
            return value;
        }

        return Internal::ScaleTypeTo<T, T>( value,
                                            lowPoint, highPoint,
                                            T::NominalMinimum, T::NominalMaximum );
    }

    /// Scale a value from the Nominal range of one type to a defined range of another type, with optional "Inversion" and a fallback
    /// value if the input is Out-Of-Range.
    /// 'Inversion' in this case means that the input is subtracted from `FromT::NominalMaximum` before scaling.
    /// So a value of `FromT::NominalMaximum` would scale to `minimumOutput` with inversion; or `maximumOutput` without.
    ///
    /// Both ToT and FromT must be HamJet Types.
    ///
    /// PENDING: FiFi: Potentially we can move the usages of this to the one with auto inversion.
    ///                But this requires changes to the upstream code. Remove this comment when inversion is added to all throttle actuators.
    template<typename ToT, typename FromT>
    ToT ScaleTo( FromT value, ToT minimum, ToT maximum, bool isInverted, ToT defaultValue )
    {
        if ( HamJet::Types::IsInRange( value ) )
        {
            auto actual = isInverted ? static_cast<FromT>( ( FromT::NominalMinimum + FromT::NominalMaximum ) - value ) : value;
            // Get the Output in terms of the provided points
            return ScaleTo<ToT>( actual, minimum, maximum );
        }
        return defaultValue;
    }

    /// Same as ScaleTo with isInverted above, but this can handle the inversion by itself.
    /// Inversion means minimum is greater than maximum.
    ///
    template<typename ToT, typename FromT>
    ToT ScaleToWithAutoInversion( FromT value, ToT minimum, ToT maximum, ToT defaultValue )
    {
        if ( HamJet::Types::IsInRange( value ) &&
             HamJet::Types::IsInRange( minimum ) &&
             HamJet::Types::IsInRange( maximum ) )
        {
            bool isInverted = ( minimum > maximum );
            // Get the Output in terms of the provided points:
            return isInverted ? ScaleTo<ToT>( static_cast<FromT>( ( FromT::NominalMinimum + FromT::NominalMaximum ) - value ), maximum, minimum)
                              : ScaleTo<ToT>( value, minimum, maximum );
        }
        return defaultValue;
    }

    /// The opposite of ScaleToWithAutoInversion above + OOR High/Low handling for the ToType.
    ///
    template<typename ToT, typename FromT>
    ToT ScaleToWithAutoInversion( FromT value, FromT min, FromT max )
    {
        if ( HamJet::Types::IsInRange( min ) &&
             HamJet::Types::IsInRange( max ) &&
             HamJet::Types::IsInRange( value ) )
        {
            ToT scaledValue = ToT::Error;
            if ( bool inverted = ( min > max );
                 inverted )
            {
                if constexpr ( HasOutOfRangeHighLow<ToT>::value )
                {
                    scaledValue = Internal::ScaleTypeToWithOutOfRangeHighLow<ToT>( value, max, min, ToT::NominalMinimum, ToT::NominalMaximum );
                    if ( scaledValue == ToT::OutOfRangeHigh )
                    {
                        scaledValue = ToT::OutOfRangeLow;
                    }
                    else if ( scaledValue == ToT::OutOfRangeLow )
                    {
                        scaledValue = ToT::OutOfRangeHigh;
                    }
                    else
                    {
                        // Nothing. Inversion of in range value is handled below
                    }
                }
                else
                {
                    scaledValue = Internal::ScaleTypeTo<ToT>( value, max, min, ToT::NominalMinimum, ToT::NominalMaximum );
                }

                if ( HamJet::Types::IsInRange( scaledValue ) )
                {
                    scaledValue = ToT( ToT::NominalMinimum + ToT::NominalMaximum) - scaledValue;
                }
                else
                {
                    // Nothing. Default to Error.
                }
            }
            else
            {
                if constexpr ( HasOutOfRangeHighLow<ToT>::value )
                {
                    scaledValue = Internal::ScaleTypeToWithOutOfRangeHighLow<ToT>( value, min, max, ToT::NominalMinimum, ToT::NominalMaximum );
                }
                else
                {
                    scaledValue = Internal::ScaleTypeTo<ToT>( value, min, max, ToT::NominalMinimum, ToT::NominalMaximum );
                }
            }
            return scaledValue;
        }
        return ToT::Error;
    }

    /// Scale from one type to another using a scaling consisting of a gain and an offset,
    /// e.g. in the form "scaled = m.x + c" where m is the gain and c is the offset.
    ///
    /// In case of the scaled value is outside of the range of ToT, will be set to ToT::Error
    /// ToT must be a HamJet type. FromT must just be convert-able to int.
    /// Gain is expected to be expressed in the physical units of FromT and ToT
    /// For example, if FromT = HJTypes::Voltage and ToT = HJTypes::Temperature then gain should
    /// be "Degrees per Volt" (and NOT "Degrees per milli-Volt")
    ///
    /// E.g.: TemperatureBipolarShortish output = ScaleTo<TemperatureBipolarShortish, Voltage, GainSuperHighLong>( 1000, 10, 5 )
    /// returns 15 (15 degC)
    ///
    template<typename ToT, typename FromT, typename GainT>
    ToT ScaleToWithGainAndOffset( FromT value, GainT gain, ToT offset )
    {
        ToT scaledValue;
        int64_t scaledInt = HamJet::RTE::Math::Divide<int64_t>( (int64_t) value * gain, GainT::Scale );
        scaledInt = HamJet::RTE::Math::Divide<int64_t>( scaledInt * ToT::ScaleMul * FromT::ScaleDiv, ToT::ScaleDiv * FromT::ScaleMul );
        scaledInt += offset;
        if ( ( scaledInt > ToT::Maximum ) || ( scaledInt < ToT::Minimum ) )
        {
            scaledValue = ToT::Error;
        }
        else
        {
            scaledValue = static_cast<typename ToT::BaseT>( scaledInt );
        }
        return scaledValue;
    }


    // ======================================== Arithmetic Conversions ========================================

    /// Transforms a bipolar type into a unipolar type, clamping to the nominal maximum of FromT.
    /// The return value is scaled such that 0% is at FromT::NominalMinimum and 100% is at FromT::NominalMaximum.
    ///
    template<typename ToT, typename FromT>
    ToT Depolarise( FromT value )
    {
        // Perform NotFitted handling for types that have it before doing anything else.
        // If either one does not, it will be converted to ToT::Error below.
        if constexpr ( HamJet::Data::Utilities::HasNotFitted<ToT>::value && HamJet::Data::Utilities::HasNotFitted<FromT>::value )
        {
            if ( value == FromT::NotFitted )
            {
                return ToT::NotFitted;
            }
        }

        ToT returnValue = ToT::Error;
        if ( HamJet::Types::IsInRange( value ) )
        {
            if ( value >= FromT::NominalMaximum )
            {
                returnValue = ToT::NominalMaximum;
            }
            else if ( value <= FromT::NominalMinimum )
            {
                returnValue = ToT::NominalMinimum;
            }
            else
            {
                returnValue = ScaleTo<ToT, FromT>( value,
                                                   static_cast<ToT>( ToT::NominalMinimum ),
                                                   static_cast<ToT>( ToT::NominalMaximum ) );
            }
        }
        return returnValue;
    }

    /// Transforms a Unipolar type into a Bipolar type, clamping to the nominal maximum of FromT.
    /// The return value is scaled such that -100% is at FromT::NominalMinimum and 100% is at FromT::NominalMaximum.
    ///
    template<typename ToT, typename FromT>
    ToT Polarise( FromT value )
    {
        // Yes - this actually works. And we Unit-Test it to prove it.
        // Walk it through if you don't believe me.
        return Depolarise<ToT, FromT>( value );
    }

    /// Transforms a bipolar type into a unipolar type by taking the absolute value
    /// Preserves NotFitted special values - any other non-in range value is converted to ToT::Error
    ///
    template<typename ToT, typename FromT>
    ToT Abs( FromT value )
    {
        ToT returnValue = ToT::Error;

        if ( value == FromT::NotFitted )
        {
            returnValue = ToT::NotFitted;
        }
        else
        {
            // Let TypeTo handle converting out of range values to Error
            returnValue = TypeTo<ToT>( HamJet::RTE::Math::Abs( value ), false );
        }
        return returnValue;
    }

    /// Multiply two values of arbitrary (potentially different) types, with a conversion to a specified result type.
    /// Results will be rounded to the nearest representable value, and may be clamped to the range of the result type if required.
    /// It is up to the user to provide a dimensionally correct result type.
    /// The result will be nullopt if either value given is not InRange.
    ///
    template<typename ToT, typename FromA, typename FromB>
    std::optional<ToT> MultiplyTo( FromA a, FromB b, bool clampToRange = false )
    {
        std::optional<ToT> result{};
        if ( HamJet::Types::IsInRange( a ) && HamJet::Types::IsInRange( b ) )
        {
            float afloat = ToFloat( a );
            float bfloat = ToFloat( b );
            result = Internal::FloatingPointTo<ToT>( afloat * bfloat, clampToRange );
        }
        return result;
    }

    /// Multiply two values of arbitrary (potentially different) types, with a conversion to a specified result type.
    /// This will raise a compiler error if the ranges of the two "From" Types, when multiplied, exceed the range of the "To" type.
    /// Therefore, there is no need to specify "clampToRange", two InRange values will always result in an InRange result.
    /// If either value is out of range, the result will still be nullopt.
    ///
    /// Results will be rounded to the nearest representable value.
    /// It is up to the user to provide a dimensionally correct result type.
    ///
    template<typename ToT, typename FromA, typename FromB>
    std::optional<ToT> MultiplyToWithGuaranteedRange( FromA a, FromB b )
    {
        static_assert( ( FromA{ FromA::Maximum }.ToFloat() * FromB{ FromB::Maximum }.ToFloat() ) <= ToT{ ToT::Maximum }.ToFloat(),
                       "Target type is too small - FromA::Maximum * FromB::Maximum > ToT::Maximum!" );
        static_assert( ( FromA{ FromA::Minimum }.ToFloat() * FromB{ FromB::Minimum }.ToFloat() ) >= ToT{ ToT::Minimum }.ToFloat(),
                       "Target type is too small - FromA::Minimum * FromB::Minimum < ToT::Minimum!" );
        return MultiplyTo<ToT>( a, b, false );
    }

    /// Divide two values of arbitrary (potentially different) types, with a conversion to a specified result type.
    /// Results will be rounded to the nearest representable value, and may be clamped to the range of the result type if required.
    /// It is up to the user to provide a dimensionally correct result type.
    /// Division by 0 is defined to result in 0 rather than UB. It is up to the user to prevent this if this is undesirable.
    ///
    template<typename ToT, typename FromA, typename FromB>
    std::optional<ToT> DivideTo( FromA a, FromB b, bool clampToRange = false )
    {
        std::optional<ToT> result{};
        if ( HamJet::Types::IsInRange( a ) && HamJet::Types::IsInRange( b ) )
        {
            float aFloat = ToFloat( a );
            float bFloat = ToFloat( b );
            result = Internal::FloatingPointTo<ToT>( HamJet::RTE::Math::Divide( aFloat, bFloat ), clampToRange );
        }
        return result;
    }

    // ======================================== String Conversions ========================================

    enum class UnitsInclusion
    {
        // Don't add any units
        Exclude,
        // Include units
        Include,
        // Use the ASCII variant of the units
        IncludeASCII,
    };

    /// 'Working' functions for conversion operations. It is recommended to not use these directly (hence the namespace)!!!
    ///
    namespace Internal
    {
        /// Intended for internal use by the ToString<>() functions.
        ///
        /// It is recommended to not use this directly (hence the namespace).
        ///
        /// Relies on the functionality of:
        /// HJTypes ToString()
        /// Convert::ToFloat(...)
        /// Convert::ToInteger(...)
        /// StringHelper::Format(...)
        /// StringHelper::Concatenate(...)
        /// It is the user's responsibility to confirm the correctness of types and arguments passed to this function
        ///
        template<typename T>
        static void BuildValueString( T value, char* pbuffer, uint32_t bufferSize,
                                      uint_fast8_t decimalPlaces, UnitsInclusion unitsInclusion )
        {
            if ( pbuffer != nullptr )
            {
                // Check if the Type has possible decimal places to convert to float and we need to display decimal places
                if ( ( T::ScaleMul > 1 ) && ( decimalPlaces > 0 ) )
                {
                    // Format the desired decimal places float format string
                    char floatFormat[5];
                    HamJet::RTE::Utilities::StringHelper::Format( floatFormat, sizeof( floatFormat ), "%%.%df", decimalPlaces );

                    // Format the value with the decimal places format
                    float valueF = Convert::ToFloat( value );
                    HamJet::RTE::Utilities::StringHelper::Format( pbuffer, bufferSize, floatFormat, valueF );
                }
                else
                {
                    // Integer-based type - just assign it
                    int64_t valueI = Convert::ToInteger<int64_t>( value );
                    HamJet::RTE::Utilities::StringHelper::Format( pbuffer, bufferSize, "%lld", valueI );
                }

                if ( unitsInclusion != UnitsInclusion::Exclude )
                {
                    // Add unit string to value string
                    const char* punits = ( unitsInclusion == UnitsInclusion::IncludeASCII )
                                         ? T::UnitsASCII
                                         // This string is UTF-8 encoded and is "const char8_t*" type (since C++20),
                                         // but for the purpose of stitching two strings together, this casting is OK.
                                         // The actual decoding / presenting should be taken care of at the interface,
                                         // e.g., NMEA0183, Qt Application, Windows Application
                                         // One string might be ASCII encoded but it is a subset of UTF-8. In Qt5, the
                                         // C++ string is treated as UTF-8 encoded and is coverted to UTF-16 which is what
                                         // Qt uses for text data.
                                         : reinterpret_cast<const char*>(T::Units);
                    HamJet::RTE::Utilities::StringHelper::Concatenate( pbuffer, bufferSize, punits );
                }
            }
        }
    }
    // namespace Internal

    /// Convert a numerical HamJet::Types type to string value by filling the given buffer
    /// Relies on the functionality of:
    /// HJTypes ToString()
    /// Convert::ToFloat(...)
    /// Convert::ToInteger(...)
    /// StringHelper::Format(...)
    /// StringHelper::Concatenate(...)
    /// It is the user's responsibility to confirm the correctness of types and arguments passed to this function
    ///
    /// Example usage:
    /// Convert::ToString<RPM>( (RPM)555, myBuffer, bufferSize );
    /// Contents of myBuffer should be "555RPM"
    ///
    /// Convert::ToString<RPM>( (RPM)666, myBuffer, bufferSize, 0, UnitsInclusion::Exclude );
    /// Contents of myBuffer should be "666"
    ///
    /// Convert::ToString<RPM>( RPM::NotFitted, myBuffer, bufferSize );
    /// Contents of myBuffer should be "Not Fitted"
    ///
    /// Convert::ToString<AngleRadiansBipolar>( (AngleRadiansBipolar)12345, myBuffer, bufferSize, 2 );
    /// Contents of myBuffer should be "1.23rad"
    ///
    template<typename T>
    static void ToString( T value, char* pbuffer, uint32_t bufferSize,
                          uint_fast8_t decimalPlaces = 0, UnitsInclusion unitsInclusion = UnitsInclusion::Include )
    {
        // Types' ToString returns nullptr if the value does not correspond to one of the defined "text" values
        auto* pvalueString = T::ToString( value );

        // It's a valid number
        // PENDING - Is it? T::ToString returns nullptr if it is not one of the defined "entry" values,
        //           but that does not guarantee it is in-range
        if ( pvalueString == nullptr )
        {
            Internal::BuildValueString<T>( value, pbuffer, bufferSize, decimalPlaces, unitsInclusion );
        }
        else
        {
            // ToString was able to produce its own text, so use it
            HamJet::RTE::Utilities::StringHelper::Copy( pbuffer, bufferSize, pvalueString );
        }
    }

    // NOTE: unitsInclusion does double duty as a specifier for the encoding of deviance symbol+/- as well as the units.
    //       A future enhancement here could be to create separate overload sets of these methods for
    //       char8_t* pbuffer vs char* pbuffer which is used to determine the encoding, and change unitsInclusion to be just a bool.
    template<typename valueT, typename devianceT>
    static void ToString( valueT value, devianceT devianceValue,
                          char* pbuffer, uint32_t bufferSize,
                          uint_fast8_t decimalPlaces = 0, uint_fast8_t devianceDecimalPlaces = 0,
                          UnitsInclusion unitsInclusion = UnitsInclusion::Include )
    {
        // Types' ToString returns nullptr if the value does not correspond to one of the defined "text" values
        auto* pvalueString = valueT::ToString( value );

        // It's a valid number
        if ( pvalueString == nullptr )
        {
            Internal::BuildValueString<valueT>( value, pbuffer, bufferSize, decimalPlaces, unitsInclusion );

            // Add the tolerance to the string
            // " +/- NNNNNCCCCCC" e.g. " +/- 65535kg/m^3"
            // PENDING: sizes totally made-up
            const char* devianceSymbol = ( unitsInclusion == UnitsInclusion::Include )
                                         // This string is UTF-8 encoded and is "const char8_t*" type (since C++20),
                                         // but for the purpose of stitching two strings together, this casting is OK.
                                         // The actual decoding / presenting should be taken care of at the interface,
                                         // e.g., NMEA0183, Qt Application, Windows Application
                                         // One string might be ASCII encoded but it is a subset of UTF-8. In Qt5, the
                                         // C++ string is treated as UTF-8 encoded and is coverted to UTF-16 which is what
                                         // Qt uses for text data.
                                         ? reinterpret_cast<const char*>(u8" \u00B1 ")
                                         : " +/- ";
            char devianceCompleteBuffer[24];
            char devianceValueBuffer[12];

            Internal::BuildValueString<devianceT>( devianceValue, devianceValueBuffer, sizeof( devianceValueBuffer ), devianceDecimalPlaces, unitsInclusion );

            HamJet::RTE::Utilities::StringHelper::Format( devianceCompleteBuffer, sizeof( devianceCompleteBuffer ), "%s%s", devianceSymbol, devianceValueBuffer );
            HamJet::RTE::Utilities::StringHelper::Concatenate( pbuffer, bufferSize, devianceCompleteBuffer );
        }
        else
        {
            // ToString was able to produce its own text, so use it
            HamJet::RTE::Utilities::StringHelper::Copy( pbuffer, bufferSize, pvalueString );
        }
    }

    template<class T>
    static void EnumToString( T value, char* pbuffer, uint32_t bufferSize, bool useAbbreviation =false )
    {
        // Types' ToString returns nullptr if the value does not correspond to one of the defined "text" values
        auto* pvalueString = ToString( value, useAbbreviation );

        if ( pvalueString == nullptr )
        {
            HamJet::RTE::Utilities::StringHelper::Copy( pbuffer, bufferSize, "???" );
        }
        else
        {
            HamJet::RTE::Utilities::StringHelper::Copy( pbuffer, bufferSize, pvalueString );
        }
    }

    // Safely extract a string from a blob into a char[], ensuring we have a null terminator and no buffer overruns
    template<int N>
    void BlobToString( char (&buffer)[N], const HamJet::RTE::Collections::Blob& blob )
    {
        uint32_t i;
        for ( i = 0; ( i < blob.Count() ) && ( i < N - 1 ) && ( blob.Byte(i) != 0 ); ++i )
        {
            buffer[i] = blob.Byte(i);
        }
        // Ensure we have a null terminator
        buffer[i] = 0;
    }


    // ======================================== Conversions with Gain / Ratio ========================================

    /// Apply a gain to a "type-less" value to obtain a value of a certain HamJet Type
    template<typename OutT, typename GainT>
    OutT ApplyGain( uint32_t value, GainT gain, bool clampToRange=false )
    {
        OutT result = OutT::Error;
        if ( HamJet::Types::IsInRange( gain ) )
        {
            // Using floating point arithmetic here as it is likely no slower than all the checks required to ensure
            // correct overflow behaviour, and results in much simpler code.
            float scaledValue = ToFloat( gain ) * value;
            result = FloatTo<OutT>( scaledValue, clampToRange );
        }
        return result;
    }

    /// Divide by a ratio to obtain a value of the same type
    template<typename T, typename RatioT>
    T DivideByRatio( T value, RatioT ratio, bool clampToRange = false )
    {
        return DivideTo<T>( value, ratio, clampToRange ).value_or( T::Error );
    }

    /// Divide by two ratios to obtain a value of the same type.
    /// Maintains precision better than calling the single Ratio version twice, and won't prematurely clamp to range.
    template<typename T, typename RatioT>
    T DivideByRatios( T value, RatioT ratio1, RatioT ratio2, bool clampToRange = false )
    {
        T result = T::Error;
        if ( HamJet::Types::IsInRange( ratio1 ) && HamJet::Types::IsInRange( ratio2 ) && HamJet::Types::IsInRange( value ) )
        {
            float valueFloat = ToFloat( value );
            float ratio1Float = ToFloat( ratio1 );
            float ratio2Float = ToFloat( ratio2 );
            if ( ratio1Float == 0.0f || ratio2Float == 0.0f )
            {
                return FloatTo<T>( 0.0f, clampToRange );
            }
            result = FloatTo<T>( ( valueFloat / ratio1Float / ratio2Float ), clampToRange );
        }
        return result;
    }

    /// Multiply by a ratio to obtain a value of the same type
    template<typename T, typename RatioT>
    T MultiplyByRatio( T value, RatioT ratio, bool clampToRange = false )
    {
        return MultiplyTo<T>( value, ratio, clampToRange ).value_or( T::Error );
    }

    /// Multiply by two ratios to obtain a value of the same type.
    /// Maintains precision better than calling the single Ratio version twice, and won't prematurely clamp to range.
    template<typename T, typename RatioT>
    T MultiplyByRatios( T value, RatioT ratio1, RatioT ratio2, bool clampToRange = false )
    {
        T result = T::Error;
        if ( HamJet::Types::IsInRange( ratio1 ) && HamJet::Types::IsInRange( ratio2 ) && HamJet::Types::IsInRange( value ) )
        {
            float valueFloat = ToFloat( value );
            float ratio1Float = ToFloat( ratio1 );
            float ratio2Float = ToFloat( ratio2 );
            result = FloatTo<T>( valueFloat * ratio1Float * ratio2Float, clampToRange );
        }
        return result;
    }

    /// Multiply by a ratio to obtain a value of the same type
    /// This will raise a compiler error if the ranges of the two Types, when multiplied, exceeds the range of the original type.
    /// Therefore, there is no need to specify "clampToRange", two InRange values will always result in an InRange result.
    /// If either value is out of range, the result will still be Error.
    template<typename T, typename RatioT>
    T MultiplyByRatioWithGuaranteedRange( T value, RatioT ratio )
    {
        return MultiplyToWithGuaranteedRange<T>( value, ratio ).value_or( T::Error );
    }
}
// namespace HamJet::Data::Utilities::Convert

namespace HamJet::Data::Utilities
{
    template<typename T>
    constexpr T Zero = Convert::ConstantTo<T>( 0u );

    template<typename T>
    T ToZeroPreservingSpecialValues( T value )
    {
        return HamJet::Types::IsInRange( value ) ? Zero<T> : value;
    }

    template<typename T>
    bool IsNotFitted( T value )
    {
        return ( value == T::NotFitted );
    }

    template<typename T>
    bool IsFitted( T value )
    {
        return ( value != T::NotFitted );
    }

    template<typename T>
    bool IsError( T value )
    {
        return ( value == T::Error );
    }
}
