/// Useful Utility functions for working with "HamJet" Data Types.
///

#pragma once

// Includes
#include <stdint.h>
#include <type_traits>
#include <limits>
#include "HamRTime/Math/Arithmetic.h"
#include "HamRTime/Patterns/Rampable.h"
#include "HamRTime/Patterns/Steppable.h"
#include "HamRTime/Compatibility.h"
#include "HJDataUtilities/BaseTypes.h"

// Windows headers define these ancient macros, which break the numeric_limits ones I've included from <limits>,
// We could #define NOMINMAX but that would require re-ordering a bunch of headers to make sure it was included first.
#undef min
#undef max

namespace HamJet::Data::Utilities
{
// PENDING: HLDM #1196: We need to sharpen our Linux GCC makefiles to C++20, but before that this is required to keep it building under C++17.
// The SDU doesn't currently use these concepts anyway.
#ifndef TOOLCHAIN_LINUX_GCC
    // Concept to detect types with BaseT type definition.
    // These can be Numeric Types or Flags types.
    template<typename T>
    concept HasBaseT = requires { typename T::BaseT; };

    // Concept to detect types with a Value() method that returns BaseT.
    // i.e. Flags types.
    template<typename T>
    concept HasValueMethod = requires( const T& t )
    {
        // PENDING: Limited support in Crossworks libcxx 1.5 for <concepts>,
        // and upgrading Builders to 1.6 requires coordination.
        // So we need to implement this without using them for now:
        t.Value();
        requires std::is_same_v<decltype( t.Value() ), typename T::BaseT>;
    };

    // Concept to detect types with a BaseValue() method that returns BaseT.
    // i.e. numeric types.
    template<typename T>
    concept HasBaseValueMethod = requires( const T& t )
    {
        // PENDING: Limited support in Crossworks libcxx 1.5 for <concepts>,
        // and upgrading Builders to 1.6 requires coordination.
        // So we need to implement this without using them for now:
        t.BaseValue();
        requires std::is_same_v<decltype( t.BaseValue() ), typename T::BaseT>;
    };

    /// Concept for enums, because C++20 didn't add a std::is_enum concept.
    template<typename T>
    concept IsEnum = std::is_enum_v<T>;

    // Default: use T itself (for integers and floating point)
    template<typename T>
    struct BaseType
    {
        using type = T;
    };

    // Specialisation for enums:
    template<HamJet::Data::Utilities::IsEnum T>
    struct BaseType<T>
    {
        using type = typename std::underlying_type_t<T>;
    };

    // Specialization for types with BaseT (Numeric and Flags types)
    template<HamJet::Data::Utilities::HasBaseT T>
    struct BaseType<T>
    {
        using type = typename T::BaseT;
    };
#endif

    // PENDING: We can choose to refactor the "nifty" SFINAE to use the nicer C++20 concepts, later:
    //
    // Some "nifty" SFINAE to automatically detect whether T::NotFitted exists:
    template<typename T>
    struct HasNotFitted
    {
    private:
        template<class U>
        static std::true_type Test( decltype( U::NotFitted )* );

        template<class U>
        static std::false_type Test( ... );

    public:
        static constexpr bool value = decltype(Test<T>(0))::value;
    };

    // Some "nifty" SFINAE to automatically detect whether T::Error exists:
    template<typename T>
    struct HasError
    {
    private:
        template<class U>
        static std::true_type Test( decltype( U::Error )* );

        template<class U>
        static std::false_type Test( ... );

    public:
        static constexpr bool value = decltype( Test<T>( 0 ) )::value;
    };

    // Some "nifty" SFINAE to automatically detect whether T::OutOfRangeHigh and T::OutOfRangeLow exist:
    template<typename T>
    struct HasOutOfRangeHighLow
    {
    private:
        template<class U>
        static std::true_type Test( decltype( U::OutOfRangeHigh )*, decltype( U::OutOfRangeLow )* );

        template<class U>
        static std::false_type Test( ... );

