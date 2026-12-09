/// Monitors LCULocalControl buttons and fires triggers when Button Events occur.
///

// Includes
#include "HamRTime/Timing/SystemTick.h"
#include "HJTypes/Utilities.h"
#include "LCULocalControlButtonMonitor.h"
#include "Context.h"

#include "HamRTime/Diagnostics/Debug.h"

using AVX3::LCULocalControlButtonMonitor;
using AVX3::ButtonVector;
using AVX3::ButtonStateReceiver;
using AVX3::LockableButtonStateReceiver;

using namespace HamJet::Types::HJTypes;


ButtonVector* LCULocalControlButtonMonitor::_pbuttons = nullptr;
uint8_t LCULocalControlButtonMonitor::_fittedButtonCount = 0;

ButtonStateReceiver LCULocalControlButtonMonitor::_onOffButton;
ButtonStateReceiver LCULocalControlButtonMonitor::_steeringIncrementButton;
ButtonStateReceiver LCULocalControlButtonMonitor::_steeringDecrementButton;
ButtonStateReceiver LCULocalControlButtonMonitor::_reverseIncrementButton;
ButtonStateReceiver LCULocalControlButtonMonitor::_reverseDecrementButton;
ButtonStateReceiver LCULocalControlButtonMonitor::_rpmIncrementButton;
ButtonStateReceiver LCULocalControlButtonMonitor::_rpmDecrementButton;
ButtonStateReceiver LCULocalControlButtonMonitor::_gearboxButton;
ButtonStateReceiver LCULocalControlButtonMonitor::_navSelectButton;
ButtonStateReceiver LCULocalControlButtonMonitor::_navEscapeButton;
ButtonStateReceiver LCULocalControlButtonMonitor::_navUpButton;
ButtonStateReceiver LCULocalControlButtonMonitor::_navDownButton;
LockableButtonStateReceiver LCULocalControlButtonMonitor::_alarmButton;

bool LCULocalControlButtonMonitor::_alarmButtonActive;


void LCULocalControlButtonMonitor::Init( ButtonVector& buttons )
{
    _pbuttons = &buttons;
}

void LCULocalControlButtonMonitor::Tick()
{
    if ( _pbuttons != nullptr )
    {
        for ( const auto& iterator : *_pbuttons )
        {
            iterator.Item().Tick();
        }
    }

    PollButtons();
}


void LCULocalControlButtonMonitor::SetAlarmButtonActive( bool active )
{
    // Set the button to be active or inactive, and lock it so that when the Notification changes
    // the user won't accidentally silence the wrong Notification
    _alarmButtonActive = active;
    _alarmButton.Lock();
}

