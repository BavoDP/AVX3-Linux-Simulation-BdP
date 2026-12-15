/// A singly-linked list where the list items inherit from SinglyLinkedListNode and
/// carry pointers to the next item. The storage for the list
/// Nodes is managed elsewhere.
///
/// Interface is similar to C# LinkedList<T> and our LinkedList class, but
/// with some methods missing as they are harder to implement for a LinkedList
/// and weren't needed at time of implementation.
///

#pragma once

// Includes
#include <stdint.h>
#include <cstddef>


// Defines & Macros

// Types

namespace HamJet {
namespace RTE {
namespace Collections
{

/// A node in a linked list. In most cases a list item will inherit
/// from this class to allocate the appropriate memory.
///
class SinglyLinkedListNode
{
public:
    /// Pointer to the next item in the linked list.  May be null.
    SinglyLinkedListNode* pNext;

protected:
    SinglyLinkedListNode() :
        pNext( nullptr )
    { }
};


/// A singlydoubly-linked list where the list items inherit from SinglyLinkedListNode and
/// carry pointers to the next items. The storage for the list
/// Nodes is managed elsewhere.
///
class BaseSinglyLinkedList
{
public:

    /// Create a new BaseSinglyLinkedList.
    /// The storage for the Nodes is managed elsewhere.
    ///
    BaseSinglyLinkedList();

    /// Gets the number of Nodes actually contained in the LinkedList.
    ///
    uint32_t Count() const { return _count; }

    /// Removes all items from the list.
    /// NOTE:- Does NOT actually clear pointers of the LinkedListNode items themselves -
    /// only the LinkedList data itself is cleared.
    ///
    void Clear();

    /// Returns true if the list is empty.
    ///
    bool IsEmpty() const { return ( _count == 0 ); }

protected:

    void AddAfter( SinglyLinkedListNode* pafter, SinglyLinkedListNode& node );
    void AddFirst( SinglyLinkedListNode& node );
    void AddLast( SinglyLinkedListNode& node );
    bool Contains( const SinglyLinkedListNode& node ) const;
    bool Remove( SinglyLinkedListNode& node );
    SinglyLinkedListNode* RemoveFirst();
    SinglyLinkedListNode* RemoveLast();

    // Pointer to the first node
    SinglyLinkedListNode* _pfirst;

    // Pointer to the last node
    SinglyLinkedListNode* _plast;

    // Number of nodes in the list
    uint32_t _count;
};

template<typename T>
class SinglyLinkedListIterator;

template<typename T>
class SinglyLinkedList : public BaseSinglyLinkedList
{
public:

    using iterator = SinglyLinkedListIterator<T>;
    using difference_type = ptrdiff_t;
    using size_type = size_t;
    using value_type = T;
    using pointer = T*;
    using reference = T&;

    SinglyLinkedList() = default;

    /// Inserts the specified Node AFTER the specified existing Node in the SinglyLinkedList.
    /// Does NOT check that the node we're inserting after is actually included in the list.
    /// If unsure the user should call "Contains" first to check (the check is not included
    /// by default because it is O(N)).
    ///
    /// If 'after' is 'nullptr', Node is inserted at the START of the list.
    ///
    void AddAfter( T* pafter, T& item )
    {
        BaseSinglyLinkedList::AddAfter( static_cast<SinglyLinkedListNode*>( pafter ), static_cast<SinglyLinkedListNode&>( item ) );
    }

    /// Adds the specified Node at the Start of the LinkedList.
    ///
    void AddFirst( T& item ) { BaseSinglyLinkedList::AddFirst( static_cast<SinglyLinkedListNode&>( item ) ); }

    /// Adds the specified Node at the end of the SinglyLinkedList.
    ///
    void AddLast( T& item ) { BaseSinglyLinkedList::AddLast( static_cast<SinglyLinkedListNode&>( item ) ); }

    /// Does the list already contain the specified item?
    ///
    bool Contains( T& item ) { return BaseSinglyLinkedList::Contains( static_cast<SinglyLinkedListNode&>( item ) ); }

