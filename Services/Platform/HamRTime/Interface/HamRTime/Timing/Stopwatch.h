/// Measures elapsed time.
/// Maximum time is UINT32_MAX msec, which equals approx 49.710 days.
///
/// Note: This does not handle timer wrapping: SystemTick wraps around the timer's starting point
///

#pragma once

// Includes
#include <stdint.h>

// Defines

// Types

namespace HamJet {
namespace RTE {
namespace Timing
{
    /// Measures elapsed time.
    class Stopwatch
    {
    public:
        /// Creates a new, stopped instance.
        Stopwatch();

        /// Gets the total elapsed time measured by the current instance,
        /// in milliseconds.
        uint32_t ElapsedMilliseconds();

        /// Indicates whether the Stopwatch timer is running.
        bool IsRunning() const;

        /// Starts measuring the elapsed time for an interval. 
        /// Debug Asserts if the Stopwatch is already running.
        void Start();

        /// Restarts measuring the elapsed time for an interval provided the 
        /// conditional is true regardless of whether its already running or not.
        void RestartIf(bool conditional);

        /// Restarts measuring the elapsed time for an interval regardless of
        /// whether its already running or not.
        void Restart();

        /// Stops time interval measurement and resets the elapsed time to zero.
        void Reset();

    private:
        bool _running;
        uint32_t _start;
    };
}
}
}


// Global data

// Macros

// Functions
