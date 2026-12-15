/// A vector is a bit like an Array, which may be dynamically populated with up to a certain Capacity number of items.
/// Provides a safe interface as long as the bounds are checked correctly when manually iterating.
/// Also provides some convenience functions.
///

#pragma once

// Includes
#include <stdint.h>
#include <utility>
#include <algorithm>
#include <type_traits>
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Patterns/Functor.h"
#include "HamRTime/Collections/Span.h"

// Defines

// Types

namespace HamJet {
namespace RTE {
namespace Collections
{
    /// A wrapper for the underlying data of a Vector, that can be accessed via range-for loops.
    ///
    /// Usage:
    /// FixedSizeVector<T, MaximumItems> items;
    /// for ( const VectorIterator<T>& iter : items )
    /// //or( const auto& iterator : items )
    /// {
    ///    T& value = iterator.Item();
    ///    // and if required:
    ///    uint32_t i = iterator.Index();
    ///    ...
    /// }
    ///
    /// Note that the const applies to the Iterator here, not to the Value.
    /// Also note that the const will be added by auto if not by the user, as the * operator overload
    /// has const specifiers.
    ///
    /// If you want to actually understand how this works, the above snippet is translated by the compiler into:
    /// auto && __range = items;
    /// for ( auto __begin = items.begin(),
    ///      __end = items.end();
    ///      __begin != __end; ++__begin )
    /// {
    ///     const auto& iterator = *__begin;
    /// }
    /// Where __begin and __end are of type VectorIterator<T>.
    /// Therefore this type needs to overload the !=, ++ and * operators to work correctly.
    /// In addition, items needs to implement VectorIterator<T>& begin() and end() functions.
    ///
    template<typename T>
    class VectorIterator
    {
    public:
        /// Satisfy the iterator trait requirements used by the standard library (eg in algorithms) for specialisation and overloading.
        using iterator_category = std::forward_iterator_tag;
        using value_type = VectorIterator<T>;
        using difference_type = std::ptrdiff_t;
        using pointer = VectorIterator<T>*;
        using reference = VectorIterator<T>&;

        /// The accessor for the item stored by the iterator.
        ///
        T& Item() const { return **_pcurrent; }

        /// Accessor for the index of the current item.
        ///
        uint32_t Index() const { return ( _pcurrent - _pstart ); }

        /// For use internal to Array classes only:

        /// Construct the iterator with a pointer to the fixed size storage.
        /// It is required to construct, hold and return two iterators,
        /// one pointed to the start (which will be incremented) and one pointed to the end.
        ///
        explicit VectorIterator( T** pdata ) :
            _pstart( pdata ),
            _pcurrent( pdata )
        {}

        /// Call on begin() to point the begin iterator back to the start.
        ///
        void Reset()
        {
            _pcurrent = _pstart;
        }

        /// Call on end() to point the end iterator to the current end.
        ///
        void Set( T** pdata )
        {
            _pcurrent = pdata;
        }

        /// This is what allows begin() != end() to work.
        ///
        bool operator!= ( const VectorIterator<T>& other )
        {
            return this->_pcurrent != other._pcurrent;
        }

        /// This is required to satisfy the iterator requirements
        ///
        bool operator== ( const VectorIterator<T>& other )
        {
            return this->_pcurrent == other._pcurrent;
        }

        /// This is what is used to iterate from the beginning to the end.
        ///
        void operator++()
        {
            ++_pcurrent;
        }

        /// This is what is used to actually get the iterator.
        /// It uses the * operator assuming it's a pointer, but we
        /// can overload that operator.
        ///
        /// All functions intended to be used inside the range-for expression are const,
        /// and anything required by the underlying implementation is non-const.
        /// So forcing the automatic dereference to be const means the user can't screw it up!
        ///
        const VectorIterator<T>& operator*()
        {
            return *this;
        }

    private:
        T** const _pstart;
        T** _pcurrent;
    };

