/// A fixed size map with enum keys and O(1) lookup and O(N) storage.
/// This is essentially a wrapper around FixedSizeArray to allow use of a strongly typed enum
/// (or anything else castable to uint32_t) as the index.
/// Allocates for _Capacity contiguous entries; this makes it suitable for use with contiguous
/// enums where you want an entry for each value up to the enum's Count.
/// Not so suited for use with sparsely populated enums, unless you're willing to take a large memory hit.
///
/// Example usage:
///
/// enum class MyIndex
/// {
///     First = 0,
///     Second,
///     Third,
///     Count
/// };
///
/// EnumMap<MyIndex, uint32_t, MyIndex::Count> map{ 1u, 2u, 3u };
/// uint32_t firstValue = map[First];
///
#pragma once

// Includes
#include <stdint.h>
#include "HamRTime/Collections/Array.h"
#include "HamRTime/Collections/Pair.h"

namespace HamJet::RTE::Collections
{
    template<typename TIndex, typename TValue, auto Count>
    class EnumMap : public FixedSizeArray<TValue, static_cast<uint32_t>( Count )>
    {
        static constexpr auto _Capacity = static_cast<uint32_t>( Count );
        using FixedSizeArray<TValue, _Capacity>::FixedSizeArray;
    public:
        /// Construct from an array of Pairs of values, with the Pair consisting of Index, Item.
        /// The array must be smaller than the size of the Map, all values should be initialised.
        /// Duplicate indices should probably be avoided, but in this implementation the last occurrence will be used.
        /// The Indices may be in a different order than the Enum specifies.
        /// However, care must be taken that each Index must be less than Count.
        /// If it is not, this will invoke UB.
        /// In a constexpr context, this UB will be caught, so the recommendation is to use this in a constexpr context.
        ///
        template<uint32_t N>
        constexpr explicit EnumMap( const HamJet::RTE::Collections::Pair<TIndex, TValue>( &values )[N] )
        {
            static_assert( N <= _Capacity );
            for ( auto& value : values )
            {
                FixedSizeArray<TValue, _Capacity>::ItemUnchecked( (uint32_t)value.Item1 ) = value.Item2;
            }
        }

        /// WARNING: Using operator[] to access beyond bounds will cause a trace assert
        const TValue& operator[]( TIndex index ) const
        {
            return FixedSizeArray<TValue, _Capacity>::operator[]( (uint32_t) index );
        }

        TValue& operator[]( TIndex index )
        {
            return FixedSizeArray<TValue, _Capacity>::operator[]( (uint32_t) index );
        }

        /// Bounds checking for safe usage with operator[]
        ///
        constexpr bool Contains( TIndex index ) const { return static_cast<uint32_t>( index ) < _Capacity; }

        // Safe accessors: Returns nullptr if index is OOR
        constexpr const TValue* At( TIndex index ) const
        {
            if ( !Contains( index ) )
            {
                return nullptr;
            }
            return &( FixedSizeArray<TValue, _Capacity>::ItemUnchecked( (uint32_t)index ) );
        }

        TValue* At( TIndex index )
        {
            if ( !Contains( index ) )
            {
                return nullptr;
            }
            return &( FixedSizeArray<TValue, _Capacity>::ItemUnchecked( (uint32_t)index ) );
        }
    };

    // A 2D Enum Map is an enum map of an enum map, which can be verbose to create without this helper alias.
    // Take care as the size will be sizeof(TValue) * Count0 * Count1.
    template<typename TIndex0, typename TIndex1, typename TValue, auto Count0, auto Count1>
    using EnumMap2D = EnumMap<TIndex0, EnumMap<TIndex1, TValue, Count1>, Count0>;
}
