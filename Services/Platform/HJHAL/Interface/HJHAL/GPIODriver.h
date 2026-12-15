/// Base class definition for GPIO Driver.
///
///

#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/ErrorNo.h"


// Defines

// Types

namespace HamJet {
namespace Drivers
{
    /// Generic GPIO driver interface. The actual implementation is made
    /// available elsewhere.
    ///
    class GPIODriver
    {
    public:

        enum Config : uint16_t
        {
            TypeInput       = 0x0000,
            TypeOutput      = 0x0001,
            TypeAlternate   = 0x0002,
            TypeAnalog      = 0x0003,
            TypeOther       = 0x0004,
            Type            = 0x0007,

            ModePushPull    = 0x0000,
            ModeOpenDrain   = 0x0008,
            Mode            = 0x0008,

            InitialLow      = 0x0000,
            InitialHigh     = 0x0010,
            Initial         = 0x0010,

            PullNone        = 0x0000,
            PullUp          = 0x0020,
            PullDown        = 0x0040,
            Pull            = 0x0060,

            Alternate0      = 0x0000,
            Alternate1      = 0x0100,
            Alternate2      = 0x0200,
            Alternate3      = 0x0300,
            Alternate4      = 0x0400,
            Alternate5      = 0x0500,
            Alternate6      = 0x0600,
            Alternate7      = 0x0700,
            Alternate8      = 0x0800,
            Alternate9      = 0x0900,
            Alternate10     = 0x0A00,
            Alternate11     = 0x0B00,
            Alternate12     = 0x0C00,
            Alternate13     = 0x0D00,
            Alternate14     = 0x0E00,
            Alternate15     = 0x0F00,
            Alternate       = 0x0F00,

            SpeedLow        = 0x0000,
            SpeedMedium     = 0x1000,
            SpeedFast       = 0x2000,
            SpeedHigh       = 0x3000,
            Speed           = 0x3000,

            DefaultConfig = TypeInput + PullNone,
        };

        /// Initialises all of the counters on this driver
        GPIODriver() : _status( ErrorNo::ErrorOK ) { }

        /// Reinitialise the driver
        ///
        virtual bool Reinitialise() = 0;

        /// Take a single reading from a single pin with the Digital Input Device.
        ///
        /// @param  pin     IO Pin number (0 = PIN0, 7 = PIN7, etc)
        /// @param  reading On success, holds value read from IO Pin
        ///
        /// @return         'true' on success, 'false' on error
        ///
        virtual bool Read( uint32_t pin, bool& reading ) = 0;

        /// Set the output state of a single pin with the Digital Output Device.
        ///
        /// @param  pin     IO Pin number (0 = PIN0, 7 = PIN7, etc)
        /// @param  active  Raw state to set on pin
        ///
        /// @return         'true' on success, 'false' on error
        ///
        virtual bool Write( uint32_t pin, bool active ) = 0;

        /// Set the output state of a set of pins with the Digital Output Device.
        /// Depending on the actual driver implementation, this implementation may
        /// or may not be optimised to be faster than sequential calls to Write.
        ///
        /// @param  ppins    IO Pin number (0 = PIN0, 7 = PIN7, etc)
        /// @param  pstates  Raw state to set on pin
        /// @param  count    The number of pins to set
        ///
        /// @return         'true' on success on writing ALL pins, 'false' on error
        ///                 All pins that were possible to write to will still be written on failure.
        ///                 IE implementations should NOT short-circuit to return early when a single pin
        ///                 cannot be written.
        ///
        virtual bool WriteMultiple( const uint32_t* ppins, const bool *pstates, uint32_t count ) = 0;

        /// Toggle the output state of a single pin with the Digital Output Device.
        ///
        /// @param  pin     IO Pin number (0 = PIN0, 7 = PIN7, etc)
        ///
        /// @return         'true' on success, 'false' on error
        ///
        virtual bool Toggle( uint32_t pin ) = 0;

        /// Return the maximum number (capacity) of Ports for this Device.
        /// This is effectively the maximum number of instances of this Driver.
        ///
        /// @return         Maximum number (capacity) of Ports
        ///
        virtual uint32_t PortCapacity() const = 0;

        /// Return the maximum number (capacity) of Pins per Port for this Device.
        ///
        /// @return         Maximum number (capacity) of Pins per Port
        ///
        virtual uint32_t PinCapacity() const = 0;

        /// The high level status of this driver. Used to report initialization and run-time
        /// errors.
        ///
        virtual ErrorNo Status() const { return _status; }

    protected:

        ErrorNo _status;

    };

}
}