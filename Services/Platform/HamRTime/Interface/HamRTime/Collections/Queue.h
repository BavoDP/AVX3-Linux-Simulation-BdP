/// A type-safe thread-safe queue.
///
/// NOTE that the current implementation is optimised for POD (Plain Old Data -
/// Google it) types that can be easily copied with the '=' assignment operator.
/// This may cause code bloat if used a lot with many different types of class
/// and struct types. They may be more suited to the RootQueue implementation
/// that uses memcpy() to enqueue and dequeue items. If so, create another
/// variant of BaseQueueT<T> that uses RootQueue Enqueue/Dequeue/Peek.
///
/// PENDING:(WLF:) It would be nice to get 'Contains' functionality back in
/// here at some point. My first attempt didn't work and it wasn't needed
/// straight away.
/// Look back in previous revisions to find out what was tried before...
/// I.e. - Pre [5368]
///
#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/Threading/AutoLock.h"


// Defines

namespace HamJet {
namespace RTE {
namespace Collections
{
    // Types

    /// A queue of untyped objects. Used as the root class of all Queue types.
    /// Writes to the Tail, reads from the Head.
    /// Do not use this queue directly - use one of the derived class templates
    /// instead ('Queue' and 'QueueN').
    ///
    class RootQueue
    {
    public:
        /// Return true if the queue is full
        bool IsFull() const { return _count == _Capacity; }

        /// Return true if the queue is empty
        bool IsEmpty() const { return _count == 0; }

        /// Discard the item at the tail of the queue.
        ///
        /// @return true  if there was an item at the tail
        ///
        bool Unqueue();

        /// Flushes the queue and makes it empty.
        void Clear();

        /// Returns the number of items currently in the queue
        uint32_t Count() const { return _count; }

        /// Returns the number of items the queue can store
        uint32_t Capacity() const { return _Capacity; }

    protected:
        /// Explicitly delete the default constructor - thou shall not pass
        RootQueue() = delete;
        /// Constructor that causes BaseQueue to allocate storage (with 'new')
        RootQueue(uint32_t capacity, uint32_t itemSize);
        /// Constructor that provides existing storage
        RootQueue(uint8_t* pitems, uint32_t capacity, uint32_t itemSize);

        //PENDING:(WLF:) These are not currently usd by the BaseQueueT<T>
        // implementation.
        // I could leave them here as they do no harm, but I am commenting them
        // out to indicate that they are not used - but may be required in the
        // future...
        //
        ///// Root 'Enqueue' function that copies the item into the tail of the
        ///// queue
        //bool Enqueue(const void* pitem);
        ///// Root 'Dequeue' function that copies the item out from the head of
        ///// the queue
        //bool Dequeue(void* pitem);
        ///// Root 'Peek' function that copies the item from the head of the
        ///// queue but leaves the queue untouched
        //bool Peek(void* pitem);

        void* Item(uint32_t index) const { return _pitems + (_ItemSize * index); }
        uint32_t Next(uint32_t index) const { return (index == (_Capacity - 1)) ? 0 : (index + 1); }

        uint32_t _head;
        uint32_t _tail;
        uint32_t _count;
        const uint32_t _Capacity;
        const uint32_t _ItemSize;
        uint8_t* _pitems;

    };

    /// Base implementation of a Queue optimised for POD (Plain Old Data -
    /// Google it) types that can be easily copied with the '=' assignment
    /// operator.
    /// Do not use this queue directly - use one of the derived class templates
    /// instead ('Queue' and 'QueueN').
    ///
    /// NOTE that this does not use the RootQueue Enqueue/Dequeue/Peek
    /// functions (in favour of the assignment operator).
    ///
    template<typename T>
    class BaseQueueT : public RootQueue
    {
    public:
        virtual bool Enqueue(const T& item)
        {
            HamJet::RTE::Threading::AutoLock lock;
            if (!IsFull())
            {
                ((T*)_pitems)[_tail] = item;
                _tail = Next(_tail);
                _count++;
                return true;
            }
            return false;
        }

        virtual bool Dequeue(T& item)
        {
            HamJet::RTE::Threading::AutoLock lock;
            if (!IsEmpty())
            {
                item = ((T*)_pitems)[_head];
                _head = Next(_head);
                _count--;
                return true;
            }
            return false;
        }

        virtual bool Peek(T& item)
        {
            HamJet::RTE::Threading::AutoLock lock;
            if (!IsEmpty())
            {
                item = ((T*)_pitems)[_head];
                return true;
            }
            return false;
        }

    protected:
        /// Explicitly delete the default constructor - thou shall not pass
        BaseQueueT() = delete;

        /// Constructor that causes RootQueue to allocate storage (with 'new')
        BaseQueueT(uint32_t capacity)
            : RootQueue(capacity, sizeof(T))
        { }
        /// Constructor that provides existing storage
        BaseQueueT(T* pitems, uint32_t capacity)
            : RootQueue((uint8_t*)pitems, capacity, sizeof(T))
        { }
    };


    /// A type-safe thread-safe queue.
    ///
    /// T is the type of the items in the queue. The capacity is set
    /// at creation time.
    ///
    template<typename T>
    class Queue : public BaseQueueT<T>
    {
    public:
        /// Create a new queue that can hold 'capacity' items
        Queue(uint32_t capacity)
            : BaseQueueT<T>(capacity)
        { }
    };

    /// A type-safe thread-safe queue.
    ///
    /// T is the type of the items in the queue. The capacity is set
    /// at compilation time.
    ///
    template<typename T, uint32_t CapacityN>
    class QueueN : public BaseQueueT<T>
    {
    public:
        /// Create a new queue that can hold 'CapacityN' items
        QueueN()
            : BaseQueueT<T>(_items, CapacityN)
        { }

    private:
        T _items[CapacityN];
    };


    // Global data

    // Macros

    // Functions

}
}
}
