/// Monitors and sends state of SDUConsole buttons
/// Also monitors the state of Associated buttons via the system model
///
///

#pragma once

#include "AVX3SystemModel/Layout/AssociatedAlarmAckOrSilenceHMI.h"
#include "HJTypes/Types.h"
#include "HamRTime/Collections/Array.h"
#include "RateLimitedSender.h"
#include "SDUConsoleInputMap.h"
#include "InputButton.h"
#include "ButtonReceiver.h"

namespace AVX3 {

class SDUConsoleButtonMonitor
{

public:
    /// Initialise the buttons for this node
    ///
    static void Init( ButtonVector& buttons );

    /// Poll the state to see if anything has changed
    /// @attribute Handler(CommandTick, 10)
    ///
    static void Tick();

    /// Enable/Disable events from the Local trigger for the Nav Up button
    ///
    static void SetNavUpButtonActive( bool active );

    /// Enable/Disable events from the Local trigger for the Nav Down button
    ///
    static void SetNavDownButtonActive( bool active );

    /// Enable/Disable events from the Local trigger for the Alarm button
    /// This is required every time the Notification changes, even if the level doesn't.
    ///
    static void SetAlarmButtonActive( bool active );

    /// Sets the Bound Button Function
    ///
    static void SetBoundButtonFunction( uint32_t index, Button::Function function );

    /// Handle Button updates and generate events from the associated Alarm Ack Or Silence Input
    ///
    /// @attribute Handler(AssociatedAlarmAckOrSilenceButtonInputUpdated, Function)
    ///
    static void HandleAssociatedAlarmAckOrSilenceButtonInputUpdated( HamJet::Models::SystemModels::AVX3::AssociatedAlarmAckOrSilenceHMI& sender,
                                                                     const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

private:
    // Private constructor as this is a static class
    SDUConsoleButtonMonitor() = default;
    ~SDUConsoleButtonMonitor() = default;

    struct BoundButtonFunction
    {
        BoundButtonFunction( SDUConsoleInputMap::SDUButton button, Button::Function function ) :
            Button( button ),
            Function( function )
        {}

        SDUConsoleInputMap::SDUButton Button;
        Button::Function Function;
    };

    /// Send the state of the Remote buttons
    ///
    static void SendRemoteButtons();

    static ButtonVector* _pbuttons;

    static RateLimitedSender _remoteButtonSender;

    /// Generate button events locally so classes in this Node can handle its own buttons if required
    static LockableButtonStateReceiver _upButton;
    static LockableButtonStateReceiver _downButton;
    static LockableButtonStateReceiver _alarmButton;
    static LockableButtonStateReceiver _associatedAlarmButton;

    static bool _navUpButtonActive;
    static bool _navDownButtonActive;
    static bool _alarmButtonsActive;

    static constexpr uint32_t _MaxSDUSoftButtonCount = 5;
    using BoundButtons = HamJet::RTE::Collections::FixedSizeArray< BoundButtonFunction, _MaxSDUSoftButtonCount >;
    static BoundButtons _boundButtons;
    static_assert( _MaxSDUSoftButtonCount <= ( SDUConsoleInputMap::SDUButton::SoftButton4 + 1 ), "BoundButtonFunction size exceeds _MaxSDUSoftButtonCount" );

    /// An event has occurred on the "Up" Button
    /// Will not fire for ButtonEvent::None, or when the NavUpButtonActive has been set false.
    ///
    /// @attribute Trigger(UpButtonEvent, Function)
    ///
    static void UpButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent );

    /// An event has occurred on the "Down" Button
    /// Will not fire for ButtonEvent::None, or when the NavDownButtonActive has been set false.
    ///
    /// @attribute Trigger(DownButtonEvent, Function)
    ///
    static void DownButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent );

    /// An event has occurred on the "Alarm" Button
    /// Will not fire for ButtonEvent::None, or when the AlarmButtonActive has been set false.
    ///
    /// @attribute Trigger(AlarmButtonEvent, Function)
    ///
    static void AlarmButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent );
};

}
