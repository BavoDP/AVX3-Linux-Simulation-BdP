/// Manages the Gearbox State Indicators: Drive, Neutral and Backflush for the LCU.
///
/// Consists of three AdjustableIndicators for D, N, B.
///

#pragma once

// Includes
#include "GearboxLamp.h"


namespace AVX3
{
    // Types
    class LocalGearboxLamp : public GearboxLamp
    {
    public:
        /// Initialise the base GearboxLamp WITHOUT an Availability Indicator
        ///
        static void Init( AdjustableIndicator& driveIndicator,
                          AdjustableIndicator& neutralIndicator,
                          AdjustableIndicator& backflushIndicator );

        /// Tick at the `GearboxLamp::_TickPeriod`
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void Tick();

    private:
        // Private constructor as this is a static class
        LocalGearboxLamp() = delete;

    };

}
// namespace AVX3
