/// HamJet wrapper for STM32F4xx CPU Support.
///
/// Full processor control can be achieved by combining this header with direct
/// access of the registers via the Rowley-supplied "STM32/include/stm32f4xx.h"
/// include file (this file is automagically included by this header).
///
/// Basically, we write all processor-specific code directly in the Drivers. If
/// we need a function available in many places or if it's tidier to encapsulate
/// a specific operation into a function, then we may put it in this file as a
/// macro, or as a local function in the Driver that needs it.
///
/// The ST-supplied Firmware Library (CMSIS) is used as a guide ONLY!!! Useful
/// code may be copied and pasted and adapted to use the Rowley uP register and
/// bit definitions.
///
/// If you need to refer to the ST Library, you will need to download it from
/// the ST website. See "STM32 Standard Peripheral Libraries" at:
/// http://www.st.com/web/catalog/tools/FM147/CL1794/SC961/SS1743/LN1939
///
/// @file   HJ_STM32F4xx.h
/// @date   06/01/2016
///

#ifndef __HJ_STM32F4xx_H__
#define __HJ_STM32F4xx_H__

// Includes
#if !defined (STM32F407xx) && !defined(STM32F469xx)
    // Default to the most feature-rich uP that we use. This is to get access to
    // as many peripheral definitions as possible.
    #define STM32F469xx
#endif
#include <stdint.h>
#include "STM32F4xx.h"


// Defines & Macros
/// Register holding the size of the flash memory in Kb
/// See STM32F4x5&7xx Reference Manual (RM0090 - Rev 7):
///     Sect 39.2 "Flash size"
#define FLASH_SIZE_REGISTER     (*(uint16_t*)0x1FFF7A22)
#define FLASH_SIZE_F_SIZE_MASK  (0xFFFF)

/// Processor Unique ID Register
/// This doesn't seem to be in any of the Rowley include files so we just define
/// it here from info in the Processor Reference Manual.
/// This register is 96 bits long and can be read as bytes/half/words/words.
/// This is the base address, so the other 4 words just increment from here.
#define UNIQUE_ID_REGISTER      ((uint32_t*)0x1FFF7A10)

/// VREFINT Calibration Value Register
/// This doesn't seem to be in any of the Rowley include files so we just define
/// it here from info in the Processor Reference Manual & Data-Sheet.
/// Calibration data is acquired by the ADC during the manufacturing process at
/// VDDA = 3.3 V. It can be used to evaluate the actual VDDA voltage level with the.
/// following formula:
/// VDDA = 3.3 V * VREFINT_CAL / VREFINT_DATA
/// VREFINT_CAL Register holds the Raw data acquired at temperature of 30 degC @ VDDA = 3.3 V
#define VREFINT_CAL_REGISTER    ((uint16_t*)0x1FFF7A2A)


/// IWDG watchdog KR keys
#define IWDG_ENABLE     0x0000CCCC
#define IWDG_ACCESS     0x00005555
#define IWDG_RELOAD     0x0000AAAA

/// SCB AIRCR Key Value
#define SCB_AIRCR_VECTKEY_KEY   0x05FA0000uL

/// Internal Oscillator frequency in Hz
#define HSI_FREQ        16000000

/// Bit-Banding
/// addr =  absolute address
/// bit =  bit NUMBER (0 - 31)
#define PERIPHERAL_BIT_BAND_ADDRESS(addr, bit)      \
    ((volatile uint32_t*)(PERIPH_BB_BASE + (((uint32_t)(addr) - PERIPH_BASE) * 32) + (bit * 4)))
#define PERIPHERAL_BIT_BAND(addr, bit)              (*(PERIPHERAL_BIT_BAND_ADDRESS(addr, bit)))

#define SRAM_BIT_BAND_ADDRESS(addr, bit)            \
    ((volatile uint32_t*)(SRAM_BB_BASE + (((uint32_t)(addr) - SRAM_BASE) * 32) + (bit * 4)))
#define SRAM_BIT_BAND(addr, bit)                    (*(SRAM_BIT_BAND_ADDRESS(addr, bit)))

/// The base of the stream registers for DMA1
#define DMA1_Streamx            ((DMAStreamRegisters*) DMA1_Stream0_BASE)
/// The base of the channel registers for DMA2
#define DMA2_Streamx            ((DMAStreamRegisters*) DMA2_Stream0_BASE)

