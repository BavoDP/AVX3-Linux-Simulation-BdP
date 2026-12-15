/// A queue of pointers to Buffers utilising a LinkedList to allow easy
/// insertion and removal.
/// The Buffer Queue has an option to allow setting of an Event when
/// something is attempted to be added to the Queue.
///
/// @file   BufferQueue.h
/// @date   11/09/2015
///

#ifndef __BUFFERQUEUE_H__
#define __BUFFERQUEUE_H__

// Includes
#include <stdint.h>

#include "HamRTime/Blocking/ISettable.h"
#include "HamRTime/Collections/LinkedList.h"
#include "HamRTime/Collections/Buffer.h"


// Defines & Macros

// Types

// Forward-declare the Unit Test classes so we can be friends :-)
// Need to forward-declare as they are not in this namespace.
class TestBufferQueue;
class TestSortedBufferQueue;


namespace HamJet {
namespace RTE {
namespace Collections
{

    class BufferListNode : public LinkedListNode
    {
    public:
        /// A pointer to the actual Buffer item. Storage for this is
        /// managed elsewhere.
        ///
        Buffer* pItem;
    };

    typedef LinkedList<BufferListNode> BufferLinkedList;

    /// A linked queue of pointers to objects of type BufferT (derived from
    /// Buffer) with a capacity set at construction (run-time).
    ///
    template<class BufferT>
    class BufferQueue
    {
    public:
        static const uint32_t DefaultCapacity = 20; //WLF:-CSR-: TEMPORARY???

        /// Create a new Buffer Queue for BufferT* objects with the default
        /// capacity and no 'Enqueue' event.
        ///
        BufferQueue()
            : _capacity(DefaultCapacity), _penqueueEvent(nullptr),
            _maxQueuedCount(0), _rejectedEnqueueCount(0)
        {
            InitialiseStorage();
        }

        /// Create a new Buffer Queue for BufferT* objects with the specified
        /// capacity that sets the notifying Event on any call to 'Enqueue()'.
        ///
        BufferQueue(uint32_t capacity, HamJet::RTE::Blocking::ISettable* penqueueEvent = nullptr)
            : _capacity(capacity), _penqueueEvent(penqueueEvent),
            _maxQueuedCount( 0 ), _rejectedEnqueueCount( 0 )
        {
            InitialiseStorage();
        }

        /// Enqueue a single buffer of type BufferT onto the tail of this buffer
        /// queue, and Set the notifying Event if one has been supplied.
        /// The BufferT object will have it's reference count incremented.
        ///
        /// 'Virtual' so it can be overridden by SortedBufferQueue.
        ///
        /// @param buffer  The buffer to add to the tail of this buffer queue.
        ///
        virtual bool Enqueue(BufferT& buffer)
        {
            bool success = false;
            BufferListNode* pnode = _unusedNodes.RemoveFirst();

            if (pnode != nullptr)
            {
                pnode->pItem = &buffer;
                // -:BQUSERCLAIM:- Search on this text to find all matching un-claims...
                pnode->pItem->RegisterClaim();
                _usedNodes.AddLast( *pnode );
                // Update High-tide mark
                if ( _usedNodes.Count() > _maxQueuedCount )
                {
                    _maxQueuedCount = _usedNodes.Count();
                }
                success = true;
            }
            else
            {
                _rejectedEnqueueCount++;
            }

            HamJet::RTE::Blocking::ISettable::SafeSet(_penqueueEvent);
            return success;
        } // Enqueue

        /// Dequeue a single buffer of type BufferT from the head of this buffer
        /// queue.
        /// If desired, the BufferT object will have it's reference count decremented.
        /// However the normal expected operation is for the caller to decrement the
        /// reference count once it has finished with the object.
        ///
        /// @param releaseClaim Whether or not to decrement the object's reference
        ///                     count auto-magically (defaults to 'false').
        ///
        /// @return A pointer to the dequeued buffer. If a buffer cannot be
        ///         dequeued 'nullptr' will be returned.
        ///
        BufferT* Dequeue( bool releaseClaim =false )
        {
            BufferT* pbuffer = nullptr;
            BufferListNode* pnode = _usedNodes.RemoveFirst();

            if (pnode != nullptr)
            {
                pbuffer = (BufferT*)(pnode->pItem);
                if ( releaseClaim )
                {
                    // -:BQUSERCLAIM:- Release the claim made at Enqueue()...
                    // -:SBQUSERCLAIM:- Release the claim made at Enqueue()/Requeue()...
                    pnode->pItem->ReleaseClaim();
                }
                _unusedNodes.AddLast(*pnode);
            }
            return pbuffer;
        } // Dequeue

        /// Get a pointer to the buffer at the head of the queue without
        /// dequeuing it.
        ///
        BufferT* Peek() const
        {
            BufferListNode* pnode = _usedNodes.First();
            if (pnode != nullptr)
            {
                return (BufferT*)(pnode->pItem);
            }
            return nullptr;
        } // Peek

        /// Get a pointer to the buffer at the tail of the queue.
        ///
        BufferT* PeekTail() const
        {
            BufferListNode* pnode = _usedNodes.Last();
            if (pnode != nullptr)
            {
                return (BufferT*)(pnode->pItem);
            }
            return nullptr;
        } // PeekTail

        /// Get the number of buffers currently in the buffer queue.
        ///
        uint32_t Count() const { return _usedNodes.Count(); }

        /// Get the maximum capacity of the buffer queue.
        ///
        uint32_t Capacity() const { return _capacity; }

        // Metrics
        /// All-time High-tide mark of items in the queue
        uint32_t MaxQueuedCount() const { return _maxQueuedCount; }
        /// Number of times an Enqueue() was rejected 'cos the queue was full
        uint16_t RejectedQueueCount() const { return _rejectedEnqueueCount; }

    protected:
        BufferLinkedList _usedNodes;
        BufferLinkedList _unusedNodes;
        BufferListNode* _pnodes;
        const uint32_t _capacity;
        HamJet::RTE::Blocking::ISettable* const _penqueueEvent;

        void InitialiseStorage()
        {
            // Thise is one of the unavoidable uses of 'new' that we can't
            // eliminate. It is the price of having variable-sized BufferQueues.
            _pnodes = new BufferListNode[_capacity];
            // PENDING:(WLF:-CSR-:) We should _DEBUG_ASSERT_ on this call to 'new'
            // returning 'nullptr' - BUT we're in a Header file ('cos Template) so
            // can't #include "Debug.h"!!!
            // If we don't get the storage - leave '_unusedNodes' EMPTY!
            if (_pnodes != nullptr)
            {
                for (uint32_t i = 0; i < _capacity; i++)
                {
                    _unusedNodes.AddLast(_pnodes[i]);
                }
            }
        }

        // Metrics
        /// All-time High-tide mark of items in the queue
        uint32_t _maxQueuedCount;
        /// Number of times an Enqueue() was rejected 'cos the queue was full
        uint16_t _rejectedEnqueueCount;

        // Give the Unit Test classes deep access
        friend class ::TestBufferQueue;
        friend class ::TestSortedBufferQueue;
    };


    // Global data

    // Macros

    // Functions

} // Collections
} // RTE
} // HamJet

#endif // __BUFFERQUEUE_H__
