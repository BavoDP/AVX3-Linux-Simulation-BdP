/// Generic restartable variable period timer.
///

#pragma once

// Includes
#include <stdint.h>
#include "HamRTime/Patterns/Functor.h"
#include "HamRTime/Collections/SinglyLinkedList.h"


// Types

namespace HamJet::RTE::Timing
{

/// Generic restartable variable period timer.
///
class Timer : public HamJet::RTE::Collections::SinglyLinkedListNode
{
public:
    using Callback = HamJet::RTE::Patterns::IFunctor0<void>;

    static const uint32_t Infinite = UINT32_MAX;

    /// Creates a new timer that calls the callback upon expiry.
    ///
    /// Constructor & Destructor call TimerManager Add()/Remove() and should therefore only be called from the Command Thread,
    /// or before thread creation.
    ///
    /// @param callback Function to call when the timer expires.
    ///                 This implementation guarantees that the callback is only called from the Command Thread.
    ///
    Timer( const Callback& callback );

    ~Timer();

    /// Start (or restart) the timer in one-shot mode.
    ///
    /// Thread-safe, can be called from interrupt or any thread.
    ///
    /// @param dueTime  The time in ms before the timer fires.
    ///
    void StartOneShot( uint32_t dueTime );

    /// Start the timer, according to the specified period, which will repeat on expiry.
    ///
    /// Thread-safe, can be called from interrupt or any thread.
    ///
    /// @param period   The time in ms before the next and every subsequent firing.
    ///                 Timer::Infinite will stop the Timer.
    ///
    void StartPeriodic( uint32_t period );

    /// Start (or restart) the timer for the specified one-shot time, followed by a repeating period.
    ///
    /// @param dueTime  the time in ms before the timer first fires.
    /// @param period   the time in ms before every subsequent firing. 'Infinite' makes for a single-shot timer.
    ///
    void Start( uint32_t dueTime, uint32_t period = Infinite );

    /// Continue/Restart the timer, according to the specified period, which will repeat on expiry.
    /// If the timer is currently running, it will be allowed to expire before the new period is applied.
    /// If the timer is not running, the effect will be the same as StartPeriodic().
    ///
    /// Thread-safe, can be called from interrupt or any thread.
    ///
    /// @param period   The time in ms before every subsequent firing.
    ///                 Timer::Infinite will turn a running Timer into a single-shot Timer, and will have no effect on a non-running Timer.
    ///
    void ContinuePeriodic( uint32_t period );

    /// Stop the timer.
    /// Changes the due time to Infinite.
    ///
    /// Thread-safe, can be called from interrupt or any thread.
    ///
    void Stop();

    /// Returns true if this timer is currently running
    ///
    /// Thread-safe, can be called from interrupt or any thread
    ///
    bool IsRunning() const;

    /// Returns the currently remaining time for this Timer (in ms).
    /// Will return Infinite if the Timer is not running.
    ///
    /// Thread-safe, can be called from interrupt or any thread
    ///
    uint32_t Remaining() const { return IsRunning() ? _remain : Infinite; }

    /// Internal function that moves this timer on one tick
    /// Should only be called from TimerManager::TickAll() - which is called from a CommandTick
    void Tick();

private:

    void StartPeriod();
    void ContinuePeriod();

    /// Change the period.
    /// Changes will not take effect until the next expiry.
    /// If the timer is not currently running, SetPeriod() will not start it.
    ///
    /// Thread-safe, can be called from interrupt or any thread.
    ///
    void SetPeriod( uint32_t period );

    uint32_t _remain;
    uint32_t _period;

    const Callback& _Callback;
};

}
// namespace HamJet::RTE::Timing
