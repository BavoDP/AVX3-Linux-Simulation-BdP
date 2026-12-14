/// Inspired by C++20's Span class, but a lot more simple.
/// Should be passed by value and can be iterated over.
/// Note that the iterator should be const as this does NOT re-evaluate
/// end each time. So items cannot be added to or removed while iterating.
/// For the same reason, Spans should be short-lived and should not be used
/// where there is a possibility of another thread modifying the underlying data.
///

#pragma once
#include <iterator>
#include <cstdint>

namespace HamJet::RTE::Collections
{
    template<typename IteratorT>
    class Span
    {
    public:
        /// Default constructor is an empty span:
        ///
        Span() : Span( {}, {} ) {}

        /// Construct a span directly from a container.
        /// This should be constrained more (see the std::span implementation in libcxx) but just use this with sensible types.
        ///
        template<typename Container>
        Span( Container& container ) : Span( std::begin( container ), std::end( container ) ) {}

        /// Construct a span directly from a const container.
        /// This should be constrained more (see the std::span implementation in libcxx) but just use this with sensible types.
        ///
        template<typename Container>
        Span( const Container& container ) : Span( std::cbegin( container ), std::cend( container ) ) {}

        explicit Span( IteratorT begin, IteratorT end ) : _begin( begin ), _end( end ) {}
        const IteratorT& begin() const { return _begin; }
        const IteratorT& end() const { return _end; }

        bool IsEmpty() const { return _begin == _end; }

        /// Note: For IteratorT that are random access (e.g. a pointer), this is just a cheap subtraction.
        /// For IteratorT that are not, it will perform a counting loop, which will be slower but still correct.
        //
        uint32_t Count() const { return std::distance( _begin, _end ); }

    private:
        IteratorT _begin;
        IteratorT _end;
    };

    // Deduction guides:
    // A Container<T> -> Span<T*>
    template<class Container>
    Span( Container& container ) -> Span<typename Container::value_type*>;

    // A const Container<T> -> Span<const T*>
    template<class Container>
    Span( const Container& container ) -> Span<const typename Container::value_type*>;
}
