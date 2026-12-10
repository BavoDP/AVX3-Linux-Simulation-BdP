/// Monitors and sends state of BIUConsole buttons
/// as a BackupButtonInput. Also sets off local
/// button events for other classes in this node.
///

// Includes
#include "BIUConsoleButtonMonitor.h"
#include "TerminatorSetupManager.h"

#include "AVX3Protocol/Protocol.h"
#include "HJTypes/Types.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;

// initialize static class vars
ButtonVector* BIUConsoleButtonMonitor::_pbuttons = nullptr;
RateLimitedSender BIUConsoleButtonMonitor::_backupButtonInputSender;
ButtonStateReceiver BIUConsoleButtonMonitor::_reverseIncrementButton;
ButtonStateReceiver BIUConsoleButtonMonitor::_reverseDecrementButton;
ButtonStateReceiver BIUConsoleButtonMonitor::_steeringIncrementButton;
ButtonStateReceiver BIUConsoleButtonMonitor::_steeringDecrementButton;
ButtonStateReceiver BIUConsoleButtonMonitor::_onOffButton;
bool BIUConsoleButtonMonitor::_pendingSteeringButtonsRealease = false;
bool BIUConsoleButtonMonitor::_reverseIsInverted = false;

void BIUConsoleButtonMonitor::Init( ButtonVector& buttons )
{
    _pbuttons = &buttons;
}

void BIUConsoleButtonMonitor::Tick()
{
    if ( _pbuttons != nullptr )
    {
        for ( const auto& iterator : *_pbuttons )
        {
            iterator.Item().Tick();
        }
        // SendState will determine what to send for itself
        SendBackupButtons();
    }
}

void BIUConsoleButtonMonitor::SendBackupButtons()
{
    HamJet::Protocols::AVX3Protocol::BackupButtonInput backupButton;
    // Set button states to NotFitted as default
    backupButton.OnOff = ButtonState::IsNotFitted;
    backupButton.Gearbox = ButtonState::IsNotFitted;
    backupButton.RPMIncrement = ButtonState::IsNotFitted;
    backupButton.RPMDecrement = ButtonState::IsNotFitted;
    backupButton.SteeringIncrement = ButtonState::IsNotFitted;
    backupButton.SteeringDecrement = ButtonState::IsNotFitted;
    backupButton.ReverseIncrement = ButtonState::IsNotFitted;
    backupButton.ReverseDecrement = ButtonState::IsNotFitted;
    bool backupButtonInputChanged = false;
    bool backupButtonInputPresent = false;

    ButtonEvent localOnOffButtonEvent = ButtonEvent::None;
    ButtonEvent localReverseIncrementButtonEvent = ButtonEvent::None;
    ButtonEvent localReverseDecrementButtonEvent = ButtonEvent::None;

    // Cycle through the buttons in this unit and assign their states to messages depending on their function
    if ( _pbuttons != nullptr )
    {
        for ( const auto& iterator : *_pbuttons )
        {
            Button& button = iterator.Item();
            bool isUnused = false;
            switch ( button.GetFunction() )
            {
                // Backup buttons
            case Button::Function::BackupToggle:
                backupButtonInputPresent = true;
                backupButton.OnOff = button.GetButtonState();
                localOnOffButtonEvent = _onOffButton.Update( backupButton.OnOff );
                break;
            case Button::Function::BackupGearboxControl:
                backupButtonInputPresent = true;
                backupButton.Gearbox = button.GetButtonState();
                break;
            case Button::Function::RPMIncrement:
                backupButtonInputPresent = true;
                backupButton.RPMIncrement = button.GetButtonState();
                break;
            case Button::Function::RPMDecrement:
                backupButtonInputPresent = true;
                backupButton.RPMDecrement = button.GetButtonState();
                break;
            case Button::Function::SteeringIncrement:
                backupButtonInputPresent = true;
                backupButton.SteeringIncrement = button.GetButtonState();
                break;
            case Button::Function::SteeringDecrement:
                backupButtonInputPresent = true;
                backupButton.SteeringDecrement = button.GetButtonState();
                break;
            case Button::Function::ReverseIncrement:
            {
                backupButtonInputPresent = true;
                ButtonState buttonState = button.GetButtonState();
                if ( !_reverseIsInverted )
                {
                    backupButton.ReverseIncrement = buttonState;
                }
                else
                {
                    backupButton.ReverseDecrement = buttonState;
                }
                localReverseIncrementButtonEvent = _reverseIncrementButton.Update( buttonState );
                break;
            }
            case Button::Function::ReverseDecrement:
            {
                backupButtonInputPresent = true;
                ButtonState buttonState = button.GetButtonState();
                if ( !_reverseIsInverted )
                {
                    backupButton.ReverseDecrement = buttonState;
                }
                else
                {
                    backupButton.ReverseIncrement = buttonState;
                }
                localReverseDecrementButtonEvent = _reverseDecrementButton.Update( buttonState );
                break;
            }
            default:
                // This button does not go into the BackupButtonInput message
                isUnused = true;
                break;
            }
            if ( isUnused == false )
            {
                backupButtonInputChanged |= button.ButtonStateChanged();
            }
        }
    }

    // Send the BackupButtonInput message if any of the fields were populated
    if ( backupButtonInputPresent )
    {
        _backupButtonInputSender.Send( &backupButton, backupButtonInputChanged );
    }

    // Fire off the local events if required
    if ( TerminatorSetupManager::InSetup() )
    {
        if ( Button::IsDown( backupButton.SteeringIncrement ) &&
             Button::IsDown( backupButton.SteeringDecrement ) )
        {
            // Both buttons are pressed! We will wait for them to be released
            // then tell others that these buttons have been pressed at the same time.
            _pendingSteeringButtonsRealease = true;
        }
        else if ( ( _pendingSteeringButtonsRealease ) &&
                  ( backupButton.SteeringIncrement == ButtonState::IsUp ) &&
                  ( backupButton.SteeringDecrement == ButtonState::IsUp ) )
        {
            // Fire off dual steering buttons pressed local event
            SteeringButtonsPressed();
            _pendingSteeringButtonsRealease = false;
        }
        else
        {
            // No action required
        }

        if ( localOnOffButtonEvent != ButtonEvent::None )
        {
            OnOffButtonEvent( localOnOffButtonEvent );
        }

        if ( localReverseIncrementButtonEvent != ButtonEvent::None )
        {
            ReverseIncrementButtonEvent( localReverseIncrementButtonEvent );
        }

        if ( localReverseDecrementButtonEvent != ButtonEvent::None )
        {
            ReverseDecrementButtonEvent( localReverseDecrementButtonEvent );
        }
    }
    else
    {
        // Clear when not in terminator setup.
        _pendingSteeringButtonsRealease = false;
    }
}