    public:
        static constexpr bool value = decltype(Test<T>(0, 0))::value;
    };

    // Some "nifty" SFINAE to automatically detect whether T::OutOfRangeHigh (but not necessarily OutOfRangeLow) exists:
    template<typename T>
    struct HasOutOfRangeHigh
    {
    private:
        template<class U>
        static std::true_type Test( decltype( U::OutOfRangeHigh )* );

        template<class U>
        static std::false_type Test( ... );

    public:
        static constexpr bool value = decltype( Test<T>( 0 ) )::value;
    };

    // Some "nifty" SFINAE to automatically detect whether T::OutOfRangeLow exists:
    template<typename T>
    struct HasOutOfRangeLow
    {
    private:
        template<class U>
        static std::true_type Test( decltype( U::OutOfRangeLow )* );

        template<class U>
        static std::false_type Test( ... );

    public:
        static constexpr bool value = decltype( Test<T>( 0 ) )::value;
    };

    // Some "nifty" SFINAE to automatically detect whether T::OutOfRange exists:
    template<typename T>
    struct HasOutOfRange
    {
    private:
        template<class U>
        static std::true_type Test( decltype( U::OutOfRange )* );

        template<class U>
        static std::false_type Test( ... );

    public:
        static constexpr bool value = decltype( Test<T>( 0 ) )::value;
    };

    // Some "nifty" SFINAE to automatically detect whether T::Unlimited exists:
    template<typename T>
    struct HasUnlimited
    {
    private:
        template<class U>
        static std::true_type Test( decltype( U::Unlimited )* );

        template<class U>
        static std::false_type Test( ... );

    public:
        static constexpr bool value = decltype( Test<T>( 0 ) )::value;
    };

    // Some "nifty" SFINAE to automatically detect whether T::Unlimited exists:
    template<typename T>
    struct HasInvalidCalibration
    {
    private:
        template<class U>
        static std::true_type Test( decltype( U::InvalidCalibration )* );

        template<class U>
        static std::false_type Test( ... );

    public:
        static constexpr bool value = decltype( Test<T>( 0 ) )::value;
    };


    // ======================================== 'Clamping' Utilities ========================================

    /// Clamp a T of any type to the given range.
    /// Will not preserve Error values!
    ///
    template <typename T>
    T ClampToRange( const T& value, const T& minimum, const T& maximum )
    {
        if ( value < minimum )
        {
            return minimum;
        }
        else if ( value > maximum )
        {
            return maximum;
        }
        else
        {
            return value;
        }
    }

    /// Clamp a T of a HamJet::Type to its nominal limits.
    /// Will preserve Error values
    ///
    template <typename T>
    T ClampToNominalLimits( const T& value )
    {
        if ( !HamJet::Types::IsInRange( value ) )
        {
            return value;
        }
        else
        {
            return ClampToRange<T>( value, T::NominalMinimum, T::NominalMaximum );
        }
    }


    // ======================================== Tolerance-checking Utilities ========================================

    /// Check if two values of a HamJet::Types T are within a certain tolerance.
    /// If either value is out of range this will return false.
    /// Values that differ by exactly the threshold count as a match.
    /// An Out-Of-Range tolerance counts as "within tolerance" (we assume it's 'Not Fitted').
    ///
    template <typename T>
    bool IsWithinTolerance( const T& valueA, const T& valueB, const T& tolerance )
    {
        if ( !HamJet::Types::IsInRange( valueA ) || !HamJet::Types::IsInRange( valueB ) )
        {
            return false;
        }
        else if ( !HamJet::Types::IsInRange( tolerance ) )
        {
            return true;
        }
        else
        {
            return HamJet::RTE::Math::Equals( valueA, valueB, tolerance );
        }
    }

