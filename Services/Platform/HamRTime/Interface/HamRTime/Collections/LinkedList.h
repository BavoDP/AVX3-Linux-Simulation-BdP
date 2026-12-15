/// A doubly-linked list where the list items inherit from LinkedListNode and
/// carry pointers to the next and previous items. The storage for the list
/// Nodes is managed elsewhere. If you need a singly linked list, see "SinglyLinkedList"
///
/// Interface is based on C# LinkedList<T> for maximum friendliness :-)
/// and similar to our "List" class.
///
/// PENDING - future enhancements:
///   * "Apply" method - apply a function to every element in the list.
///   * "Insert" method - insert an item so that the list is sorted according
///     to a given comparitor.
///   * Support for range based for loops
///   * Add iterator (see SinglyLinkedList)
///

#pragma once

// Includes
#include <stdint.h>


// Defines & Macros

// Types

namespace HamJet {
namespace RTE {
namespace Collections
{

    /// A node in a linked list. In most cases a list item will inherit
    /// from this class to allocate the appropriate memory.
    ///
    class LinkedListNode
    {
    public:
        /// Pointer to the next item in the linked list.  May be null.
        LinkedListNode* pNext;
        /// Pointer to the previous item in the linked list.  May be null.
        LinkedListNode* pPrevious;

    protected:
        LinkedListNode() :
            pNext(nullptr), pPrevious(nullptr)
        { }
    };

    /// A doubly-linked list where the list items inherit from LinkedListNode and
    /// carry pointers to the next and previous items. The storage for the list
    /// Nodes is managed elsewhere.
    ///
    /// Interface is based on C# LinkedList<T> for maximum friendliness :-)
    /// and similar to our "List" class.
    ///
    class BaseLinkedList
    {
    public:

        /// Create a new BaseLinkedList.
        /// The storage for the Nodes is managed elsewhere.
        ///
        BaseLinkedList();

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

        void AddAfter( LinkedListNode* pafter, LinkedListNode& node );
        void AddBefore( LinkedListNode* pbefore, LinkedListNode& node );
        void AddFirst( LinkedListNode& node );
        void AddLast( LinkedListNode& node );
        bool Contains( const LinkedListNode& node ) const;
        bool Remove( LinkedListNode& node, bool skipCheck );
        LinkedListNode* RemoveFirst();
        LinkedListNode* RemoveLast();

        // Pointer to the first node
        LinkedListNode* _pfirst;

        // Pointer to the last node
        LinkedListNode* _plast;

        // Number of nodes in the list
        uint32_t _count;
    };

    template<typename T>
    class LinkedList : public BaseLinkedList
    {
    public:

        LinkedList() = default;

        /// Inserts the specified Node AFTER the specified existing Node in the LinkedList.
        /// Does NOT check that the node we're inserting after is actually included in the list.
        /// If unsure the user should call "Contains" first to check (the check is not included
        /// by default because it is O(N)).
        ///
        /// If 'after' is 'nullptr', Node is inserted at the START of the list.
        ///
        void AddAfter( T* pafter, T& item )
        {
            BaseLinkedList::AddAfter( static_cast<LinkedListNode*>(pafter), static_cast<LinkedListNode&>(item) );
        }

        /// Inserts the specified Node BEFORE the specified existing Node in the LinkedList.
        /// Does NOT check that the node we're inserting before is actually included in the list.
        /// If unsure the user should call "Contains" first to check (the check is not included
        /// by default because it is O(N)).
        ///
        /// If 'before' is 'nullptr', Node is inserted at the END of the list.
        ///
        void AddBefore( T* pbefore, T& item )
        {
            BaseLinkedList::AddBefore( static_cast<LinkedListNode*>(pbefore), static_cast<LinkedListNode&>(item) );
        }

        /// Adds the specified Node at the Start of the LinkedList.
        ///
        void AddFirst(T& item) { BaseLinkedList::AddFirst(static_cast<LinkedListNode&>(item)); }

        /// Adds the specified Node at the End of the LinkedList.
        ///
        void AddLast(T& item) { BaseLinkedList::AddLast(static_cast<LinkedListNode&>(item)); }

        /// Does the list already contain the specified item?
        ///
        bool Contains(T& item) { return BaseLinkedList::Contains(static_cast<LinkedListNode&>(item)); }

        /// Removes the specified Node from the LinkedList.
        /// If "skipCheck" is true, the function will NOT check that the item
        /// to remove is actually in the list. This can lead to the list being corrupted.
        ///
        bool Remove(T& item, bool skipCheck = false) { return BaseLinkedList::Remove(static_cast<LinkedListNode&>(item), skipCheck); }

        /// Removes and returns the Node at the Start of the LinkedList.
        ///
        T* RemoveFirst() { return static_cast<T*>( BaseLinkedList::RemoveFirst() ); }

        /// Removes and returns the Node at the End of the LinkedList.
        ///
        T* RemoveLast() { return static_cast<T*>( BaseLinkedList::RemoveLast() ); }

        /// Gets the First Node of the LinkedList.
        ///
        T* First() const { return static_cast<T*>( _pfirst ); }

        /// Gets the Last Node of the LinkedList.
        ///
        T* Last() const { return static_cast<T*>( _plast ); }

        /// Returns the item following the given item in the list.  A
        /// helper method to make type safe iterating easier.
        ///
        /// @return   the item following pitem, or nullptr on end of list
        ///
        static T* Next( const T& item ) { return static_cast<T*>( item.pNext ); }

        /// Returns the item before the given item in the list.  A
        /// helper method to make type safe iterating easier.
        ///
        /// @return   the item preceding pitem, or nullptr on start of list
        ///
        static T* Previous( const T& item ) { return static_cast<T*>( item.pPrevious ); }

        /// Scan the list and find the item that matches the given
        /// predicate.
        ///
        /// The predicate is called for each item in the list.  The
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
        /// The predicate is called for each item in the list.  The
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

    };

    // Global data

    // Macros

    // Functions
    template<typename T>
    template<typename X>
    T* LinkedList<T>::Find( bool( *predicate )( const T& item, const X& arg ), const X& arg ) const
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
    T* LinkedList<T>::Find( bool( *predicate )( const T& ) ) const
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

}
}
}
// namespace HamJet::RTE::Collections
