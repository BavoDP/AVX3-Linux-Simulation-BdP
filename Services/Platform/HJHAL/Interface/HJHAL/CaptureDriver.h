/// Base class definition for Input Capture Driver.
/// A capture unit measures the time between two edges on an input.
/// Imported from bA2
///
/// Base class definition for Capture driver
///

#pragma once

#include "HamRTime/ErrorNo.h"

// Includes
#include <stdint.h>

// Defines

// Types

/// Generic Input Capture driver interface.  The actual implementation is made
/// available elsewhere.
///
namespace HamJet {
namespace Drivers
{
    class CaptureDriver
    {
    public:

        /// Initialise error status
        CaptureDriver() : _status( ErrorNo::ErrorNotInitialised )
        { }

        /// Read the most recent 'count' intervals for the specified channel of
        /// the Capture Device. The latest interval will be stored at presults[0].
        /// Intervals have units of 10 us (1/Frequency)
        ///
        /// @param  channel     Channel number. Mapping of this number to
        ///                     a physical timer input is implementation-dependent.
        /// @param  presults    Pointer to storage for results. Must have at least 'count' elements.
        /// @param  count       Number of readings to take.
        ///
        /// @return             Number of readings actually returned in presults[]
        ///
        virtual uint_fast8_t Read(uint16_t channel, uint16_t* presults, uint_fast8_t count) const = 0;

        /// Total number of pulses received. Will wrap to 0 on an overflow.
        ///
        /// @return   Number of pulses received.
        ///
        virtual uint32_t Received(uint16_t channel) const = 0;

        /// Capture Drivers always run at 100kHz (10 microseconds per count)
        static const uint32_t Frequency = 100000;

        virtual ErrorNo Status() const { return _status; }

    protected:
        ErrorNo _status;
    };
}
}
