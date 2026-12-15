/// STM32F4xx implementation of uP Clock Driver.
/// NOTE that this is derived from a 'Highlander' class.
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/STM32F4xxuPClockDriver.h"

#include "HJ_STM32F4xx.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"

#include "HJDataUtilities/BitArithmetic.h"
#include "HJDataUtilities/DataHelpers.h"

using HamJet::Drivers::STM32F4xxuPClockDriver;

// External data
// This is maintained here for compatibility with Rowley Associates CTL.
// C++ code should use the GetClock() function instead.
uint32_t SystemCoreClock = STM32F4xxuPClockDriver::HSIFreq;


// Local data

// Constant data
const STM32F4xxuPClockDriver::PrescalerValueMap STM32F4xxuPClockDriver::HCLKPrescalerMap[] =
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

const STM32F4xxuPClockDriver::PrescalerValueMap STM32F4xxuPClockDriver::PCLKPrescalerMap[] =
{
    { 1,  0x00 },
    { 2,  0x04 },
    { 4,  0x05 },
    { 8,  0x06 },
    { 16, 0x07 }
};

// Microcontroller clock output prescaler
const STM32F4xxuPClockDriver::PrescalerValueMap STM32F4xxuPClockDriver::MCLKPrescalerMap[] =
{
    { 1,  0x00 },
    { 2,  0x04 },
    { 3,  0x05 },
    { 4,  0x06 },
    { 5,  0x07 }
};