    template <typename T>
    class ConstVectorIterator
    {
    public:
        /// Satisfy the iterator trait requirements used by the standard library (eg in algorithms) for specialisation and overloading.
        using iterator_category = std::forward_iterator_tag;
        using value_type = ConstVectorIterator<T>;
        using difference_type = std::ptrdiff_t;
        using pointer = ConstVectorIterator<T>*;
        using reference = ConstVectorIterator<T>&;

        /// The accessor for the item stored by the iterator.
        ///
        const T& Item() const { return **_pcurrent; }

        /// Accessor for the index of the current item.
        ///
        uint32_t Index() const { return ( _pcurrent - _pstart ); }

        /// For use internal to Array classes only:

        /// Construct the iterator with a pointer to the fixed size storage.
        /// It is required to construct, hold and return two iterators,
        /// one pointed to the start (which will be incremented) and one pointed to the end.
        ///
        explicit ConstVectorIterator( T*const* pdata ) :
            _pstart( pdata ),
            _pcurrent( pdata )
        {}

        /// Call on end() to point the end iterator to the current end.
        ///
        void Set( T** pdata )
        {
            _pcurrent = pdata;
        }

        /// This is what allows begin() != end() to work.
        ///
        bool operator!= ( const ConstVectorIterator<T>& other )
        {
            return this->_pcurrent != other._pcurrent;
        }

        /// This is required to satisfy the iterator requirements
        ///
        bool operator== ( const ConstVectorIterator<T>& other )
        {
            return this->_pcurrent == other._pcurrent;
        }

        /// This is what is used to iterate from the beginning to the end.
        ///
        void operator++()
        {
            ++_pcurrent;
        }

        /// This is what is used to actually get the iterator.
        /// It uses the * operator assuming it's a pointer, but we
        /// can overload that operator.
        ///
        /// All functions intended to be used inside the range-for expression are const,
        /// and anything required by the underlying implementation is non-const.
        /// So forcing the automatic dereference to be const means the user can't screw it up!
        ///
        const ConstVectorIterator<T>& operator*()
        {
            return *this;
        }

    private:
        T*const* const _pstart;
        T*const* _pcurrent;
    };

    // A read-only view of a Vector is implemented by a Span over ConstVectorIterators.
    template<typename T>
    using VectorView = Span<ConstVectorIterator<T>>;

    /// An interface to a Vector that may be dynamically populated with items.
    /// Always has a fixed Capacity, but also has a Count of currently populated items,
    /// and the amount of Free Space left.
    ///
    template <typename T>
    class Vector
    {
    public:
        /// Get the Capacity of the Vector
        ///
        virtual uint32_t Capacity() const = 0;

        /// Get a modifiable reference to an item in the Vector
        /// Will TRACE_ASSERT if an attempt is made to read
        /// outside the Capacity.
        ///
        virtual T& Item( uint32_t i ) = 0;

        /// Get a const reference to an item in the Vector
        /// Will TRACE_ASSERT if an attempt is made to read
        /// outside the Capacity.
        ///
        virtual const T& Item( uint32_t i ) const = 0;

        /// Get the Count of currently populated items
        ///
        virtual uint32_t Count() const = 0;

        /// Get the amount of Free Space available
        ///
        virtual uint32_t FreeSpace() const = 0;

        /// Get whether the index given is the last valid index.
        /// May be implemented differently by different inheriting classes.
        ///
        virtual bool IsLastValidIndex( uint32_t i ) const = 0;

        /// Add a reference to an item.
        /// Returns whether the item was added successfully.
        ///
        virtual bool Add( T& item ) = 0;

        /// Get a modifiable pointer to an item in the Array
        /// Will return nullptr if an attempt is made to read
        /// outside the LastValidIndex.
        ///
        virtual T* ItemIfExists( uint32_t i ) = 0;

        /// Get a constant pointer to an item in the Array
        /// Will return nullptr if an attempt is made to read
        /// outside the LastValidIndex.
        ///
        virtual const T* ItemIfExists( uint32_t i ) const = 0;

        /// Clear out the currently populated items
        ///
        virtual void Clear() = 0;

