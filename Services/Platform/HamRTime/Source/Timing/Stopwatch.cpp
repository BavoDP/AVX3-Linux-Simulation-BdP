/// Measures elapsed time.
/// Maximum time is UINT32_MAX msec, which equals approx 49.710 days.
///
/// Note: This does not handle timer wrapping: SystemTick wraps around the timer's starting point
///

// Includes
#include "HamRTime/Timing/Stopwatch.h"
#include "HamRTime/Timing/SystemTick.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::RTE::Timing;

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

Stopwatch::Stopwatch()
    : _running(false), _start(0)
{
    static_assert(SystemTick::TicksPerSec == 1000, "StopWatch assumes SystemTick Tick Count is in milliseconds");
}

uint32_t Stopwatch::ElapsedMilliseconds()
{
    _DEBUG_ASSERT_(_running);

    if (_running)
    {
        uint32_t current = SystemTick::GetTickCount();
        if (_start > current)
        {
            // When tickCount wraps around it counts from MAX to 0; hence the plus 1.
            return ( SystemTick::TickCountWrapsAt - (_start - current) ) + 1;
        }
        else
        {
            return current - _start;
        }
    }
    else
    {
        return 0;
    }
}

bool Stopwatch::IsRunning() const
{
    return _running;
}

void Stopwatch::Start()
{
    _DEBUG_ASSERT_(!_running);

    Restart();
}

void Stopwatch::RestartIf(bool conditional)
{
    if (conditional)
    {
        Restart();
    }
}

void Stopwatch::Restart()
{
    _running = true;
    _start = SystemTick::GetTickCount();
}

void Stopwatch::Reset()
{
    _DEBUG_ASSERT_(_running);

    _running = false;
}
