/// A data structure for maintaining entries regarding specific Errors, based on the Error ID and SubCode.
/// Supports delaying Errors by a fixed duration, based on a repeated cycle involving a Tick,
/// and then going through the checks to see if an Error is Masked or Present.
/// The reason to delay Masked Errors from being activated immediately is to prevent race conditions where the Mask
/// condition is raised slightly after the Error condition is raised, or heals slightly before the Error condition heals.
///

#include "MaskedErrors.h"

using AVX3::Internal::Entry;

void Entry::Tick( uint8_t ticksUntilExpiry )
{
    if ( _state == State::ActiveAndNotMasked )
    {
        IncrementTickCount( ticksUntilExpiry );
    }
    else
    {
        _tickCount = 0;
    }
    // Reset to Empty every Tick (but leave the Tick Count where it is).
    // If the Entry is recorded as Active every Tick, it will continue counting down.
    // If not, the tick count will be reset on the next Tick.
    _state = State::Empty;
}

void Entry::RecordIsMasked()
{
    if ( _state == State::ActiveAndNotMasked ||
         _state == State::ActiveAndMasked )
    {
        _state = State::ActiveAndMasked;
    }
    else
    {
        _state = State::NotActiveAndMasked;
    }
}

void Entry::RecordIsActive()
{
    if ( _state == State::NotActiveAndMasked ||
         _state == State::ActiveAndMasked )
    {
        _state = State::ActiveAndMasked;
    }
    else
    {
        _state = State::ActiveAndNotMasked;
    }
}

bool Entry::IsMasked( uint8_t delayTicks ) const
{
    return ( _state == State::ActiveAndMasked ||
             _state == State::NotActiveAndMasked ||
           ( _state == State::ActiveAndNotMasked && ( _tickCount < delayTicks ) ) );
}

bool Entry::IsEmpty() const
{
    return _state == State::Empty;
}

bool Entry::IncrementTickCount( uint8_t delayTicks )
{
    if ( _tickCount < delayTicks )
    {
        _tickCount++;
    }

    return _tickCount >= delayTicks;
}