/// Provides the system wide allocate only heap via new() and delete()
///
/// @file   LinuxSystemHeap.cpp
/// @author MLH
/// @date    5/11/2008
///
// A clone of Win32SystemHeap.cpp

// Includes
#include <stdint.h>
#include <cstdlib>

#include "HamRTime/Memory/SystemHeap.h"
#include "HamRTime/Diagnostics/Debug.h"

// Defines

// Types

// External data

// Local data

// Just a place holder under Win32.
namespace HamJet {
namespace RTE {
namespace Memory {
    
    static uint8_t _pheapBuffer[16384];
    Heap SystemHeap::_heap(_pheapBuffer, sizeof(_pheapBuffer));

} // namespace Memory
} // namespace RTE
} // namespace HamJet


// Constant data

// Global data

// Macros

// External Functions

// Local Functions