// Types
/// Remap the crappy Rowley-Associates-supplied anonymous struct typedef (with
/// no tag) to our own alias.
/// We do this in this manner as the user of the Driver doesn't need to know
/// about the register structure - that's the whole point of having a Driver.
#ifdef __cplusplus
namespace HamJet {
namespace Drivers
{
    struct ADCRegisters : public ADC_TypeDef {};
    struct GPIORegisters : public GPIO_TypeDef {};
    struct I2CRegisters : public I2C_TypeDef {};
    struct SPIRegisters : public SPI_TypeDef {};
    struct USARTRegisters : public USART_TypeDef {};
    struct CANRegisters : public CAN_TypeDef {};
    struct TIMRegisters : public TIM_TypeDef {};
    struct DMARegisters : public DMA_TypeDef {};
    struct DMAStreamRegisters : public DMA_Stream_TypeDef {};

    // Define a struct that can be used to access TIM2-7 as an array
    // Unfortunately the TIM registers are not contiguous in memory
    // so need to add padding
    struct TIMRegistersIndexable {
        TIMRegisters TIM;
        // Pad so we can access TIM2-7 as an array
        // SIZEOF(TIMRegisters) = 0x54 bytes
        // Interval between TIM registers in memory is 0x400 bytes
        // => 940 bytes padding
        uint32_t RESERVED[235];
    };

    struct GPIORegistersIndexable
    {
        GPIORegisters GPIO;
        uint8_t RESERVED[0x400 - sizeof(GPIORegisters)];
    };
    static const GPIORegistersIndexable* GPIO_Indexed = ((GPIORegistersIndexable*) GPIOA_BASE);

    struct CANTxMailbox : public CAN_TxMailBox_TypeDef {};

}
}

/// The base of the general-purpose timers TIM2-TIM5 and basic timers TIM6 & 7
#define TIMx                    ((TIMRegistersIndexable*) TIM2_BASE)

#endif // __cplusplus


// Global data

// Functions

#ifdef __cplusplus
extern "C"
{
#endif
/// Resets all the RCC stuff.
/// This will clear HSEON and HSEBYP and disable PLL (in RCC->CR), and will
/// leave HSI as the system clock source.
/// This also leaves ALL Non-reserved RCC->CFGR bits cleared to '0'
static __INLINE void RCC_Reset()
{
    // Disable APB2 Peripheral Reset
    RCC->APB2RSTR = 0x00000000;
    // Disable APB1 Peripheral Reset
    RCC->APB1RSTR = 0x00000000;

    // Disable ALL AHB Peripheral Clocks (CWFH - EXCEPT for the CCM Data RAM - this is ON by default, and we should leave it on)
    RCC->AHB1ENR = RCC_AHB1ENR_CCMDATARAMEN;
    RCC->AHB2ENR = 0x00000000;
    RCC->AHB3ENR = 0x00000000;
    // ENABLE FLITF and SRAM1/2 clocks in Sleep Mode
    RCC->AHB1LPENR = RCC_AHB1LPENR_FLITFLPEN | RCC_AHB1LPENR_SRAM1LPEN
                    | RCC_AHB1LPENR_SRAM2LPEN;
    // Disable ALL APB2 Peripheral Clocks
    RCC->APB2ENR = 0x00000000;
    // Disable ALL APB1 Peripheral Clocks
    RCC->APB1ENR = 0x00000000;

    // Set HSION bit (with default Trim) in preparation for making it the
    // System Clock
    RCC->CR = (RCC->CR & ~RCC_CR_HSITRIM) | RCC_CR_HSITRIM_4 | RCC_CR_HSION;
    // Select HSI as System Clock
    // Also resets all pre-scalars, sets HSI/2 as PLL source, blah blah blah
    RCC->CFGR = 0x00000000;
    // Reset HSEON, CSSON and PLLON bits
    RCC->CR &= ~(RCC_CR_HSEON | RCC_CR_CSSON | RCC_CR_PLLON);
    // Reset HSEBYP bit
    // (The HSEBYP bit can be written only if the HSE oscillator is disabled)
    RCC->CR &= ~(RCC_CR_HSEBYP);
    // Disable all Clock interrupts
    RCC->CIR = 0x00000000;
}
#ifdef __cplusplus
}
#endif


#endif  // __HJ_STM32F4xx_H__
