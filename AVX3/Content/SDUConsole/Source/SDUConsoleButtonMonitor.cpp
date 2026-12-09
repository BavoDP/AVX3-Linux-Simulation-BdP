/// Monitors and sends state of SDUConsole buttons
///

// Includes
#include "HamRTime/Timing/SystemTick.h"
#include "AVX3Protocol/Protocol.h"

#include "SDUConsole.h"
#include "Context.h"
#include "SDUConsoleButtonMonitor.h"

#include "ConsoleModelManager.h"


using AVX3::SDUConsoleButtonMonitor;
using AVX3::ButtonVector;
using namespace HamJet::Types;
using namespace HamJet::Models::SystemModels::AVX3;

// initialize static class vars
ButtonVector* SDUConsoleButtonMonitor::_pbuttons = nullptr;
AVX3::RateLimitedSender SDUConsoleButtonMonitor::_remoteButtonSender;

AVX3::LockableButtonStateReceiver SDUConsoleButtonMonitor::_upButton;
AVX3::LockableButtonStateReceiver SDUConsoleButtonMonitor::_downButton;
AVX3::LockableButtonStateReceiver SDUConsoleButtonMonitor::_alarmButton;
AVX3::LockableButtonStateReceiver SDUConsoleButtonMonitor::_associatedAlarmButton;

bool SDUConsoleButtonMonitor::_navUpButtonActive = false;
bool SDUConsoleButtonMonitor::_navDownButtonActive = false;
bool SDUConsoleButtonMonitor::_alarmButtonsActive = false;

SDUConsoleButtonMonitor::BoundButtons SDUConsoleButtonMonitor::_boundButtons
{
    BoundButtonFunction( SDUConsoleInputMap::SDUButton::SoftButton0, Button::Function::NoFunction ),
    BoundButtonFunction( SDUConsoleInputMap::SDUButton::SoftButton1, Button::Function::NoFunction ),
    BoundButtonFunction( SDUConsoleInputMap::SDUButton::SoftButton2, Button::Function::NoFunction ),
    BoundButtonFunction( SDUConsoleInputMap::SDUButton::SoftButton3, Button::Function::NoFunction ),
    BoundButtonFunction( SDUConsoleInputMap::SDUButton::SoftButton4, Button::Function::NoFunction )
};

void SDUConsoleButtonMonitor::Init( ButtonVector& buttons )
{
    _pbuttons = &buttons;
}

void SDUConsoleButtonMonitor::Tick()
{
    if ( _pbuttons != nullptr )
    {
        for ( const auto& iterator : *_pbuttons )
        {
            iterator.Item().Tick();
        }
        // SendState will determine what to send for itself
        SendRemoteButtons();
    }
}

void SDUConsoleButtonMonitor::SetNavUpButtonActive( bool active )
{
    if ( ( _navUpButtonActive != active ) && ( active == true ) )
    {
        // We just switched to using this button locally, lock it
        _upButton.Lock();
    }
    _navUpButtonActive = active;
}

void SDUConsoleButtonMonitor::SetNavDownButtonActive( bool active )
{
    if ( ( _navDownButtonActive != active ) && ( active == true ) )
    {
        // We just switched to using this button locally, lock it
        _downButton.Lock();
    }
    _navDownButtonActive = active;
}

void SDUConsoleButtonMonitor::SetAlarmButtonActive( bool active )
{
    // Set the button to be active or inactive, and lock it so that when the Notification changes
    // the user won't accidentally silence the wrong Notification
    _alarmButtonsActive = active;
    _alarmButton.Lock();
    // Do the same with the associated alarm button
    _associatedAlarmButton.Lock();
}

void SDUConsoleButtonMonitor::HandleAssociatedAlarmAckOrSilenceButtonInputUpdated( AssociatedAlarmAckOrSilenceHMI& sender, const SourceEvents& eventFlags )
{
    if ( eventFlags.LatchedSourceExpired || eventFlags.LatchedSourceInvalidated )
    {
        // Lock the ButtonReceiver so that no press event will be caused until after the button is Up
        _associatedAlarmButton.Lock();
    }
    else if ( eventFlags.LatchedSourceUpdated )
    {
        auto buttonEvent = _associatedAlarmButton.Update( sender.AlarmAckOrSilenceInput().Value( HJTypes::ButtonState::IsUnknown ) );

        if ( ( buttonEvent != HJTypes::ButtonEvent::None ) && _alarmButtonsActive )
        {
            AlarmButtonEvent( buttonEvent );
        }
    }
    // else not an event we care about
}


