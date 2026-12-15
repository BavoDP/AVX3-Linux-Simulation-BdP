/// A wrapper around an Expiry Timer and an action that will be run once the Timer expires.
/// i.e. an action that will be *deferred* until the timer expires.
///
/// This can be useful for the simple case of adding a delay to an action, but the main benefit is that for temporary conditions,
/// the setup for the condition can be co-located with the logic for cleaning it up.
///
/// Instead of a pattern of:
/// On Event:
///     StartFoo();
///     timer.Start( fooTime );
/// On Tick:
///     if ( timer.IsExpired() )
///     {
///         timer.Stop();
///         StopFoo();
///     }
/// On Stop Event:
///     timer.Stop();
///     StopFoo();
///
/// You can use:
/// On Event:
///     StartFoo();
///     timer.Start( fooTime, stopFooFunc );
/// On Tick:
///     timer.Poll();
/// On Stop Event:
///     timer.Stop();
///
/// This ensures that StopFoo is called exactly once, without requiring multiple call-sites and explicit checks.
/// It also saves a little micro-managing around timer expiry.
/// This is only a small benefit, but it adds up if multiple timers are in play.
///

#pragma once

#include "HamRTime/Timing/ExpiryTimer.h"
#include "HamRTime/Patterns/Functor.h"


namespace HamJet::RTE::Timing
{
    class DeferredActionTimer
    {
    public:
        DeferredActionTimer() = default;

        /// Start the internal timer and register an action for it to perform upon expiry.
        /// The action will be invoked on the first Poll() when the timer has Expired, or Stop(), whichever is sooner.
        /// The action will only ever be invoked once. The same timer may be re-started with a different action.
        /// If a timer is re-started, with the same or a different action, the pending action will be dropped.
        ///
        /// Note that the underlying implementation of the action must have a lifetime that exceeds the Timer instance.
        ///
        void Start( uint32_t ms, const HamJet::RTE::Patterns::IFunctor0<void>& action );

        /// Poll the internal timer and invoke the action if it has expired.
        /// If expired, it then stops the timer and de-registers the action so that it will no longer be invoked on subsequent calls to Stop().
        ///
        void Poll();

        /// Invoke the action if it hasn't already been invoked by Poll() or Stop().
        /// Stops the timer and de-registers the action so that it will no longer be invoked on subsequent calls to Stop().
        ///
        void Stop();

        /// Stops the timer and de-registers the action so that it will no longer be invoked on subsequent calls to Stop().
        /// Does not invoke the action.
        ///
        void Cancel();

        /// Pass through IsActive, but not IsRunning or IsExpired.
        /// As we automatically Stop the timer on Poll, this timer is always either Active or not.
        ///
        bool IsActive() const { return _timer.IsActive(); }

    private:
        ExpiryTimer _timer = {};
        const HamJet::RTE::Patterns::IFunctor0<void>* _paction = nullptr;
    };
}
