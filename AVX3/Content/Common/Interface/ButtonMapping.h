/// ButtonMapping structs that map either an ADC Channel or a GPIO InputPin attached to a button to a function
///

#pragma once

// Includes
#include "HJHAL/HAL.h"
#include "Button.h"


// Types
namespace AVX3
{
    struct ADCButtonMapping
    {
        ADCButtonMapping() = default;

        ADCButtonMapping( HamJet::Drivers::HWMap::ADCChannel channel,
                          Button::Function function,
                          HamJet::Types::HJTypes::Voltage pressedThreshold,
                          HamJet::Types::HJTypes::Voltage notPressedThreshold ) :
            Channel( channel ),
            Function( function ),
            PressedThreshold( pressedThreshold ),
            NotPressedThreshold( notPressedThreshold )
        {}

        HamJet::Drivers::HWMap::ADCChannel Channel = HamJet::Drivers::HWMap::ADCChannel( HamJet::Drivers::HWMap::ChannelNone );
        Button::Function Function = Button::Function::NoFunction;
        HamJet::Types::HJTypes::Voltage PressedThreshold = 0;
        HamJet::Types::HJTypes::Voltage NotPressedThreshold = 0;
    };

    struct GPIOButtonMapping
    {
        GPIOButtonMapping() = default;

        GPIOButtonMapping( HamJet::Drivers::HWMap::InputPin channel,
                           Button::Function function ) :
            Channel( channel ),
            Function( function )
        {}

        HamJet::Drivers::HWMap::InputPin Channel = HamJet::Drivers::HWMap::InputPin( HamJet::Drivers::HWMap::ChannelNone );
        Button::Function Function = Button::Function::NoFunction;
    };

}
// namespace AVX3
