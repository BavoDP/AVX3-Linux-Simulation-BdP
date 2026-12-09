/// A polled timer that expires after a given timeout.
/// Not intended for highly accurate timings - hence the polled nature and
/// a slight discontinuity that may result in timeout occuring 1 msec late.
///
/// Note: This does not handle timer wrapping: SystemTick wraps around the timer's starting point
///

#pragma once

// Includes
#include <stdint.h>

// Defines

// Types
class TestExpiryTimer;

namespace HamJet {
namespace RTE {
namespace Timing
{

    /// A polled timer that expires after a given timeout.
    ///
    class ExpiryTimer
    {
    public:
        /// Create a new expiring timer that is initially off (and therefore
        /// not expired).
        ///
        ExpiryTimer();

        /// Create a new expiry timer and start it immediately. The timer will
        /// expire after the given number of milliseconds.
        /// Maximum time is INT32_MAX msec, which equals approx 24.855 days.
        ///
        explicit ExpiryTimer(uint32_t ms);

        /// Start this timer. The timer will expire after the given number
        /// of milliseconds.
        /// Maximum time is INT32_MAX msec, which equals approx 24.855 days.
        ///
        void Start(uint32_t ms);

        /// Equivalent to calling if ( !timer.IsRunning() ) { timer.Start(ms); }
        /// This is a common enough pattern to avoid repeating.
        ///
        void StartIfNotAlreadyRunning(uint32_t ms);

        /// Start a stopped timer or shorten the remaining time of a running timer.
        ///
        void StartIfNotAlreadyRunningOrShortenRemaining( uint32_t ms );

        /// Stop the timer (stopped timers always report as 'not expired').
        ///
        void Stop();

        /// Stop the timer if it has expired (stopped timers always report as 'not expired').
        ///
        void StopIfExpired();

        /// Poll timer and return true if timer has expired, false otherwise
        /// (test int32_t -delta to prevent wrap-around issues).
        ///
        bool IsExpired() const;

        /// Poll timer and return true if timer is running (may or may not
        /// have expired).
        ///
        bool IsRunning() const;

        /// Poll timer and return true if timer is running and not expired.
        ///
        bool IsActive() const;

        /// Poll timer and return how many ms are remaining before the timer
        /// expires
        ///
        uint32_t Remaining() const;

    private:
        bool IsOutOfTime() const;

        uint32_t _end;

        /// Magic value used to signal 'Timer Off'.
        /// Note that this causes a slight discontinuity around this value as
        /// if the expiry time equals this, it will be set to 'this + 1'.
        /// This is OK for Expiry Timers as they are not meant to be exactly
        /// precise anyway.
        static const uint32_t TimerOff = 0;

        /// Give the Unit Tests deep access
        friend class ::TestExpiryTimer;
    };
}
}
}

// Global data

// Macros

// Functions
