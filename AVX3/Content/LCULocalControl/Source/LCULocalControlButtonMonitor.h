/// Monitors LCULocalControl buttons and fires triggers when Button Events occur.
///

#pragma once

#include "HJTypes/Types.h"

#include "InputButton.h"
#include "ButtonReceiver.h"

namespace AVX3 {

    class LCULocalControlButtonMonitor
    {

    public:
        /// Initialise the buttons for this node
        ///
        static void Init( ButtonVector& buttons );

        /// Poll the state to see if anything has changed
        /// @attribute Handler(CommandTick, 10)
        ///
        static void Tick();

        /// Enable/Disable events from the Local trigger for the Alarm button
        /// This is required every time the Notification changes, even if the level doesn't.
        ///
        static void SetAlarmButtonActive( bool active );

    private:
        // Private constructor as this is a static class
        LCULocalControlButtonMonitor() = default;
        ~LCULocalControlButtonMonitor() = default;

        static void PollButtons();

        static ButtonVector* _pbuttons;
        static uint8_t _fittedButtonCount;

        /// Generate button events locally so classes in this Node can handle its own buttons:
        // OnOff:
        static ButtonStateReceiver _onOffButton;
        // Control Panel:
        static ButtonStateReceiver _steeringIncrementButton;
        static ButtonStateReceiver _steeringDecrementButton;
        static ButtonStateReceiver _reverseIncrementButton;
        static ButtonStateReceiver _reverseDecrementButton;
        static ButtonStateReceiver _rpmIncrementButton;
        static ButtonStateReceiver _rpmDecrementButton;
        static ButtonStateReceiver _gearboxButton;
        // Display Navigation:
        static ButtonStateReceiver _navUpButton;
        static ButtonStateReceiver _navDownButton;
        static ButtonStateReceiver _navSelectButton;
        static ButtonStateReceiver _navEscapeButton;
        // Alarm:
        static LockableButtonStateReceiver _alarmButton;

        static bool _alarmButtonActive;

        /// An event has occurred on the "On/Off" Button
        /// Will not fire for ButtonEvent::None.
        ///
        /// @attribute Trigger(OnOffButtonEvent, Function)
        ///
        static void OnOffButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent );

        /// An event has occurred on at least one of the buttons on the Control Panel.
        /// Still fires even if all are ButtonEvent::None.
        /// This is because Inc/Dec Demands need None to clear the last Inc/Dec.
        ///
        /// These are all grouped so that if multiple buttons are pressed during one poll,
        /// only one event will fire (which makes it easier for the consumer to minimise
        /// the amount of "on change" sends).
        ///
        /// @attribute Trigger(ControlPanelIncDecButtonEvent, Function)
        ///
        static void ControlPanelIncDecButtonEvent( HamJet::Types::HJTypes::ButtonEvent steeringIncrementButtonEvent,
                                                   HamJet::Types::HJTypes::ButtonEvent steeringDecrementButtonEvent,
                                                   HamJet::Types::HJTypes::ButtonEvent reverseIncrementButtonEvent,
                                                   HamJet::Types::HJTypes::ButtonEvent reverseDecrementButtonEvent,
                                                   HamJet::Types::HJTypes::ButtonEvent rpmIncrementButtonEvent,
                                                   HamJet::Types::HJTypes::ButtonState rpmIncrementButtonState,
                                                   HamJet::Types::HJTypes::ButtonEvent rpmDecrementButtonEvent,
                                                   HamJet::Types::HJTypes::ButtonState rpmDecrementButtonState );

        /// An event has occurred on the "Gearbox" Button
        /// Will not fire for ButtonEvent::None.
        ///
        /// @attribute Trigger(ControlPanelGearboxButtonEvent, Function)
        ///
        static void ControlPanelGearboxButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent );

        /// An event has occurred on the "Nav Up" Button
        /// Will not fire for ButtonEvent::None.
        ///
        /// @attribute Trigger(NavigateUpButtonEvent, Function)
        ///
        static void NavigateUpButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent );

        /// An event has occurred on the "Nav Down" Button
        /// Will not fire for ButtonEvent::None.
        ///
        /// @attribute Trigger(NavigateDownButtonEvent, Function)
        ///
        static void NavigateDownButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent );

        /// An event has occurred on the "Select" Button
        /// Will not fire for ButtonEvent::None.
        ///
        /// @attribute Trigger(NavigateSelectButtonEvent, Function)
        ///
        static void NavigateSelectButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent );

        /// An event has occurred on the "Escape" Button
        /// Will not fire for ButtonEvent::None.
        ///
        /// @attribute Trigger(NavigateEscapeButtonEvent, Function)
        ///
        static void NavigateEscapeButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent );

        /// An event has occurred on the "Alarm" Button
        /// Will not fire for ButtonEvent::None.
        ///
        /// @attribute Trigger(AlarmButtonEvent, Function)
        ///
        static void AlarmButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent );

    };

}
// namespace AVX3
