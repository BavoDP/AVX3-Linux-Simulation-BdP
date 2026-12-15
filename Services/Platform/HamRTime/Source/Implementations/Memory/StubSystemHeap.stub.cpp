/// Provides the system wide allocate only heap via new() and delete()
///
/// @file   StubSystemHeap.cpp
/// @date   03/11/2015
///

// Includes
#include "HamRTime/Memory/SystemHeap.h"
#include "HamRTime/Diagnostics/Debug.h"

#include <cstdlib>

// Defines

// Types

// External data

// Local data

namespace HamJet {
namespace RTE {
namespace Memory {
    
    // Just a testing stub.
    static uint8_t _pheapBuffer[1];
    Heap SystemHeap::_heap(_pheapBuffer, (uint32_t) sizeof(_pheapBuffer));

} // namespace Memory
} // namespace RTE
} // namespace HamJet


// Constant data

// Global data

// Macros

// External Functions

// Local Functions
