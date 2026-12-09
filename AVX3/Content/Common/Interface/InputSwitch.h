/// A single Input-driven Switch.
/// Input may be ADC-based or GPIO-based.
///

#pragma once

// Includes
#include <stdint.h>
#include "Switch.h"
#include "Input.h"
#include "HamRTime/Timing/ExpiryTimer.h"


// Defines

// Types
namespace AVX3
{

class InputSwitch : public Switch
{
public:
    /// Create a Switch around an Input, with a specified debounce time period (in ms)
    ///
    InputSwitch( Input& input, uint32_t debounceTime = 20 );

protected:
    /// Poll the Switch. Debounces and updates the Switch state based on the state of the Input.
    /// The design recommends a tick period of 10ms but the code will handle different.
    ///
    void Poll() override;


private:
    const uint32_t _DebounceTime;
    HamJet::RTE::Timing::ExpiryTimer _debounceTimer;
    Input& _input;
    InputState _lastInputState;

};

}
// namespace AVX3
