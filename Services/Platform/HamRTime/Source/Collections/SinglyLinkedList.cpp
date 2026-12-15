/// A doubly-linked list where the list items inherit from SinglyLinkedListNode and
/// carry pointers to the next and previous items. The storage for the List
/// Nodes is managed elsewhere.
///
/// Interface is based on C# SinglyLinkedList<T> for maximum friendliness :-)
/// and similar to our "List" class.
///

// Includes
#include "HamRTime/Collections/SinglyLinkedList.h"
#include "HamRTime/Threading/AutoLock.h"

using namespace HamJet::RTE::Threading;


// Defines & Macros

// Class Implementation
namespace HamJet {
namespace RTE {
namespace Collections
{
BaseSinglyLinkedList::BaseSinglyLinkedList()
    : _pfirst( nullptr ), _plast( nullptr ), _count( 0 )
{ }

void BaseSinglyLinkedList::Clear()
{
    _pfirst = nullptr;
    _plast = nullptr;
    _count = 0;
}


/// Adds the specified Node at the Start of the SinglyLinkedList.
///
void BaseSinglyLinkedList::AddFirst( SinglyLinkedListNode& node )
{
    AutoLock lock;

    node.pNext = _pfirst;

    if ( _plast == nullptr )
    {
        // There was no last - so record this as the last
        _plast = &node;
    }
    // Set this node as the new first
    _pfirst = &node;
    _count++;
}

/// Adds the specified Node at the End of the SinglyLinkedList.
///
void BaseSinglyLinkedList::AddLast( SinglyLinkedListNode& node )
{
    AutoLock lock;

    node.pNext = nullptr;

    if ( _plast != nullptr )
    {
        // There was already a last - link it to the new last
        _plast->pNext = &node;
    }
    else
    {
        // There was no last - therefore there was no first!!!
        // Record this as the first
        _pfirst = &node;
    }
    // Set this node as the new last
    _plast = &node;
    _count++;
}

/// Inserts the specified Node AFTER the specified existing Node in the SinglyLinkedList.
/// Does NOT check that the node we're inserting after is actually included in the list.
/// If unsure the user should call "Contains" first to check (the check is not included
/// by default because it is O(N)).
///
/// If 'after' is 'nullptr', node is inserted at the START of the list.
///
void BaseSinglyLinkedList::AddAfter( SinglyLinkedListNode* pafter, SinglyLinkedListNode& node )
{
    AutoLock lock;

    if ( pafter == nullptr )
    {
        // Inserting before First
        node.pNext = _pfirst;

        if ( node.pNext == nullptr )
        {
            // List was EMPTY - this is now the first AND the last
            _plast = &node;
        }

        _pfirst = &node;
    }
    else if ( pafter == _plast )
    {
        // Inserting after last
        node.pNext = pafter->pNext;

        _plast->pNext = &node;

        _plast = &node;
    }
    else
    {
        // Inserting somewhere in the middle
        node.pNext = pafter->pNext;

        pafter->pNext = &node;
    }
    _count++;
}


/// Removes the specified Node from the SinglyLinkedList.
/// If "skipCheck" is true, the function will NOT check that the item
/// to remove is actually in the list. This can lead to the list being corrupted.
///
bool BaseSinglyLinkedList::Remove( SinglyLinkedListNode& node )
{
    AutoLock lock;

    bool removed = false;

    SinglyLinkedListNode* pprevious = nullptr;
    SinglyLinkedListNode* pwalk = _pfirst;
    for ( ; ( pwalk != nullptr ) && ( pwalk != &node ); pwalk = pwalk->pNext )
    {
        pprevious = pwalk;
    }
    if ( pwalk == &node )
    {
        if ( &node == _pfirst )
        {
            // Removing the first
            _pfirst = node.pNext;
            if ( node.pNext == nullptr )
            {
                // This was the only item in the List - it's now empty
                _plast = nullptr;
            }
        }
        else if ( node.pNext == nullptr )
        {
            // Removing the last (and there is something else first)
            _plast = pprevious;
            pprevious->pNext = nullptr;
        }
        else
        {
            // Removing in the middle of the List
            pprevious->pNext = node.pNext;
        }
        _count--;
        removed = true;
    }

    return removed;
}

/// Removes and returns the Node at the START of the SinglyLinkedList.
///
SinglyLinkedListNode* BaseSinglyLinkedList::RemoveFirst()
{
    AutoLock lock;

    SinglyLinkedListNode* pnode = nullptr;
    if ( _count > 0 )
    {
        pnode = _pfirst;
        Remove( *_pfirst );
        // Set the nodes next and last pointers to nullptr since it's no
        // longer in the list and we're giving back a pointer to it.
        pnode->pNext = nullptr;
    }
    return pnode;
}

/// Removes and returns the Node at the END of the SinglyLinkedList.
///
SinglyLinkedListNode* BaseSinglyLinkedList::RemoveLast()
{
    AutoLock lock;

    SinglyLinkedListNode* pnode = nullptr;

    if ( _count > 0 )
    {
        pnode = _plast;
        Remove( *_plast );

        // Set the nodes next pointer to nullptr since we're giving back
        // a pointer to it.
        pnode->pNext = nullptr;
    }
    return pnode;
}

bool BaseSinglyLinkedList::Contains( const SinglyLinkedListNode& node ) const
{
    for ( const SinglyLinkedListNode* pwalk = _pfirst; pwalk != nullptr; pwalk = pwalk->pNext )
    {
        if ( pwalk == &node )
        {
            return true;
        }
    }
    return false;
}

}
}
}
