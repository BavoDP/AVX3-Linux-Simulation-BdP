/// A polymorphic Array interface with a Fixed Size template implementation.
/// This allows classes to be written to handle arbitrary sizes of arrays
/// without making the entire class a template, by allowing the user to
/// be responsible for constructing the Array however it likes.
///

#pragma once

// Includes
#include <stdint.h>
#include <type_traits>
#include "HamRTime/Collections/Vector.h"
#include "HamRTime/Collections/Pair.h"
#include "HamRTime/Math/Arithmetic.h"
#include "HamRTime/Diagnostics/Debug.h"

// Defines

// Types

namespace HamJet::RTE::Collections
{
    /// This is a wrapper template for a c-style array - the wrapped array is statically sized (the capacity is
    /// the template parameter N) and may optionally have a dynamic count specified via the contents of a uint8_t*
    /// that is passed in to the constructor.
    /// This is useful for handling protocol arrays - which are fixed size, whilst allowing us to the have optional
    /// count fields in our protocol.
    /// The Count() and iteration methods handle the optional count and are also limited to the capacity (N) for
    /// safety.
    /// WARNING: An operator[] access beyond Count() will cause a trace assert
    template<typename T, uint_fast8_t N>
    class ArrayWrapper
    {
    public:
        // Constructor for a fixed sized array - iterators will traverse the whole array (N items)
        explicit ArrayWrapper( T( &array )[N] ) :
            _array( array ), _pcount( nullptr )
        {}

        // Constructor for a variable sized array - iterators will traverse only the used items (*pcount items) which will be <=N
        ArrayWrapper( T( &array )[N], const uint8_t& count ) :
            _array( array ), _pcount( &count )
        {}

        static constexpr uint_fast8_t Capacity = N;

        uint8_t Count() const
        {
            return ( _pcount == nullptr ) || ( *_pcount > N ) ? N : *_pcount;
        }

        const T& operator[]( uint32_t index ) const
        {
            _DEBUG_ASSERT_( index < Count() );
            _TRACE_ASSERT_( index < N );
            return _array[index];
        }

        /// C++ iterator support
        const T* begin() const
        {
            return &_array[0];
        }

        const T* end() const
        {
            if ( _pcount == nullptr || *_pcount >= N )
            {
                // Fixed sized array - end is one index beyond our array
                return &_array[N];
            }
            else
            {
                return &_array[*_pcount];
            }
        }

    private:
        // Delete copy constructors
        ArrayWrapper( ArrayWrapper<T, N>& dummy ) = delete;

        // The data and count we wrap may change on us, but we will never change it nor rebind.
        const T ( &_array )[N];
        const uint8_t* const _pcount;
    };

    /// PENDING: HLDM #677: Without struct support for CAP Parameters, this becomes necessary.
    /// With struct support, this would become unnecessary, and I would prefer to have struct support than use this.
    /// This probably belongs in some Algorithms or Collections::Utilities header, along with Find and other such algorithms.
    /// However seeing as we don't have this header already, and that it's tightly coupled with ArrayWrapper, and only exists
    /// to smooth over the lack of struct support, it has been placed here as an ArrayWrapper supporting function.
    ///
    /// Zip two ArrayWrappers into a Vector of Pairs.
    /// The result will be truncated if one of the ArrayWrappers is shorter than the other.
    /// The order of the elements in the Pair is determined by the order of the ArrayWrappers passed in.
    /// The intended use case of this function is to create a Span of Pairs suitable for consumption by a Lookup,
    /// from two Arrays as given by CAP Parameters. These Parameters should always have the same count,
    /// so truncation shouldn't occur in practice.
    ///
    template<typename T1, typename T2, uint32_t N>
    FixedSizeVector<Pair<T1, T2>, N> Zip( const ArrayWrapper<T1, N>& first, const ArrayWrapper<T2, N>& second )
    {
        FixedSizeVector<Pair<T1, T2>, N> result;
        // Count() will be <= N, enforced by the ArrayWrapper, so no need to check for it here
        const uint32_t count = HamJet::RTE::Math::Min( first.Count(), second.Count() );
        for ( uint32_t i = 0; i < count; i++ )
        {
            result.Add( { first[i], second[i] } );
        }
        return result;
    }

    /// Check for equality of a Parameter given in an array, either null terminated or correctly counted,
    /// against a second string (which must be null terminated).
    /// If a null terminator is found in the array, that will be treated as the end,
    /// if not, the Count will be used, and compared as if a null terminator would be the next character.
    /// Ie if Count = 3, ['a', 'b', 'c', 'd', '\0'] vs "abc" will compare true, but vs "abcd" will not.
    /// T is restricted to either [const, volatile] char or uint8_t (unsigned char)
    ///
    template<typename T, uint32_t N,
        typename std::enable_if_t<
        std::is_same_v<char, std::remove_cv_t<T>> ||
        std::is_same_v<uint8_t, std::remove_cv_t<T>>
        >* =nullptr
    >
    const bool IsEqual( const ArrayWrapper<T, N>& first, const char* psecond )
    {
        if ( psecond == nullptr )
        {
            return false;
        }
        for ( const auto character : first )
        {
            if ( *psecond != character )
            {
                return false;
            }
            if ( character == '\0' )
            {
                return true;
            }
            psecond++;
        }
        // Hit the end of the array with no null terminator, but everything in psecond was correct up to this point.
        // Give it one last chance:
        return ( *psecond == '\0' );
    }

}
