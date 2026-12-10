/// Manages the Lamps for indicating DPI status and functionality.
///
/// A 'Lamp' is defined as one or more indicators which may encode more state information
/// than a simple on/off by using several indicator configurations and/or time dependent
/// flashing behaviour.
///

#pragma once

// Includes
#include "GPIOIndicator.h"

#include "AVX3Protocol/Protocol.h"
#include "NMEA2000Protocol/Protocol.h"
#include "HamRTime/Timing/ExpiryTimer.h"


namespace AVX3
{
    // Types
    class DPILamp
    {
    public:
        /// Initialise with hardware output pins for the Indicators that will be used
        ///
        static void Init( HamJet::Drivers::HWMap::OutputPin redControl,
                          HamJet::Drivers::HWMap::OutputPin greenControl,
                          HamJet::Drivers::HWMap::OutputPin redDPI,
                          HamJet::Drivers::HWMap::OutputPin greenDPI );

        /// Handler to update the Indicator state according to the current status
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void Update();

        /// Handle Lamp Test Command messages to this specific Node.
        /// Used to indicate a specific DPIU during Binding.
        ///
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNLampTest)
        ///
        static bool HandleLampTestCommand( const HamJet::Protocols::AVX3Protocol::LampTestParameterPairs& fields,
                                           HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

    private:
        // Private & deleted constructor & destructor as this is a static class
        DPILamp() = delete;
        ~DPILamp() = delete;

        static GPIOIndicator _redControl;
        static GPIOIndicator _greenControl;
        static GPIOIndicator _redDPI;
        static GPIOIndicator _greenDPI;

        static FlashableIndicator _redControlIndicator;
        static FlashableIndicator _greenControlIndicator;
        static FlashableIndicator _redDPIIndicator;
        static FlashableIndicator _greenDPIIndicator;

        static HamJet::RTE::Timing::ExpiryTimer _indicationTimer;
    };

}
// namespace AVX3
