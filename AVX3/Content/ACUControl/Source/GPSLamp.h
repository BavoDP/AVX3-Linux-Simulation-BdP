/// Manages the GPS lamp for the ACUControl Node.
///
/// A lamp is defined as one or more indicators which may encode more state information
/// than a simple on/off by using several indicator configurations and/or time dependent
/// flashing behaviour.
///

#pragma once

// Includes
#include "HJTypes/Types.h"
#include "GPIOIndicator.h"


namespace AVX3
{
    // Types
    class GPSLamp
    {
    public:
        /// Initialise the GPSLamp with hardware output pins for the Indicators that it will use
        ///
        static void Init( HamJet::Drivers::HWMap::OutputPin green, HamJet::Drivers::HWMap::OutputPin red );

        /// Update the GPS lamp state based on the Position Fix Status.
        ///
        static void UpdateGPSLampState( HamJet::Types::HJTypes::PositionFixStatus positionFixStatus );

    private:
        // Private & deleted constructor & destructor as this is a static class
        GPSLamp() = delete;
        ~GPSLamp() = delete;

        static GPIOIndicator _greenIndicator;
        static GPIOIndicator _redIndicator;
        static FlashableIndicator _flashableGreenIndicator;
        static FlashableIndicator _flashableRedIndicator;
    };

}
// namespace AVX3
