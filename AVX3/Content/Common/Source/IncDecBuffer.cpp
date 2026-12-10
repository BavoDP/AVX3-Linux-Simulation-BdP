/// A class to provide buffering of Inc/Dec values before they are sent on the wire.
/// Attempts to improve behaviour on the wire, avoiding dropped Inc/Dec demands under
/// poor or unlucky network conditions, by buffering values until they are sent successfully.
///
/// @file   IncDecBuffer.cpp
/// @date   18/12/2018
///

#include "IncDecBuffer.h"

using AVX3::IncDecBuffer;
using HamJet::Types::HJTypes::IncDec;
using namespace HamJet::Types;

IncDecBuffer::IncDecBuffer() :
    _remainingSendCount( 0 ),
    _writeIndex( 0 ),
    _buffer
    {
        IncDec::None,
        IncDec::None,
        IncDec::None,
        IncDec::None,
        IncDec::None
    }
{
}

IncDec IncDecBuffer::Value() const
{
    // The first item is always what we want to send
    return _buffer[0];
}

void IncDecBuffer::SetValue( IncDec value )
{
    if ( value == IncDec::Invalid )
    {
        // Invalid, drop
    }
    else
    {
        // Duplicate Elision optimisation:
        // If there's already at least one value buffered, and this value is the same
        // as the last one, discard it as successive instances of the same value will have
        // no effect except to fill up the buffer and introduce lag
        bool isDuplicate = ( ( _writeIndex >= 1 ) &&
                             ( _buffer[_writeIndex - 1] == value ) );

        // If we're trying to add 'None' and there is nothing in our buffer and the last value
        // queued was also 'None', treat this as a duplicate, and don't add it
        // This ensures HasChangeToSend() drops back to false when we continually
        // call SetValue( IncDec::None ) - which is the normal operating state
        if ( value == IncDec::None &&
             _writeIndex == 0 &&
             _buffer[0] == IncDec::None )
        {
            isDuplicate = true;
        }

        // None Elision Optimisation:
        // If this is an Inc or a Dec, there are more than two values in the buffer, and the last one is None,
        // and the one before that is the opposite of the given value, overwrite the last value instead
        // as the consumer will action any change (Inc None Dec is the same to the consumer as Inc Dec,
        // but Inc None Inc is not the same as Inc Inc)
        IncDec oppositeValue = IncDec::Invalid;
        if ( value == IncDec::Increment )
        {
            oppositeValue = IncDec::Decrement;
        }
        else if ( value == IncDec::Decrement )
        {
            oppositeValue = IncDec::Increment;
        }
        else
        {
            // Leave as Invalid
        }
        bool canOverwrite = ( ( _writeIndex >= 2 ) &&
                              ( _buffer[_writeIndex - 2] == oppositeValue ) &&
                              ( _buffer[_writeIndex - 1] == IncDec::None ) );

        if ( isDuplicate )
        {
            // Don't add
        }
        else if ( canOverwrite )
        {
            _buffer[_writeIndex - 1] = value;
        }
        else if ( _writeIndex < _BufferSize )
        {
            if ( _writeIndex == 0 )
            {
                // The first value, start the send count
                _remainingSendCount = _RequiredSendCount;
            }
            _buffer[_writeIndex] = value;
            _writeIndex++;
        }
        else
        {
            // Don't add
        }
    }
}

bool IncDecBuffer::HasUrgentChangeToSend() const
{
    // If used to condition a RateLimitedSender "sendImmediately" flag this means that
    // it will send the first instance of a changed value immediately.
    // Subsequent changes will still be somewhat rate limited as a new change can only occur
    // after more than one successful send, the second of which must be rate limited.
    // With a 10ms poll and 100ms Fast Rate sending, this will rate limit to an average of 50ms.
    // The upside is that this minimises lag significantly.
    static_assert( _RequiredSendCount > 1, "The comment is now wrong" );
    return ( _remainingSendCount == _RequiredSendCount );
}

bool IncDecBuffer::HasChangeToSend() const
{
    // Signal to the user that there is a change to send as long as the buffer isn't empty.
    // If used to condition a RateLimitedSender "changed" flag this means that it will try to empty the
    // buffer at the fast rate.
    return ( _writeIndex != 0 );
}

void IncDecBuffer::RegisterSent()
{
    if ( _remainingSendCount > 0 )
    {
        _remainingSendCount--;
    }

    if ( _remainingSendCount == 0 )
    {
        // Get ready to send the next value in the buffer (if there is one)
        AdvanceBufferIfPossible();
    }
}

void IncDecBuffer::AdvanceBufferIfPossible()
{
    if ( _writeIndex > 0 )
    {
        // Decrement the write index first
        _writeIndex--;
        // Now values [0.._writeIndex] need replacing, with the last one being set to None
        // rather than reading past the old write index
        for ( uint_fast8_t i = 0; i < _writeIndex; i++ )
        {
            _buffer[i] = _buffer[i + 1];
        }
        _buffer[_writeIndex] = IncDec::None;

        // We should now be ready to send a new value
        _remainingSendCount = _RequiredSendCount;
    }
}
