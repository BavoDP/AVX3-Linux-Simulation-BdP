/// STM32F3xx implementation of PWM Driver.

#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/PWMDriver.h"


// Defines

// Types

namespace HamJet {
namespace Drivers
{
    /// Interface to the PWM implementation.
    ///
    class STM32F3xxPWMDriver : public PWMDriver
    {
    public:
        enum class Port : uint32_t
        {
            TIM1 = 0x40012c00,
            TIM2 = 0x40000000,
            TIM3 = 0x40000400,
            TIM4 = 0x40000800,

            // SSR: The following timers should work on the STMF303VE, but have not been tested:
            // TIM6 = 0x40001000,
            // TIM7 = 0x40001400 ,
            // TIM8 = 0x40013400,
            // TIM15 = 0x40014000,
            // TIM16 = 0x40014400,
            // TIM17 = 0x40014800,
            // TIM20 = 0x40015000
        };

        /// STM32F3xxPWMDriver Constructor
        ///
        STM32F3xxPWMDriver(enum Port port, uint_fast8_t channelMask, uint_fast8_t invertedMask);
        bool Enable(uint16_t channel, bool enable) override;
        bool SetFrequency(uint32_t hertz) override;
        bool SetDutyCycle(uint16_t channel, uint16_t dutyCycle) override;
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

    protected:
        struct TIMRegisters& _timBase;

    private:
        static const uint32_t _TotalNumOfPorts = 12;
        static const uint32_t _NumChannelsPerTimer = 4;

        void ConfigureTimer(enum Port port, uint_fast8_t channelMask, uint_fast8_t invertedMask);

        uint32_t _pclk;
        uint32_t _actualBaseFreq;

        const uint8_t _ChannelMask;
        uint16_t _dutyCycles[_NumChannelsPerTimer];
    };

}
}