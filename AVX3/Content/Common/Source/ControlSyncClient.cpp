/// ControlSync Client for anything that needs to be synchronised to Control Sync messages.
///
/// Runs a periodic Timer that provides regular app-wide Triggers that will gradually be synchronised to incoming message
/// events (Control Sync message reception).
/// Once synchronised, the Triggers should stay regular and on-time in the absence of several synchronising messages.
///

// Includes
#include "ControlSyncClient.h"

using namespace AVX3;
using HamJet::RTE::Timing::SynchronisingTimer;


const HamJet::RTE::Patterns::Function<void> ControlSyncClient::_Callback( &TimerCallback );
// 50 ms Period - Allow to jump by max of 2 ms when synchronising
SynchronisingTimer ControlSyncClient::_syncTimer( _Callback, _SyncPeriod, 0, 2 );
uint8_t ControlSyncClient::_count;


void ControlSyncClient::Synchronise( uint_fast8_t syncCount )
{
    // In the case of a slightly late Sync we need to avoid mistakenly decrementing back to the value we just used.
    // This could cause for example two '7's (Input Syncs) to be triggered in a row, and we would then be almost a full
    // cycle out while thinking we were gravy.
    // So if the Sync is EARLY - we adopt the value (as that is what we should use at the next Trigger).
    // But if the Sync is LATE - we adopt the value + 1 (as THAT is what we should use next at the next Trigger).
    // Most of the time we will probably be setting the same value we already have - but let's not waste time checking - JFDI...
    if ( _syncTimer.Remaining() < ( _SyncPeriod / 2 ) )
    {
        _count = syncCount;
    }
    else
    {
        // NOTE: If a Sync comes in EXACTLY half-way between two Triggers, it will be counted as a "Early Event / Late Sync" situation.
        // I.e. - the Timer will be pushed LONGER to delay the Event and line it up with the next expected Sync.
        _count = ( syncCount + 1 ) % ( _MaxCount + 1 );
    }
    _syncTimer.Sync();
}

void ControlSyncClient::TimerCallback()
{
    if ( ( _count & 0x1 ) != 0 )
    {
        // Odd Sync count => trigger Input + Feedback message sends
        SyncInputAndFeedback();
    }
    else
    {
        // Even Sync count => trigger Demand + Output message sends
        SyncDemandAndOutput();
    }
    if ( ++_count > _MaxCount )
    {
        _count = 0;
    }
}
