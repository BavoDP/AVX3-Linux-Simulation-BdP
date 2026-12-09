///
/// A type safe ordered list.
///
/// @file   List.h
/// @date   22/06/2007
///

#pragma once

// Includes
#include <stdint.h>
#include <stddef.h>

// Defines

// Types

namespace HamJet {
namespace RTE {
namespace Collections
{
    /// A list of untyped objects. Used as the base class of List<T>
    ///
    class BaseList
    {
    public:
        /// Warning: don't add a BaseList destructor -- see note in Pool.h.

        static const int32_t NotFound = -1;

        /// Returns the number of items in the list
        uint32_t Count() const { return _index; }

        /// Returns the number of remaining items that could fit in the list
        uint32_t RemainingCount() const { return _capacity - _index; }

        /// Returns true if all items in the list are used
        bool IsFull() const { return _index == _capacity; }

        /// Returns true if the list is empty.
        bool IsEmpty() const { return _index == 0; }

        /// Returns the number of items the list can store
        uint32_t Capacity() const { return _capacity; }

        /// Clears the list and makes it empty.
        void Clear();

        /// Removes the element at the specified index of the List.
        /// Note that this is an array list, so removing is O(N).
        void RemoveAt(uint32_t index);

        /// Gets a simple pointer to the array of items in the list.
        /// Returns size of the array currently in use (in bytes).
        /// Designed to be used for encoding directly into PDU blobs
        /// and arrays.
        uint32_t GetRawData(const uint8_t** pdata) const { *pdata = _pitems; return _index* _itemSize; }

    protected:
        BaseList(uint32_t capacity, uint32_t itemSize);

        BaseList( uint32_t capacity, uint32_t itemSize, uint8_t* pstorage );

        bool Add(const void* pitem);
        bool Remove(const void* pitem);
        void* Item(uint32_t index) const;
        int32_t IndexOf(const void* pitem) const;
        bool Insert(uint32_t index, const void* pitem);

    private:
        uint8_t* _pitems;
        uint32_t _index;
        const uint32_t _capacity;
        const uint32_t _itemSize;
    };

    /// A type safe ordered list.
    ///
    /// T is the type of the items in the list.  The capacity is set
    /// at creation time.
    ///
    template<class T>
    class List : public BaseList
    {
    public:
        /// Create a new list that can hold 'capacity' items
        List(uint32_t capacity)
            : BaseList(capacity, sizeof(T))
        {
        }

        /// Add a copy of the given item to the list.
        ///
        /// @return  true if the item was added, false if the list is
        ///          full
        ///
        bool Add(const T& item)
        {
            return BaseList::Add(&item);
        }

        /// Removes the LAST occurrence of the given item from the List.
        ///
        /// Note that this is an array list, so removing is O(N).
        ///
        bool Remove(const T& item)
        {
            return BaseList::Remove(&item);
        }

        /// Get a item from the list by index
        ///
        /// @return  the item, or 'nullptr' if index was past the end of the
        ///          list
        ///
        T* Item(uint32_t index) const
        {
            return static_cast<T*>(BaseList::Item(index));
        }

        /// Scan the list and find the item that matches the given
        /// predicate.
        ///
        /// The predicate is called for each item in the list.  The
        /// predicate should return true if the item matches, or false to
        /// keep searching.
        ///
        /// @param predicate  a function to call on each item
        ///
        /// @return           the item matched by the predicate, or 'nullptr'
        ///                   if the predicate returned false for all
        ///                   items
        ///
        T* Find(bool(*predicate)(const T& item)) const;

        /// Scan the list and find the item that matches the given
        /// predicate.
        ///
        /// The predicate is called for each item in the list.  The
        /// predicate should return true if the item matches, or false to
        /// keep searching.
        ///
        /// @param predicate  a function to call on each item
        /// @param args        the rest of the arguments to pass to the predicate
        ///
        /// @return           the item matched by the predicate, or 'nullptr'
        ///                   if the predicate returned false for all
        ///                   items
        ///
        template<typename... X>
        T* Find(bool(*predicate)(const T& item, const X& ...args), const X& ...args) const;