    /// Check if two values of a HamJet::Types T are within a certain tolerance.
    /// If either value is out of range this will return TRUE (hence the different name).
    /// Values that differ by exactly the threshold count as a match.
    /// An Out-Of-Range tolerance counts as "within tolerance" (we assume it's 'Not Fitted').
    ///
    template <typename T>
    bool IsWithinToleranceOrOutOfRange( const T& valueA, const T& valueB, const T& tolerance )
    {
        if ( !HamJet::Types::IsInRange( valueA ) ||
             !HamJet::Types::IsInRange( valueB ) ||
             !HamJet::Types::IsInRange( tolerance ) )
        {
            return true;
        }
        else
        {
            return HamJet::RTE::Math::Equals( valueA, valueB, tolerance );
        }
    }

    /// Check if two values of a HamJet::Types T are within a certain tolerance OR equally Out-Of-Range.
    /// If either value is out of range this will return TRUE *ONLY IF THEY ARE THE SAME*.
    /// I.e. A change from 'Not Fitted' to 'Error' will return FALSE; but a constant 'Error' will return TRUE.
    /// Values that differ by exactly the threshold count as a match.
    /// An Out-Of-Range tolerance counts as "within tolerance" (we assume it's 'Not Fitted').
    ///
    /// This is essentially the same behaviour as `HamJet::RTE::Utilities::ChangeDetectorWithTolerance`.
    ///
    template <typename T>
    bool IsWithinToleranceOrEqualOutOfRange( const T& valueA, const T& valueB, const T& tolerance )
    {
        if ( !HamJet::Types::IsInRange( valueA ) ||
             !HamJet::Types::IsInRange( valueB ) )
        {
            return valueA == valueB;
        }
        if ( !HamJet::Types::IsInRange( tolerance ) )
        {
            return true;
        }
        return HamJet::RTE::Math::Equals( valueA, valueB, tolerance );
    }

    /// Check if a value of a HamJet::Types T is above another, within a certain tolerance.
    /// IE it can be a certain amount below, and still count as "Above"
    /// If either value is out of range this will return false.
    /// Values that differ by exactly the threshold count as a match.
    /// An Out-Of-Range tolerance counts as "within tolerance" (we assume it's 'Not Fitted').
    ///
    template <typename T>
    bool IsWithinToleranceOrAbove( const T& valueA, const T& valueB, const T& tolerance )
    {
        if ( !HamJet::Types::IsInRange( valueA ) || !HamJet::Types::IsInRange( valueB ) )
        {
            return false;
        }
        else if ( !HamJet::Types::IsInRange( tolerance ) )
        {
            return true;
        }
        else
        {
            if ( valueA >= valueB )
            {
                // Strictly above
                return true;
            }
            else
            {
                return HamJet::RTE::Math::Equals( valueA, valueB, tolerance );
            };
        }
    }

    /// Check if a value of a HamJet::Types T is below another, within a certain tolerance.
    /// IE it can be a certain amount above, and still count as "Below"
    /// If either value is out of range this will return false.
    /// Values that differ by exactly the threshold count as a match.
    /// An Out-Of-Range tolerance counts as "within tolerance" (we assume it's 'Not Fitted').
    ///
    template <typename T>
    bool IsWithinToleranceOrBelow( const T& valueA, const T& valueB, const T& tolerance )
    {
        if ( !HamJet::Types::IsInRange( valueA ) || !HamJet::Types::IsInRange( valueB ) )
        {
            return false;
        }
        else if ( !HamJet::Types::IsInRange( tolerance ) )
        {
            return true;
        }
        else
        {
            if ( valueA <= valueB )
            {
                // Strictly below
                return true;
            }
            else
            {
                return HamJet::RTE::Math::Equals( valueA, valueB, tolerance );
            };
        }
    }

    /// Check if a value of a HamJet::Types T is above another, without any extra tolerance.
    /// If either value is out of range this will return false.
    ///
    template <typename T>
    bool IsAboveOrEqual( const T& valueA, const T& valueB )
    {
        if ( !HamJet::Types::IsInRange( valueA ) || !HamJet::Types::IsInRange( valueB ) )
        {
            return false;
        }

        return ( valueA >= valueB );
    }

