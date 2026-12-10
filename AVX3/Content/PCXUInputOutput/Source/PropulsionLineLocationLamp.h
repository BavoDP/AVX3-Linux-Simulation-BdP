/// Manages the Propulsion Line Location Lamp.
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
    class PropulsionLineLocationLamp
    {
    public:
        /// Initialise the PropulsionLineLocationLamp with hardware output pins for the Indicators that it will use
        ///
        static void Init( HamJet::Drivers::HWMap::OutputPin redOuter,
                          HamJet::Drivers::HWMap::OutputPin greenOuter,
                          HamJet::Drivers::HWMap::OutputPin redInner,
                          HamJet::Drivers::HWMap::OutputPin greenInner );

        /// @attribute Handler(NewNodeRecordLoaded, Function)
        ///
        static void HandleNewNodeRecordLoaded();

    private:
        // Private & deleted constructor & destructor as this is a static class
        PropulsionLineLocationLamp() = delete;
        ~PropulsionLineLocationLamp() = delete;

        static GPIOIndicator _redOuter;
        static GPIOIndicator _greenOuter;
        static GPIOIndicator _redInner;
        static GPIOIndicator _greenInner;

        static FlashableIndicator _redOuterIndicator;
        static FlashableIndicator _greenOuterIndicator;
        static FlashableIndicator _redInnerIndicator;
        static FlashableIndicator _greenInnerIndicator;
    };

}
