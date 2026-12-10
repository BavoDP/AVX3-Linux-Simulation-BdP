/// Interface for a single button
/// Needs to be driven by a ButtonMonitor static class.
/// Follows the design in Basic Controls.vsd - Act Button Diagnostics
///

#pragma once

// Includes
#include <stdint.h>
#include "HJTypes/Types.h"
#include "HamRTime/Collections/Vector.h"


// Defines

// Types
namespace AVX3
{

class Button
{
public:

    // The function of a button
    // Not sent over the wire, only used for internal mapping
    enum class Function
    {
        NoFunction = 0,
        TakeControl,
        BackupToggle,
        BackupGearboxControl,
        LocalToggle,
        LocalGearboxControl,
        RPMIncrement,
        RPMDecrement,
        SteeringIncrement,
        SteeringDecrement,
        ReverseIncrement,
        ReverseDecrement,
        RemotePortOuterGearboxControl,
        RemotePortInnerGearboxControl,
        RemoteCentrePortGearboxControl,
        RemoteCentreStarboardGearboxControl,
        RemoteCentreGearboxControl,
        RemoteStarboardInnerGearboxControl,
        RemoteStarboardOuterGearboxControl,
        AlarmAckOrSilence,
        DisplaySoftButton,
        DisplayNavigateUp,
        DisplayNavigateDown,
        DisplayNavigateSelect,
        DisplayNavigateEscape,
        VirtualAnchorToggle,
        StationKeepingToggle,
        MouseboatHoldToggle,
        MouseboatGainDecrement,
        MouseboatGainIncrement,
        HybridAutomatic,
        HybridElectric,
        HybridBoost,
        HybridDiesel,
        HybridGeneration,
        HybridVesselInformation,
        HybridElectricMachineInformation,
        HybridBatteryInformation,
        HybridTemperatureInformation,
        HybridSafetyInformation,
        JETfighterActivate,
        JETfighterIdleThrottle
    };

    /// Create a button from with a given function
    ///
    Button( Function function );

    /// Default constructor to allow initialising "do nothing" buttons
    ///
    Button();

    /// Tick the button. Updates the button state based on the state of the Input
    /// The design recommends a tick period of 10ms but the code will handle different
    ///
    virtual void Tick() = 0;

    /// Get the current state of the button
    ///
    virtual HamJet::Types::HJTypes::ButtonState GetButtonState() = 0;

    /// Get whether the current state of the button is a change from the last time GetButtonState() was called
    ///
    bool ButtonStateChanged()
    {
        return _buttonStateChanged;
    }

    /// Is the button in an Ok state (not Stuck and not Unknown)?
    ///
    bool ButtonIsOk();

    /// Get the function of this button
    ///
    Function GetFunction() const
    {
        return ( _alternativeFunction == Function::NoFunction ) ? _function : _alternativeFunction;
    }

    /// Set the function of this button. Use this for buttons where the Function is not fixed
    /// at construction time.
    ///
    void SetFunction( Function function )
    {
        _function = function;
    }

    /// Set an alternative function of this button.
    /// It will report this Function until ClearAlternativeFunction is called.
    /// This can be used for buttons where they may have a specific function,
    /// which may be overridden in certain circumstances.
    ///
    void SetAlternativeFunction( Function function )
    {
        _alternativeFunction = function;
    }

    /// Clear the Alternative function, which will restore the original function.
    ///
    void ClearAlternativeFunction()
    {
        _alternativeFunction = Function::NoFunction;
    }

    /// Is the button being pressed down? It doesn't matter how long has been held down.
    ///
    static bool IsDown( HamJet::Types::HJTypes::ButtonState buttonState );

    static Function ToFunction( HamJet::Types::HJTypes::PropulsionLineLocation location );

    /// Find the button with the given function in the vector of Buttons, and return whether it is OK.
    /// If the function is not found, returns "OK" as it is assumed that it is not fitted, and therefore
    /// no fault should be raised.
    /// Templated so you can pass in a Vector of any T that is derived from Button.
    ///
    template <typename ButtonT>
    static bool ButtonIsOk( HamJet::RTE::Collections::Vector<ButtonT>& buttons, Function function )
    {
        for ( const auto& iterator : buttons )
        {
            Button& button = iterator.Item();
            if ( button.GetFunction() == function )
            {
                return button.ButtonIsOk();
            }
        }

        // No such function fitted, so must be "OK"
        return true;
    }

protected:
    Function _function;
    Function _alternativeFunction;
    HamJet::Types::HJTypes::ButtonState _lastButtonState;
    bool _buttonStateChanged;

};

/// It is best practice to use this alias when passing references to Buttons between classes,
/// rather than (Button**, uint32_t), (Button*[N]), or the sneakily buggy (Button*, uint32_t)!
/// See http://hamctl/trac/ticket/7086
using ButtonVector = HamJet::RTE::Collections::Vector<Button>;



}
// namespace AVX3
