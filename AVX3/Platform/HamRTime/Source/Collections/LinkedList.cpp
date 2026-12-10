/// A doubly-linked list where the list items inherit from LinkedListNode and
/// carry pointers to the next and previous items. The storage for the List
/// Nodes is managed elsewhere.
///
/// Interface is based on C# LinkedList<T> for maximum friendliness :-)
/// and similar to our "List" class.
///

// Includes
#include "HamRTime/Collections/LinkedList.h"
#include "HamRTime/Threading/AutoLock.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::RTE::Threading;


// Defines & Macros

// Class Implementation
namespace HamJet {
namespace RTE {
namespace Collections
{
    BaseLinkedList::BaseLinkedList()
        : _pfirst(nullptr), _plast(nullptr), _count(0)
    { }

    void BaseLinkedList::Clear()
    {
        _pfirst = nullptr;
        _plast = nullptr;
        _count = 0;
    }


    /// Adds the specified Node at the Start of the LinkedList.
    ///
    void BaseLinkedList::AddFirst(LinkedListNode& node)
    {
        AutoLock lock;

        node.pNext = _pfirst;
        node.pPrevious = nullptr;

        if ( _pfirst != nullptr )
        {
            _DEBUG_ASSERT_INFO_( _pfirst != &node, "BaseLinkedList: Attempting to re-insert the same node as first!" );
            // There was already a first - link it to the new first
            _pfirst->pPrevious = &node;
        }
        if ( _plast == nullptr )
        {
            // There was no last - so record this as the last
            _plast = &node;
        }
        // Set this node as the new first
        _pfirst = &node;
        _count++;
    }

