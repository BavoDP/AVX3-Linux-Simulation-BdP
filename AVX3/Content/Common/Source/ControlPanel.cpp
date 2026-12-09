/// Common class for handling button events on a control panel with all buttons.
/// Used to determine the propulsion line demands from button inputs.
///

// Includes
#include "ControlPanel.h"
#include "HamRTime/Diagnostics/Debug.h"

using AVX3::ControlPanel;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;


// Class Implementation
ControlPanel::ControlPanel( GearboxDemandSTM* pgearboxDemandStateMachine /*= nullptr*/,
                            uint_fast8_t propulsionLineCount /* = 1 */ ) :
    _pgearboxDemandStateMachine( pgearboxDemandStateMachine ),
    _steeringDemand(),
    _reverseDemand(),
    _throttleDemand(),
    _throttleIncrement(),
    _throttleDecrement(),
    _propulsionLineCount( propulsionLineCount ),
    _sendCount( 0 )
{}

void ControlPanel::SetShaftEngagementControlIsFitted( bool isFitted )
{
    if ( _pgearboxDemandStateMachine == nullptr )
    {
        _DEBUG_ASSERT_INFO_( false, "Construct me with a gearbox demand STM if you want me to handle gearbox button!" );
        return;
    }

    if ( isFitted )
    {
        _pgearboxDemandStateMachine->GearboxFitted();
    }
    else
    {
        _pgearboxDemandStateMachine->ForceNotFitted();
    }
}

void ControlPanel::SetBackflushIsAvailable( bool isAvailable )
{
    if ( _pgearboxDemandStateMachine == nullptr )
    {
        _DEBUG_ASSERT_INFO_( false, "Construct me with a gearbox demand STM if you want me to handle gearbox button!" );
        return;
    }

    _pgearboxDemandStateMachine->SetBackflushAvailable( isAvailable );
}

void ControlPanel::SetGearChangeWaitTime( TimeInterval waitTime )
{
    if ( _pgearboxDemandStateMachine == nullptr )
    {
        _DEBUG_ASSERT_INFO_( false, "Construct me with a gearbox demand STM if you want me to handle gearbox button!" );
        return;
    }

    _pgearboxDemandStateMachine->SetGearChangeWaitTime( waitTime );
}

void ControlPanel::SetGearboxButtonIsAvailable( bool isAvailable )
{
    if ( _pgearboxDemandStateMachine == nullptr )
    {
        _DEBUG_ASSERT_INFO_( false, "Construct me with a gearbox demand STM if you want me to handle gearbox button!" );
        return;
    }

    _pgearboxDemandStateMachine->SetGearboxButtonAvailable( isAvailable );
}

void ControlPanel::HandleShaftEngagementOutput( GearboxState output, AVX3Types::PropulsionLineMode mode,
                                                AVX3Types::PropulsionLineMode panelControlMode )
{
    if ( _pgearboxDemandStateMachine == nullptr )
    {
        _DEBUG_ASSERT_INFO_( false, "Construct me with a gearbox demand STM if you want me to handle gearbox button!" );
        return;
    }

    // If the Mode is Unknown, assume we're in control so that we don't accidentally force our Gearbox STM
    const bool propulsionLineIsUnderPanelControl = ( mode == panelControlMode ) || ( mode == AVX3Types::PropulsionLineMode::Unknown );

    _pgearboxDemandStateMachine->Update( output, !propulsionLineIsUnderPanelControl );
}

void ControlPanel::Tick()
{
    if ( _pgearboxDemandStateMachine != nullptr )
    {
        _pgearboxDemandStateMachine->CheckExpiry();
    }
}

void ControlPanel::HandleShaftEngagementFeedback( GearboxState feedback, bool isForcingNeutral, bool propulsionLineIsUnderPanelControl )
{
    if ( _pgearboxDemandStateMachine == nullptr )
    {
        _DEBUG_ASSERT_INFO_( false, "Construct me with a gearbox demand STM if you want me to handle gearbox button!" );
        return;
    }

    _pgearboxDemandStateMachine->Update( feedback, isForcingNeutral, propulsionLineIsUnderPanelControl );
}

bool ControlPanel::HandleSteeringButtonEvent( ButtonEvent plusButtonEvent,
                                              ButtonEvent minusButtonEvent )
{
    _steeringDemand.SetValue( InterpretIncDecButtonEvent( plusButtonEvent, minusButtonEvent ) );
    return _steeringDemand.HasChangeToSend();
}

