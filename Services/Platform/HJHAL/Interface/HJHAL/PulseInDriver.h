/// Base class definition for Pulse In Driver.
///

// Includes
#include <stdint.h>

#include "HamRTime/ErrorNo.h"

#pragma once

// Defines

// Types

/// Generic Pulse In driver interface. The actual implementation is made
/// available elsewhere.
///
namespace HamJet {
namespace Drivers
{
    class PulseInDriver
    {
    public:
        /// Constructor
        ///
        PulseInDriver() : _status( ErrorNo::ErrorNotInitialised )
        { }

        /// Get pulse in signal frequency
        /// Return true if read is OK.
        ///
        virtual bool Frequency( uint32_t channel, uint32_t& frequency ) = 0;

        /// Get pulse in signal duty cycle.
        /// Return true if read is OK.
        /// Duty Cycle is scaled to 0x0000 - 0xFFFF from 0% - 100%.
        ///
        virtual bool DutyCycle( uint32_t channel, uint16_t& dutyCycle ) = 0;

        /// Get the FSD value of this specific type of Pulse In. Used for scaling normalised
        /// Pulse In Driver duty cycle to the 'raw' value for the specific device.
        /// E.g A 12-bit Pulse In has FSD of 0x0FFF.
        ///
        /// @return             Full-Scale Deflection value of specific Pulse In
        ///
        virtual uint16_t FSD() const = 0;

        /// Base FSD of all Pulse In Drivers. All settings are normalised to this.
        static const uint16_t BaseFSD = 0xFFFF;

        virtual ErrorNo Status() const { return _status; }

    protected:
        /// Pulse In Drivers always run at 1MHz (1 microseconds per count)
        static constexpr uint32_t _TimerFrequency = 1000000;

        /// Signal read is considered as failure once the last valid pulse timed out.
        /// This also limits the minimum frequency we can capture: 1000 / 200 = 5 Hz.
        static constexpr uint32_t _SignalTimeoutInMs = 200;

        ErrorNo _status;

    };

}
}
