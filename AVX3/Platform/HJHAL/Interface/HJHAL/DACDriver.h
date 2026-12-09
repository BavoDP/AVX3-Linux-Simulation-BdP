/// Base class definition for DAC Driver.
///

#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/ErrorNo.h"

// Defines

// Types

/// Generic DAC driver interface.  The actual implementation is made
/// available elsewhere.
///
namespace HamJet {
namespace Drivers
{
    class DACDriver
    {
    public:
        /// Initialises all of the counters on this driver
        DACDriver() : _status(ErrorNotInitialised) { }

        /// Enable the selected DAC channel. Disabled channels are equivalent to
        /// 0 (i.e - steady inactive state).
        ///
        /// @param  channel     Channel to enable/disable.
        /// @param  enable      True to enable, false to disable
        ///
        virtual void Enable(uint16_t channel, bool enable) = 0;

        /// Set a singular channel of the DAC Device.
        ///
        /// @param  channel     DAC Channel number (0 = AOUT0, 7 = AOUT7, etc).
        /// @param  value       New value as 16-bit % of reference, relative to BaseFSD.
        ///                     The driver will normalise the value to its own FSD.
        ///
        virtual void Set(uint16_t channel, uint16_t value) = 0;

        /// Apply any changes that have been made. This guarantees that the state of the DACs
        /// are up to date, but not calling it does not guarantee that the state will not change.
        /// Some implementations will apply changes automatically when the Set function is called.
        ///
        virtual void Flush() = 0;

        /// Get the FSD value of the DAC implementation. Used for scaling DAC
        /// resolutions to the resolution used by the driver.
        ///
        /// @return             Full-Scale Deflection value of DAC
        ///
        virtual uint16_t FSD() = 0;

        static const uint16_t BaseFSD = 0xFFFF;

        /// The high level status of this driver.  Used to report
        /// initialisation and run-time errors.
        ///
        /// @return             Status of the driver
        ///
        virtual ErrorNo const Status() { return _status; }

    protected:
        ErrorNo _status;
    };
}
}
