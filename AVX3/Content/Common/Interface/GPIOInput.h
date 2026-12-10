/// GPIO implementation of Input abstract class
/// May be user input ie a button, or may be something internal to the system
///
/// The important thing is that an Input only has InputState states.
/// Note: All GPIOInputs are sense aware.
///
/// @file   GPIOInput.h
/// @date   20/05/16
///

#ifndef __GPIOINPUT_H__
#define __GPIOINPUT_H__

// Includes
#include "Input.h"
#include "HJHAL/HAL.h"
// Defines

// Types
namespace AVX3
{

class GPIOInput: public Input
{
public:
    /// Create a GPIOInput to wrap a given GPIO InputPin
    ///
    GPIOInput(HamJet::Drivers::HWMap::InputPin input);

    /// Default constructor to create dummy object
    /// A GPIOInput constructed in this way will always return InputState::Invalid
    ///
    GPIOInput();
    
    /// @see Input::Get()
    ///
    virtual InputState Get() override;

private:
    HamJet::Drivers::HWMap::InputPin _input;
};
} // namespace AVX3


// Global data

// Macros

// Functions

#endif // __GPIOINPUT_H__