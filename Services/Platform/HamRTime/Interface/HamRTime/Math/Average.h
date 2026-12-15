/// A very average class.
///

#pragma once

// Includes
#include "HamRTime/Math/Arithmetic.h"

// Defines

// Types
namespace HamJet::RTE::Math
{
    /// T: The type of the values to average. This value will be treated as SumT for
    /// summing and dividing, so will not use any += or / operator overloads if they exist.
    ///
    /// BaseT: The base numeric type of T. Used to cast away a loss of precision warning.
    /// For HamJet Types, this must be T::BaseT.
    /// For built-in types, this must be the same as T.
    ///
    /// N: Maximum supported number of adds. It is fine to add fewer than N,
    /// but attempts to add more will fail silently.
    /// It will however keep the average it last had.
    ///
    /// SumT: The type to hold the temporary sum in.
    /// Needs to be large enough to avoid overflow when N values are added together.
    /// If T is signed, SumT must be signed to avoid UB.
    /// If T is unsigned, SumT may be signed or unsigned, but a mismatch will reduce the effective width of SumT by 1 bit.
    /// For integer SumT, this means the class will support up to:
    /// ( ( sizeof( SumT ) * 8) - log2(N) ) bit wide types of the same signedness as SumT.
    /// ( ( sizeof( SumT ) * 8 ) - 1 - log2( N ) ) bit wide types for unsigned T and signed SumT.
    /// ie if SumT is int64_t and N is 256, then it supports (64 - 8) = 56 bit wide signed types,
    /// and (64 - 1 - 8) = 55 bit wide unsigned types.
    ///
    template<typename T, typename BaseT, uint32_t N, typename SumT>
    class Average
    {
    public:
        /// Construct an Average that can be added to repeatedly.
        /// Defaults to zero if no values are added.
        ///
        Average() :
            _DefaultValue( 0 ),
            _sumOfValues( 0 ),
            _valueCount( 0 )
        {}

        /// Construct an Average that can be added to repeatedly.
        /// Defaults to errorValue if no values are added.
        ///
        Average( T errorValue ) :
            _DefaultValue( errorValue ),
            _sumOfValues( 0 ),
            _valueCount( 0 )
        {}

        /// Add a value to the set of values to be averaged.
        /// IsInRange check is optional.
        ///
        void Add( T value, bool (*pisInRange) (T value) = nullptr )
        {
            if ( ( pisInRange != nullptr) && ( !pisInRange( value ) ) )
            {
                // Drop
            }
            else if ( _valueCount >= N )
            {
                // Drop
            }
            else
            {
                _sumOfValues += value;
                _valueCount++;
            }
        }

        /// Get the mean of all the added values.
        /// If no values have been added, returns 0 or errorValue, depending on construction.
        ///
        T Value() const
        {
            if ( _valueCount == 0 )
            {
                return _DefaultValue;
            }
            else
            {
                // Use Divide here so that integer SumT will be rounded, but floating point SumT will not.
                SumT average = Divide<SumT>( _sumOfValues, static_cast<SumT>( _valueCount ) );
                // Explicit cast to avoid "loss of precision" warning.
                // The average should always be in range of the type
                return T( static_cast<BaseT>( average ) );
            }
        }

    private:
        const T _DefaultValue;
        SumT _sumOfValues;
        uint32_t _valueCount;
    };

    /// An Average that supports up to ( 64 - log2(N) ) bit wide signed types,
    /// and ( 63 - log2(N) ) bit wide unsigned types.
    /// Rounds the final value to the nearest integer.
    ///
    template<typename T, typename BaseT, uint32_t N>
    using IntegerAverage = Average<T, BaseT, N, int64_t>;

    /// An Average that supports floating point types.
    /// May lose precision with high N.
    ///
    template<uint32_t N>
    using FloatAverage = Average<float, float, N, float>;
}

// Global data

// Macros

// Functions
