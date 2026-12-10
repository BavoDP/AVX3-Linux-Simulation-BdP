/// STM32F4xx Timer Driver.
///

// Includes
#include <stdint.h>

#include "HamRTime/ErrorNo.h"

#pragma once

// Defines

// Types

namespace HamJet {
namespace Drivers
{
    class STM32F4xxTimerDriver
    {
    public:

        static constexpr uint_fast8_t PortCount = 12;
        enum class Port : uint32_t
        {
            TIM1 = 0x40010000,
            TIM2 = 0x40000000,
            TIM3 = 0x40000400,
            TIM4 = 0x40000800,
            TIM5 = 0x40000C00,
            TIM8 = 0x40010400,
            TIM9 = 0x40014000,
            TIM10 = 0x40014400,
            TIM11 = 0x40014800,
            TIM12 = 0x40001800,
            TIM13 = 0x40001C00,
            TIM14 = 0x40002000
        };

        /// STM32F4xx uses TIM1-5,8 to provide a total of 24 Input Capture channels
        /// [ TIM9-14 can also do Input Capture (without DMA), but this driver
        ///   is not currently set up to use them. ]
        ///
        /// The Capture channels consume a DMA resource each, which means this
        /// DMA is then not available for other peripherals.
        /// The STM32 DMA mapping is (DMAx:stream:channel):
        ///     TIM1_CH1 - DMA2:1:6   (Blocks DMA for DCMI, ADC3, USART6)
        ///              - DMA2:3:6   (Blocks DMA for ADC2, SPI1,4,5, SDIO, TIM8:2)
        ///              - DMA2:6:0   (Shares DMA with TIM1:2,3. Blocks DMA for CRYP, SDIO, USART6, TIM1:3)
        ///     TIM1_CH2 - DMA2:2:6   (Blocks DMA for TIME8:1,2,3, ADC2, SPI1, USART1, USART6)
        ///              - DMA2:6:0   (Shares DMA with TIM1:1,3. Blocks DMA for CRYP, SDIO, USART6, TIM1:3)
        ///     TIM1_CH3 - DMA2:6:6   (Blocks DMA for TIM1:1,2,3, CRYP, SDIO, USART6)
        ///              - DMA2:6:0   (Shares DMA with TIM1:1,2. Blocks DMA for CRYP, SDIO, USART, TIM1:3)
        ///     TIM1_CH4 - DMA2:4:6   (Shares DMA with TIM1. Blocks DMA for ADC1, TIM8:3)
        ///
        ///     TIM2_CH1 - DMA1:5:3   (Blocks DMA for SPI3, I2C1, USART2, TIM3:2, DAC1)
        ///     TIM2_CH2 - DMA1:6:3   (Shares DMA with TIM2:4. Blocks DMA for I2C1, TIM4, USART2, TIM5, DAC2)
        ///     TIM2_CH3 - DMA1:1:3   (Shares DMA with TIM2. Blocks DMA for USART3, TIM5:4, TIM5, TIM6)
        ///     TIM2_CH4 - DMA1:6:3   (Shares DMA with TIM2:2. Blocks DMA for I2C1, TIM4, USART2, TIM5, DAC2)
        ///              - DMA1:7:3   (Shares DMA with TIM2. Blocks DMA for SPI3, I2C1, TIM4:3, UART5, TIM3:3, I2C2)
        ///
        ///     TIM3_CH1 - DMA1:4:5   (Shares DMA with TIM3. Blocks DMA for TPI2, TIM7, I2C3, UART4, TIM5:2, USART3)
        ///     TIM3_CH2 - DMA1:5:5   (Blocks DMA for SPI3, I2C1, TIM2:1, USART2, DAC1)
        ///     TIM3_CH3 - DMA1:7:5   (Blocks DMA for SPI3, I2C1, TIM4:3, TIM2, TIM2:4, UART5, I2C2)
        ///     TIM3_CH4 - DMA1:2:5   (Shares DMA with TIM3. Blocks DMA for SPI3, TIM7, I2C3, UART4, TIM5:1, I2C2)
        ///
        ///     TIM4_CH1 - DMA1:0:2   (Blocks DMA for SPI3, I2C1, UART5, TIM5:3, TIM5)
        ///     TIM4_CH2 - DMA1:3:2   (Blocks DMA for SPI2, USART3, TIM5:4, TIM5, I2C2)
        ///     TIM4_CH3 - DMA1:7:2   (Blocks DMA for SPI3, I2C1, TIM2:4, TIM2, UART5, TIM3:3, I2C2)
        ///     TIM4_CH4 - NOT ALLOWED (has no DMA stream)
        ///
        ///     TIM5_CH1 - DMA1:2:6   (Blocks DMA for SPI3, TIM7, I2C3, UART4, TIM3:4, TIM3, I2C2)
        ///     TIM5_CH2 - DMA1:4:6   (Blocks DMA for SPI2, TIM7, I2C3, UART4, TIM3:1, TIM3, USART3)
        ///     TIM5_CH3 - DMA1:0:6   (Shares DMA with TIM5. Blocks DMA for SPI3, I2C1, TIM4:1, UART5)
        ///     TIM5_CH4 - DMA1:1:6   (Shares DMA with TIM5. Blocks DMA for TIM2, TIM2:3, USART3, TIM6)
        ///              - DMA1:3:6   (Shares DMA with TIM5. Blocks DMA for SOI2, TIM4:2, USART3, I2C2)
        ///
        ///     TIM8_CH1 - DMA2:2:0   (Shares DMA with TIM8:2,3. Blocks DMA for ADC2, SPI1, UART1, UART6, TIM1:2)
        ///     TIM8_CH2 - DMA2:2:0   (Shares DMA with TIM8:1,3. Blocks DMA for ADC2, SPI1, UART1, UART6, TIM1:2)
        ///              - DMA2:3:7   (Blocks DMA for ADC2, SPI1,4,5, SDIO, TIM1:1)
        ///     TIM8_CH3 - DMA2:2:0   (Shares DMA with TIM8:1,2. Blocks DMA for ADC2, SPI1, UART1, UART6, TIM1:2)
        ///              - DMA2:4:7   (Blocks DMA for ADC1 SPI4,5 TIM1:4)
        ///     TIM8_CH4 - DMA1:7:7   (Blocks DMA for DCMI USART1,6)
        ///
        ///
        static const uint_fast8_t NumChannelsPerTimer = 4;
        static const uint8_t DMAStreamMap[][NumChannelsPerTimer];
        static const uint8_t DMAChannelMap[][NumChannelsPerTimer];

        /// Constructor
        ///
        STM32F4xxTimerDriver( enum Port port, ErrorNo& status );

    protected:

        uint32_t PortNumber( enum Port port );

        /// Configure clock for the given timer port.
        ///
        bool ConfigureClock( enum Port port );

        /// Configure the timer to do what you want.
        ///
        virtual bool ConfigureTimer( enum Port port, uint32_t timClk, uint_fast8_t channelMask, uint_fast8_t invertedMask ) = 0;

        struct TIMRegisters& _timRegisters;
        uint32_t _peripheralInputFrequency;
    };

}
}