        /// C++ range-for loop support:
        virtual VectorIterator<T> begin() = 0;
        virtual ConstVectorIterator<T> begin() const = 0;
        virtual VectorIterator<T> end() = 0;
        virtual ConstVectorIterator<T> end() const = 0;
        // Note that cbegin / cend are NEVER called by range-based for loops
        // See https://en.cppreference.com/w/cpp/language/range-for
        virtual ConstVectorIterator<T> cbegin() const = 0;
        virtual ConstVectorIterator<T> cend() const = 0;
    };

    /// Helper functions to operate on Vectors.
    /// Defined outside of the base class and re-implemented for convenience in the derived classs
    /// as Crossworks threw a wobbly.

    /// Find the first item satisfying the predicate
    ///
    template<typename T>
    T* Find( Vector<T>& vector, HamJet::RTE::Patterns::IFunctor<bool, const T&>& predicate )
    {
        // We can safely cast away the const on the T*, because we added it by treating the vector as const when it isn't actually.
        return const_cast<T*>( Find( std::as_const( vector ), predicate ) );
    }

    /// Find the first item satisfying the predicate, as const from a const Vector
    ///
    template<typename T>
    const T* Find( const Vector<T>& vector, HamJet::RTE::Patterns::IFunctor<bool, const T&>& predicate )
    {
        for ( uint32_t i = 0; i < vector.Count(); i++ )
        {
            const T& item = vector.Item( i );
            if ( predicate( item ) )
            {
                return &item;
            }
        }
        return nullptr;
    }

    /// Find the first item satisfying the predicate
    ///
    template<typename T>
    T* Find( Vector<T>& vector, bool( *predicate )( const T& item ) )
    {
        // We can safely cast away the const on the T*, because we added it by treating the vector as const when it isn't actually.
        return const_cast<T*>( Find( std::as_const( vector ), predicate ) );
    }

    /// Find the first item satisfying the predicate, as const from a const Vector
    ///
    template<typename T>
    const T* Find( const Vector<T>& vector, bool( *predicate )( const T& item ) )
    {
        for ( uint32_t i = 0; i < vector.Count(); i++ )
        {
            const T& item = vector.Item( i );
            if ( predicate( item ) )
            {
                return &item;
            }
        }
        return nullptr;
    }

    /// Find the first item satisfying the predicate
    ///
    template<typename T, typename... X>
    T* Find( Vector<T>& vector, bool( *predicate )( const T& item, const X& ...args ), const X& ...args )
    {
        // We can safely cast away the const on the T*, because we added it by treating the vector as const when it isn't actually.
        return const_cast<T*>( Find( std::as_const( vector ), predicate, args... ) );
    }

    /// Find the first item satisfying the predicate, as const from a const Vector
    ///
    template<typename T, typename... X>
    const T* Find( const Vector<T>& vector, bool( *predicate )( const T& item, const X& ...args ), const X& ...args )
    {
        for ( uint32_t i = 0; i < vector.Count(); i++ )
        {
            const T& item = vector.Item( i );
            if ( predicate( item, args... ) )
            {
                return &item;
            }
        }
        return nullptr;
    }

    /// Perform an action on each populated item
    ///
    template<typename T>
    void ForEach( Vector<T>& vector, HamJet::RTE::Patterns::IFunctor<void, T&>& action )
    {
        for ( uint32_t i = 0; i < vector.Count(); i++ )
        {
            T& item = vector.Item( i );
            action( item );
        }
    }

    /// Note that this implementation of Vector only stores references to the values inside it, and is not considered as the owner of the memory.
    /// This makes it quite useful as you can store references to items of any class deriving from T, and then pass it to code as a Vector of
    /// the base class. In exchange, you must make sure the actual memory for the object remains valid for the lifetime of the Vector yourself.
    template<typename T, uint32_t _Capacity>
    class ReferenceVector : public Vector<T>
    {
    public:
        /// The Vector starts out Empty
        ///
        ReferenceVector() :
            _itemCount( 0 )
        {}

