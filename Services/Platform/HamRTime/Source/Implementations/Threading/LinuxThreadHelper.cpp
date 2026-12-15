/// Helper functions to be used inside Linux threads.

#include "HamRTime/Threading/ThreadHelper.h"

#include <errno.h>
#include <time.h>

namespace HamJet::RTE::Threading
{
    void ThreadHelper::Sleep( uint32_t milliseconds )
    {
        timespec remaining{};
        remaining.tv_sec = milliseconds / 1000;
        remaining.tv_nsec = ( milliseconds % 1000 ) * 1000000L;

        // Resume the remaining sleep if a signal interrupts it. If this happens, Linux will populate the struct with
        // the remaining time, so we can issue the call again immediately https://man7.org/linux/man-pages/man2/nanosleep.2.html.
        while ( nanosleep( &remaining, &remaining ) == -1 && errno == EINTR )
        {
        }
    }
}