bool ControlPanel::HandleReverseButtonEvent( ButtonEvent plusButtonEvent,
                                             ButtonEvent minusButtonEvent )
{
    _reverseDemand.SetValue( InterpretIncDecButtonEvent( plusButtonEvent, minusButtonEvent ) );
    return _reverseDemand.HasChangeToSend();
}

bool ControlPanel::HandleRPMButtonEvent( ButtonEvent plusButtonEvent,
                                         ButtonState plusButtonState,
                                         ButtonEvent minusButtonEvent,
                                         ButtonState minusButtonState )
{
    _throttleDemand.SetValue( InterpretIncDecButtonEvent( plusButtonEvent, minusButtonEvent ) );

    Discrete priorThrottleIncrement = _throttleIncrement;
    Discrete priorThrottleDecrement = _throttleDecrement;
    _throttleIncrement = ButtonIsPressed( plusButtonState );
    _throttleDecrement = ButtonIsPressed( minusButtonState );

    return ( _throttleDemand.HasChangeToSend() ||
             ( priorThrottleIncrement != _throttleIncrement ) ||
             ( priorThrottleDecrement != _throttleDecrement ) );
}

void ControlPanel::HandleGearboxButtonEvent( ButtonEvent gearboxButtonEvent, bool gearboxButtonInactive )
{
    if ( _pgearboxDemandStateMachine == nullptr )
    {
        _DEBUG_ASSERT_INFO_( false, "Construct me with a gearbox demand STM if you want me to handle gearbox button!" );
        return;
    }

    _pgearboxDemandStateMachine->HandleGearboxButtonEvent( gearboxButtonEvent, gearboxButtonInactive );
}

IncDec ControlPanel::SteeringDemand() const
{
    return _steeringDemand.Value();
}

IncDec ControlPanel::ReverseDemand() const
{
    return _reverseDemand.Value();
}

IncDec ControlPanel::ThrottleDemand() const
{
    return _throttleDemand.Value();
}

GearboxState ControlPanel::GearboxDemand() const
{
    if ( _pgearboxDemandStateMachine == nullptr )
    {
        _DEBUG_ASSERT_INFO_( false, "Construct me with a gearbox demand STM if you want me to handle gearbox button!" );
        return GearboxState::NotFitted;
    }

    return _pgearboxDemandStateMachine->GearboxDemand();
}

Discrete ControlPanel::ThrottleIncrement() const
{
    return _throttleIncrement;
}

Discrete ControlPanel::ThrottleDecrement() const
{
    return _throttleDecrement;
}

bool ControlPanel::DemandsShouldBeSentImmediately() const
{
    return ( _steeringDemand.HasUrgentChangeToSend() ||
             _reverseDemand.HasUrgentChangeToSend() ||
             _throttleDemand.HasUrgentChangeToSend() );
}

void ControlPanel::RegisterDemandsSent()
{
    _sendCount++;
    if ( _sendCount >= _propulsionLineCount )
    {
        _steeringDemand.RegisterSent();
        _reverseDemand.RegisterSent();
        _throttleDemand.RegisterSent();
        _sendCount = 0;
    }
}

void ControlPanel::SetPropulsionLineCount( uint_fast8_t count )
{
    _propulsionLineCount = count;
    _sendCount = 0;
}

IncDec ControlPanel::InterpretIncDecButtonEvent( ButtonEvent plusButtonEvent,
                                                 ButtonEvent minusButtonEvent )
{
    bool increment = ButtonWasPressed( plusButtonEvent );
    bool decrement = ButtonWasPressed( minusButtonEvent );

    IncDec demand;
    if ( increment && !decrement )
    {
        demand = IncDec::Increment;
    }
    else if ( decrement && !increment )
    {
        demand = IncDec::Decrement;
    }
    else
    {
        demand = IncDec::None;
    }

    return demand;
}

bool ControlPanel::ButtonWasPressed( ButtonEvent buttonEvent )
{
    // Count either a short or long button press as a press
    return ( buttonEvent == ButtonEvent::ShortPress ||
             buttonEvent == ButtonEvent::LongPress );
}

Discrete ControlPanel::ButtonIsPressed( ButtonState buttonState )
{
    switch ( buttonState )
    {
    case ButtonState::IsNotFitted:
        return Discrete::NotFitted;
    case ButtonState::IsUp:
        return Discrete::Off;
    case ButtonState::IsPressed:
    case ButtonState::IsHeld:
        return Discrete::On;
    case ButtonState::IsStuck:
    case ButtonState::IsUnknown:
    default:
        return Discrete::Error;
    }
}