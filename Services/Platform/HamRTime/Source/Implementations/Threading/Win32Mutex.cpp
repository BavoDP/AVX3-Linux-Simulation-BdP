///
/// Provides a Windows-specific implementation of the Mutex class
///
/// @file   Win32Mutex.cpp
/// @date   8/8/2018
///

// Includes
#include <windows.h>
#include "HamRTime/Threading/Mutex.h"
#include "HamRTime/Diagnostics/Debug.h"

// Defines

// Types

// External data

// Local data
namespace
{
    HamJet::RTE::Threading::Mutex GlobalMutex;
    int MutexCount = 0;
}

namespace HamJet {
namespace RTE {
namespace Threading
{

    // Constant data

    // Global data

    // Macros

    // External Functions

    // Local Functions

    void Mutex::Lock()
    {
        if (_handle == nullptr)
        {
            _handle = CreateMutex(nullptr, false, nullptr);
            _TRACE_ASSERT_(_handle != nullptr);

            // We don't really have any limitation in this implementation, but simulate the 'pool-empty'
            // that occurs in the RACTL implementation so developers remember to bump MutexCapacity when necessary
            ++MutexCount;
            _DEBUG_ASSERT_INFO_( MutexCount <= MutexCapacity, "ERROR: YOU NEED TO BUMP THE MutexCapacity!!! DO IT NOW!!! ");
        }
        DWORD result = WaitForSingleObject(_handle, INFINITE);
        _DEBUG_ASSERT_(result == WAIT_OBJECT_0);
    }

    void Mutex::Unlock()
    {
        bool success = ReleaseMutex(_handle);
        _DEBUG_ASSERT_(success);
    }

    Mutex& Mutex::Global()
    {
        return GlobalMutex;
    }

} // namespace Threading
} // namespace RTE
} // namespace HamJet
