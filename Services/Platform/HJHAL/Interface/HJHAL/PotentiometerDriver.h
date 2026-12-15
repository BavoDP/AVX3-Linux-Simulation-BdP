/// Base class definition for Potentiometer Driver.
///

#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/ErrorNo.h"


// Defines

// Types

/// Generic Potentiometer Driver interface.
/// The actual implementation is made available elsewhere.
///
namespace HamJet {
namespace Drivers
{
    class PotentiometerDriver
    {
    public:
        /// Initialises all of the counters and status of this driver
        PotentiometerDriver() : _status( ErrorNotInitialised )
        { }

        /// Enable the selected Potentiometer channel. Disabled channels are equivalent to
        /// 0 (i.e - steady inactive state).
        ///
        /// @param  channel     Channel to enable/disable.
        /// @param  enable      True to enable, false to disable
        ///
        /// @return True on success, False on failure
        ///
        virtual bool Enable( uint16_t channel, bool enable ) = 0;

        /// Set a singular channel of the Potentiometer Device.
        ///
        /// @param  channel     DRC Channel number (0 = ROUT0, 7 = ROUT7, etc).
        /// @param  value       New value as 16-bit % of full-scale.
        ///
        /// @return True on success, False on failure
        ///
        virtual bool Set( uint16_t channel, uint16_t value ) = 0;

        /// Set a singular channel of the Potentiometer Device.
        /// Non-volatile, and hence persists across power cycles.
        ///
        /// @param  channel     DRC Channel number (0 = ROUT0, 7 = ROUT7, etc).
        /// @param  value       New value as 16-bit % of full-scale.
        ///
        /// @return True on success, False on failure
        ///
        virtual bool Commit(uint16_t channel, uint16_t value) = 0;

        /// Apply any changes that have been made. This guarantees that the state of the Potentiometers
        /// are up to date, but not calling it does not guarantee that the state will not change.
        /// Some implementations will apply changes automatically when the Set function is called.
        ///
        virtual void Flush() = 0;

        /// Get the FSD value of the Potentiometer implementation. Used for scaling Potentiometer
        /// resolutions to the resolution used by the driver.
        ///
        /// @return             Full-Scale Deflection value of Potentiometer
        ///
        virtual uint16_t FSD() const = 0;

        /// Base FSD of all Potentiometer Drivers. All readings are normalised to this.
        static const uint16_t BaseFSD = 0xFFFF;

        /// Get the channel capacity of the Potentiometer implementation.
        ///
        /// @return             Channel capacity of Potentiometer
        ///
        virtual uint32_t ChannelCapacity() const = 0;

        /// The high level status of this driver. Used to report initialisation and run-time errors.
        ///
        virtual ErrorNo Status() const { return _status; }

    protected:
        ErrorNo _status;

        uint16_t DenormaliseFromBaseFSD( uint16_t value )
        {
            return ( ( value * FSD() ) / BaseFSD );
        }
    };
}
}
// namespace HamJet::Drivers


// Global data

// Macros

// Functions
