/// Provides the system wide allocate only heap via new() and delete()
///
/// @file   RACTLSystemHeap.cpp
/// @date    02/11/2015
///

// Includes
#include <stdint.h>

#include "HamRTime/Memory/SystemHeap.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"

// Defines

// Types

// External data
extern uint8_t __heap_start__;
extern uint8_t __heap_end__;

// Local data
namespace HamJet {
namespace RTE {
namespace Memory
{

    // Use the Rowley configured heap.  Make sure it initialises first
    // before any other static constructors.
    Heap SystemHeap::_heap __attribute__ ((init_priority (101))) (&__heap_start__, &__heap_end__ - &__heap_start__);

} // namespace Memory
} // namespace RTE
} // namespace HamJet

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

void* operator new(size_t size)
{
    return HamJet::RTE::Memory::SystemHeap::Acquire(size);
}

void* operator new[](size_t size)
{
    return HamJet::RTE::Memory::SystemHeap::Acquire(size);
}

void operator delete(void* ptr)
{
    // Never free
    _DEBUG_ASSERT_(false);
}

void operator delete[](void* ptr)
{
    // Never free
    _DEBUG_ASSERT_(false);
}

void* malloc(size_t size)
{
    // Never malloc()
    _TRACE_ASSERT_(false);
    return nullptr;
}

void free(void* ptr)
{
    // Never free
    _DEBUG_ASSERT_(false);
}
