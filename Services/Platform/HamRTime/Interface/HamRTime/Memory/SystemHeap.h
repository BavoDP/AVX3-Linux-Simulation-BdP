/// Provides the system wide allocate only heap via new() and delete()
///
/// @file   SystemHeap.h
/// @date   03/11/2015
///

#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/Memory/Heap.h"


// Defines

// Types
namespace HamJet {
namespace RTE {
namespace Memory
{

    /// Provides the system wide allocate only heap via new() and delete()
    ///
    class SystemHeap
    {
    public:
        static void* Acquire(size_t size);

        /// Returns heap used as a Percentage of total.
        static uint8_t Usage();
        /// Returns number of bytes remaining (amount of free space).
        static uint16_t BytesFree();

        static bool IsValid(void* pitem);
        static void Validate();

        /// "Lock" the System Heap - no more 'new' calls should be made from here on.
        static void Lock();

        /// Check for the System Heap being unlocked - doesn't return any state as we
        /// currently just _DEBUG_ASSERT_() and write a Trace Warning message.
        /// We currently always try to allocate even if the Heap is locked.
        static void CheckIsUnlocked();

    private:
        /// Maximum size of an item. Not a real restriction, but used for validation.
        static const uint16_t _MaxSize = 8192;
        /// Guard value in the header
        static const uint16_t _Guard = 0xF703;
        /// Size of the header in bytes
        static const uint32_t _HeaderSize = sizeof( uint16_t ) * 2;

        static Heap _heap;

        static bool _locked;

        /// Whether or not to provide allocation data via Trace.
        static const bool _TraceOn = false;
    };

}
}
}
// namespace HamJet::RTE::Memory

// Global data

// Macros

// Functions