    /// Removes the specified Node from the SinglyLinkedList.
    ///
    bool Remove( T& item ) { return BaseSinglyLinkedList::Remove( static_cast<SinglyLinkedListNode&>( item ) ); }

    /// Removes and returns the Node at the start of the SinglyLinkedList.
    ///
    T* RemoveFirst() { return static_cast<T*>( BaseSinglyLinkedList::RemoveFirst() ); }

    /// Removes and returns the Node at the end of the SinglyLinkedList.
    ///
    T* RemoveLast() { return static_cast<T*>( BaseSinglyLinkedList::RemoveLast() ); }

    /// Gets the First Node of the SinglyLinkedList.
    ///
    T* First() const { return static_cast<T*>( _pfirst ); }

    /// Gets the Last Node of the SinglyLinkedList.
    ///
    T* Last() const { return static_cast<T*>( _plast ); }

    /// Returns the item following the given item in the list.  A
    /// helper method to make type safe iterating easier.
    ///
    /// @return   the item following pitem, or nullptr on end of list
    ///
    static T* Next( const T& item ) { return static_cast<T*>( item.pNext ); }

    /// Scan the list and find the item that matches the given
    /// predicate.
    ///
    /// The predicate is called for each item in the list. The
    /// predicate should return true if the item matches, or false to
    /// keep searching.
    ///
    /// @param predicate  a function to call on each item
    ///
    /// @return           the item matched by the predicate, or nullptr
    ///                   if the predicate returned false for all
    ///                   items
    ///
    T* Find( bool( *predicate )( const T& item ) ) const;

    /// Scan the list and find the item that matches the given
    /// predicate.
    ///
    /// The predicate is called for each item in the list. The
    /// predicate should return true if the item matches, or false to
    /// keep searching.
    ///
    /// @param predicate  a function to call on each item
    /// @param arg        the second argument to pass to the predicate
    ///
    /// @return           the item matched by the predicate, or 'nullptr'
    ///                   if the predicate returned false for all
    ///                   items
    ///
    template<typename X>
    T* Find( bool( *predicate )( const T& item, const X& arg ), const X& arg ) const;

    /// Iterator accessors
    const iterator begin() const { return iterator( First() ); }
    const iterator end() const { return iterator( nullptr ); }

};

// Global data

// Macros

// Functions
template<typename T>
template<typename X>
T* SinglyLinkedList<T>::Find( bool( *predicate )( const T& item, const X& arg ), const X& arg ) const
{
    for ( T* pwalk = First(); pwalk != nullptr; pwalk = Next( *pwalk ) )
    {
        if ( predicate( *pwalk, arg ) )
        {
            return pwalk;
        }
    }
    return nullptr;
}

template<typename T>
T* SinglyLinkedList<T>::Find( bool( *predicate )( const T& ) ) const
{
    for ( T* pwalk = First(); pwalk != nullptr; pwalk = Next( *pwalk ) )
    {
        if ( predicate( *pwalk ) )
        {
            return pwalk;
        }
    }
    return nullptr;
}

/// Iterator for SinglyLinkedList<T>
/// This is needed rather than just using a pointer because operator++ needs to
/// call item.Next
///
template<typename T>
class SinglyLinkedListIterator
{
public:
    SinglyLinkedListIterator( T* pitem )
        : _pitem( pitem )
    {
    }

    bool operator==( const SinglyLinkedListIterator<T>& other )
    {
        return ( _pitem == other._pitem );
    }

    bool operator!=( const SinglyLinkedListIterator<T>& other )
    {
        return !( *this == other );
    }

    // Prefix
    SinglyLinkedListIterator& operator++()
    {
        if ( _pitem == nullptr )
        {
            // Already at the end
            return *this;
        }
        _pitem = static_cast<T*>( _pitem->pNext );
        return *this;
    }

    // Postfix
    SinglyLinkedListIterator operator++( int32_t dummy )
    {
        if ( _pitem == nullptr )
        {
            // Already at the end
            return *this;
        }
        (void)dummy;
        SinglyLinkedListIterator<T> clone( *this );
        _pitem = _pitem.Next();
        return clone;
    }

    T& operator*() { return *_pitem; }

private:
    T* _pitem;
};

}
}
}
