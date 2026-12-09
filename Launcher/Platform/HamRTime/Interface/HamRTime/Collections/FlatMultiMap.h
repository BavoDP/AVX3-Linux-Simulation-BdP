/// An attempt to create an alternative to the C++ standard's FlatMultiMap:
/// "multimap is an associative container that contains a sorted list of key-value pairs, while permitting multiple entries with the same key."
/// with the trade-off of that the maximum number of entries (regardless of what Key they are attached to) is known at compile time.
/// The ETL has a similar class, however that is implemented using a self-balancing tree which is too clever for me,
/// this is instead implemented on-top of a sorted vector, similar to Loki's AssocVector (Andrei Alexandrescu) and Boost's flat_FlatMultiMap,
/// except using our FixedSizeVector. This makes inserting and removing fairly costly in comparison, but lookup
/// (which in our case is likely to be much more common) should be pretty cheap.
///
/// Everything that can be made constexpr has been, however it's not currently possible to use this functionality in any meaningful way,
/// as there are no meaningful constexpr constructors. This will have to wait until C++20, or an independence day.
///

#pragma once

#include <stdint.h>
#include <initializer_list>
#include <algorithm>
#include "HamRTime/Collections/Pair.h"
#include "HamRTime/Collections/Vector.h"

namespace HamJet::RTE::Collections
{
    template<typename Key, typename T, uint32_t MaxCapacity, class Compare = std::less<Key>>
    class FlatMultiMap
    {
    public:
        // Standard library boilerplate for interoperability:
        // Satisfies Container and AssociativeContainer named Requirements:
        // https://en.cppreference.com/w/cpp/named_req/Container
        // https://en.cppreference.com/w/cpp/named_req/AssociativeContainer
        using key_type = Key;
        using mapped_type = T;
        using value_type = Pair<const key_type, mapped_type>;
        using key_compare = Compare;
        using reference = value_type&;
        using const_reference = const value_type&;
        using iterator = value_type*;
        using const_iterator = const value_type*;
        using difference_type = int32_t;
        using size_type = uint32_t;

        // Constructors:
        /// Constructs an empty container.
        ///
        constexpr FlatMultiMap() = default;

        /// Constructs the container with the contents of the initializer list init.
        ///
        /// This can be made constexpr in C++20 once std::upper_bound is made constexpr.
        /// If needed earlier, an implementation that Adds to the underlying Vector in a sorted order would be another way to do this.
        ///
        explicit FlatMultiMap( std::initializer_list<value_type> items )
        {
            for ( const auto& item : items )
            {
                Insert( item );
            }
        }

        /// Destructs the FlatMultiMap. The destructors of the elements are called and the used storage is deallocated.
        /// Note, that if the elements are pointers, the pointed-to objects are not destroyed.
        ///
        ~FlatMultiMap() = default;

        // Iterators:
        iterator begin() { return MakeIterator( _items.begin() ); }
        const_iterator begin() const { return MakeIterator( _items.begin() ); }
        const_iterator cbegin() const { return MakeIterator( _items.cbegin() ); }
        iterator end() { return MakeIterator( _items.end() ); }
        const_iterator end() const { return MakeIterator( _items.end() ); }
        iterator cend() const { return MakeIterator( _items.cend() ); }

        // Capacity:
        /// Checks if the container has no elements, i.e. whether begin() == end().
        /// empty() in the standard, renamed for consistency with HJ style.
        ///
        constexpr bool IsEmpty() const { return _items.IsEmpty(); }

        /// Returns the number of elements in the container, i.e. std::distance(begin(), end()).
        /// size() in the standard, renamed for consistency with HJ style.
        ///
        constexpr size_type Count() const { return _items.Count(); }

        /// Returns the maximum number of elements the container is able to hold due to system or library implementation limitations,
        /// i.e. std::distance(begin(), end()) for the largest container.
        /// max_size() in the standard, renamed for consistency with HJ style.
        /// Note that the "library implementation limitation" here is that we don't have an allocator to call out to!
        /// We only get what we're given.
        ///
        constexpr size_type Capacity() const { return MaxCapacity; }

        // Modifiers:
        /// Erases all elements from the container. After this call, size() returns zero.
        /// Invalidates any references, pointers, or iterators referring to contained elements.
        ///
        constexpr void Clear() { _items.Clear(); }

        /// Inserts an element into the container.
        /// If the container has elements with equivalent key, inserts at the upper bound of that range.
        /// Will return false if the container is full and the value could therefore not be added.
        /// Invalidates any references, pointers, or iterators referring to contained elements.
        ///
        bool Insert( const value_type& value )
        {
            return _items.Insert( std::upper_bound( _items.begin(), _items.end(), value, CompareByKey{} ),
                                  InternalValueType{ value.Item1, value.Item2 } );
        }

        // Lookup:
        /// Returns the number of elements with key that compares equivalent to the specified argument.
        ///
        size_type Count( const key_type& key ) const
        {
            const auto range = EqualRange( key );
            return ( range.end() - range.begin() );
        }

        /// Checks if there is an element with key equivalent to key in the container.
        ///
        bool Contains( const key_type& key ) const
        {
            // Faster than Count() != 0 as we can return early if we find one, rather than being forced to always scan the whole range.
            return std::any_of( begin(), end(),
                                [key]( const value_type& value )
                                {
                                    return value.Item1 == key;
                                } );
        }

