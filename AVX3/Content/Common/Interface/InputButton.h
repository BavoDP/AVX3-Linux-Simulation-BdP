/// State machine for a single Input-driven Button
/// Needs to be driven by a ButtonMonitor static class.
/// Follows the design in Basic Controls.vsd - Act Button Diagnostics
///

#pragma once

// Includes
#include <stdint.h>
#include "Button.h"
#include "Input.h"
#include "HamRTime/Patterns/Functor.h"
#include "HamRTime/Timing/ExpiryTimer.h"


// Defines

// Types
namespace AVX3
{

class InputButton : public Button
{
public:
    /// Create a button from an Input, with a given function and with an optional power source Function.
    /// If the Power Source goes "not OK" the Button will report Unknown.
    ///
    InputButton( Function function, Input& input,
                 HamJet::RTE::Patterns::IFunctor0<HamJet::Types::HJTypes::Discrete>* ppowerSourceIsOK = nullptr );

    /// Default constructor to allow initialising "do nothing" buttons
    ///
    InputButton();

    /// Tick the button. Updates the button state based on the state of the Input.
    /// The design recommends a tick period of 10ms but the code will handle different.
    ///
    void Tick() override;

    /// Get the current state of the button
    ///
    HamJet::Types::HJTypes::ButtonState GetButtonState() override;

private:

    void AdvanceState();

    // Timer activity variables: The time we care about is CurrentTickCount - _tick,
    // which is the number of ticks the button has currently been held down for
    uint32_t _tick;
    bool _timerEnabled;

    // Input Button State Machine variables
    enum class RawContactState : uint8_t
    {
        Unknown = 0,
        NoContact,
        Contact
    };
    RawContactState _rawState;
    bool _rawStateChanged;

    // Has the state machine ever entered the "NoContact" state (apart from in initialisation)?
    bool _enteredNoContact;
    HamJet::RTE::Patterns::IFunctor0<HamJet::Types::HJTypes::Discrete>* _ppowerSourceIsOK;

    Input* _pinput;

    HamJet::RTE::Timing::ExpiryTimer _buttonStateIsUnknownTimer;
    // How long in ms will we tolerate the Button state (from the hardware via HAL) being 'Unknown' before we raise a Fault?
    static const uint32_t _ButtonStateIsUnknownExpiryTime = 500;

    // ButtonState variables
    // all time constants are in ticks
    static const uint32_t _PressTime = 20;
    static const uint32_t _HoldTime = 800;
    static const uint32_t _StuckTime = 40000;

};

}
// namespace AVX3
