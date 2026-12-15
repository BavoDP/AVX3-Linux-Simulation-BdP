/// Provides the system wide allocate only heap via new() and delete()
///
/// @file   Win32SystemHeap.cpp
/// @date    5/11/2008
///

// Includes
#include <stdint.h>
#include <cstdlib>

#include "HamRTime/Memory/SystemHeap.h"
#include "HamRTime/Architecture.h"


// Defines

// Types

// External data

// Local data
namespace HamJet {
namespace RTE {
namespace Memory
{
    // Just a place holder under Win32

    // Size is pretty much irrelevant - we never actually Acquire...
    static uint8_t _heapBuffer[HamJet::RTE::Architecture::alignment];
    Heap SystemHeap::_heap(_heapBuffer, (uint32_t) sizeof(_heapBuffer));
}
}
}
// namespace HamJet::RTE::Memory


// Constant data

// Global data

// Macros

// External Functions
using HamJet::RTE::Memory::SystemHeap;

void* operator new(size_t size)
{
    // This will Assert (Debug) if the SystemHeap is Locked
    SystemHeap::CheckIsUnlocked();
    return malloc( size );
}

void* operator new[]( size_t size )
{
    // This will Assert (Debug) if the SystemHeap is Locked
    SystemHeap::CheckIsUnlocked();
    return malloc( size );
}


// Local Functions