        /// Scan the list and find the item that matches the given
        /// predicate.
        ///
        /// With this version of Find, the predicate takes the item parameter
        /// as a T directly, without a reference -- nicer for lists of pointers.
        /// It also returns a T directly, meaning you must supply a not-found
        /// value to Find (usually 'nullptr' for lists of pointers).
        ///
        /// @param predicate  a function to call on each item
        /// @param args        the rest of the arguments to pass to the predicate
        /// @param notFound   value returned if predicate false for all items
        ///
        /// @return           the item matched by the predicate, or notFound
        ///                   if the predicate returned false for all items
        ///
        template<typename... X>
        T Find(bool(*predicate)(T item, const X& ...args), T notFound, const X& ...args) const;

        /// Finds the index of the given item in the list.
        ///
        /// @return  the index, or NotFound if the item was not found
        ///
        int32_t IndexOf(const T& item) { return BaseList::IndexOf(&item); }

        /// Inserts the given item at the given index. If the index is
        /// past the end of the list, then add to the end.
        ///
        /// @return true if the item was added, false if list was already full.
        ///
        bool Insert(uint32_t index, const T& item) { return BaseList::Insert(index, &item); }

        /// Inserts the given item so that the list is sorted according to
        /// the comparator. Item will be inserted at the first point where the comparator
        /// returns a value > 0, with the item to add being the 'right' argument.
        ///
        /// @return true if the item was added, false if list was already full.
        ///
        bool Insert(int32_t(*comparator)(const T& left, const T& right), const T& item);

    protected:
        /// Create a new list that can hold 'capacity' items inside the given storage
        List(uint32_t capacity, T* pstorage)
            : BaseList(capacity, sizeof(T), reinterpret_cast<uint8_t*>( pstorage ) )
        {
        }
    };

    /// A List that uses a compile-time known storage
    ///
    template<class T, uint32_t _Capacity>
    class FixedSizeList : public List<T>
    {
    public:
        FixedSizeList() :
            List<T>( _Capacity, _storage )
        {}

        /// Copy Constructor
        ///
        FixedSizeList( const FixedSizeList& other ) :
            List<T>( _Capacity, _storage )
        {
            for ( uint32_t i = 0; i < other.Count(); i++ )
            {
                List<T>::Add( other._storage[i] );
            }
        }

        /// Assignment operator
        FixedSizeList& operator= ( const FixedSizeList& other )
        {
            for ( uint32_t i = 0; i < other.Count(); i++ )
            {
                List<T>::Add( other._storage[i] );
            }
            return *this;
        }

    private:
        T _storage[_Capacity];
    };

    // External data

    // Local data

    // Constant data

    // Global data

    // Macros

    // External Functions

    // Local Functions

    template<typename T>
    T* List<T>::Find(bool(*predicate)(const T&)) const
    {
        for (uint32_t i = 0; i < Count(); i++)
        {
            if (predicate(*Item(i)))
            {
                return Item(i);
            }
        }
        return nullptr;
    }

    template<typename T>
    template<typename... X>
    T* List<T>::Find(bool(*predicate)(const T&, const X& ...), const X& ...args) const
    {
        for (uint32_t i = 0; i < Count(); i++)
        {
            if (predicate(*Item(i), args...))
            {
                return Item(i);
            }
        }
        return nullptr;
    }

    template<typename T>
    template<typename... X>
    T List<T>::Find(bool(*predicate)(T, const X& ...), T notFound, const X& ...args) const
    {
        for (uint32_t i = 0; i < Count(); i++)
        {
            T item = *Item(i);
            if (predicate(item, args...))
            {
                return item;
            }
        }
        return notFound;
    }

    template<typename T>
    bool List<T>::Insert(int32_t(*comparator)(const T& left, const T& right), const T& item)
    {
        // Scan through until we find the right place to insert
        for (uint32_t i = 0; i < Count(); i++)
        {
            if (comparator(*Item(i), item) > 0)
            {
                return Insert(i, item);
            }
        }
        // Never found.  Must be the last item.
        return Add(item);
    }
}
}
}

