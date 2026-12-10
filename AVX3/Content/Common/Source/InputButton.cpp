/// State machine for a single Input-driven InputButton
/// Needs to be driven by a ButtonMonitor static class.
/// Follows the design in Basic Controls.vsd - Act InputButton Diagnostics
///

#include "InputButton.h"
#include "HamRTime/Timing/SystemTick.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE;


InputButton::InputButton() :
    Button(),
    _ppowerSourceIsOK( nullptr ),
    _pinput( nullptr )
{
    // Other private class members will never be used
    // InputButton will always return ButtonState::IsUnknown
}

InputButton::InputButton( Function function, Input& input, Patterns::IFunctor0<Discrete>* ppowerSourceIsOK /*= nullptr*/ ) :
    Button( function ),
    _ppowerSourceIsOK( ppowerSourceIsOK ),
    _pinput( &input )
{
    _tick = Timing::SystemTick::GetTickCount();
    _timerEnabled = false;

    _rawState = RawContactState::Unknown;
    _rawStateChanged = true;
    _enteredNoContact = false;

}

void InputButton::Tick()
{
    AdvanceState();
}

ButtonState InputButton::GetButtonState()
{
    if ( _function == Function::NoFunction )
    {
        return ButtonState::IsNotFitted;
    }
    if ( _pinput == nullptr )
    {
        return ButtonState::IsUnknown;
    }
    if ( _rawState == RawContactState::Unknown )
    {
        return ButtonState::IsUnknown;
    }

    // time is the time the button IS being held down
    uint32_t time = 0;
    if ( _timerEnabled )
    {
        time = Timing::SystemTick::GetTickCount() - _tick;
    }

    // ALL paths set a value...
    ButtonState state;

    if ( time < _PressTime )
    {
        // held but not for long enough to register a press
        state = ButtonState::IsUp;
    }
    else if ( time < _HoldTime )
    {
        // held long enough for a press but not a hold
        state = ButtonState::IsPressed;
    }
    else if ( time < _StuckTime )
    {
        // held long enough to register as held but not stuck
        state = ButtonState::IsHeld;
    }
    else
    {
        // held so long the button is probably stuck
        state = ButtonState::IsStuck;
    }
    // If we have never seen a NoContact raw state (i.e. we only ever saw Contact),
    // then the button is probably stuck. Report Unknown until it's been held long enough to count as stuck.
    if ( ( !_enteredNoContact ) && ( state != ButtonState::IsStuck ) )
    {
        state = ButtonState::IsUnknown;
    }
    if ( _lastButtonState != state )
    {
        _buttonStateChanged = true;
    }
    else
    {
        _buttonStateChanged = false;
    }
    _lastButtonState = state;
    return state;
}


void InputButton::AdvanceState()
{
    if (_pinput == nullptr)
    {
        // InputButton is null - do nothing
        return;
    }

    InputState buttonState =_pinput->Get();

    // Work out if we should change state
    if ( _ppowerSourceIsOK != nullptr && ( ( *_ppowerSourceIsOK )() == Discrete::Off ) )
    {
        _buttonStateIsUnknownTimer.Stop();
        if ( _rawState != RawContactState::Unknown )
        {
            _rawStateChanged = true;
        }
        _rawState = RawContactState::Unknown;
    }
    else
    {
        if ( buttonState == InputState::Unknown )
        {
            // Just don't change state UNLESS we've put up with this for far too long enough by half already...
            _buttonStateIsUnknownTimer.StartIfNotAlreadyRunning( _ButtonStateIsUnknownExpiryTime );
            if ( _buttonStateIsUnknownTimer.IsExpired() )
            {
                if ( _rawState != RawContactState::Unknown )
                {
                    _rawStateChanged = true;
                }
                _rawState = RawContactState::Unknown;
            }
        }
        else
        {
            _buttonStateIsUnknownTimer.Stop();
            if ( buttonState == InputState::Active )
            {
                if ( _rawState != RawContactState::Contact )
                {
                    // Transition to Contact state
                    _rawStateChanged = true;
                    _rawState = RawContactState::Contact;
                }
            }
            else if ( buttonState == InputState::Inactive )
            {
                if ( _rawState != RawContactState::NoContact )
                {
                    // Transition to NoContact state
                    _enteredNoContact = true;
                    _rawStateChanged = true;
                    _rawState = RawContactState::NoContact;
                }
            }
            else
            {
                // Invalid
                _DEBUG_ASSERT_(false);
            }
        }
    }
    // Now do the correct behaviour for our state, new or otherwise
    if ( _rawState == RawContactState::NoContact )
    {
        if ( _rawStateChanged )
        {
            // Entry to NoContact state
            _rawStateChanged = false;
            _timerEnabled = false;
        }
        // when in NoContact state reset the timer
        _tick = Timing::SystemTick::GetTickCount();
    }
    else if ( _rawState == RawContactState::Contact )
    {
        if ( _rawStateChanged )
        {
            _rawStateChanged = false;
            // Entry to Contact state
            _timerEnabled = true;
        }
    }
    else if ( _rawState == RawContactState::Unknown )
    {
        if ( _rawStateChanged )
        {
            // Entry to Unknown state
            _rawStateChanged = false;
            _timerEnabled = false;
        }
        // when in Unknown state reset the timer
        _tick = Timing::SystemTick::GetTickCount();
    }
    else
    {
        // we're in a state that has no handler
        _DEBUG_ASSERT_( false );
    }
}
