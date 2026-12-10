/// Interface for a single button
/// Needs to be driven by a ButtonMonitor static class.
/// Follows the design in Basic Controls.vsd - Act Button Diagnostics
///

#include "Button.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;


Button::Button() :
    Button( Function::NoFunction )
{
    // Button will always return ButtonState::IsUnknown
}

Button::Button( Function function ) :
    _function( function ),
    _alternativeFunction( Function::NoFunction ),
    _lastButtonState( ButtonState::IsUnknown ),
    _buttonStateChanged( false )
{
}

bool Button::ButtonIsOk()
{
    ButtonState state = GetButtonState();

    return ( ( state == ButtonState::IsUp ) ||
             ( state == ButtonState::IsNotFitted) ||
             ( state == ButtonState::IsPressed ) ||
             ( state == ButtonState::IsHeld ) );
}

bool Button::IsDown( ButtonState buttonState )
{
    return ( ( buttonState == ButtonState::IsPressed) || ( buttonState == ButtonState::IsHeld ) );
}

Button::Function Button::ToFunction( PropulsionLineLocation location )
{
    Function function = Function::NoFunction;

    switch ( location )
    {
    case PropulsionLineLocation::PortOuter:
        function = Function::RemotePortOuterGearboxControl;
        break;
    case PropulsionLineLocation::PortInner:
        function = Function::RemotePortInnerGearboxControl;
        break;
    case PropulsionLineLocation::Centre:
        function = Function::RemoteCentreGearboxControl;
        break;
    case PropulsionLineLocation::StarboardInner:
        function = Function::RemoteStarboardInnerGearboxControl;
        break;
    case PropulsionLineLocation::StarboardOuter:
        function = Function::RemoteStarboardOuterGearboxControl;
        break;
    case PropulsionLineLocation::CentrePort:
        function = Function::RemoteCentrePortGearboxControl;
        break;
    case PropulsionLineLocation::CentreStarboard:
        function = Function::RemoteCentreStarboardGearboxControl;
        break;
    default:
        // Unknown or not supported location
        _DEBUG_ASSERT_( false );
        break;
    }
    return function;
}