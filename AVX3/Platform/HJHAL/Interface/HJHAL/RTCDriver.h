/// Base class definition for Real Time Clock Drivers.
///

#pragma once

// Includes
#include <stdint.h>

#include "HJTypes/Types.h"
#include "HamRTime/ErrorNo.h"


// Types
namespace HamJet {
namespace Drivers
{
    /// Generic base RTC Driver interface.
    /// The actual implementation is made available elsewhere.
    ///
    class RTCDriver
    {
    public:

        /// Constructor
        RTCDriver() : _status(ErrorNotInitialised) {}

        /// Get the current time as a Unix Time and additional hundredths of a second.
        ///
        /// @returns    true if the time reading is valid, false if the device is not initialised
        ///             or the time is for some other reason invalid
        ///
        virtual bool Time( HamJet::Types::HJTypes::UnixTime &time, HamJet::Types::HJTypes::CentiSeconds& centiSeconds ) const = 0;

        /// Set the current time
        ///
        /// @returns    true if the time was set successfully, false otherwise
        ///
        virtual bool SetTime( HamJet::Types::HJTypes::UnixTime time, HamJet::Types::HJTypes::CentiSeconds centiSeconds ) = 0;

        /// The high level status of this driver. Used to report initialisation
        /// and run-time errors.
        ///
        virtual ErrorNo Status() const { return _status; }

    protected:
        ErrorNo _status;


    };
}
}
