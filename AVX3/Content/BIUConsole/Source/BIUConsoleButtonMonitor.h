/// Monitors and sends state of BIUConsole buttons
/// as a BackupButtonInput. Also sets off local
/// button events for other classes in this node.
///

#pragma once

#include "RateLimitedSender.h"
#include "InputButton.h"
#include "ButtonReceiver.h"

namespace AVX3 {

class BIUConsoleButtonMonitor
{

public:
    /// Initialise the buttons for this node
    ///
    static void Init( ButtonVector& buttons );

    /// Poll the state to see if anything has changed
    /// @attribute Handler(CommandTick, 10)
    ///
    static void Tick();

    /// Invert the reverse axis input
    /// This inverts what is sent out in the BackupButton message,
    /// but not which triggers are called (e.g. an event on the "up" button always
    /// causes ReverseIncrementButtonEvent to be called).
    ///
    static void SetReverseIsInverted( bool inverted ) { _reverseIsInverted = inverted; }

private:
    // Private constructor as this is a static class
    BIUConsoleButtonMonitor() = default;
    ~BIUConsoleButtonMonitor() = default;

    /// Send the state of the Backup buttons in a BackupButtonInput message
    ///
    static void SendBackupButtons();

    /// Notify Steering Buttons Pressed ( both buttons pressed at the same time )
    /// Two buttons are deemed to be pressd at the same time as long as
    /// their pressed down time overlap.
    ///
    ///            [-----]
    /// Button1 ---[     ]-----
    ///
    ///                [-----]
    /// Button2 -------[     ]-----
    ///
    /// @attribute Trigger(SteeringButtonsPressed, Function)
    ///
    static void SteeringButtonsPressed();

    /// An event has occurred on the "OnOff" Button
    /// Will not fire for ButtonEvent::None, or when not in terminator setup.
    ///
    /// @attribute Trigger(OnOffButtonEvent, Function)
    ///
    static void OnOffButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent );

    /// An event has occurred on the "Up"/"ReverseIncrement" Button
    /// Will not fire for ButtonEvent::None, or when not in terminator setup.
    ///
    /// @attribute Trigger(ReverseIncrementButtonEvent, Function)
    ///
    static void ReverseIncrementButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent );

    /// An event has occurred on the "Down"/"ReverseDecrement" Button
    /// Will not fire for ButtonEvent::None, or when not in terminator setup.
    ///
    /// @attribute Trigger(ReverseDecrementButtonEvent, Function)
    ///
    static void ReverseDecrementButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent );

    static ButtonVector* _pbuttons;

    /// Generate button events locally so classes in this node can handle its own buttons if required
    static ButtonStateReceiver _reverseIncrementButton;
    static ButtonStateReceiver _reverseDecrementButton;
    static ButtonStateReceiver _steeringIncrementButton;
    static ButtonStateReceiver _steeringDecrementButton;
    static ButtonStateReceiver _onOffButton;

    static bool _pendingSteeringButtonsRealease;
    static bool _reverseIsInverted;

    static RateLimitedSender _backupButtonInputSender;
};

}
// namespace AVX3
