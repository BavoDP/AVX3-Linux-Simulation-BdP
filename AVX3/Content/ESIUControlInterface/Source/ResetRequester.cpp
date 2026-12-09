#include "ResetRequester.h"

using namespace AVX3;

void ResetRequester::RequestReset()
{
    if ( _state == State::NoRequest )
    {
        _state = State::WritingRequest;
    }
}

void ResetRequester::Tick()
{
    switch ( _state )
    {
    case State::WritingRequest:
        // Wait for someone to call NotifyResetCommandWritten
        break;
    case State::HoldingHigh:
        if ( _timer.IsExpired() )
        {
            // We've been requesting for long enough... assume we're done
            _timer.Start( _StandOffTime );
            _state = State::Standoff;
        }
        break;
    case State::Standoff:
        if ( _timer.IsExpired() )
        {
            _timer.Stop();
            _state = State::NoRequest;
        }
        break;
    case State::NoRequest:
    default:
        // No action required
        break;
    }
}

void AVX3::ResetRequester::NotifyResetCommandWritten()
{
    if ( _state == State::WritingRequest )
    {
        // We've been holding high for a while, so we need to start the standoff timer
        // before we can start a new request
        _timer.Start( _ResetFaultsRequestHighTime );
        _state = State::HoldingHigh;
    }
}
