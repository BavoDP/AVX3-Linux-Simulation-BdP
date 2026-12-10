/// STM32F3xx implementation of RTC Driver.
///

#pragma once

// Includes
#include "HJHAL/RTCDriver.h"

#include <stdint.h>

// Defines

// Types
namespace HamJet {
namespace Drivers
{
    class STM32F3xxRTCDriver : public RTCDriver
    {
    public:
        STM32F3xxRTCDriver(uint32_t hseFrequency);

        ///
        /// @see    RTCDriver::Time()
        ///
        bool Time( HamJet::Types::HJTypes::UnixTime &time, HamJet::Types::HJTypes::CentiSeconds& centiSeconds ) const override;

        ///
        /// @see    RTCDriver::SetTime()
        ///
        bool SetTime( HamJet::Types::HJTypes::UnixTime time,  HamJet::Types::HJTypes::CentiSeconds centiSeconds ) override;

    private:
        bool EnterInit() const;

        // The prescalers must be chosen such f(CK_SPRE) = 1 Hz, where:
        //     f(CK_SPRE) = f(RTCCLK) / ((PREDIV_S+1)*(PREDIV_A+1))
        // The resolution of the sub-second clock depends on PREDIV_S and is:
        //     1 / (PREDIV_S+1)
        // The manual recommends setting PREDIV_A as high as possible to minimise consumption,
        // but it cannot be higher than 127, so we set PREDIV_A+1 = 125
        //
        // For STM32 F3 when using HSE as the RTC_CK source it is always prescaled by 32,
        // so PREDIV_S depents on the HSE frequency. For all of our nodes so far,
        // f(HSE) = 24 MHz so f(RTCCLK) = 750 KHz, so PREDIV_S+1 = 6000
        //
        // which gives:
        //    f(CK_SPRE) = 750 KHz / ((5999+1)*(124+1)) = 1 Hz
        //
        static const uint32_t _RTCCLKPrescale = 32;
        static const uint32_t _PredivAsync = 124u;
        uint32_t _predivSync;
    };
}
}