void LCULocalControlButtonMonitor::PollButtons()
{
    ButtonEvent onOffButtonEvent = ButtonEvent::None;
    // NOTE that generally the Local Control works differently to the Backup. In Backup, the Backup Demand Controller "swallows" button Events
    // before they get to the Control Panel unless Backup is "Active". So the Backup Demand does not change unless Backup Control is Active.
    // In Local Control button Events always get passed on to the Control Panel, and go all the way through to the Local Demand regardless of
    // whether or not Local Control is 'Active' - so it is up to the Propulsion Controller to obey / ignore Local Demands appropriately.
    // However, for Jets that have no Steering Nozzle and/or no Reverse Duct we will "swallow" the Events here for Local so they don't get to
    // the Control Panel or the Local Demand. IMHO it makes more sense to never see a Steering / Reverse +/- Event when it is not relevant.
    ButtonEvent steeringIncrementButtonEvent = ButtonEvent::None;
    ButtonEvent steeringDecrementButtonEvent = ButtonEvent::None;
    ButtonEvent reverseIncrementButtonEvent = ButtonEvent::None;
    ButtonEvent reverseDecrementButtonEvent = ButtonEvent::None;
    ButtonEvent rpmIncrementButtonEvent = ButtonEvent::None;
    ButtonEvent rpmDecrementButtonEvent = ButtonEvent::None;
    ButtonEvent gearboxButtonEvent = ButtonEvent::None;
    ButtonEvent navSelectButtonEvent = ButtonEvent::None;
    ButtonEvent navEscapeButtonEvent = ButtonEvent::None;
    ButtonEvent navUpButtonEvent = ButtonEvent::None;
    ButtonEvent navDownButtonEvent = ButtonEvent::None;
    ButtonEvent alarmButtonEvent = ButtonEvent::None;

    // Save these Button States as they need to drive the Increment/Decrement throttle hardware directly
    ButtonState rpmIncrementButtonState = ButtonState::IsUnknown;
    ButtonState rpmDecrementButtonState = ButtonState::IsUnknown;

    if ( _pbuttons != nullptr )
    {
        // Cycle through the buttons in this unit and update the button events depending on their function
        for ( const auto& iterator : *_pbuttons )
        {
            Button& button = iterator.Item();
            // As getting the button state more than once affects the ButtonStateChanged, do this up front first to avoid mistakes
            ButtonState buttonState = button.GetButtonState();

            // Check at the start of every loop that there is still room in the message
            switch ( button.GetFunction() )
            {
            case Button::Function::LocalToggle:
                onOffButtonEvent = _onOffButton.Update( buttonState );
                break;
            case Button::Function::LocalGearboxControl:
                gearboxButtonEvent = _gearboxButton.Update( buttonState );
                break;
            case Button::Function::RPMIncrement:
                rpmIncrementButtonEvent = _rpmIncrementButton.Update( buttonState );
                rpmIncrementButtonState = buttonState;
                break;
            case Button::Function::RPMDecrement:
                rpmDecrementButtonEvent = _rpmDecrementButton.Update( buttonState );
                rpmDecrementButtonState = buttonState;
                break;
            case Button::Function::SteeringIncrement:
                // Only generate Events if we have a Steering Nozzle (either 'Normal' or 'Steering Boost' Role)
                if ( Utilities::RoleHasSteering( Context::JetRole() ) )
                {
                steeringIncrementButtonEvent = _steeringIncrementButton.Update( buttonState );
                }
                break;
            case Button::Function::SteeringDecrement:
                // Only generate Events if we have a Steering Nozzle (either 'Normal' or 'Steering Boost' Role)
                if ( Utilities::RoleHasSteering( Context::JetRole() ) )
                {
                steeringDecrementButtonEvent = _steeringDecrementButton.Update( buttonState );
                }
                break;
            case Button::Function::ReverseIncrement:
                // Only generate Events if we have a Reverse Duct ('Normal' Jets only)
                if ( Utilities::RoleHasReverse( Context::JetRole() ) )
                {
                reverseIncrementButtonEvent = _reverseIncrementButton.Update( buttonState );
                }
                break;
            case Button::Function::ReverseDecrement:
                // Only generate Events if we have a Reverse Duct ('Normal' Jets only)
                if ( Utilities::RoleHasReverse( Context::JetRole() ) )
                {
                reverseDecrementButtonEvent = _reverseDecrementButton.Update( buttonState );
                }
                break;
            case Button::Function::DisplayNavigateUp:
                navUpButtonEvent = _navUpButton.Update( buttonState );
                break;
            case Button::Function::DisplayNavigateDown:
                navDownButtonEvent = _navDownButton.Update( buttonState );
                break;
            case Button::Function::DisplayNavigateSelect:
                navSelectButtonEvent = _navSelectButton.Update( buttonState );
                break;
            case Button::Function::DisplayNavigateEscape:
                navEscapeButtonEvent = _navEscapeButton.Update( buttonState );
                break;
            case Button::Function::AlarmAckOrSilence:
                alarmButtonEvent = _alarmButton.Update( buttonState );
                break;
            default:
                // No Button::Function supported by the LCU corresponding to this button
                break;
            }
        }
    }

    // Fire off the local events if required
    if ( onOffButtonEvent != ButtonEvent::None )
    {
        OnOffButtonEvent( onOffButtonEvent );
    }

    // Always fire this event so that the Control Panel is updated
    // with None to clear the Inc/Dec demands
    ControlPanelIncDecButtonEvent( steeringIncrementButtonEvent,
                                   steeringDecrementButtonEvent,
                                   reverseIncrementButtonEvent,
                                   reverseDecrementButtonEvent,
                                   rpmIncrementButtonEvent,
                                   rpmIncrementButtonState,
                                   rpmDecrementButtonEvent,
                                   rpmDecrementButtonState );

    if ( gearboxButtonEvent != ButtonEvent::None )
    {
        ControlPanelGearboxButtonEvent( gearboxButtonEvent );
    }

    if ( navUpButtonEvent != ButtonEvent::None )
    {
        NavigateUpButtonEvent( navUpButtonEvent );
    }

    if ( navDownButtonEvent != ButtonEvent::None )
    {
        NavigateDownButtonEvent( navDownButtonEvent );
    }

    if ( navSelectButtonEvent != ButtonEvent::None )
    {
        NavigateSelectButtonEvent( navSelectButtonEvent );
    }

    if ( navEscapeButtonEvent != ButtonEvent::None )
    {
        NavigateEscapeButtonEvent( navEscapeButtonEvent );
    }

    if ( (_alarmButtonActive) && ( alarmButtonEvent != ButtonEvent::None ) )
    {
        AlarmButtonEvent( alarmButtonEvent );
    }
}