    /// Check if a value of a HamJet::Types T is below another, without any extra tolerance.
    /// If either value is out of range this will return false.
    ///
    template <typename T>
    bool IsBelowOrEqual( const T& valueA, const T& valueB )
    {
        if ( !HamJet::Types::IsInRange( valueA ) || !HamJet::Types::IsInRange( valueB ) )
        {
            return false;
        }

        return ( valueA <= valueB );
    }


    // ======================================== Math Utilities ========================================

    /// Negate (i.e. multiply by -1) the value of a numeric type.
    /// Will preserve special values, with the exception of OutOfRangeHigh and OutOfRangeLow which would be swapped (if the Type supports them).
    ///
    template<typename T>
    T AdditiveInverse( T value )
    {
        constexpr bool canMultiplyByNegative1 =( std::is_signed_v<typename T::BaseT> && ( T::Offset == 0 ) );
        constexpr bool canUseNegativeOffset = ( T::Offset < 0 );
        static_assert( canMultiplyByNegative1 || canUseNegativeOffset, "T must be a bipolar type" );

        T inverted = T::NotFitted;

        if ( !HamJet::Types::IsInRange( value ) )
        {
            inverted = value;
            if constexpr ( HasOutOfRangeHighLow<T>::value )
            {
                if ( value == T::OutOfRangeHigh )
                {
                    inverted = T::OutOfRangeLow;
                }
                else if ( value == T::OutOfRangeLow )
                {
                    inverted = T::OutOfRangeHigh;
                }
                else
                {
                    // Leave as 'value'
                }
            }
        }
        else
        {
            if constexpr ( canMultiplyByNegative1 )
            {
                // This is an optimisation for this case: the actual mathematics for the Offset handling
                // still works just fine for T::Offset = 0. However we don't need to branch or perform addition when
                // we can just multiply by -1.
                inverted = static_cast<T>( value * -1 );
            }
            else if constexpr ( canUseNegativeOffset )
            {
                // Offsets are negative: ie if "true" 0 is represented by 1000, then T::Offset is -1000
                // We want to reflect our value about "true" 0, so we need the positive value.
                const auto absOffset = -1 * T::Offset;
                if ( value >= absOffset )
                {
                    inverted = static_cast<T>( absOffset - ( value - absOffset ) );
                }
                else
                {
                    inverted = static_cast<T>( absOffset + ( absOffset - value ) );
                }
            }
            else
            {
                // Should be impossible due to static_assert at top of function.
                // I'm not sure how positive offsets or signed-integer based types with offsets would work,
                // but we don't have any at the moment, so this is left unimplemented for now.
            }
            if ( !HamJet::Types::IsInRange( inverted ) )
            {
                if constexpr ( HasOutOfRangeHighLow<T>::value )
                {
                    if ( value > T::FromConstant( 0 ) )
                    {
                        inverted = T::OutOfRangeLow;
                    }
                    else
                    {
                        inverted = T::OutOfRangeHigh;
                    }
                }
                else
                {
                    inverted = T::Error;
                }
            }
        }
        return inverted;
    }

    /// Add two values, clamping to T::Maximum or T::Minimum if the result goes out-of-range
    /// If either is not in range, returns Error
    ///
    template<typename T>
    T AddWithClamp( T value1, T value2 )
    {
        if ( !HamJet::Types::IsInRange( value1 ) || !HamJet::Types::IsInRange( value2 ) )
        {
            return T::Error;
        }
        int64_t sum = static_cast<int64_t>( value1 ) + value2;
        if ( sum > T::Maximum )
        {
            return T::Maximum;
        }
        else if ( sum < T::Minimum )
        {
            return T::Minimum;
        }
        return T{ static_cast<typename T::BaseT>( sum ) };
    }