        // Construct with a single item
        explicit ReferenceVector( T& item ) :
            ReferenceVector()
        {
            _items[_itemCount++] = &item;
        }

        /// Copy Constructor - more efficient than the default
        /// as it only copies the populated items.
        ///
        ReferenceVector( const ReferenceVector<T, _Capacity>& other )
        {
            _itemCount = other._itemCount;
            for ( uint32_t i = 0; i < _itemCount; i++ )
            {
                _items[i] = other._items[i];
            }
        }

        /// Copy assignment operator - more efficient than the default
        /// as it only copies the populated items.
        ///
        ReferenceVector<T, _Capacity>& operator= ( const ReferenceVector<T, _Capacity>& other )
        {
            _itemCount = other._itemCount;
            for ( uint32_t i = 0; i < _itemCount; i++ )
            {
                _items[i] = other._items[i];
            }
            return *this;
        }

        /// @see Vector::Capacity
        ///
        uint32_t Capacity() const override { return _Capacity; }

        /// @see Vector::Item
        ///
        T& Item( uint32_t i ) override
        {
            _TRACE_ASSERT_( i < _itemCount );
            return *_items[i];
        }

        /// @see Vector::Item (const overload)
        ///
        const T& Item( uint32_t i ) const override
        {
            _TRACE_ASSERT_( i < _itemCount );
            return *_items[i];
        }

        /// @see Vector::Count
        ///
        uint32_t Count() const override { return _itemCount; }

        /// @see Vector::FreeSpace
        ///
        uint32_t FreeSpace() const override { return Capacity() - _itemCount; }

        /// @see Vector::IsLastValidIndex
        /// The LastValidIndex of a Reference Vector is the index of the last populated item.
        ///
        bool IsLastValidIndex( uint32_t i ) const override
        {
            return ( i == ( _itemCount - 1 ) );
        }

        /// @see Vector::Add
        /// As items are added by reference, we can guarantee that all items in the array that are
        /// populated are non-null.
        ///
        bool Add( T& item ) override
        {
            if ( _itemCount >= _Capacity )
            {
                return false;
            }
            _items[_itemCount++] = &item;
            return true;
        }

        /// @see Vector::ItemIfExists
        ///
        T* ItemIfExists( uint32_t i ) override
        {
            return ( i < _itemCount ) ? _items[i] : nullptr;
        }

        /// @see Vector::ItemIfExists (const overload)
        ///
        const T* ItemIfExists( uint32_t i ) const override
        {
            return ( i < _itemCount ) ? _items[i] : nullptr;
        }

        /// @see Vector::Clear
        /// We don't need to reset the pointers as we're guaranteed
        /// to never access out of bounds.
        ///
        void Clear() override
        {
            _itemCount = 0;
        }

        /// Find the first item satisfying the predicate
        ///
        T* Find( HamJet::RTE::Patterns::IFunctor<bool, const T&>& predicate )
        {
            return HamJet::RTE::Collections::Find( *this, predicate );
        }

        /// Find the first item satisfying the predicate
        ///
        const T* Find( HamJet::RTE::Patterns::IFunctor<bool, const T&>& predicate ) const
        {
            return HamJet::RTE::Collections::Find( *this, predicate );
        }

        /// Find the first item satisfying the predicate
        /// Note that lambdas passed as "predicate" won't automatically decay to function pointers
        /// when calling this method due to the variadic arguments. If you want to use a lambda you can either:
        ///   - Use a hack to force the lambda to decay to a function point, e.g.
        ///     myVec.Find( +myLambdaPredicate, arg1 );
        ///   - If you only need to pass one argument to the predicate (which is the case most of the time), define
        ///     a new overload of this method that just takes one arg
        ///   - Use std::find_if
        ///   - Template this method like std::find and just have a unary predicate
        ///   - ... or just define a function and pass that in
        ///
        template<typename... X>
        T* Find( bool( *predicate )( const T& item, const X& ...args ), const X& ...args )
        {
            return HamJet::RTE::Collections::Find( *this, predicate, args... );
        }

