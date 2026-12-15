/// An Unordered, Flat, Associative Container with equivalent algorithmic complexity to a linear search through a vector.
/// Enforces a 1:1 Mapping of Keys to Values.
/// Interface design is attempting to match std::unordered_map, with modifications to:
/// 1) Allow only a fixed capacity
/// 2) Avoid needing exceptions
/// 3) Avoid Hashes and Allocators: this is unnecessary complexity for us
///
/// This is basically just a wrapper over a Vector and some helper functions, the benefits being that it:
/// 1) Better signals intent
/// 2) Reduces duplication and places for bugs to slip in
/// 3) Handles the invariant that there can only be one value per Key in a systematic way
/// 4) Is a common data structure in other languages and other codebases
///

#pragma once

#include <stdint.h>
#include <initializer_list>
#include <algorithm>
#include "HamRTime/Collections/Pair.h"
#include "HamRTime/Collections/Vector.h"

namespace HamJet::RTE::Collections
{
    template<typename Key, typename T, uint32_t MaxCapacity, class KeyEqual = std::equal_to<Key>>
    class UnorderedFlatMap
    {
    public:
        // Boilerplate to satisfy Container and parts of UnorderedAssociativeContainer:
        // https://en.cppreference.com/w/cpp/named_req/Container
        // https://en.cppreference.com/w/cpp/named_req/UnorderedAssociativeContainer
        // With the exception of hasher, local_iterator, const_local_iterator as these are not relevant to this implementation
        using key_type = Key;
        using mapped_type = T;
        using value_type = Pair<const key_type, mapped_type>;
        using key_equal = KeyEqual;
        using reference = value_type&;
        using const_reference = const value_type&;
        // This is unsorted, so we can allow modification of the underlying node.
        using iterator = value_type*;
        using const_iterator = const value_type*;
        using difference_type = int32_t;
        using size_type = uint32_t;

        // Constructors:
        /// Constructs an empty container.
        ///
        constexpr UnorderedFlatMap() = default;

        /// Constructs the container with the contents of the initializer list init.
        ///
        constexpr explicit UnorderedFlatMap( std::initializer_list<value_type> items )
        {
            for ( const auto& item : items )
            {
                Insert( item );
            }
        }

        /// Destructs the map. The destructors of the elements are called and the used storage is deallocated.
        /// Note, that if the elements are pointers, the pointed-to objects are not destroyed.
        ///
        ~UnorderedFlatMap() = default;

        // Element Access:
        /// We can't throw the out_of_range exception, so rather than returning a reference this will return nullptr
        /// if the container does not have an element with the specified key.
        ///
        mapped_type* At( const key_type& key )
        {
            if ( auto* pelement = Find( key );
                 pelement != end() )
            {
                return &( pelement->Item2 );
            }
            return nullptr;
        }

        const mapped_type* At( const key_type& key ) const
        {
            if ( const auto* pelement = Find( key );
                 pelement != end() )
            {
                return &( pelement->Item2 );
            }
            return nullptr;
        }

        /// We cannot implement operator[] with a reference as it can fail on the internal storage being full.
        /// We could cheat in the same way as At() and return a pointer, but in any case the "friendly" usage
        /// afforded by operator[] is not possible. Prefer InsertOrAssign instead.

        // Iterators:
        iterator begin() { return MakeIterator( _items.begin() ); }
        const_iterator begin() const { return MakeIterator( _items.begin() ); }
        const_iterator cbegin() const { return MakeIterator( _items.cbegin() ); }
        iterator end() { return MakeIterator( _items.end() ); }
        const_iterator end() const { return MakeIterator( _items.end() ); }
        const_iterator cend() const { return MakeIterator( _items.cend() ); }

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

        /// Inserts element(s) into the container, if the container doesn't already contain an element with an equivalent key.
        /// Simply adds to the end of the storage, does not invalidate existing references, pointers, or iterators referring to contained elements.
        /// Will return false if the container already contains an element with the same key, or if the
        /// container is full and the value could therefore not be added.
        ///
        constexpr bool Insert( const value_type& value )
        {
            if ( Contains( value.Item1 ) )
            {
                return false;
            }
            return _items.Add( InternalValueType{ value.Item1, value.Item2 } );
        }

