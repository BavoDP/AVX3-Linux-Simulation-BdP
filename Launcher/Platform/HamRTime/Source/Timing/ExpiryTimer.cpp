/// A polled timer that expires after a given timeout.
///
/// Note: This does not handle timer wrapping: SystemTick wraps around the timer's starting point
///

// Includes
#include <stdint.h>

#include "HamRTime/Timing/ExpiryTimer.h"
#include "HamRTime/Timing/SystemTick.h"
#include "HamRTime/Diagnostics/Debug.h"

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

namespace HamJet {
namespace RTE {
namespace Timing
{
    ExpiryTimer::ExpiryTimer()
        : _end(TimerOff)
    {
    }

    ExpiryTimer::ExpiryTimer(uint32_t ms) : ExpiryTimer()
    {
        Start(ms);
    }

    void ExpiryTimer::Start(uint32_t ms)
    {
        _DEBUG_ASSERT_(ms <= (uint32_t )INT32_MAX);
        _end = Timing::SystemTick::GetTickCount() + ms;
        if (_end == TimerOff)
        {
            // Introduced discontinuity to avoid the magic value.

            if (ms == 0)
            {
                // Special case: asked to start the timer with no time (i.e. start as expired).
                // Need to avoid the magic value so go backwards to stay expired.
                _end--;
            }
            else
            {
                _end++;
            }
        }
    }

    void ExpiryTimer::StartIfNotAlreadyRunning( uint32_t ms )
    {
        if ( !IsRunning() )
        {
            Start( ms );
        }
    }

    void ExpiryTimer::StartIfNotAlreadyRunningOrShortenRemaining( uint32_t ms )
    {
        if ( !IsRunning() || ( Remaining() > ms ) )
        {
            Start( ms );
        }
    }

    void ExpiryTimer::Stop()
    {
        _end = TimerOff;
    }

    void ExpiryTimer::StopIfExpired()
    {
        if ( IsExpired() )
        {
            Stop();
        }
    }

    bool ExpiryTimer::IsExpired() const
    {
        return IsRunning() && IsOutOfTime();
    }

    bool ExpiryTimer::IsActive() const
    {
        return IsRunning() && !IsOutOfTime();
    }

    bool ExpiryTimer::IsRunning() const
    {
        return ( _end != TimerOff );
    }

    uint32_t ExpiryTimer::Remaining() const
    {
        if ( IsExpired() )
        {
            return 0;
        }
        else
        {
            return ( _end - Timing::SystemTick::GetTickCount() );
        }
    }

    bool ExpiryTimer::IsOutOfTime() const
    {
        // The int32_t casting is to handle tick wrapping issue.
        // This limits the maximum timeout to int32_t but keeps the object size to minimum.
        //
        return ( (int32_t)( _end - Timing::SystemTick::GetTickCount() ) <= 0 );
    }
}
}
}