        /// Find the first item satisfying the predicate
        ///
        template<typename... X>
        const T* Find( bool( *predicate )( const T& item, const X& ...args ), const X& ...args ) const
        {
            return HamJet::RTE::Collections::Find( *this, predicate, args... );
        }

        /// Find the first item satisfying the predicate
        ///
        const T* Find( bool( *predicate )( const T& item ) ) const
        {
            return HamJet::RTE::Collections::Find( *this, predicate );
        }

        /// Return true if any entry satisfies the predicate
        ///
        bool Any( bool( *predicate )( const T& item ) ) const
        {
            return HamJet::RTE::Collections::Find( *this, predicate ) != nullptr;
        }

        /// Return true if any entry satisfies the predicate
        ///
        template<typename... X>
        bool Any( bool( *predicate )( const T& item, const X& ...args ), const X& ...args ) const
        {
            return HamJet::RTE::Collections::Find( *this, predicate, args... ) != nullptr;
        }

        /// Perform an action on each populated item
        ///
        void ForEach( HamJet::RTE::Patterns::IFunctor<void, T&>& action )
        {
            HamJet::RTE::Collections::ForEach( *this, action );
        }

        /// C++ range-for loop support:

        /// @see Vector::begin()
        ///
        VectorIterator<T> begin() override
        {
            VectorIterator<T> iter( &( _items[0] ) );
            return iter;
        }

        ConstVectorIterator<T> begin() const override
        {
            ConstVectorIterator<T> iter( &( _items[0] ) );
            return iter;
        }

        /// @see Vector::end()
        ///
        VectorIterator<T> end() override
        {
            VectorIterator<T> iter( &( _items[_itemCount] ) );
            return iter;
        }

        ConstVectorIterator<T> end() const override
        {
            ConstVectorIterator<T> iter( &( _items[_itemCount] ) );
            return iter;
        }

        /// @see Vector::cbegin()
        ///
        ConstVectorIterator<T> cbegin() const override
        {
            ConstVectorIterator<T> iter( &( _items[0] ) );
            return iter;
        }

        /// @see Vector::end()
        ///
        ConstVectorIterator<T> cend() const override
        {
            ConstVectorIterator<T> iter( &( _items[_itemCount] ) );
            return iter;
        }

    private:
        T* _items[_Capacity];
        uint32_t _itemCount;
    };

    /// A fixed size implementation of a Vector.
    /// The type T must be default-constructible, and either copyable or movable.
    /// If default construction is not possible, consider using FixedSizeVector<optional<T>> as a workaround,
    /// or implementing this class using placement new and a buffer rather than as a wrapper on a C Array.
    /// The only reason this has not been implemented is time constraints.
    ///
    /// Does not actually inherit from Vector as it's not really suitable to do so. The Iterators don't work and Add should take T rather than T&.
    /// In any case it is much more flexible to define interfaces in terms of Spans and other such View types, and construct these
    /// when required rather than using virtual dispatch.
    /// With this in mind Vector would be better named ReferenceVector and ReferenceVector as FixedSizeReferenceVector.
    /// Or we should just use something like FixedSizeVector<std::reference_wrapper<T>>.
    ///
    template<typename T, uint32_t _Capacity>
    class FixedSizeVector
    {
    public:
        using value_type = T;

        static_assert( std::is_default_constructible_v<T>, "The type T must be default-constructible" );
        static_assert( std::is_copy_assignable_v<T> || std::is_move_assignable_v<T>, "The type T must be either copyable or movable" );

        /// The Vector starts out Empty
        ///
        constexpr FixedSizeVector() :
            _items{},
            _itemCount( 0 )
        {}

        /// If T has a destructor, it will be called if the Vector that owns it is destroyed.
        ///
        ~FixedSizeVector() = default;

        // Construct with a single item
        explicit constexpr FixedSizeVector( const T& item ) :
            FixedSizeVector()
        {
            static_assert( std::is_copy_assignable_v<T>, "The type must be copyable to be duplicated across the whole Vector" );
            _items[_itemCount++] = item;
        }

        // No "move" version of the single item constructor

