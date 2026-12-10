/// Manages the Gearbox State Indicators: Drive, Neutral and Backflush.
///
/// Consists of three AdjustableIndicators for D, N, B; and an optional "Availability" AdjustableIndicator.
///
/// NOTE that this class provides a base - it is expected to be used by a derived class to actually control the Gearbox Lamps
/// for the particular Unit it is in.
///

#pragma once

// Includes
#include "HJTypes/Types.h"

#include "Indicator.h"


namespace AVX3
{
    // Types
    class GearboxLamp
    {
    public:
        /// Initialise the GearboxLamp with the Indicators that it will use
        ///
        static void Init( AdjustableIndicator& driveIndicator,
                          AdjustableIndicator& neutralIndicator,
                          AdjustableIndicator& backflushIndicator,
                          AdjustableIndicator* pavailabilityIndicator );

        /// Update the current Indication values
        ///
        static void UpdateIndication( HamJet::Types::HJTypes::GearboxState gearboxState,
                                      HamJet::Types::HJTypes::GearboxState gearboxDemand );

    private:
        // Private constructor as this is a static class
        GearboxLamp() = delete;

        /// Handle Active and Inactive Indicator states
        static void TickBinary();

        /// Handle Flashing Indicator state
        /// Will return true if something is flashing
        static bool TickFlashing();

    protected:
        // This is expected to be Ticked by an implementing class - and it MUST be at the `_TickPeriod`
        static void Tick();

        // Keep this aligned with the Tick period on the Handler
        static constexpr uint32_t _TickPeriod = 100;

        // The length of time for each flash, and the space between, in ms. Must be a multiple of _TickPeriod.
        static constexpr uint32_t _FlashPeriod = 100;

        static uint8_t _flashTicks;

        static Indicator* _pdrive;
        static Indicator* _pneutral;
        static Indicator* _pbackflush;
        static Indicator* _pbutton;

        enum class LampState
        {
            Inactive,
            Active,
            Flashing
        };

        static LampState _driveState;
        static LampState _neutralState;
        static LampState _backflushState;
        static LampState _buttonState;

    };

}
