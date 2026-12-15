/// Helper functions that can be used inside threads.
///

// Includes
#include <stdint.h>
#include <ctl_api.h>

#include "HamRTime/Threading/ThreadHelper.h"
#include "HamRTime/Diagnostics/Debug.h"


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
        // Correct for the ctl Tick period being something other than 1msec
        _DEBUG_ASSERT_(milliseconds <= (UINT32_MAX / ctl_get_ticks_per_second()));
        milliseconds *= ctl_get_ticks_per_second();
        milliseconds /= 1000;
        if (milliseconds == 0)
        {
            milliseconds = 1;
        }
        ctl_timeout_wait(ctl_get_current_time() + milliseconds);

    }


    ///  The unique identifier of the currently running thread.
    ///
    uint32_t ThreadHelper::ID()
    {
        return (uint32_t)ctl_task_executing;

    }

}
}
}