        /// Copy Constructor - more efficient than the default
        /// as it only copies the populated items.
        ///
        constexpr FixedSizeVector( const FixedSizeVector<T, _Capacity>& other )
        {
            static_assert( std::is_copy_assignable_v<T>, "This type is move-only, use a temporary or use std::move to create one" );

            _itemCount = other._itemCount;
            for ( uint32_t i = 0; i < _itemCount; i++ )
            {
                _items[i] = other._items[i];
            }
        }

        /// Copy assignment operator - more efficient than the default
        /// as it only copies the populated items.
        ///
        constexpr FixedSizeVector<T, _Capacity>& operator= ( const FixedSizeVector<T, _Capacity>& other )
        {
            static_assert( std::is_copy_assignable_v<T>, "This type is move-only, use a temporary or use std::move to create one" );

            _itemCount = other._itemCount;
            for ( uint32_t i = 0; i < _itemCount; i++ )
            {
                _items[i] = other._items[i];
            }
            return *this;
        }

        /// Move Constructor - more efficient than the default
        /// as it only moves the populated items.
        ///
        constexpr FixedSizeVector( FixedSizeVector<T, _Capacity>&& other )
        {
            _itemCount = other._itemCount;
            for ( uint32_t i = 0; i < _itemCount; i++ )
            {
                _items[i] = std::move( other._items[i] );
            }

            other.Clear();
        }

        /// Move assignment operator - more efficient than the default
        /// as it only moves the populated items.
        ///
        constexpr FixedSizeVector<T, _Capacity>& operator= ( FixedSizeVector<T, _Capacity>&& other )
        {
            _itemCount = other._itemCount;
            for ( uint32_t i = 0; i < _itemCount; i++ )
            {
                _items[i] = std::move( other._items[i] );
            }

            other.Clear();
            return *this;
        }

        /// @see Vector::Capacity
        ///
        static constexpr uint32_t Capacity() { return _Capacity; }

        /// @see Vector::Item
        ///
        T& Item( uint32_t i )
        {
            _TRACE_ASSERT_( i < _itemCount );
            return _items[i];
        }

        /// @see Vector::Item (const overload)
        ///
        const T& Item( uint32_t i ) const
        {
            _TRACE_ASSERT_( i < _itemCount );
            return _items[i];
        }

        /// @see Vector::Count
        ///
        constexpr uint32_t Count() const { return _itemCount; }

        /// @see Vector::FreeSpace
        ///
        constexpr uint32_t FreeSpace() const { return Capacity() - _itemCount; }

        /// @see Vector::IsLastValidIndex
        /// The LastValidIndex of a Vector is the index of the last populated item.
        ///
        constexpr bool IsLastValidIndex( uint32_t i ) const
        {
            return ( i == ( _itemCount - 1 ) );
        }

        /// Add an item, by copy
        ///
        constexpr bool Add( const T& item )
        {
            static_assert( std::is_copy_assignable_v<T>, "This type is move-only, use a temporary or use std::move to create one" );

            if ( _itemCount >= _Capacity )
            {
                return false;
            }
            _items[_itemCount++] = item;
            return true;
        }

        /// Add an item, by move
        ///
        constexpr bool Add( T&& item )
        {
            if ( _itemCount >= _Capacity )
            {
                return false;
            }
            _items[_itemCount++] = std::move( item );
            return true;
        }

        /// Insert an item *before* the given position, by copy, moving everything after it downwards.
        /// Returns whether the addition succeeded (it will fail if there is no free space).
        /// Will TRACE_ASSERT if an attempt is made to insert an item using an iterator that is > end().
        /// Inserting at end() is OK, this is equivalent to a normal Add.
        /// Behaviour is undefined if the position is outside of the range begin()..(begin() + Capacity()).
        ///
        constexpr bool Insert( T* position, const T& item )
        {
            static_assert( std::is_copy_assignable_v<T>, "This type is move-only, use a temporary or use std::move to create one" );

            if ( _itemCount >= _Capacity )
            {
                return false;
            }
            // Note: Checking for begin() <= position is unnecessary, as it is always true except for UB.
            _TRACE_ASSERT_( position <= end() );
            // Shift everything from where we want to insert on by one. Move backwards because moving forwards
            // over the same range doesn't work so good.
            const auto last = end();
            ++_itemCount;
            std::move_backward( position, last, end() );
            // Now that we've made a space, add our item
            *position = item;
            return true;
        }