    /// Add two values, wrapping back to T::Minimum if the result goes above T::Maximum,
    /// or to T::Maximum if the result goes below T::Minimum.
    /// Note that the wrapping is in terms of T::BaseT, so for a type with a minimum of 0% and a maximum of 100%,
    /// the result of 100% + 1% will depend on the resolution of the type - if the resolution is 1 it will wrap to 0%,
    /// but if it is 0.1 it will wrap to (1 - 0.1)%.
    /// If either is not in range, returns Error
    ///
    template<typename T>
    T AddWithWrap( T value1, T value2 )
    {
        if ( !HamJet::Types::IsInRange( value1 ) || !HamJet::Types::IsInRange( value2 ) )
        {
            return T::Error;
        }
        int64_t sum = static_cast<int64_t>( value1 ) + value2;
        if ( sum > T::Maximum )
        {
            return T{ static_cast<typename T::BaseT>( T::Minimum + sum - T::Maximum - 1 ) };
        }
        else if ( sum < T::Minimum )
        {
            return T{ static_cast<typename T::BaseT>( T::Maximum - ( T::Minimum - sum - 1 ) ) };
        }
        return T{ static_cast<typename T::BaseT>( sum ) };
    }

    /// Returns the value if it is already positive or is in any way out-of-range (such as a special value), otherwise returns the additive inverse.
    /// If the Additive Inverse is not In-Range (possible with some bipolar types), will return Error.
    /// A bit like Abs() but a little smarter with its interactions with HJTypes.
    ///
    template<typename T>
    T AlwaysPositive( T value )
    {
        static_assert( std::is_signed_v<typename T::BaseT>, "T must be a bipolar type" );

        if ( !HamJet::Types::IsInRange( value ) ||
             ( value >= 0 ) )
        {
            return value;
        }
        else if ( const T result{ static_cast<typename T::BaseT>( value * -1 ) };
                   HamJet::Types::IsInRange( result ) )
        {
            return result;
        }
        else
        {
            return T::Error;
        }
    }

    /// Returns the value if it is already negative or is in any way out-of-range (such as a special value), otherwise returns the additive inverse.
    /// If the Additive Inverse is not In-Range (possible with some bipolar types), will return Error.
    /// A bit like -1 * Abs() but a little smarter with its interactions with HJTypes.
    ///
    template<typename T>
    T AlwaysNegative( T value )
    {
        static_assert( std::is_signed_v<typename T::BaseT>, "T must be a bipolar type" );

        if ( !HamJet::Types::IsInRange( value ) ||
             ( value < 0 ) )
        {
            return value;
        }
        else if ( const T result{ static_cast<typename T::BaseT>( value * -1 ) };
                   HamJet::Types::IsInRange( result ) )
        {
            return result;
        }
        else
        {
            return T::Error;
        }
    }


    /// Class for ramping HamJet Data Types.
    /// Normal 'Rampable' limitations apply.
    ///
    /// Intended Usage:
    ///     RampableHamJetType<SignalBipolar> fooRamp;
    ///     RampableHamJetType<Percentage> barRamp;
    ///
    /// If the Target Change Restart Threshold is "Not Fitted", the class will initialise to the Rampable default (5% of the total span of `T`).
    ///
    template<typename T>
    class RampableHamJetType : public HamJet::RTE::Patterns::Rampable<typename T::BaseT>
    {
    public:
        explicit RampableHamJetType( T targetChangeRestartThreshold = T::Values::NotFitted ) :
            HamJet::RTE::Patterns::Rampable<typename T::BaseT>( T::NominalMinimum, T::NominalMaximum, 0uL )
        {
            if ( targetChangeRestartThreshold != T::Values::NotFitted )
            {
                HamJet::RTE::Patterns::Rampable<typename T::BaseT>::SetTargetChangeRestartThreshold( targetChangeRestartThreshold.BaseValue() );
            }
            // Initialise to a known (invalid) value so that any calls to `Value()` before an `Update()` return an unusable value.
            Update( T::Values::NotFitted, T::Values::Error, false );
        }

