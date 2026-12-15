/// A Timer that enables synchronising a local event to a different event.
/// Used to synchronise something local to something remote, such as a message update to reception of a triggering message.
///

// Includes
#include "HamRTime/Timing/SynchronisingTimer.h"
#include "HamRTime/Timing/SystemTick.h"
#include "HamRTime/Math/Math.h"

using namespace HamJet::RTE::Timing;


// Local Functions

SynchronisingTimer::SynchronisingTimer( const Callback& callback, uint32_t period, int32_t offset /*= 0*/, uint32_t maxJump /*= 1*/ ) :
    _timerCallback( this, &SynchronisingTimer::Expired ),
    _timer( _timerCallback ),
    _Callback( callback ),
    _Period( period ), _Offset( offset ), _MaxJump( maxJump ),
    _shift( 0 )
{
    _timer.StartPeriodic( period );
    _lastExpiry = SystemTick::GetTickCount();
}

void SynchronisingTimer::Sync()
{
    const auto now = SystemTick::GetTickCount();
    int32_t error = _lastExpiry - now - ( _Offset - _Period );
    uint32_t correction;

    // We know that the local event fired at most 'period' ms ago.
    // On the first run the event may not have yet fired, which is why we recorded the time when we started the timer.

    // Is the Sync early or late?
    if ( error >= (int32_t)( _Period / 2 ) )
    {
        // NOTE: If a Sync comes in EXACTLY half-way between two local events, it will be counted as a "Early Event / Late Sync" situation.
        // I.e. - the Timer will be pushed LONGER to delay the Event and line it up with the next expected Sync.
        error -= _Period;
    }

    if ( const uint32_t absoluteError = Math::Abs( error );
         absoluteError <= _Margin )
    {
        // Close enough
        correction = 0;
    }
    // Because the timer change is a step behind the sync, we check against DOUBLE the margins
    // to avoid overshooting from successive big changes.
    else if ( absoluteError < ( _MaxJump * 2 ) )
    {
        // Only marginally out - nudge our way closer...
        correction = 1;
    }
    else if ( absoluteError < ( _QuantumLeapMargin * 2 ) )
    {
        // A fair way out - but not a massive amount
        correction = _MaxJump;
    }
    else
    {
        // Waaaaay out - like different post-code!
        correction = _QuantumLeapMargin;
    }

    if ( error < 0 )
    {
        // Local event fired early / Sync came late - Insert a delay at the next expiry callback
        _shift = correction;
    }
    else
    {
        // Sync came early / Local event fired late - Pull back the timer at the next expiry callback
        _shift = correction * -1;
    }
}

void SynchronisingTimer::Expired()
{
    _lastExpiry = SystemTick::GetTickCount();

    if ( _shift != 0 )
    {
        // Apply the correction for the next expiry callback
        _timer.Start( _Period + _shift, _Period );
        _shift = 0;
    }
    // Call the application function wot actually does the business...
    _Callback();
}
