/// A wrapper around an Expiry Timer and an action that will be run once the Timer expires.
/// i.e. an action that will be *deferred* until the timer expires.
///
/// This can be useful for the simple case of adding a delay to an action, but the main benefit is that for temporary conditions,
/// the setup for the condition can be co-located with the logic for cleaning it up.
///

#include "HamRTime/Timing/DeferredActionTimer.h"

using HamJet::RTE::Timing::DeferredActionTimer;

void DeferredActionTimer::Start( uint32_t ms, const HamJet::RTE::Patterns::IFunctor0<void>& action )
{
    _timer.Start( ms );
    _paction = &action;
}

void DeferredActionTimer::Poll()
{
    if ( _timer.IsExpired() )
    {
        Stop();
    }
}

void DeferredActionTimer::Stop()
{
    _timer.Stop();
    if ( _paction != nullptr )
    {
        ( *_paction )( );
        _paction = nullptr;
    }
}

void DeferredActionTimer::Cancel()
{
    _timer.Stop();
    _paction = nullptr;
}
