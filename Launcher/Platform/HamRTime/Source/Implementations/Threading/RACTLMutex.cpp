///
/// Provides a Rowley Associates Crossworks Tasking Library (CTL) specific implementation of the Mutex class
///
/// @file   RACTLMutex.cpp
/// @date   8/8/2018
///

// Includes
#include "HamRTime/Threading/Mutex.h"
#include "HamRTime/OSAL.h"
#include "HamRTime/Diagnostics/Debug.h"
#include <ctl_api.h>

// Defines

// Types

// External data

// Local data
namespace
{
    HamJet::RTE::Threading::Mutex GlobalMutex;

    CTL_MUTEX_t CtlMutexs[HamJet::RTE::Threading::MutexCapacity];
    int MutexCount = 0;

    bool initialised = false;
}

namespace HamJet {
namespace RTE {
namespace Threading
{
    // Local data

    // Constant data

    // Global data

    // Macros

    // External Functions

    // Local Functions

    void Mutex::Lock()
    {
        if (!OSAL::Initialised())
        {
            // Do not perform Lock and Unlock operations until startup has been complete,
            // the Idle thread has been created, and the CTL library has been initialised
            // (during C runtime startup, Lock and Unlock can be called many times before
            //  main is executed, from constructors of static objects)
            return;
        }

        if (_handle == nullptr)
        {
            if (!initialised)
            {
               for ( int i = 0; i < MutexCapacity; ++i )
               {
                   ctl_mutex_init(&CtlMutexs[i]);
               }
               initialised = true;
            }

            // Check for availability
            _TRACE_ASSERT_( MutexCount < MutexCapacity );

            // Allocate the OS mutex to this Mutex instance
            _handle = &CtlMutexs[MutexCount++];
        }

        ctl_mutex_lock((CTL_MUTEX_t *)_handle, CTL_TIMEOUT_NONE, 0);
    }

    void Mutex::Unlock()
    {
        if (!OSAL::Initialised())
        {
            // Do not perform Lock and Unlock operations until startup has been complete,
            // the Idle thread has been created, and the CTL library has been initialised
            // (during C runtime startup, Lock and Unlock can be called many times before
            //  main is executed, from constructors of static objects)
            return;
        }

        ctl_mutex_unlock((CTL_MUTEX_t *)_handle);
    }

    Mutex& Mutex::Global()
    {
        return GlobalMutex;
    }

} // namespace Threading
} // namespace RTE
} // namespace HamJet