        /// Returns a range containing all elements with the given key in the container.
        /// The range is defined by two iterators, one pointing to the first element that is not less than key and another pointing to the
        /// first element greater than key.
        /// Alternatively, the first iterator may be obtained with LowerBound(), and the second with UpperBound().
        ///
        Span<iterator> EqualRange( const key_type& key )
        {
            const auto [b, e] = std::equal_range( begin(), end(), key, CompareByKey{} );
            return Span<iterator>{ b, e };
        }

        /// Returns a range containing all elements with the given key in the container.
        /// The range is defined by two iterators, one pointing to the first element that is not less than key and another pointing to the
        /// first element greater than key.
        /// Alternatively, the first iterator may be obtained with LowerBound(), and the second with UpperBound().
        ///
        Span<const_iterator> EqualRange( const key_type& key ) const
        {
            const auto [b, e] = std::equal_range( begin(), end(), key, CompareByKey{} );
            return Span<const_iterator>{ b, e };
        }

        /// Returns an iterator pointing to the first element that is not less than (i.e. greater or equal to) key.
        /// The range {begin(), LowerBound(k)} contains everything before k, and {LowerBound(k), end()} contains k and everything after.
        ///
        iterator LowerBound( const key_type& key )
        {
            return std::lower_bound( begin(), end(), key, CompareByKey{} );
        }

        /// Returns an iterator pointing to the first element that is not less than (i.e. greater or equal to) key.
        /// The range {begin(), LowerBound(k)} contains everything before k, and {LowerBound(k), end()} contains k and everything after.
        ///
        const_iterator LowerBound( const key_type& key ) const
        {
            return std::lower_bound( begin(), end(), key, CompareByKey{} );
        }

        /// Returns an iterator pointing to the first element that is greater than key.
        /// The range {begin(), UpperBound(k)} contains k and everything before it, and {UpperBound(k), end()} contains everything after.
        ///
        iterator UpperBound( const key_type& key )
        {
            return std::upper_bound( begin(), end(), key, CompareByKey{} );
        }

        /// Returns an iterator pointing to the first element that is greater than key.
        /// The range {begin(), UpperBound(k)} contains k and everything before it, and {UpperBound(k), end()} contains everything after.
        ///
        const_iterator UpperBound( const key_type& key ) const
        {
            return std::upper_bound( begin(), end(), key, CompareByKey{} );
        }

    private:
        // As this is implemented on-top of a sorted vector, iterators are contiguous.
        // We do have to ensure that the Key is not modifiable, even when supplying a non-const iterator.
        // If the user is allowed to modify the key, they are able to make the underlying vector unsorted, which breaks the map,
        // and invalidates existing pointers/references/iterators.
        // However, internally we need a modifiable Key as our FixedSizeVector does not support non-modifiable objects.
        // This is not for satisfying the named Requirements, just for exposition:
        using InternalValueType = Pair<key_type, mapped_type>;

        // A function object to wrap up the key_compare function object we're given, that then supplies overloads
        // for all the combinations we end up needing once we start using the standard algorithms.
        class CompareByKey : public key_compare
        {
        public:

            constexpr CompareByKey()
            {}

            constexpr bool operator()( const key_type& lhs,
                                       const key_type& rhs ) const
            {
                return key_compare::operator()( lhs, rhs );
            }

            constexpr bool operator()( const value_type& lhs,
                                       const value_type& rhs ) const
            {
                return operator()( lhs.Item1, rhs.Item1 );
            }

            constexpr bool operator()( const InternalValueType& lhs,
                                       const InternalValueType& rhs ) const
            {
                return operator()( lhs.Item1, rhs.Item1 );
            }

            constexpr bool operator()( const value_type& lhs,
                                       const key_type& rhs ) const
            {
                return operator()( lhs.Item1, rhs );
            }

            constexpr bool operator()( const key_type& lhs,
                                       const value_type& rhs ) const
            {
                return operator()( lhs, rhs.Item1 );
            }

            constexpr bool operator()( const InternalValueType& lhs,
                                       const key_type& rhs ) const
            {
                return operator()( lhs.Item1, rhs );
            }

            constexpr bool operator()( const key_type& lhs,
                                       const InternalValueType& rhs ) const
            {
                return operator()( lhs, rhs.Item1 );
            }

            constexpr bool operator()( const InternalValueType& lhs,
                                       const value_type& rhs ) const
            {
                return operator()( lhs.Item1, rhs.Item1 );
            }

            constexpr bool operator()( const value_type& lhs,
                                       const InternalValueType& rhs ) const
            {
                return operator()( lhs.Item1, rhs.Item1 );
            }
        };

        // This is tricky with the std::pair, as we need to know that the layout is identical for a reinterpret_cast to be
        // safe here. This is not guaranteed by the standard and is a bit controversial, as there's nothing stoping partial
        // specialisation of the single const case where it could re-order fields or change padding.
        // However, we're using our much simpler Pair, that does none of these things, so this should be perfectly safe.
        static iterator MakeIterator( InternalValueType* raw )
        {
            return reinterpret_cast<iterator>( raw );
        }

        static const_iterator MakeIterator( const InternalValueType* raw )
        {
            return reinterpret_cast<const_iterator>( raw );
        }

        FixedSizeVector<InternalValueType, MaxCapacity> _items;
    };
}