/// Manages the External Interface lamp for the VDRIUExternalInterface Node.
///
/// A lamp is defined as one or more indicators which may encode more state information
/// than a simple on/off by using several indicator configurations and/or time dependent
/// flashing behaviour.
///

#pragma once

// Includes
#include "GPIOIndicator.h"


namespace AVX3
{
    // Types
    class ExternalInterfaceLamp
    {
    public:
        /// Initialise the ExternalInterfaceLamp with hardware output pins for the Indicators that it will use
        ///
        static void Init( HamJet::Drivers::HWMap::OutputPin green, HamJet::Drivers::HWMap::OutputPin red );

        /// Handler to update the state
        ///
        /// @attribute Handler(CommandTick, 200)
        ///
        static void Update();

    private:
        // Private & deleted constructor & destructor as this is a static class
        ExternalInterfaceLamp() = delete;
        ~ExternalInterfaceLamp() = delete;

        static GPIOIndicator _greenIndicator;
        static GPIOIndicator _redIndicator;
        static FlashableIndicator _flashableGreenIndicator;
        static FlashableIndicator _flashableRedIndicator;
    };

}