        /// Update and return the ramped position output based on ordinary position input.
        ///
        T Update( T current, T output, bool withRamp )
        {
            return T( HamJet::RTE::Patterns::Rampable<typename T::BaseT>::Update( current.BaseValue(), output.BaseValue(), withRamp ) );
        }

        /// Return the current value of the ramp as a 'T'.
        /// If no ramp is in-progress this will be the value from the last 'Update()'.
        ///
        T Value() { return T( HamJet::RTE::Patterns::Rampable<typename T::BaseT>::Value() ); }
    };

    /// A derived class from steppable that will handle NotFitted value.
    /// When NotFItted is Set() as a value it will Reset() and set its value to NotFitted
    ///
    template<typename T, uint8_t Steps>
    class SteppableHamJetType : public HamJet::RTE::Patterns::Steppable<T, Steps>
    {
        using BaseT = typename T::BaseT;

    public:
        void Set( BaseT value ) override
        {
            if ( value == T::NotFitted )
            {
                HamJet::RTE::Patterns::Steppable<T, Steps>::Reset();
                T::_value =  T::NotFitted;
            }
            else
            {
                HamJet::RTE::Patterns::Steppable<T, Steps>::Set( value );
            }
        }
    };

    // A helper class for summing a bunch of HamJet::Types:: values. The Value() function will return T's default value
    // if the resulting sum is invalid. A sum is considered invalid if:
    //  - No values have been added.
    //  - Any added value out of range.
    //  - The resulting sum is out of range.
    //  - The resulting sum overflows or underflows.
    // The templated type must have the standard interface provided by a HamJet::Types type including: A BaseT type,
    // a BaseValue() function, a static ::FromConstant() function, a default constructor. The invalid value for T
    // can be optionally specified by calling the non-default constructor.
    template<typename T>
    class Sum
    {
    public:
        using BaseT = typename T::BaseT;

        static constexpr BaseT BaseTMax = std::numeric_limits<BaseT>::max();
        static constexpr BaseT BaseTMin = std::numeric_limits<BaseT>::min();

        Sum() = default;

        Sum( T invalidValue ) :
            _invalidValue( invalidValue ),
            _sum( invalidValue ),
            _anyValues( false )
        { }

        void Add( T value )
        {
            if ( !_anyValues )
            {
                // Not using HamJet::Data::Utilities::Zero<T> here because it introduces a circular header dependency
                // on Convert.h
                _sum = T::FromConstant( 0 );
            }

            if ( HamJet::Types::IsInRange( value ) )
            {
                if ( HamJet::Types::IsInRange( _sum ) )
                {

                    // Check for overflow/underflow. Note we can't just perform the sum and check the result, as it's UB.
                    // We use implicit conversion to base type for comparisons and sums.
                    // PENDING: Do we have an existing overflow test somewhere?
                    // https://stackoverflow.com/a/1514309
                    if ( ( ( value.BaseValue() > 0 ) && _sum.BaseValue() > ( BaseTMax - value.BaseValue() ) ) ||   /*overflow*/
                         ( ( value.BaseValue() < 0 ) && _sum.BaseValue() < ( BaseTMin - value.BaseValue() ) ) )    /*underflow*/
                    {
                        // We've overflowed! ::Error is conventionally the default value.
                        _sum = _invalidValue;
                    }
                    else
                    {
                        // Do the sum
                        _sum = T( _sum.BaseValue() + value.BaseValue() );
                    }
                }
                // else - we're already at _invalidValue/::Error

                // Check we haven't summed out of the allowed range.
                if ( !HamJet::Types::IsInRange( _sum ) )
                {
                    _sum = _invalidValue;
                }
            }
            else
            {
                // Passed an OOR value
                _sum = _invalidValue;
            }

            _anyValues = true;
        }

        T Value()
        {
            return _sum;
        }

    private:
        T _invalidValue = {};
        T _sum = {};
        bool _anyValues = false;
    };

}
// namespace HamJet::Data::Utilities
