/// STM32F3xx implementation of uP Clock Driver.
/// NOTE that this is a 'Highlander' class.
///
/// @file   STM32F3xxuPClockDriver.cpp
/// @date   04/03/2015
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/STM32F3xxuPClockDriver.h"

#include "HJ_STM32F3xx.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"

#include "HJDataUtilities/BitArithmetic.h"
#include "HJDataUtilities/DataHelpers.h"

using HamJet::Drivers::STM32F3xxuPClockDriver;

// External data
// This is maintained here for compatibility with Rowley Associates CTL.
// C++ code should use the GetClock() function instead.
uint32_t SystemCoreClock = STM32F3xxuPClockDriver::HSIFreq;


// Local data

// Constant data
const STM32F3xxuPClockDriver::PrescalerValueMap STM32F3xxuPClockDriver::_HCLKPrescalerMap[] =
{
    { 1,   0x00 },
    { 2,   0x08 },
    { 4,   0x09 },
    { 8,   0x0A },
    { 16,  0x0B },
    { 64,  0x0C },
    { 128, 0x0D },
    { 256, 0x0E },
    { 512, 0x0F }
};

const STM32F3xxuPClockDriver::PrescalerValueMap STM32F3xxuPClockDriver::_PCLKPrescalerMap[] =
{
    { 1,  0x00 },
    { 2,  0x04 },
    { 4,  0x05 },
    { 8,  0x06 },
    { 16, 0x07 }
};

const STM32F3xxuPClockDriver::PrescalerValueMap STM32F3xxuPClockDriver::_ADCPrescalerMap[] =
{
    { 1,    0x10 },
    { 2,    0x11 },
    { 4,    0x12 },
    { 6,    0x13 },
    { 8,    0x14 },
    { 10,   0x15 },
    { 12,   0x16 },
    { 16,   0x17 },
    { 32,   0x18 },
    { 64,   0x19 },
    { 128,  0x1A },
    { 256,  0x1B }
};


// Global data

// Macros

// External Functions

// Local Functions

// Find the Greatest Common Divisor of two integer numbers
static uint32_t GCD(uint32_t a, uint32_t b)
{
    if (b == 0)
    {
        return a;
    }
    return GCD(b, a % b);
}

static uint32_t GetPrescaler(uint32_t value)
{
    uint32_t exp = ((value & 0x3) + ((value & 0x4) ? 1 : 0) + ((value & 0x8) ? 1 : 0));
    return 1 << exp;
}


// Class Implementation

