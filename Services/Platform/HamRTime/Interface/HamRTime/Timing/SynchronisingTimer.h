/// A Timer that enables synchronising a local event to a different event.
/// Used to synchronise something local to something remote, such as a message update to reception of a triggering message.
///

#pragma once

// Includes
#include "HamRTime/Timing/Timer.h"


// Types

namespace HamJet::RTE::Timing
{
/// A Timer that enables synchronising a local event to a different event.
/// Used to synchronise something local to something remote, such as a message update to reception of a triggering message.
///
/// Note that the synchronisation will normally adjust the event period by up to 1 ms per sync. This reduces the final jitter and stops
/// the called event from changing too much. This is important with control loops where a, say, 5 ms change on a 20 ms loop is too much.
///
class SynchronisingTimer
{
public:
    using Callback = HamJet::RTE::Timing::Timer::Callback;

    /// Create a new Synchronising Timer that calls the given function at the given period.
    /// Note that the period must not be greater than the period of the Sync. You can synchronise a half-second event to a
    /// 1 sec sync, but you can't synchronise a 2 sec event to a 1 sec sync.
    ///
    /// @param callback   The function to call (the "local event")
    /// @param period     Time in ms between calling the function
    /// @param offset     The time in ms before/after the sync that the event should synchronise to
    /// @param maxJump    Maximum ms the synchroniser can jump in one go for mid-size errors
    ///                   Errors less than (MaxJump * 2) are corrected 1 ms at a time.
    ///                   Errors >= (MaxJump * 2) but < (QuantumLeapMargin * 2) are corrected by MaxJump per Sync.
    ///                   Errors >= (QuantumLeapMargin * 2) are corrected by QuantumLeapMargin per Sync.
    ///
    SynchronisingTimer( const Callback& callback, uint32_t period, int32_t offset = 0, uint32_t maxJump = 1 );

    // Used for the Unit Tests so that we can make many of these
    ~SynchronisingTimer() = default;

    /// Call when the synchronisation event occurs. The Timer will slowly pull the expiry to match.
    /// Any required adjustment will be applied at the next expiry.
    ///
    void Sync();

    /// The time remaining before the next expiry and Callback (in ms).
    ///
    uint32_t Remaining() const { return _timer.Remaining(); }

private:
    // Acceptable margin that means no adjustment is necessary
    static constexpr uint32_t _Margin = 1;
    // The absolute maximum that can EVER be adjusted in one go EVER.
    // Will only apply to Synchronising Timers with large enough periods.
    static constexpr uint32_t _QuantumLeapMargin = 100;

    void Expired();

    HamJet::RTE::Patterns::Functor<SynchronisingTimer, void> _timerCallback;
    HamJet::RTE::Timing::Timer _timer;
    /// The function for this Synchronising Timer to call at the specified period (the "local event")
    const Callback& _Callback;
    /// The period of the local event in ms
    const uint32_t _Period;
    /// The offset in ms before/after the sync that the event should occur
    const int32_t _Offset;
    /// The maximum error that can be corrected per Sync.
    /// Errors less than DOUBLE this are corrected 1 ms at a time.
    /// Errors >= (MaxJump * 2) but < (QuantumLeapMargin * 2) are corrected by MaxJump per Sync.
    /// Errors >= (QuantumLeapMargin * 2) are corrected by QuantumLeapMargin per Sync.
    const uint32_t _MaxJump;

    /// The amount to shift the timer on the next fire
    int32_t _shift;
    /// The time the local event last fired
    uint32_t _lastExpiry;
};

}
// namespace HamJet::RTE::Timing
