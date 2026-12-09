/// STM32F4xx implementation of PWM Driver.
///
///

#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/PWMDriver.h"
#include "HJHAL/Extensions/STM32F4xxTimerDriver.h"


// Defines

// Types

namespace HamJet {
namespace Drivers
{
    /// Interface to the PWM implementation.
    ///
    class STM32F4xxPWMDriver : public PWMDriver, public STM32F4xxTimerDriver
    {
    public:
        /// STM32F4xxPWMDriver Constructor
        ///
        STM32F4xxPWMDriver( enum Port port, uint_fast8_t channelMask, uint_fast8_t invertedMask );
        bool Enable( uint16_t channel, bool enable ) override;
        bool SetFrequency( uint32_t hertz ) override;
        /// Limitation on current implementation:
        /// PENDING: AX: The output duty cycle is significantly higher than expected at higher frequency.
        ///              For example, at 5kHz, output measured 32% when this is set to 20%.
        bool SetDutyCycle( uint16_t channel, uint16_t dutyCycle ) override;
        /// NOT USED in this Driver - Does nothing.
        bool Flush() override { return true; }

        /// This is a 16-bit PWM
        uint16_t FSD() const override { return 0xFFFF; }
        /// Each driver defines the maximum value
        uint32_t MaxFrequency() const override { return MaxFrequencyLimit; }
        /// We want to guarantee a 1 in 1000 (0.1%) resolution, so this means the lowest the Count
        /// Register can be is 1000, so the fastest we can run this at is TIMx MAX / 1000.
        /// According to the STM32Fxx Reference Manual, the slowest maximum TIMx Clock is 84 MHz.
        /// This is a TIMx running off PCLK1 (which has a maximum of 42 MHz) which is then
        /// multiplied by 2 (assuming APBx presc != 1).
        /// So 84 MHz / 1000 = 84 KHz.
        /// Yes, we could run faster than this on a TIMx connected to PCLK2 (which has a maximum
        /// of 84 MHz), but this guarantees our desired resolution for ALL TIMx's.
        static const uint32_t MaxFrequencyLimit = 84000;


        /// The maximum number of intervals is one less than the buffer depth
        /// (due to the fencepost thing). E.g. A buffer depth of 25 gives
        /// maximum intervals of 24.
        static const uint_fast8_t BufferDepth = 25;

        /// By forcing the max count to be BufferDepth/2, we don't have to stop the
        /// DMA while we do this (the tail won't get over-written while we're using it)
        static const uint_fast8_t MaxRead = ( BufferDepth / 2 );

    private:
        /// @ See STM32F4xxTimerDriver::ConfigureTimer
        bool ConfigureTimer( enum Port port, uint32_t timClk, uint_fast8_t channelMask, uint_fast8_t invertedMask ) override;

        uint32_t _actualBaseFreq;

        const uint8_t _ChannelMask;
        uint16_t _dutyCycles[NumChannelsPerTimer];
    };

}
}
