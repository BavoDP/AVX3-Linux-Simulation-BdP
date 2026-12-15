/// Linux implementation of RTC Driver.
///

#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/RTCDriver.h"

// Defines

// Types

namespace HamJet {
namespace Drivers
{
    class LinuxRTCDriver : public RTCDriver
    {
    public:
        LinuxRTCDriver();

        ///
        /// @see    RTCDriver::Time()
        ///
        bool Time(HamJet::Types::HJTypes::UnixTime &time, HamJet::Types::HJTypes::CentiSeconds& centiSeconds) const override;

        ///
        /// @see    RTCDriver::SetTime()
        ///
        bool SetTime(HamJet::Types::HJTypes::UnixTime time, HamJet::Types::HJTypes::CentiSeconds centiSeconds) override;

        ///
        /// @see    RTCDriver::Status()
        ///
        ErrorNo Status() const override { return TimeIsSet() ? ErrorOK : ErrorNotInitialised; }

    private:
        static constexpr uint32_t _CentiSecondsPerMicroSecond = 10000;

        bool TimeIsSet() const;

    };
}
}

// Global data

// Macros

// Functions
