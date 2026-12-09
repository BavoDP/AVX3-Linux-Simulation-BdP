/// ADC implementation of Input abstract class
/// May be user input ie a button, or may be something internal to the system
///
/// The important thing is that an Input only has InputState states.
/// Note: This means if you want raw ADC values you'll want another class!
///
/// @file   ADCInput.h
/// @date   20/05/16
///

// Includes
#include "ADCInput.h"
#include "HJHAL/HAL.h"

#include "HamRTime/Diagnostics/Debug.h"

// Types
using AVX3::ADCInput;
using AVX3::InputState;


/// Default constructor to create dummy object
/// An ADCInput constructed in this way will always return InputState::Invalid
///
ADCInput::ADCInput()
: _input(static_cast<HamJet::Drivers::HWMap::ADCChannel>( HamJet::Drivers::HWMap::ChannelNone ) )
{

}

ADCInput::ADCInput( HamJet::Drivers::HWMap::ADCChannel input, HamJet::Types::HJTypes::Voltage adcReference, HamJet::Types::HJTypes::Voltage activeThreshold, HamJet::Types::HJTypes::Voltage inactiveThreshold )
{
    // No assertion of input != ADCNone because it is possible to have an input
    // set to ADCNone in a DLU CIUConsole that doesn't have buttons.
    _DEBUG_ASSERT_(HamJet::Types::IsValid(adcReference));
    _DEBUG_ASSERT_(HamJet::Types::IsValid(activeThreshold));
    _DEBUG_ASSERT_(HamJet::Types::IsValid(inactiveThreshold));

    _input = input;
    _adcReference = adcReference;
    _activeThreshold = activeThreshold;
    _inactiveThreshold = inactiveThreshold;
    _activeLow = _activeThreshold <= _inactiveThreshold;
}

InputState ADCInput::Get()
{
    InputState state;
    int32_t raw;

    if ( ( _input == static_cast<HamJet::Drivers::HWMap::ADCChannel>( HamJet::Drivers::HWMap::ChannelNone ) ) ||
        !HamJet::Types::IsValid(_adcReference) ||
        !HamJet::Types::IsValid(_activeThreshold) ||
        !HamJet::Types::IsValid(_inactiveThreshold))
    {
        state = InputState::Invalid;
    }
    else if (HamJet::Drivers::HAL::ReadADC(_input, raw))
    {
        _DEBUG_ASSERT_(raw >= 0);

        if (raw >= 0)
        {
            HamJet::Types::HJTypes::Voltage reading = (raw * _adcReference) / HamJet::Drivers::ADCDriver::BaseFSD;

            if (_activeLow)
            {
                if (reading < _activeThreshold)
                {
                    state = InputState::Active;
                }
                else if (reading > _inactiveThreshold)
                {
                    state = InputState::Inactive;
                }
                else
                {
                    state = InputState::Unknown;
                }
            }
            else
            {
                if (reading > _activeThreshold)
                {
                    state = InputState::Active;
                }
                else if (reading < _inactiveThreshold)
                {
                    state = InputState::Inactive;
                }
                else
                {
                    state = InputState::Unknown;
                }
            }
        }
        else
        {
            state = InputState::Unknown;
        }
    }
    else
    {
        state = InputState::Unknown;
    }

    return state;
}