void SDUConsoleButtonMonitor::SendRemoteButtons()
{
    // getting button state for all the physical button in SDU. (defined in SDUConsoleInputMap::SDUButton)
    auto physicalButtonState = []( SDUConsoleInputMap::SDUButton button, bool& changed ) -> HJTypes::ButtonState
    {
        Button& sduButton = _pbuttons->Item( static_cast<uint32_t>( button ) );
        HJTypes::ButtonState buttonState = sduButton.GetButtonState();
        changed = changed || sduButton.ButtonStateChanged();
        return buttonState;
    };

    // bound button state
    auto boundButtonState = []( Button& button ) -> HJTypes::ButtonState
    {
        // When current gearbox button function is DisplaySoftButton, this is likely set to its another function (non-gearbox control).
        //  In such scenario, set the state to IsUp to prevent any unintended gearbox button action
        return button.GetFunction() == Button::Function::DisplaySoftButton ? HJTypes::ButtonState::IsUp : button.GetButtonState();
    };

    HJTypes::ButtonEvent localUpButtonEvent = HJTypes::ButtonEvent::None;
    HJTypes::ButtonEvent localDownButtonEvent = HJTypes::ButtonEvent::None;
    HJTypes::ButtonEvent localAlarmButtonEvent = HJTypes::ButtonEvent::None;

    bool buttonInputChanged = false;

    // Default role to primary so that it can send button states
    const auto operatorHMIRole =  SDUConsole::NodeRecordExists() ? SDUConsole::Context().LocalOperatingPosition.Role
                                                                 : AVX3Types::OperatorHMIRole::Primary;
    const auto isEngineeringStation =  SDUConsole::NodeRecordExists() ? SDUConsole::Context().LocalEngineeringStationIsFitted
                                                                      : false;

    if ( isEngineeringStation || operatorHMIRole == AVX3Types::OperatorHMIRole::Primary )
    {
        HamJet::Protocols::AVX3Protocol::OperatorHMIButtonInput operatorHMIButtonToSend;

        // Cycle through the buttons and assign their states
        if ( _pbuttons != nullptr )
        {
            operatorHMIButtonToSend.NavigateUp = physicalButtonState( SDUConsoleInputMap::SDUButton::UpButton, buttonInputChanged );
            operatorHMIButtonToSend.NavigateDown = physicalButtonState( SDUConsoleInputMap::SDUButton::DownButton, buttonInputChanged );
            operatorHMIButtonToSend.NavigateSelect = physicalButtonState( SDUConsoleInputMap::SDUButton::SelectButton, buttonInputChanged );
            operatorHMIButtonToSend.AlarmAckOrSilence = physicalButtonState( SDUConsoleInputMap::SDUButton::AlarmAckOrSilenceButton, buttonInputChanged );

            for ( uint_fast8_t i = 0; i < operatorHMIButtonToSend.SoftButtonCapacity; i++ )
            {
                operatorHMIButtonToSend.SoftButton[i] = physicalButtonState( static_cast<SDUConsoleInputMap::SDUButton>( i ), buttonInputChanged );
            }

            localUpButtonEvent = _upButton.Update( operatorHMIButtonToSend.NavigateUp );
            localDownButtonEvent = _downButton.Update( operatorHMIButtonToSend.NavigateDown );
            localAlarmButtonEvent = _alarmButton.Update( operatorHMIButtonToSend.AlarmAckOrSilence );

            for ( auto const& iterator : _boundButtons )
            {
                switch ( iterator.Function )
                {
                case Button::Function::RemotePortOuterGearboxControl:
                    operatorHMIButtonToSend.PortOuterGearboxControl = boundButtonState( _pbuttons->Item( static_cast<uint32_t>( iterator.Button ) ) );
                    break;
                case Button::Function::RemotePortInnerGearboxControl:
                    operatorHMIButtonToSend.PortInnerGearboxControl = boundButtonState( _pbuttons->Item( static_cast<uint32_t>( iterator.Button ) ) );
                    break;
                case Button::Function::RemoteCentrePortGearboxControl:
                    operatorHMIButtonToSend.CentrePortGearboxControl = boundButtonState( _pbuttons->Item( static_cast<uint32_t>( iterator.Button ) ) );
                    break;
                case Button::Function::RemoteCentreGearboxControl:
                    operatorHMIButtonToSend.CentreGearboxControl = boundButtonState( _pbuttons->Item( static_cast<uint32_t>( iterator.Button ) ) );
                    break;
                case Button::Function::RemoteCentreStarboardGearboxControl:
                    operatorHMIButtonToSend.CentreStarboardGearboxControl = boundButtonState( _pbuttons->Item( static_cast<uint32_t>( iterator.Button ) ) );
                    break;
                case Button::Function::RemoteStarboardInnerGearboxControl:
                    operatorHMIButtonToSend.StarboardInnerGearboxControl = boundButtonState( _pbuttons->Item( static_cast<uint32_t>( iterator.Button ) ) );
                    break;
                case Button::Function::RemoteStarboardOuterGearboxControl:
                    operatorHMIButtonToSend.StarboardOuterGearboxControl = boundButtonState( _pbuttons->Item( static_cast<uint32_t>( iterator.Button ) ) );
                    break;
                default:
                    // No Button::Function corresponding to this button
                    break;
                }
            }
        }

        // Send the OperatorHMIButtonInput message
        _remoteButtonSender.Send( &operatorHMIButtonToSend, buttonInputChanged );
    }
    else if ( operatorHMIRole == AVX3Types::OperatorHMIRole::PrimaryHybrid )
    {
        HamJet::Protocols::AVX3Protocol::HybridButtonInput hybridButtonToSend;

        // Cycle through the buttons and assign their states
        if ( _pbuttons != nullptr )
        {
            hybridButtonToSend.NavigateUp = physicalButtonState( SDUConsoleInputMap::SDUButton::UpButton, buttonInputChanged );
            hybridButtonToSend.NavigateDown = physicalButtonState( SDUConsoleInputMap::SDUButton::DownButton, buttonInputChanged );
            hybridButtonToSend.NavigateSelect = physicalButtonState( SDUConsoleInputMap::SDUButton::SelectButton, buttonInputChanged );
            hybridButtonToSend.AlarmAckOrSilence = physicalButtonState( SDUConsoleInputMap::SDUButton::AlarmAckOrSilenceButton, buttonInputChanged );

            for ( uint_fast8_t i = 0; i < hybridButtonToSend.SoftButtonCapacity; i++ )
            {
                hybridButtonToSend.SoftButton[i] = physicalButtonState( static_cast<SDUConsoleInputMap::SDUButton>( i ), buttonInputChanged );
            }

            localUpButtonEvent = _upButton.Update( hybridButtonToSend.NavigateUp );
            localDownButtonEvent = _downButton.Update( hybridButtonToSend.NavigateDown );
            localAlarmButtonEvent = _alarmButton.Update( hybridButtonToSend.AlarmAckOrSilence );

            for ( auto const& iterator : _boundButtons )
            {
                switch ( iterator.Function )
                {
                case Button::Function::HybridAutomatic:
                    hybridButtonToSend.HybridAutomatic = boundButtonState( _pbuttons->Item( static_cast<uint32_t>( iterator.Button ) ) );
                    break;
                case Button::Function::HybridElectric:
                    hybridButtonToSend.HybridElectric = boundButtonState( _pbuttons->Item( static_cast<uint32_t>( iterator.Button ) ) );
                    break;
                case Button::Function::HybridDiesel:
                    hybridButtonToSend.HybridDiesel = boundButtonState( _pbuttons->Item( static_cast<uint32_t>( iterator.Button ) ) );
                    break;
                case Button::Function::HybridGeneration:
                    hybridButtonToSend.HybridGeneration = boundButtonState( _pbuttons->Item( static_cast<uint32_t>( iterator.Button ) ) );
                    break;
                case Button::Function::HybridBoost:
                    hybridButtonToSend.HybridBoost = boundButtonState( _pbuttons->Item( static_cast<uint32_t>( iterator.Button ) ) );
                    break;
                default:
                    // No Button::Function corresponding to this button
                    break;
                }
            }
        }

        // Send the HybridButtonInput message
        _remoteButtonSender.Send( &hybridButtonToSend, buttonInputChanged );
    }
    else
    {
    }


    // Fire off the local events if required
    if ( ( _navUpButtonActive ) && ( localUpButtonEvent != HJTypes::ButtonEvent::None ) )
    {
        UpButtonEvent( localUpButtonEvent );
    }
    if ( ( _navDownButtonActive ) && ( localDownButtonEvent != HJTypes::ButtonEvent::None ) )
    {
        DownButtonEvent( localDownButtonEvent );
    }
    if ( ( _alarmButtonsActive ) && ( localAlarmButtonEvent != HJTypes::ButtonEvent::None ) )
    {
        AlarmButtonEvent( localAlarmButtonEvent );
    }
}

void SDUConsoleButtonMonitor::SetBoundButtonFunction( uint32_t index, Button::Function function )
{
    // Check that index is valid SoftButton
    if ( index > static_cast< uint32_t >( SDUConsoleInputMap::SDUButton::SoftButton4 ) )
    {
        return;
    }

    auto& boundButton = _boundButtons.Item( index );
    boundButton.Button = static_cast< SDUConsoleInputMap::SDUButton >( index);
    boundButton.Function = function;
}
