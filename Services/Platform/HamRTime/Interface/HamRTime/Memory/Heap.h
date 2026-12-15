/// A simple, allocate only heap.
///
#pragma once

// Includes
#include <stdint.h>
#include <stddef.h>

// Defines

// Types

namespace HamJet {
namespace RTE {
namespace Memory
{

    /// A simple, allocate only heap. Optimises speed and
    /// minimises overhead.
    ///
    class Heap
    {
    public:
        Heap(void* pmemory, uint32_t capacity);

        /// Acquire a new item from the heap, if any.
        ///
        /// @return  NULL if insufficient capacity is available
        ///
        void* Acquire(size_t size);

        /// Releases all items.  Note that if the items are classes then
        /// the destructors are not called.  Use with care.
        ///
        void Clear();

        /// Capacity of the heap in bytes
        uint32_t Capacity() const { return _capacity; }
        /// Current number of bytes used in the heap
        uint32_t Used() const { return _used; }

        /// Checking function that returns true if the given item is from
        /// this heap.
        ///
        bool OwnsItem(void* pitem) const;

        /// Get whether this Heap has failed to acquire at least once since last Clear.
        /// Note that this is not the same as used == capacity,
        /// as we may hit our capacity exactly and not fail to acquire,
        /// or we may fail to acquire a larger object even with some memory left.
        ///
        bool FailedToAcquire() const { return _failedToAcquire; }

    private:
        uint32_t _capacity;
        uint32_t _used;
        bool _failedToAcquire;

        uint8_t* _pmemory;
    };

    // Global data

    // Macros

}
}
}

// Functions

inline void* operator new(size_t size, HamJet::RTE::Memory::Heap& heap)
{
    return heap.Acquire(size);
}

void operator delete(void* pitem, HamJet::RTE::Memory::Heap& heap);
