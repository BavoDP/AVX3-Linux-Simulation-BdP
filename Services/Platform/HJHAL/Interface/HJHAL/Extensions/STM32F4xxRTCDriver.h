/// STM32F4xx implementation of RTC Driver.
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
    class STM32F4xxRTCDriver : public RTCDriver
    {
    public:
        STM32F4xxRTCDriver(uint32_t hseFrequency);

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

        // The frequency that HSE must be prescaled to before reaching the RTC (1 MHz)
        // As specified in the STM32 F4 manual
        static const uint32_t _HSERTCFrequency = 1000000;

        // The prescalers must be chosen such f(CK_SPRE) = 1 Hz, where:
        //     f(CK_SPRE) = f(RTCCLK) / ((PREDIV_S+1)*(PREDIV_A+1))
        // The resolution of the sub-second clock depends on PREDIV_S and is:
        //     1 / (PREDIV_S+1)
        // The manual recommends setting PREDIV_A as high as possible to minimise consumption,
        // but it cannot be higher than 127, so we set PREDIV_A+1 = 125, PREDIV_S+1 = 8000,
        // which gives:
        //    f(CK_SPRE) = 1 MHz / ((124+1)*(7999+1)) = 1 Hz
        //
        // This means that only HSE frequencies that are a multiple of 4000 Hz are currently
        // support by this driver.
        //
        static const uint32_t _PredivAsync = 124u;
        static const uint32_t _PredivSync = 7999u;
    };
}
}

