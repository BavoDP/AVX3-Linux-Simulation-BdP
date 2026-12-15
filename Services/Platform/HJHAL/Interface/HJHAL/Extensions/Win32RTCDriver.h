/// Win32 implementation of RTC Driver.
///

#pragma once

// Includes
#include <stdint.h>
#include <windows.h>
#include <sysinfoapi.h>

#include "HJHAL/RTCDriver.h"

// Defines

// Types

namespace HamJet {
namespace Drivers
{
    class Win32RTCDriver : public RTCDriver
    {
    public:
        Win32RTCDriver();

        ///
        /// @see    RTCDriver::Time()
        ///
        bool Time( HamJet::Types::HJTypes::UnixTime &time, HamJet::Types::HJTypes::CentiSeconds& centiSeconds ) const override;

        ///
        /// @see    RTCDriver::SetTime()
        ///
        bool SetTime( HamJet::Types::HJTypes::UnixTime time, HamJet::Types::HJTypes::CentiSeconds centiSeconds ) override;

        void ResetToSystemTime() { _offsetFileTimeInteger = 0; };


    private:
        void Time( HamJet::Types::HJTypes::UnixTime &time,
                   HamJet::Types::HJTypes::CentiSeconds& centiSeconds,
                   const LONGLONG& offsetFileTimeInteger ) const;

        // FileTime is in 100-nanosecond ticks
        const static ULONGLONG _TicksPerSecond = 10000000;
        const static ULONGLONG _TicksPerCentiSecond = _TicksPerSecond / 100;

        LONGLONG _offsetFileTimeInteger;
        ULONGLONG _unixEpochFileTimeInteger;
    };
}
}

// Global data

// Macros

// Functions
