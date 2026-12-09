/// STM32F3xx implementation of PWM Driver.

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/STM32F3xxPWMDriver.h"
// Access to the Clock Driver for setting frequencies and bit-rates
#include "HJHAL/Extensions/STM32F3xxuPClockDriver.h"
// Our own wrapper that provides access to Rowley-Associates-supplied uP Definition
#include "HJ_STM32F3xx.h"

#include "HJDataUtilities/BitArithmetic.h"

#include "HamRTime/Diagnostics/Debug.h"


// Defines
// Un-define Rowley's Port mapping as it interferes with our nice Port/Channel enum
#undef TIM1
#undef TIM2
#undef TIM3
#undef TIM4


using HamJet::Drivers::STM32F3xxPWMDriver;


/// STM32F3xxPWMDriver Constructor
///
STM32F3xxPWMDriver::STM32F3xxPWMDriver(enum Port port, uint_fast8_t channelMask, uint_fast8_t invertedMask) :
    _timBase(*(struct TIMRegisters*)port),
    _ChannelMask(channelMask)
{
    uPClockDriver* prcc = STM32F3xxuPClockDriver::GetInstance();
    bool apb2;
    uint32_t apbMask = 0;
    uint32_t apbPrescaler;

    switch (port)
    {
    case Port::TIM1:
        apbMask = RCC_APB2ENR_TIM1EN;
        apb2 = true;
        break;
    case Port::TIM2:
        apbMask = RCC_APB1ENR_TIM2EN;
        apb2 = false;
        break;
    case Port::TIM3:
        apbMask = RCC_APB1ENR_TIM3EN;
        apb2 = false;
        break;
    case Port::TIM4:
        apbMask = RCC_APB1ENR_TIM4EN;
        apb2 = false;
        break;
    default:
        // Invalid TIM register base
        _DEBUG_ASSERT_(false);
        _status = ErrorNo::ErrorInvalidDevice;
        break;
    }

    if (apb2)
    {
        RCC->APB2ENR |= apbMask;
        RCC->APB2RSTR = apbMask;
        RCC->APB2RSTR = 0;
        apbPrescaler = (RCC->CFGR & RCC_CFGR_PPRE2) >> BIT_POSN(RCC_CFGR_PPRE2);
        // If apbPrescaler is 0b0xx then the prescaler is 1
        if ((apbPrescaler >> 2) == 0)
        {
            _pclk = prcc->GetClock(STM32F3xxuPClockDriver::ClockId::PCLK2);
        }
        else
        {
            // Any prescaler other than 1 multiplies pclk by 2
            _pclk = prcc->GetClock(STM32F3xxuPClockDriver::ClockId::PCLK2) * 2;
        }
    }
    else
    {
        RCC->APB1ENR |= apbMask;
        RCC->APB1RSTR = apbMask;
        RCC->APB1RSTR = 0;
        apbPrescaler = (RCC->CFGR & RCC_CFGR_PPRE1) >> BIT_POSN(RCC_CFGR_PPRE1);
        // If apbPrescaler is 0b0xx then the prescaler is 1
        if ((apbPrescaler >> 2) == 0)
        {
            _pclk = prcc->GetClock(STM32F3xxuPClockDriver::ClockId::PCLK1);
        }
        else
        {
            // Any prescaler other than 1 multiplies pclk by 2
            _pclk = prcc->GetClock(STM32F3xxuPClockDriver::ClockId::PCLK1) * 2;
        }
    }

    // Currently configures all selected channels to start disabled ("Forced-Inactive").
    ConfigureTimer(port, channelMask, invertedMask);
    // Set a default frequency of 1 kHz so any calls to 'SetDutyCycle' have something to work with...
    SetFrequency(1000);
    // NOTE that all Duty Cycle registers (CCRx) default to '0'
    memset(_dutyCycles, 0, sizeof(_dutyCycles));
}

