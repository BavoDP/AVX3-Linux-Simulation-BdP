/// Manages the Jet Location lamps.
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
    class JetLocationLamp
    {
    public:
        /// Initialise the JetLocationLamp with hardware output pins for the Indicators that it will use
        ///
        static void Init( HamJet::Drivers::HWMap::OutputPin blueOuter,
                          HamJet::Drivers::HWMap::OutputPin whiteOuter,
                          HamJet::Drivers::HWMap::OutputPin blueInner,
                          HamJet::Drivers::HWMap::OutputPin whiteInner );

        /// Handler to update the Indicator state according to the current Location
        /// NOTE - JetLocationLamp does not flash!
        ///
        /// @attribute Handler(CommandTick, 1000)
        ///
        static void Tick();

    private:
        // delete constructor & destructor as this is a static class
        JetLocationLamp() = delete;
        ~JetLocationLamp() = delete;

        static void UpdateLampBasedOnLocation( HamJet::Types::HJTypes::PropulsionLineLocation location );

        static GPIOIndicator _blueOuterIndicator;
        static GPIOIndicator _whiteOuterIndicator;
        static GPIOIndicator _blueInnerIndicator;
        static GPIOIndicator _whiteInnerIndicator;
    };

}
