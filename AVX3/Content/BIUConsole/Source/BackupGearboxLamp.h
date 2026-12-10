/// Manages the Gearbox State Indicators: Drive, Neutral and Backflush for the BIU.
///
/// Consists of three AdjustableIndicators for D, N, B; PLUS an "Availability" AdjustableIndicator.
///

#pragma once

// Includes
#include "GearboxLamp.h"

#include "AVX3Protocol/Protocol.h"
#include "ISO11783Protocol/ProtocolDefinitions.h"


namespace AVX3
{
    // Types

    class BackupGearboxLamp : public GearboxLamp
    {
    public:
        /// Use the base GearboxLamp::Init().
        /// There is nothing special required for the BackupGearboxLamp.

        /// Update the current Indication values
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNGearboxIndication)
        ///
        static void Handle( const HamJet::Protocols::AVX3Protocol::GearboxIndication& message,
                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Tick at the `GearboxLamp::_TickPeriod`
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void Tick();

    private:
        // Private constructor as this is a static class
        BackupGearboxLamp() = delete;

        // The period in ms after which all lamps will be turned off after receiving no messages
        // Must be a multiple of _TickPeriod
        static constexpr uint32_t _CoolDownPeriod = 20 * _TickPeriod;
        // The current cool down state, when this hits zero all lamps will turn off
        static uint8_t _coolDownTicks;

    };

}