// PLLP prescaler map
const STM32F4xxuPClockDriver::PrescalerValueMap STM32F4xxuPClockDriver::PLLPPrescalerMap[] =
{
    { 2,  0x00 },
    { 4,  0x01 },
    { 6,  0x02 },
    { 8,  0x03 }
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

/// STM32F4xxuPClockDriver Constructor
///
STM32F4xxuPClockDriver::STM32F4xxuPClockDriver(uint32_t oscFreq, bool externalIsXtal, uint32_t* pclocks, uint32_t nclocks)
{
    _TRACE_ASSERT_(nclocks >= ClockId::ClockIdCount);
    _TRACE_ASSERT_(MinHSEFreq <= pclocks[ClockId::SYSCLK] && pclocks[ClockId::SYSCLK] <= _MaxPLLCLKFreq);
    _TRACE_ASSERT_(pclocks[ClockId::HCLK] <= _MaxHCLKFreq);
    _TRACE_ASSERT_(pclocks[ClockId::SYSCLK] % pclocks[ClockId::HCLK] == 0);
    _TRACE_ASSERT_(PrescalerValueMap::ContainsKey(HCLKPrescalerMap, NUM_ELEMS(HCLKPrescalerMap), pclocks[ClockId::SYSCLK] / pclocks[ClockId::HCLK]));
    _TRACE_ASSERT_(pclocks[ClockId::PCLK1] <= _MaxPCLK1Freq);
    _TRACE_ASSERT_(pclocks[ClockId::HCLK] % pclocks[ClockId::PCLK1] == 0);
    _TRACE_ASSERT_(PrescalerValueMap::ContainsKey(PCLKPrescalerMap, NUM_ELEMS(PCLKPrescalerMap), pclocks[ClockId::HCLK] / pclocks[ClockId::PCLK1]));
    _TRACE_ASSERT_(pclocks[ClockId::PCLK2] <= _MaxPCLK2Freq);
    _TRACE_ASSERT_(pclocks[ClockId::HCLK] % pclocks[ClockId::PCLK2] == 0);
    _TRACE_ASSERT_(PrescalerValueMap::ContainsKey(PCLKPrescalerMap, NUM_ELEMS(PCLKPrescalerMap), pclocks[ClockId::HCLK] / pclocks[ClockId::PCLK2]));
    _TRACE_ASSERT_(pclocks[ClockId::ADCCLK] <= MaxADCCLKFreq);
    _TRACE_ASSERT_(pclocks[ClockId::ADCCLK] == (pclocks[ClockId::PCLK2] / 2)
                || pclocks[ClockId::ADCCLK] == (pclocks[ClockId::PCLK2] / 4)
                || pclocks[ClockId::ADCCLK] == (pclocks[ClockId::PCLK2] / 6)
                || pclocks[ClockId::ADCCLK] == (pclocks[ClockId::PCLK2] / 8));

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
    if (pclocks[ClockId::SYSCLK] <= 30000000)
    {
        FLASH->ACR = (FLASH->ACR & ~(FLASH_ACR_LATENCY)) | (0 << BIT_POSN(FLASH_ACR_LATENCY));
    }
    else if (pclocks[ClockId::SYSCLK] <= 60000000)
    {
        FLASH->ACR = (FLASH->ACR & ~(FLASH_ACR_LATENCY)) | (1 << BIT_POSN(FLASH_ACR_LATENCY));
    }
    else if (pclocks[ClockId::SYSCLK] <= 90000000)
    {
        FLASH->ACR = (FLASH->ACR & ~(FLASH_ACR_LATENCY)) | (2 << BIT_POSN(FLASH_ACR_LATENCY));
    }
    else if (pclocks[ClockId::SYSCLK] <= 120000000)
    {
        FLASH->ACR = (FLASH->ACR & ~(FLASH_ACR_LATENCY)) | (3 << BIT_POSN(FLASH_ACR_LATENCY));
    }
    else if (pclocks[ClockId::SYSCLK] <= 150000000)
    {
        FLASH->ACR = (FLASH->ACR & ~(FLASH_ACR_LATENCY)) | (4 << BIT_POSN(FLASH_ACR_LATENCY));
    }
    else
    {
        // Must be <= 168MHz
        FLASH->ACR = (FLASH->ACR & ~(FLASH_ACR_LATENCY)) | (5 << BIT_POSN(FLASH_ACR_LATENCY));
    }
    // Enable Pre-fetch Buffer
    FLASH->ACR |= FLASH_ACR_PRFTEN;

    // Pre-Set-up ALL our Domain Clock pre-scalers...
    uint32_t prescalers;
    uint16_t _MCO12Prescaler = 1;
    prescalers = *(PrescalerValueMap::Find(HCLKPrescalerMap, NUM_ELEMS(HCLKPrescalerMap),
                                            pclocks[ClockId::SYSCLK] / pclocks[ClockId::HCLK])) << BIT_POSN(RCC_CFGR_HPRE);
    prescalers |= *(PrescalerValueMap::Find(PCLKPrescalerMap, NUM_ELEMS(PCLKPrescalerMap),
                                            pclocks[ClockId::HCLK] / pclocks[ClockId::PCLK1])) << BIT_POSN(RCC_CFGR_PPRE1);
    prescalers |= *(PrescalerValueMap::Find(PCLKPrescalerMap, NUM_ELEMS(PCLKPrescalerMap),
                                            pclocks[ClockId::HCLK] / pclocks[ClockId::PCLK2])) << BIT_POSN(RCC_CFGR_PPRE2);
    prescalers |= *(PrescalerValueMap::Find(MCLKPrescalerMap, NUM_ELEMS(MCLKPrescalerMap),
                                            _MCO12Prescaler)) << BIT_POSN(RCC_CFGR_MCO1PRE);
    prescalers |= *(PrescalerValueMap::Find(MCLKPrescalerMap, NUM_ELEMS(MCLKPrescalerMap),
                                            _MCO12Prescaler)) << BIT_POSN(RCC_CFGR_MCO2PRE);
    RCC->CFGR = (RCC->CFGR & ~(RCC_CFGR_HPRE | RCC_CFGR_PPRE1 | RCC_CFGR_PPRE2 | RCC_CFGR_MCO1PRE | RCC_CFGR_MCO2PRE)) | prescalers;

    // We ALWAYS use the PLL for the SYSCLK so that it is available for the
    // ADCs, the USB, and TIM1 and TIM8
    uint32_t pllMultiplier;
    uint32_t pllPredivider;
    uint32_t PLLP; // 2, 4, 6, 8
    uint32_t PLLN; // 192 MHz <= PLLN <= 432 MHz
    uint32_t PLLM; // 2 <= PLLM <= 63
    uint32_t VCOInputFreq; // 1 MHz <= VCOInputFreq <= 2 MHz
    uint32_t VCOOutputFreq; // VCOOutputFreq <= 168 MHz
    uint32_t PLLCLKIn; // This is just HSIFreq for internal osc
    uint32_t PLLCLK; // This is PLLCLK which is VCOOutputFreq / PLLP

    if (useInternalOsc)
    {
        // Calculate PLL multipliers and divisors from equations in reference manual
        PLLCLK = pclocks[ClockId::SYSCLK]; // Want PLLCLK to be the value set for SYSCLK = 168 MHz
        VCOInputFreq = 1000000; // Set to 1 MHz arbitrarily, must be 1-2 MHz
        PLLM = HSIFreq / VCOInputFreq; // 16/1 = 16, This must be between 2 and 64
        // Calculate the prescaler value we need so that VCOOutputFreq fits criteria
        for (uint8_t i = 0; i < NUM_ELEMS(PLLPPrescalerMap); i++)
        {
            uint32_t _VCOOutFreq = PLLPPrescalerMap[i].Key*PLLCLK;
            if (_VCOOutFreq >= 192000000 && _VCOOutFreq <= 432000000)
            {
                // Take the highest prescaler value arbitrarily
                PLLP = PLLPPrescalerMap[i].Key; // PLLP = 2
                VCOOutputFreq = _VCOOutFreq; // 2*168=336 MHz
            }
        }
        PLLN = VCOOutputFreq / VCOInputFreq;
        // Set HSI as PLL Source
        RCC->PLLCFGR |= RCC_PLLCFGR_PLLSRC_HSI;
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

        // Calculate PLL multipliers and divisors from equations in reference manual
        PLLCLK = pclocks[ClockId::SYSCLK];
        // VCOInputFreq set to 1 MHz arbitrarily, must be between 1 MHz and 2 MHz
        VCOInputFreq = 1000000;
        PLLM = oscFreq / VCOInputFreq;
        // Calculate the prescaler value we need so that VCOOutputFreq is in required range
        for (uint8_t i = 0; i < NUM_ELEMS(PLLPPrescalerMap); i++)
        {
            uint32_t _VCOOutFreq = PLLPPrescalerMap[i].Key*PLLCLK;
            if (_VCOOutFreq >= 192000000 && _VCOOutFreq <= 432000000)
            {
                // Take the highest prescaler value arbitrarily
                PLLP = PLLPPrescalerMap[i].Key;
                VCOOutputFreq = _VCOOutFreq;
            }
        }
        PLLN = VCOOutputFreq / VCOInputFreq;
        // Set HSE as PLL Source
        RCC->PLLCFGR |= RCC_PLLCFGR_PLLSRC_HSE;
    }
    _TRACE_ASSERT_(PLLN >= 192 && PLLN <= 432);
    _TRACE_ASSERT_(PLLM >= 2 && PLLM <= 63);
    _TRACE_ASSERT_(PrescalerValueMap::ContainsKey(PLLPPrescalerMap, NUM_ELEMS(PLLPPrescalerMap), PLLP));
    _TRACE_ASSERT_(VCOInputFreq >= 1000000 && VCOInputFreq <= 2000000);
    _TRACE_ASSERT_(VCOOutputFreq >= 192000000 && VCOOutputFreq <= 432000000);
    _TRACE_ASSERT_(PLLCLK <= 168000000);

    // Set PLLM
    RCC->PLLCFGR = (RCC->PLLCFGR & ~RCC_PLLCFGR_PLLM) | (PLLM << BIT_POSN(RCC_PLLCFGR_PLLM));
    // Set PLLN
    RCC->PLLCFGR = (RCC->PLLCFGR & ~RCC_PLLCFGR_PLLN) | (PLLN << BIT_POSN(RCC_PLLCFGR_PLLN));
    // Set PLLP
    PLLP = *(PrescalerValueMap::Find(PLLPPrescalerMap, NUM_ELEMS(PLLPPrescalerMap), PLLP));
    RCC->PLLCFGR = (RCC->PLLCFGR & ~RCC_PLLCFGR_PLLP) | (PLLP << BIT_POSN(RCC_PLLCFGR_PLLP));

    // Microcontroller Clock Outputs (MCOs) ALWAYS set for PLL (which ALWAYS
    // drives the SYSCLK) divided by 2 to always be under the 100 MHz limit.
    // "It is highly recommended to change [these] only after reset before
    // enabling the external oscillators and the PLLs."
    RCC->CFGR = (RCC->CFGR & ~(RCC_CFGR_MCO1 | RCC_CFGR_MCO2 | RCC_CFGR_MCO1PRE | RCC_CFGR_MCO2PRE))
                | ((0x03) << BIT_POSN(RCC_CFGR_MCO1))
                | ((0x04) << BIT_POSN(RCC_CFGR_MCO1PRE))
                | ((0x03) << BIT_POSN(RCC_CFGR_MCO2))
                | ((0x04) << BIT_POSN(RCC_CFGR_MCO2PRE));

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
    // Rowley-supplied STM32 CPU Support Library (see system_stm32f4xx.h)...
    SystemCoreClock = pclocks[ClockId::HCLK];

    // Set-up the Common ADC Clock
    uint32_t adcPrescaler = ((pclocks[ClockId::PCLK2] / pclocks[ClockId::ADCCLK]) / 2) - 1;
    ADC->CCR &= ~ADC_CCR_ADCPRE;
    ADC->CCR |= ((adcPrescaler << BIT_POSN(ADC_CCR_ADCPRE)) & ADC_CCR_ADCPRE);
}

uint32_t STM32F4xxuPClockDriver::GetClock(uint32_t clockId) const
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
        case ClockId::ADCCLK:
            return GetClock(ClockId::PCLK2) / ((((ADC->CCR & ADC_CCR_ADCPRE) >> BIT_POSN(ADC_CCR_ADCPRE)) + 1) * 2);
         default:
            break;
    }
    _DEBUG_ASSERT_(false);
    return 0;
}
