/// Base class definition for PWM Driver.
///

// Includes
#include <stdint.h>

#include "HamRTime/ErrorNo.h"

#pragma once

// Defines

// Types

/// Generic PWM driver interface.  The actual implementation is made
/// available elsewhere.
///
namespace HamJet {
namespace Drivers
{
    class PWMDriver
    {
    public:
        // Each driver defines the maximum value
        virtual uint32_t MaxFrequency() const = 0;
        // 1 Hz Min Frequency Limit for ALL PWM Drivers
        uint32_t MinFrequency() const { return MinFrequencyLimit; }
        static const uint32_t MinFrequencyLimit = 1;

        ///
        /// Initialises all of the counters on this driver
        PWMDriver() : _status( ErrorNo::ErrorNotInitialised )
        { }

        /// Enable the selected PWM channel. Disabled channels are equivalent to
        /// 0% (i.e - steady inactive state).
        ///
        /// @param  channel     Channel to enable/disable.
        /// @param  enable      True to enable, false to disable
        ///
        /// @return         'true' on success, 'false' on error
        ///
        virtual bool Enable( uint16_t channel, bool enable ) = 0;

        /// Set the frequency for a selected PWM channel. Note that depending on the
        /// implementation, this may affect other channels.
        ///
        /// @param  hertz       New frequency in Hz
        ///
        /// @return         'true' on success, 'false' on error
        ///
        virtual bool SetFrequency( uint32_t hertz ) = 0;

        /// Read the frequency for a selected PWM channel.
        /// Return true on success and false on error.
        ///
        virtual bool Frequency( uint16_t channel, uint32_t& frequency )
        {
            // To be implemented for STM32s.
            // Lessons learnt: PWM Input Mode cannot use TI3 or TI4 as sync trigger.
            return false;
        }

        /// Set the duty cycle for a selected PWM channel.
        ///
        /// @param  channel     Channel to set. Mapping of this number to a physical pin is
        ///                     implementation-dependent.
        /// @param  dutyCycle   New duty cycle as 16-bit normalised to PWMDriver::BaseFSD
        ///
        /// @return         'true' on success, 'false' on error
        ///
        virtual bool SetDutyCycle( uint16_t channel, uint16_t dutyCycle ) = 0;

        /// Read the duty cycle for a selected PWM channel.
        /// Return true on success and false on error.
        ///
        virtual bool DutyCycle( uint16_t channel, uint16_t& dutyCycle )
        {
            // To be implemented for STM32s.
            // Lessons learnt: PWM Input Mode cannot use TI3 or TI4 as sync trigger.
            return false;
        }

        /// Apply any changes that have been made. This guarantees that the state of the PWMs
        /// are up to date, but not calling it does not guarantee that the state will not change.
        /// Some implementations will apply changes automatically when the Set* functions are called.
        ///
        /// @return         'true' on success, 'false' on error
        ///
        virtual bool Flush() = 0;

        /// Get the FSD value of this specific type of PWM. Used for scaling normalised
        /// PWM Driver duty cycle to the 'raw' value for the specific device.
        /// E.g A 12-bit PWM has FSD of 0x0FFF.
        ///
        /// @return             Full-Scale Deflection value of specific PWM
        ///
        virtual uint16_t FSD() const = 0;

        /// Base FSD of all PWM Drivers. All settings are normalised to this.
        static const uint16_t BaseFSD = 0xFFFF;

        virtual ErrorNo Status() const { return _status; }

    protected:
        ErrorNo _status;
    };

}
}
