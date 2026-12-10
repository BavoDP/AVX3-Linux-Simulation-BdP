/// State machine for a single Externally-driven Button
/// Needs to be driven by a ButtonMonitor static class.
/// Follows the design in Basic Controls.vsd - Act Button Diagnostics
///

#pragma once

// Includes
#include <stdint.h>
#include "Button.h"
#include "HamRTime/Timing/ExpiryTimer.h"


// Defines

// Types
namespace AVX3
{

class ExternalButton : public Button
{
public:
    /// Create an Externally-driven button, with a given function and with a specified timeout (in ms).
    /// If the External Source doesn't update the Button within the Timeout, the Button will revert to the Default Value.
    /// If an "IsConnected()" function is supplied, and the Button times-out the Button is set by:
    ///     - IsConnnected() => ButtonState::IsUnknown
    ///     - !IsConnnected() => Default Value
    ///
    ExternalButton( Function function, uint32_t timeout,
                    HamJet::Types::HJTypes::ButtonState defaultValue = HamJet::Types::HJTypes::ButtonState::IsUnknown,
                    bool( *isConnected )() = nullptr );

    /// Default constructor to allow initialising "do nothing" buttons
    ///
    ExternalButton();

    /// Tick the button. Updates the button state based on the externally-reported state.
    /// The design recommends a tick period of 10ms but the code will handle different.
    ///
    void Tick() override;

    /// Get the current state of the button
    ///
    HamJet::Types::HJTypes::ButtonState GetButtonState() override;

    /// Update the Button from its external source
    ///
    void Set( HamJet::Types::HJTypes::ButtonState state );

private:
    /// We would like this to be const but it can't be as it prevents us from copying the object.
    uint32_t _timeout;
    HamJet::RTE::Timing::ExpiryTimer _timer;
    /// Function to call when the external source is lost to determine if the Default is used or an 'Error' value
    bool( *_isConnected )();
    /// Value to default to when the external source is lost IF _isConnected() returns false or is not supplied
    /// We would like this to be const but it can't be as it prevents us from copying the object.
    HamJet::Types::HJTypes::ButtonState _defaultValue;
    HamJet::Types::HJTypes::ButtonState _externalState;

};

/// For classes that need full access to the ExternalButton interface:
using ExternalButtonVector = HamJet::RTE::Collections::Vector<ExternalButton>;

}
// namespace AVX3