void STM32F3xxPWMDriver::ConfigureTimer(enum Port port, uint_fast8_t channelMask, uint_fast8_t invertedMask)
{
    TIMRegisters& timPort = _timBase;

    // Auto-Reload Preload = Buffered
    // Edge-aligned Mode
    // Direction = UP
    // Update Event ENABLED
    // Counter Disabled (for now)
    timPort.CR1 = TIM_CR1_ARPE;

    timPort.CR2 = 0;

    // Not supporting slave mode
    timPort.SMCR = 0;

    // PSC=0 allows a frequency range of 2564 Hz to 168 kHz for PCLK2 (1282 Hz to 84 kHz for PCLK1)
    // maintaining duty cycle resolution of 0.1%
    // Increasing this value shifts the frequency range lower
    // Example: PSC = 1, CK_CNT = 168 MHz / (PSC + 1) = 84 MHz
    //          Max Freq = 84 MHz / 1000 = 84 kHz
    //          Min Freq = 84 MHz / 65536 = 1282 Hz
    timPort.PSC = 0;

    // Start with something non-zero so that our first 'UG' will work, and then we can disable the
    // 'UG' event.
    // Refer to the Reference Manual ARR description (17.4.12):
    //    "The counter is blocked while the auto-reload value is null"
    timPort.ARR = 1;

    _actualBaseFreq = _pclk / (timPort.PSC + 1);

    // Configure the individual channels of the timer
    for (uint32_t channel = 0; channel < _NumChannelsPerTimer; channel++)
    {
        // NOTE: TIM9-14 only have 2 channels per timer but we treat them as though they have 4
        // to make the code simpler. When writing to channels 3 & 4 it is writing to reserved memory
        if (((1 << channel) & channelMask) != 0)
        {
            volatile uint32_t* pTIMxCCMRx;

            if (channel < 2)
            {
                // Channels 1 & 2
                pTIMxCCMRx = &(timPort.CCMR1);
            }
            else
            {
                // Channels 3 & 4
                pTIMxCCMRx = &(timPort.CCMR2);
            }

            // PWM Mode configuration
            // First, disable the CCR
            timPort.CCER &= ~(TIM_CCER_CC1E << (channel * 4));
            // Second, clear the entire Mode Register section
            *pTIMxCCMRx &= ~(0x00FF << ((channel & 1) * 8));
            // Select the Polarity of the PWM
            if (((1 << channel) & invertedMask) != 0)
            {
                // "Inverted" = Active LOW
                timPort.CCER |= (TIM_CCER_CC1P << (channel * 4));
            }
            else
            {
                // "Normal" = Active HIGH
                timPort.CCER &= ~(TIM_CCER_CC1P << (channel * 4));
            }
            // Start with the Timer channel in Output "Forced-Inactive" mode,
            // and with Preload Enabled.
            // As multiple PWMs may share the same Timer, we turn it ON and leave it ON.
            // Enabled/Disable is by setting TIM_CCMRx_OCxM to PWM Mode 1/Forced-Inactive
            *pTIMxCCMRx |= (TIM_CCMR1_OC1PE | (4 << BIT_POSN(TIM_CCMR1_OC1M))) << ((channel & 1) * 8);
            // Set the duty cycle to 0 for now
            *(&timPort.CCR1 + channel) = 0;

            // Set the Capture Compare Enable Bit
            timPort.CCER |= TIM_CCER_CC1E << (channel * 4);
        }
    }

    // Force an update to load our ARR and Pre-Scalar shadow registers for the first time
    timPort.EGR = TIM_EGR_UG;

    // As multiple PWMs may share the same Timer, we turn it ON and leave it ON.
    // Enable/Disable is by setting the timer channel to Forced-Inactive/PWM1.
    // Also, configure so that only counter overflow/underflow generates an update interrupt.
    timPort.CR1 |= (TIM_CR1_CEN | TIM_CR1_URS);

    // Advanced Control Timers, TIM1 (TIM8 and TIM20 not currently supported), Main Output Enable
    if (port == Port::TIM1)
    {
        timPort.BDTR |= TIM_BDTR_MOE;
    }
}

/// Enable the selected channel. channel can be 1-4, which needs to be mapped to our index
/// @see PWMDriver::Enable()
///
bool STM32F3xxPWMDriver::Enable(uint16_t channel, bool enable)
{
    if ((channel < 1) || (4 < channel) || (((1 << (channel - 1)) & _ChannelMask) == 0))
    {
        // Illegal Channel - abort and signal failure
        _status = ErrorNo::ErrorIllegal;
        return false;
    }

    uint_fast16_t channelIndex = channel - 1;
    TIMRegisters& timPort = _timBase;

    volatile uint32_t* pTIMxCCMRx;

    if (channelIndex < 2)
    {
        pTIMxCCMRx = &(timPort.CCMR1);
    }
    else
    {
        pTIMxCCMRx = &(timPort.CCMR2);
    }

    // As multiple PWMs may share the same Timer, we turn it ON and leave it ON.
    // Enable/Disable is by setting the timer channel to Forced-Inactive/PWM1

    // First, disable the CCR
    timPort.CCER &= ~(TIM_CCER_CC1E << (channelIndex * 4));
    // Second, clear the CCMR OCxM Mode bits
    *pTIMxCCMRx &= ~(TIM_CCMR1_OC1M << ((channelIndex & 1) * 8));
    if (enable)
    {
        // PWM Mode 1
        *pTIMxCCMRx |= (6 << BIT_POSN(TIM_CCMR1_OC1M)) << ((channelIndex & 1) * 8);
    }
    else
    {
        // Forced Inactive Mode
        *pTIMxCCMRx |= (4 << BIT_POSN(TIM_CCMR1_OC1M)) << ((channelIndex & 1) * 8);
    }
    // Re-enable the CCR
    timPort.CCER |= TIM_CCER_CC1E << (channelIndex * 4);

    _status = ErrorNo::ErrorOK;
    return true;
}