        /// Insert an item *before* the given position, by move, moving everything after it downwards.
        /// Returns whether the addition succeeded (it will fail if there is no free space).
        /// Will TRACE_ASSERT if an attempt is made to insert an item using an iterator that is > end().
        /// Inserting at end() is OK, this is equivalent to a normal Add.
        /// Behaviour is undefined if the position is outside of the range begin()..(begin() + Capacity()).
        ///
        constexpr bool Insert( T* position, T&& item )
        {
            if ( _itemCount >= _Capacity )
            {
                return false;
            }
			// Note: Checking for begin() <= position is unnecessary, as it is always true except for UB.
            _TRACE_ASSERT_( position <= end() );
            // Shift everything from where we want to insert on by one. Move backwards because moving forwards
            // over the same range doesn't work so good.
            const auto last = end();
            ++_itemCount;
            std::move_backward( position, last, end() );
            // Now that we've made a space, add our item
            *position = std::move( item );
            return true;
        }

        /// Remove the item at the given position, moving everything after it upwards to fill the gap.
        /// Will TRACE_ASSERT if an attempt is made to remove an item using an iterator that is >= end().
        /// Behaviour is undefined if the position is outside of the range begin()..(begin() + Capacity()).
        ///
        constexpr void Remove( T* position )
        {
            // Note: Checking for begin() <= position is unnecessary, as it is always true except for UB.
            _TRACE_ASSERT_( position < end() );
            // Shift everything after the removed item back by one, overwriting the removed item.
            std::move( position + 1, end(), position );
            --_itemCount;
        }

        /// Remove the item at the given index, moving everything after it upwards to fill the gap.
        /// Checks that the index is valid and returns true if it was and the removal succeeded, or false otherwise.
        ///
        constexpr bool RemoveAt( uint32_t i )
        {
            if ( i >= _itemCount )
            {
                return false;
            }
            Remove( begin() + i );
            return true;
        }

        /// @see Vector::ItemIfExists
        ///
        constexpr T* ItemIfExists( uint32_t i )
        {
            return ( i < _itemCount ) ? &_items[i] : nullptr;
        }

        /// @see Vector::ItemIfExists (const overload)
        ///
        constexpr const T* ItemIfExists( uint32_t i ) const
        {
            return ( i < _itemCount ) ? &_items[i] : nullptr;
        }

        /// @see Vector::Clear
        /// We don't need to reset the pointers to trivially destructible items as we're guaranteed
        /// to never access out of bounds.
        ///
        constexpr void Clear()
        {
            if constexpr ( std::is_trivially_destructible_v<T> )
            {
                _itemCount = 0;
            }
            else
            {
                // Ensure destructors run (if applicable) on Clear,
                // resetting the "uninitialised" items to default.
                for ( ; _itemCount > 0; _itemCount-- )
                {
                    _items[_itemCount - 1] = T{};
                }
            }
        }

        constexpr bool IsEmpty() const { return _itemCount == 0; }

        /// C++ range-for loop support:

        /// @see Vector::begin()
        ///
        constexpr T* begin()
        {
            return &( _items[0] );
        }

        constexpr const T* begin() const
        {
            return cbegin();
        }

        constexpr const T* cbegin() const
        {
            return &( _items[0] );
        }

        /// @see Vector::end()
        ///
        constexpr T* end()
        {
            return &( _items[_itemCount] );
        }

        constexpr const T* end() const
        {
            return cend();
        }

        constexpr const T* cend() const
        {
            return &( _items[_itemCount] );
        }

    private:
        T _items[_Capacity];
        uint32_t _itemCount;
    };
}
}
}

