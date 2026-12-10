/// A simple, allocate only heap.
///
/// @file   Heap.cpp
/// @date   03/11/2015
///

// Includes
#include <stdint.h>

#include "HamRTime/Memory/Heap.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Architecture.h"

// Defines

// Types
using namespace HamJet::RTE;
using namespace HamJet::RTE::Diagnostics;
// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions
namespace HamJet {
namespace RTE {
namespace Memory
{

    Heap::Heap(void* pmemory, uint32_t capacity)
        : _capacity(capacity), _used(0), _failedToAcquire(false),
          _pmemory(static_cast<uint8_t *>(pmemory))
    {
        Trace::Assert(capacity % HamJet::RTE::Architecture::alignment == 0);
    }

    void* Heap::Acquire(size_t size)
    {
        _DEBUG_ASSERT_(size != 0);

        if (size == 0)
        {
            // C++ requires objects have different addresses.  Round up.
            size = HamJet::RTE::Architecture::alignment;
        }

        // Round up to the nearest aligned amount
        size = (size + HamJet::RTE::Architecture::alignment - 1) / HamJet::RTE::Architecture::alignment * HamJet::RTE::Architecture::alignment;

        uint32_t  remain = _capacity - _used;

        if (remain >= size)
        {
            // remain always fits in a uint32_t , and remain >= size, so can cast to uint32_t safely
            _used += (uint32_t )size;

            return _pmemory + _used - size;
        }
        else
        {
            _failedToAcquire = true;
            return NULL;
        }
    }

    void Heap::Clear()
    {
        _used = 0;
        _failedToAcquire = false;
    }

    bool Heap::OwnsItem(void* pitem) const
    {
        uint8_t* p = (uint8_t *)pitem;

        // Must be in our range and aligned
        return p >= _pmemory 
            && p < (_pmemory + _capacity)
            && ((uintptr_t)p & (HamJet::RTE::Architecture::alignment - 1)) == 0;
    }

} // namespace Memory
} // namespace RTE
} // namespace HamJet

void operator delete(void* pitem, HamJet::RTE::Memory::Heap& pool)
{
    (void)pitem;
    (void)pool;
    // You can't delete, only Clear()
    Trace::Assert(false);
}