/// Set the frequency for a selected PWM channel. Note that this will affect all
/// channels on the same timer.
/// @see PWMDriver::SetFrequency()
///
bool STM32F3xxPWMDriver::SetFrequency(uint32_t hertz)
{
    if ((hertz < MinFrequencyLimit) || (MaxFrequencyLimit < hertz) || (hertz > _pclk / 1000))
    {
        // Illegal Frequency - abort and signal failure
        _status = ErrorNo::ErrorIllegal;
        return false;
    }

    TIMRegisters& timPort = _timBase;
    // Start with our existing Prescaler (PSC) - which is initialised to 0 at construction...
    uint32_t newPSC = timPort.PSC;
    uint32_t newPeriod = _actualBaseFreq / hertz;

    if ((newPeriod < 1000) || (65535 < newPeriod))
    {
        // Frequency is too high or too low and we can not achieve it at current
        // counter clock frequency (CK_CNT), so we need to change the prescaler value (PSC)
        // Aim for an ARR of 10000 as that gives a decent combo of Frequency range and
        // Duty Cycle resolution. By my count, it gives a Frequency range of roughly a factor
        // of 10-ish in both directions...
        if (_pclk >= (10000 * hertz))
        {
            newPSC = (_pclk / (10000 * hertz)) - 1;
        }
        else
        {
            // Fall-back to minimum Prescaler for highest frequency support
            newPSC = 0;
        }
        newPeriod = (_pclk / (newPSC + 1)) / hertz;
    }
    if ((1000 <= newPeriod) && (newPeriod <= 65535))
    {
        // All good! Make it so (but only if something's changed)...
        if ((newPeriod != (timPort.ARR + 1)) || (timPort.PSC != newPSC))
        {
            // Set the new PSC (even tho' it may not have changed)
            timPort.PSC = newPSC;
            _actualBaseFreq = _pclk / (newPSC + 1);
            // Set the new ARR (which actually sets the Frequency)
            // It will be loaded into the shadow register at the next UEV (on the next
            // counter overflow/underflow)
            timPort.ARR = newPeriod - 1;

            // Maintain same duty cycle for all channels used on this timer
            for (uint_fast16_t channelIndex = 0; channelIndex < _NumChannelsPerTimer; channelIndex++)
            {
                if (((1 << channelIndex) & _ChannelMask) != 0)
                {
                    uint32_t periodVal = (newPeriod * _dutyCycles[channelIndex]) / BaseFSD;

                    // Update the CCR - it will be loaded into the shadow register at the next UEV (on the next
                    // counter overflow/underflow)
                    *(&timPort.CCR1 + channelIndex) = periodVal;
                }
            }
        }
        _status = ErrorNo::ErrorOK;
        return true;
    }
    // Else - Illegal Frequency - abort and signal failure
    _status = ErrorNo::ErrorIllegal;
    return false;
}

/// Set the duty cycle for a selected PWM channel.
/// @see PWMDriver::SetDutyCycle()
///
bool STM32F3xxPWMDriver::SetDutyCycle(uint16_t channel, uint16_t dutyCycle)
{
    if ((channel < 1) || (4 < channel) || (((1 << (channel - 1)) & _ChannelMask) == 0))
    {
        // Illegal Channel - abort and signal failure
        _status = ErrorNo::ErrorIllegal;
        return false;
    }

    uint_fast16_t channelIndex = channel - 1;
    TIMRegisters& timPort = _timBase;
    uint32_t periodVal = ((timPort.ARR + 1) * dutyCycle) / BaseFSD;

    // Update the CCR - it will be loaded into the shadow register at the next UEV (on the next
    // counter overflow/underflow)
    *(&timPort.CCR1 + channelIndex) = periodVal;
    // Record the new Duty Cycle for any changes in Frequency
    _dutyCycles[channelIndex] = dutyCycle;

    _status = ErrorNo::ErrorOK;
    return true;
}
