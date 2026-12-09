/// Helper functions that can be used inside threads.
///
/// @file   Win32ThreadHelper.cpp
/// @date   27/11/2015
///

// Includes
#include <stdint.h>
#include <windows.h>

#include "HamRTime/Threading/ThreadHelper.h"

// Defines & Macros

// Types

// External data

// Local data

// Constant data

// Global data

// External Functions

// Local Functions

namespace HamJet {
namespace RTE {
namespace Threading
{
    /// Suspend execution of the currently running thread for the given
    /// number of milliseconds.
    ///
    void ThreadHelper::Sleep(uint32_t milliseconds)
    {
        // Note that GetTickCount() and Sleep() are funny - GetTickCount()
        // moves to a different clock so that some times it seems that
        // Sleep() returns earlier than it should
        ::Sleep(milliseconds);
    } // Sleep


    ///  The unique identifier of the currently running thread.
    ///
    uint32_t ThreadHelper::ID()
    {
        return GetCurrentThreadId();
    } // ID

}   // namespace Threading
}   // namespace RTE
}   // namespace HamJet