        /// Inserts element(s) into the container, if the container doesn't already contain an element with an equivalent key.
        /// Simply adds to the end of the storage.
        /// If the container already contains an element with an equivalent key, it instead overwrites the existing value.
        /// Returns a pair, the first item being whether the operation succeeded (can fail due to insufficient storage),
        /// the second item being whether this was an Insert (true) or Assign (false)
        ///
        Pair<bool, bool> InsertOrAssign( const key_type& key, const T& value )
        {
            if ( auto* pelement = Find( key );
                 pelement != end() )
            {
                pelement->Item2 = value;
                // Assign always succeeds
                return { true, false };
            }
            else
            {
                // Insert may fail, if it does this has neither succeeded nor inserted, if it succeeds it will have done both
                const bool inserted = Insert( { key, value } );
                return { inserted, inserted };
            }
        }

        /// Not from the standard, but something that we need to be able to do to re-key items without
        /// invalidating iterators or references (except to the replaced item).
        /// We cannot implement Remove + Add as two operations without invalidating all iterators.
        /// We cannot implement extract + insert with the same effect without extra complexity.
        /// This can only work for an unordered flat map, as we do not need to sort or balance by key.
        ///
        bool ChangeKey( const key_type& oldKey, const key_type& newKey )
        {
            if ( Contains( newKey ) )
            {
                // Cannot replace with a key that already exists: Go use that element instead!
                return false;
            }
            // We need the InternalValueType, not the value_type here, so we can't re-use Find(key).
            if ( auto* pelement = std::find_if( _items.begin(), _items.end(), KeyMatches{ oldKey } );
                 pelement != _items.end() )
            {
                pelement->Item1 = newKey;
                return true;
            }
            // key not found, so couldn't replace
            return false;
        }

        /// Remove the element with the given key, if it exists.
        /// If successful, will invalidate existing references, pointers, or iterators referring to contained elements.
        /// In actuality, the implementation only invalidates elements that are contained after the removed element,
        /// but this shouldn't really be depended on.
        /// Returns true if the element existed and was removed, false otherwise.
        ///
        bool Remove( const key_type& key )
        {
            // We need the InternalValueType, not the value_type here, so we can't re-use Find(key).
            if ( auto* pelement = std::find_if( _items.begin(), _items.end(), KeyMatches{ key } );
                 pelement != _items.end() )
            {
                _items.Remove( pelement );
                return true;
            }
            // Not found
            return false;
        }

        // Lookup:
        /// Returns the number of elements with key that compares equivalent to the specified argument.
        ///
        constexpr size_type Count( const key_type& key ) const
        {
            return Contains( key ) ? 1 : 0;
        }

        /// Checks if there is an element with key equivalent to key in the container.
        ///
        constexpr bool Contains( const key_type& key ) const
        {
            // Would like to use any_of here, but that's only constexpr in C++20
            for ( const auto& element : _items )
            {
                if ( key_equal{}( element.Item1, key ) )
                {
                    return true;
                }
            }
            return false;
        }

        /// Finds element with specific key.
        /// IMPORTANT: unlike At, and instead like std::find and other std algorithms, it returns an iterator which will be the end()
        /// of the container if the element couldn't be found, and NOT nullptr.
        iterator Find( const key_type& key )
        {
            return std::find_if( begin(), end(), KeyMatches{ key } );
        }

        const_iterator Find( const key_type& key ) const
        {
            return std::find_if( begin(), end(), KeyMatches{ key } );
        }

    private:
        // We do have to ensure that the Key is not modifiable, even when supplying a non-const iterator.
        // If the user is allowed to modify the key, they will invalidate existing pointers/references/iterators.
        // However, internally we need a modifiable Key as our FixedSizeVector does not support non-modifiable objects.
        // This is not for satisfying the named Requirements, just for exposition:
        using InternalValueType = Pair<key_type, mapped_type>;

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

        struct KeyMatches
        {
            const key_type& TargetKey;

            // Accepts either InternalValueType or value_type:
            bool operator()( const InternalValueType& value ) const
            {
                return key_equal{}( value.Item1, TargetKey );
            }

            bool operator()( const value_type& value ) const
            {
                return key_equal{}( value.Item1, TargetKey );
            }
        };

        FixedSizeVector<InternalValueType, MaxCapacity> _items;
    };
}
