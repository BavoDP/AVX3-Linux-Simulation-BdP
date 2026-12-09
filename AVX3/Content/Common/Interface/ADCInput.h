/// ADC implementation of Input abstract class
/// May be user input ie a button, or may be something internal to the system
///
/// The important thing is that an Input only has InputState states. 
/// Note: This means if you want raw ADC values you'll want another class!
///
/// @file   ADCInput.h
/// @date   20/05/16
///

#ifndef __ADCINPUT_H__
#define __ADCINPUT_H__

// Includes
#include "Input.h"

#include "HJHAL/HAL.h"
#include "HJTypes/Types.h"

// Defines

// Types
namespace AVX3
{

class ADCInput : public Input
{
public:
    /// Create an ADCInput to wrap a given ADC Channel
    ///
    /// If the active threshold is equal or less than the inactive threshold the logic will be active low
    /// Otherwise the logic will be active high. Note the raw value must exceed these thresholds to trigger,
    /// a raw value equal to them will count as Invalid.
    ///
    /// @param input                the ADC channel wrapped by this Input
    /// @param adcReference         the ADC reference voltage
    /// @param activeThreshold      the threshold above/below which the Input will count as Active
    /// @param inactiveThreshold    the threshold below/above which the Input will count as Inactive
    ///
    ADCInput( HamJet::Drivers::HWMap::ADCChannel input, HamJet::Types::HJTypes::Voltage adcReference, HamJet::Types::HJTypes::Voltage activeThreshold, HamJet::Types::HJTypes::Voltage inactiveThreshold );

    /// Default constructor to create dummy object
    /// An ADCInput constructed in this way will always return InputState::Invalid
    ///
    ADCInput();

    /// @see Input::Get()
    ///
    /// When the raw value lies between the active and inactive thresholds this function will return Invalid
    ///
    virtual InputState Get() override;

private:
    HamJet::Drivers::HWMap::ADCChannel _input;
    HamJet::Types::HJTypes::Voltage _adcReference;
    HamJet::Types::HJTypes::Voltage _activeThreshold;
    HamJet::Types::HJTypes::Voltage _inactiveThreshold;
    bool _activeLow;

};
} // namespace AVX3


// Global data

// Macros

// Functions

#endif // __ADCINPUT_H__