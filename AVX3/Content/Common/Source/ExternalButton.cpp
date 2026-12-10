/// State machine for a single Externally-driven Button
/// Needs to be driven by a ButtonMonitor static class.
/// Follows the design in Basic Controls.vsd - Act Button Diagnostics
///

#include "ExternalButton.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;


ExternalButton::ExternalButton() :
    Button(),
    _timeout( 0 ),
    _timer(),
    _isConnected( nullptr ),
    _defaultValue( ButtonState::IsUnknown ),
    _externalState( ButtonState::IsUnknown )

{
    // Other private class members will never be used, and the Button will never expire
    // ExternalButton will always return ButtonState::IsUnknown
}

ExternalButton::ExternalButton( Function function, uint32_t timeout,
                                ButtonState defaultValue /*= ButtonState::IsUnknown*/,
                                bool( *isConnected )() /*= nullptr*/ ) :
    Button( function ),
    _timeout( timeout ),
    _timer(),
    _isConnected( isConnected ),
    _defaultValue( defaultValue ),
    _externalState( ButtonState::IsUnknown )
{
    // Kick-off our first expiry check - Button State initializes to 'IsUnknown'
    Set( _externalState );
}

void ExternalButton::Tick()
{
    if ( _timer.IsExpired() )
    {
        // We are expired...
        if ( (_isConnected == nullptr) || !_isConnected() )
        {
            // Revert to the specified Default value
            // Use 'Set' so all the other condition variables get updated as well...
            Set( _defaultValue );
        }
        else
        {
            // We should still be getting updated - Use an 'Error' value
            // Use 'Set' so all the other condition variables get updated as well...
            Set( ButtonState::IsUnknown );
        }
        // Stay expired - this counteracts the use of 'Set()' above, and also an ExpiryTimer will eventually become "un-expired" again
        // if we wait long enough without kicking it...
        _timer.Start( 0 );
    }
}

ButtonState ExternalButton::GetButtonState()
{
    _buttonStateChanged = (_lastButtonState != _externalState);
    _lastButtonState = _externalState;
    return _lastButtonState;
}

void ExternalButton::Set( ButtonState state )
{
    if ( Function::NoFunction != _function )
    {
        _externalState = state;
        // Re-start the Expiry Timer
        _timer.Start( _timeout );
    }
}