/// STM32F3xxuPClockDriver Constructor
///
STM32F3xxuPClockDriver::STM32F3xxuPClockDriver(uint32_t oscFreq, bool externalIsXtal, uint32_t* pclocks, uint32_t nclocks)
{
    _TRACE_ASSERT_((nclocks >= ClockId::ClockIdCount)
                && (MinHSEFreq <= pclocks[ClockId::SYSCLK] && pclocks[ClockId::SYSCLK] <= _MaxPLLCLKFreq)
                && (pclocks[ClockId::HCLK] <= _MaxHCLKFreq)
                && (pclocks[ClockId::SYSCLK] % pclocks[ClockId::HCLK] == 0)
                && (PrescalerValueMap::ContainsKey(_HCLKPrescalerMap, NUM_ELEMS(_HCLKPrescalerMap), pclocks[ClockId::SYSCLK] / pclocks[ClockId::HCLK]))
                && (pclocks[ClockId::PCLK1] <= _MaxPCLK1Freq)
                && (pclocks[ClockId::HCLK] % pclocks[ClockId::PCLK1] == 0)
                && (PrescalerValueMap::ContainsKey(_PCLKPrescalerMap, NUM_ELEMS(_PCLKPrescalerMap), pclocks[ClockId::HCLK] / pclocks[ClockId::PCLK1]))
                && (pclocks[ClockId::PCLK2] <= _MaxPCLK2Freq)
                && (pclocks[ClockId::HCLK] % pclocks[ClockId::PCLK2] == 0)
                && (PrescalerValueMap::ContainsKey(_PCLKPrescalerMap, NUM_ELEMS(_PCLKPrescalerMap), pclocks[ClockId::HCLK] / pclocks[ClockId::PCLK2]))
                && (pclocks[ClockId::ADC12] <= _MaxPLLCLKFreq)
                && (PrescalerValueMap::ContainsKey(_ADCPrescalerMap, NUM_ELEMS(_ADCPrescalerMap), pclocks[ClockId::SYSCLK] / pclocks[ClockId::ADC12]))
                && (pclocks[ClockId::ADC34] <= _MaxPLLCLKFreq)
                && (PrescalerValueMap::ContainsKey(_ADCPrescalerMap, NUM_ELEMS(_ADCPrescalerMap), pclocks[ClockId::SYSCLK] / pclocks[ClockId::ADC34])));

    bool useInternalOsc = false;
    if (oscFreq == UseInternalOsc)
    {
        oscFreq = HSIFreq;
        useInternalOsc = true;
    }
    _TRACE_ASSERT_(MinHSEFreq <= oscFreq  && oscFreq <= MaxHSEFreq);

    // RCC system reset - just to get everything in a known state
    RCC_Reset();

    // Set-up Flash wait state(s)
    //WLF:-Test if this gets smaller by calculating the register value and writing it ONCE
    if (pclocks[ClockId::SYSCLK] <= 24000000)
    {
        FLASH->ACR = (FLASH->ACR & ~(FLASH_ACR_LATENCY)) | (0 << BIT_POSN(FLASH_ACR_LATENCY));
    }
    else if (pclocks[ClockId::SYSCLK] <= 48000000)
    {
        FLASH->ACR = (FLASH->ACR & ~(FLASH_ACR_LATENCY)) | (1 << BIT_POSN(FLASH_ACR_LATENCY));
    }
    else
    {
        // Must be <= 72MHz
        FLASH->ACR = (FLASH->ACR & ~(FLASH_ACR_LATENCY)) | (2 << BIT_POSN(FLASH_ACR_LATENCY));
    }
    // Enable Pre-fetch Buffer
    FLASH->ACR |= FLASH_ACR_PRFTBE;

    // Pre-Set-up ALL our Domain Clock pre-scalers...
    uint32_t prescalers;
    prescalers = *(PrescalerValueMap::Find(_HCLKPrescalerMap, NUM_ELEMS(_HCLKPrescalerMap),
                                            pclocks[ClockId::SYSCLK] / pclocks[ClockId::HCLK])) << BIT_POSN(RCC_CFGR_HPRE);
    prescalers |= *(PrescalerValueMap::Find(_PCLKPrescalerMap, NUM_ELEMS(_PCLKPrescalerMap),
                                            pclocks[ClockId::HCLK] / pclocks[ClockId::PCLK1])) << BIT_POSN(RCC_CFGR_PPRE1);
    prescalers |= *(PrescalerValueMap::Find(_PCLKPrescalerMap, NUM_ELEMS(_PCLKPrescalerMap),
                                            pclocks[ClockId::HCLK] / pclocks[ClockId::PCLK2])) << BIT_POSN(RCC_CFGR_PPRE2);
    RCC->CFGR = (RCC->CFGR & ~(RCC_CFGR_HPRE | RCC_CFGR_PPRE1 | RCC_CFGR_PPRE2)) | prescalers;

    // ...INCLUDING the ADC Clock pre-scalers (which we store away for easy access
    // later on)
    _adc12Prescaler = pclocks[ClockId::SYSCLK] / pclocks[ClockId::ADC12];
    _adc34Prescaler = pclocks[ClockId::SYSCLK] / pclocks[ClockId::ADC34];
    prescalers = *(PrescalerValueMap::Find(_ADCPrescalerMap, NUM_ELEMS(_ADCPrescalerMap), _adc12Prescaler)) << BIT_POSN(RCC_CFGR2_ADCPRE12);
    prescalers |= *(PrescalerValueMap::Find(_ADCPrescalerMap, NUM_ELEMS(_ADCPrescalerMap), _adc34Prescaler)) << BIT_POSN(RCC_CFGR2_ADCPRE34);
    RCC->CFGR2 = (RCC->CFGR2 & ~(RCC_CFGR2_ADCPRE12 | RCC_CFGR2_ADCPRE34)) | prescalers;

    // We ALWAYS use the PLL for the SYSCLK so that it is available for the
    // ADCs, the USB, and TIM1 and TIM8
    uint32_t pllMultiplier;
    uint32_t pllPredivider;
    if (useInternalOsc)
    {
        // Using the HSI - PLL I/P = HSI/2
        pllMultiplier = (pclocks[ClockId::SYSCLK] / (HSIFreq / 2));
        pllPredivider = 0;
        // Set HSI/2 as PLL Source
        RCC->CFGR &= ~RCC_CFGR_PLLSRC_HSE_PREDIV;
    }
    else
    {
        // Using HSE (an External Xtal or Oscillator) as input to PLL
        if (!externalIsXtal)
        {
            // Not using a Xtal/Ceramic Resonator - Bypass the oscillator
            // (The HSEBYP bit can be written only if the HSE oscillator is disabled)
            RCC->CR |= RCC_CR_HSEBYP;
        }
        // Enable HSE
        RCC->CR |= RCC_CR_HSEON;
        // Wait till HSE is ready
        // PENDING:NOTE that this is a wait FOREVER.
        // If the Oscillator isn't ready, there's no point continuing - OR IS THERE???
        while ((RCC->CR & RCC_CR_HSERDY) == 0)
            ;

        // Determine the best pre-divider and multiplier factors
        uint32_t gcd = GCD(pclocks[ClockId::SYSCLK], oscFreq);
        pllPredivider = (oscFreq / gcd);
        pllMultiplier = (pclocks[ClockId::SYSCLK] / gcd);
        // Set HSE/x as PLL Source
        RCC->CFGR |= RCC_CFGR_PLLSRC_HSE_PREDIV;
    }
    _TRACE_ASSERT_(pllPredivider <= 16);
    _TRACE_ASSERT_(pllMultiplier <= 16);
    // Set PLL pre-division factor
    RCC->CFGR2 = (RCC->CFGR2 & ~RCC_CFGR2_PREDIV) | ((pllPredivider - 1) << BIT_POSN(RCC_CFGR2_PREDIV));
    // Set PLL multiplication factor
    RCC->CFGR = (RCC->CFGR & ~RCC_CFGR_PLLMUL) | ((pllMultiplier - 2) << BIT_POSN(RCC_CFGR_PLLMUL));

    // Enable PLL
    RCC->CR |= RCC_CR_PLLON;
    // Wait till PLL is ready
    // PENDING:NOTE that this is a wait FOREVER - DOES IT HAVE TO BE???
    while ((RCC->CR & RCC_CR_PLLRDY) == 0)
        ;

    // Select PLL as the System Clock source
    RCC->CFGR = (RCC->CFGR & ~RCC_CFGR_SW) | RCC_CFGR_SW_PLL;
    // Wait till our selection is confirmed as System Clock source
    // PENDING:NOTE that this is a wait FOREVER - DOES IT HAVE TO BE???
    while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL)
        ;

    // Update the local copy that we use to determine Clock Frequencies.
    // NOTE that 'SystemCoreClock' is available globally through the
    // Rowley-supplied STM32 CPU Support Library (see system_stm3234xx.h)...
    SystemCoreClock = pclocks[ClockId::HCLK];

    // Microcontroller Clock Output (MCO) ALWAYS set for PLL/2 (which ALWAYS
    // drives the SYSCLK)
    RCC->CFGR = (RCC->CFGR & ~RCC_CFGR_MCO) | RCC_CFGR_MCO_PLL;

    // Reset the ADCs as there are only 2 ADC RCC resets for 4 ADCs
    // Need to Enable the clock first
    RCC->AHBENR |= RCC_AHBENR_ADC12EN | RCC_AHBENR_ADC34EN;
    // Now Reset the ADCs
    RCC->AHBRSTR |= RCC_AHBRSTR_ADC12RST | RCC_AHBRSTR_ADC34RST;
    RCC->AHBRSTR &= ~(RCC_AHBRSTR_ADC12RST | RCC_AHBRSTR_ADC34RST);
    // Finally, disable them again - the actual Drivers will enable them if
    // required
    RCC->AHBENR &= ~(RCC_AHBENR_ADC12EN | RCC_AHBENR_ADC34EN);
}

uint32_t STM32F3xxuPClockDriver::GetClock(uint32_t clockId) const
{
    switch (clockId)
    {
        case ClockId::SYSCLK:
            return SystemCoreClock * GetPrescaler((RCC->CFGR & RCC_CFGR_HPRE) >> BIT_POSN(RCC_CFGR_HPRE));
        case ClockId::HCLK:
            return SystemCoreClock;
        case ClockId::PCLK1:
            return SystemCoreClock / GetPrescaler((RCC->CFGR & RCC_CFGR_PPRE1) >> BIT_POSN(RCC_CFGR_PPRE1));
        case ClockId::PCLK2:
            return SystemCoreClock / GetPrescaler((RCC->CFGR & RCC_CFGR_PPRE2) >> BIT_POSN(RCC_CFGR_PPRE2));
        case ClockId::ADC12:
            return GetClock(ClockId::SYSCLK) / _adc12Prescaler;
        case ClockId::ADC34:
            return GetClock(ClockId::SYSCLK) / _adc34Prescaler;
         default:
            break;
    }
    _DEBUG_ASSERT_(false);
    return 0;
}