    /// Adds the specified Node at the End of the LinkedList.
    ///
    void BaseLinkedList::AddLast(LinkedListNode& node)
    {
        AutoLock lock;

        node.pPrevious = _plast;
        node.pNext = nullptr;

        if ( _plast != nullptr )
        {
            _DEBUG_ASSERT_INFO_( _plast != &node, "BaseLinkedList: Attempting to re-insert the same node as last!" );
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

    /// Inserts the specified Node AFTER the specified existing Node in the LinkedList.
    /// Does NOT check that the node we're inserting after is actually included in the list.
    /// If unsure the user should call "Contains" first to check (the check is not included
    /// by default because it is O(N)).
    ///
    /// If 'after' is 'nullptr', node is inserted at the START of the list.
    ///
    void BaseLinkedList::AddAfter(LinkedListNode* pafter, LinkedListNode& node)
    {
        AutoLock lock;

        _DEBUG_ASSERT_INFO_( pafter != &node, "BaseLinkedList: Attempting to insert a node after itself!" );

        if (pafter == nullptr)
        {
            // Inserting before First
            node.pPrevious = pafter;
            node.pNext = _pfirst;

            // node.pPrevious is 'nullptr'
            if (node.pNext != nullptr)
            {
                node.pNext->pPrevious = &node;
            }
            else
            {
                // List was EMPTY - this is now the first AND the last
                _plast = &node;
            }

            _pfirst = &node;
        }
        else if (pafter == _plast)
        {
            // Inserting after last
            node.pPrevious = pafter;
            node.pNext = pafter->pNext;

            node.pPrevious->pNext = &node;
            // node.pNext is 'nullptr'

            _plast = &node;
        }
        else
        {
            // Inserting somewhere in the middle
            node.pPrevious = pafter;
            node.pNext = pafter->pNext;

            node.pPrevious->pNext = &node;
            node.pNext->pPrevious = &node;
        }
        _count++;
    }

    /// Inserts the specified Node BEFORE the specified existing Node in the LinkedList.
    /// Does NOT check that the node we're inserting before is actually included in the list.
    /// If unsure the user should call "Contains" first to check (the check is not included
    /// by default because it is O(N)).
    ///
    /// If 'before' is 'nullptr', node is inserted at the END of the list.
    ///
    void BaseLinkedList::AddBefore( LinkedListNode* pbefore, LinkedListNode& node )
    {
        AutoLock lock;

        _DEBUG_ASSERT_INFO_( pbefore != &node, "BaseLinkedList: Attempting to insert a node before itself!" );

        if ( pbefore == nullptr )
        {
            // Inserting after Last
            node.pPrevious = _plast;
            node.pNext = pbefore;

            // node.pNext is 'nullptr'
            if ( node.pPrevious != nullptr )
            {
                node.pPrevious->pNext = &node;
            }
            else
            {
                // List was EMPTY - this is now the last AND the first
                _pfirst = &node;
            }

            _plast = &node;
        }
        else if ( pbefore == _pfirst )
        {
            // Inserting before first
            node.pPrevious = pbefore->pPrevious;
            node.pNext = pbefore;

            node.pNext->pPrevious = &node;
            // node.pPrevious is 'nullptr'

            _pfirst = &node;
        }
        else
        {
            // Inserting somewhere in the middle
            node.pNext = pbefore;
            node.pPrevious = pbefore->pPrevious;

            node.pNext->pPrevious = &node;
            node.pPrevious->pNext = &node;
        }
        _count++;
    }

    /// Removes the specified Node from the LinkedList.
    /// If "skipCheck" is true, the function will NOT check that the item
    /// to remove is actually in the list. This can lead to the list being corrupted.
    ///
    bool BaseLinkedList::Remove(LinkedListNode& node, bool skipCheck)
    {
        AutoLock lock;

        bool removed = false;

        // Sanity check that there IS something in the List - just 'cos they're
        // giving us a reference to a Node don't mean it's perfectly safe..
        if ( skipCheck || Contains(node) )
        {
            if ( _count > 0 )
            {
                if ( node.pPrevious == nullptr )
                {
                    // Removing the first
                    _pfirst = node.pNext;
                    if ( node.pNext != nullptr )
                    {
                        node.pNext->pPrevious = nullptr;
                    }
                    else
                    {
                        // This was the ONLY item in the List - it's now EMPTY
                        _plast = nullptr;
                    }
                }
                else if ( node.pNext == nullptr )
                {
                    // Removing the last (and there is something else first)
                    _plast = node.pPrevious;
                    node.pPrevious->pNext = nullptr;
                }
                else
                {
                    // Removing in the middle of the List
                    node.pNext->pPrevious = node.pPrevious;
                    node.pPrevious->pNext = node.pNext;
                }
                _count--;
                removed = true;
            }
        }

        return removed;
    }

    /// Removes and returns the Node at the START of the LinkedList.
    ///
    LinkedListNode* BaseLinkedList::RemoveFirst()
    {
        AutoLock lock;

        LinkedListNode* pnode = nullptr;
        if (_count > 0)
        {
            pnode = _pfirst;
            // Can efficiently use "Remove" here becase the node being
            // removed is the first
            Remove(*_pfirst, true);
            // Set the nodes next and last pointers to nullptr since it's no
            // longer in the list and we're giving back a pointer to it.
            pnode->pNext = nullptr;
            pnode->pPrevious = nullptr;
        }
        return pnode;
    }

    /// Removes and returns the Node at the END of the LinkedList.
    ///
    LinkedListNode* BaseLinkedList::RemoveLast()
    {
        AutoLock lock;

        LinkedListNode* pnode = nullptr;

        if (_count > 0)
        {
            pnode = _plast;
            // Don't use Remove() here because it would be O(N).

            if (pnode->pPrevious != nullptr)
            {
                pnode->pPrevious->pNext = nullptr;
            }
            // Set _plast to the previous node - which may be nullptr if
            // this is the last item in the list.
            _plast = pnode->pPrevious;
            _count--;

            // Set the nodes next and last pointers to nullptr since we're giving back
            // a pointer to it.
            pnode->pNext = nullptr;
            pnode->pPrevious = nullptr;
        }
        return pnode;
    }

    bool BaseLinkedList::Contains(const LinkedListNode& node) const
    {
        for ( const LinkedListNode* pwalk = _pfirst; pwalk != nullptr; pwalk = pwalk->pNext )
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
// HamJet::RTE::Collections
