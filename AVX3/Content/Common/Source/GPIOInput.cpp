/// GPIO implementation of Input abstract class
/// May be user input ie a button, or may be something internal to the system
///
/// The important thing is that an Input only has InputState states.
///
/// @file   GPIOInput.cpp
/// @date   20/05/16
///

// Includes
#include "GPIOInput.h"

// Types
using AVX3::GPIOInput;
using AVX3::InputState;

GPIOInput::GPIOInput( HamJet::Drivers::HWMap::InputPin input )
{
    _input = input;
}

GPIOInput::GPIOInput()
{
    _input = static_cast<HamJet::Drivers::HWMap::InputPin>( HamJet::Drivers::HWMap::ChannelNone );
}

InputState GPIOInput::Get()
{
    InputState state = InputState::Unknown;
    if ( _input == HamJet::Drivers::HWMap::ChannelNone )
    {
        state = InputState::Invalid;
    }
    else
    {
        bool raw;
        if ( HamJet::Drivers::HAL::ReadPin( _input, raw, true ) )
        {
            state = raw ? InputState::Active : InputState::Inactive;
        }
    }
    return state;
}