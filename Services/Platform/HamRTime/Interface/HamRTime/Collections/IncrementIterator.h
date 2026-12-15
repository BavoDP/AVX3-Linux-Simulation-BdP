#pragma once

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Collections/Span.h"

#include <type_traits>

namespace HamJet::RTE::Collections
{
    namespace Internal
    {
        template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, bool> = false>
        T Add( T a, uint32_t b ) { return a + b; }

        template <typename T, std::enable_if_t<std::is_class_v<T>, bool> = false>
        T Add( T a, uint32_t b )
        {
            using BaseT = typename T::BaseT;
            return static_cast<T>( static_cast<BaseT>( a ) + b );
        }

        template<typename T, std::enable_if_t<std::is_enum_v<T>, bool> = false>
        T Add( T a, uint32_t b )
        {
            using BaseT = std::underlying_type_t<T>;
            return static_cast<T>( static_cast<BaseT>( a ) + b );
        }
    }

    // A simple iterator which yields consecutive values of a type. Works for integers, enums, and code-gen Numeric Types
    template<typename T>
    class IncrementIterator
    {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = T;
        using pointer = T*;
        using reference = T&;

        explicit IncrementIterator( T first ) : _current( first )
        {
        }

        T operator*() const
        {
            return _current;
        }

        // Prefix operator
        IncrementIterator<T>& operator++()
        {
            // increment the _current value by one
            _current = Internal::Add( _current, 1u );
            return *this;
        }

        bool operator!= ( const IncrementIterator<T>& other ) const
        {
            return this->_current != other._current;
        }


        bool operator== ( const IncrementIterator<T>& other ) const
        {
            return this->_current == other._current;
        }

    private:
        T _current;
    };

    template<typename T>
    Span<IncrementIterator<T>> MakeRangeCounted( T first, uint32_t count )
    {
        auto span = Span<IncrementIterator<T>>
        {
            IncrementIterator<T>{ first },
            IncrementIterator<T>{ Internal::Add( first, count ) }
        };
        // We rely on end() being one past the last iteration. This isn't the case if T has wrapped. This is a DEBUG
        // failure only because it'll iterate 0 times, which isn't necessarily catastrophic.
        _DEBUG_ASSERT_( count == 0 || ( span.begin() != span.end() ) );
        return span;
    }

    template<typename T>
    Span<IncrementIterator<T>> MakeRangeInclusive( T first, T last )
    {
        return Span<IncrementIterator<T>>
        {
            IncrementIterator<T>{ first },
            IncrementIterator<T>{ Internal::Add( last, 1 ) }
        };
    }

    template<typename T>
    Span<IncrementIterator<T>> MakeRangeExclusive( T first, T last )
    {
        return Span<IncrementIterator<T>>
        {
            IncrementIterator<T>{ first },
            IncrementIterator<T>{ last }
        };
    }
}
