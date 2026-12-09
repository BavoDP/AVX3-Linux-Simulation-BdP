/// A single Input-driven Switch.
/// Input may be ADC-based or GPIO-based.
///

#include "InputSwitch.h"


using namespace AVX3;
using namespace HamJet::Types::HJTypes;


InputSwitch::InputSwitch( Input& input, uint32_t debounceTime /*= 20*/ ) :
    Switch(),
    _DebounceTime( debounceTime),
    _debounceTimer(),
    _input( input ),
    _lastInputState( InputState::Invalid )
{
}

void InputSwitch::Poll()
{
    InputState stateNow = _input.Get();
    if ( stateNow != _lastInputState )
    {
        _debounceTimer.Start( _DebounceTime );
    }
    else if ( _debounceTimer.IsExpired() )
    {
        _debounceTimer.Stop();
        switch ( stateNow )
        {
        case InputState::Active:
            SetState( Discrete::On );
            break;
        case InputState::Inactive:
            SetState( Discrete::Off );
            break;
        case InputState::Unknown:
        case InputState::Invalid:
        default:
            SetState( Discrete::Error );
            break;
        }
    }
    else
    {
        // We're debouncing, or state is stable - Do Nothing...
    }
    _lastInputState = stateNow;
}
