/// STM32F3xx implementation of PulseOut Driver.
/// Initially based off STM32F1xxPulseOutDriver.cpp which was written for BA2

// Includes
#include "HJHAL/Extensions/STM32F3xxPulseOutDriver.h"

// Our own wrapper that provides access to Rowley-Associates-supplied uP Definition
#include "HJ_STM32F3xx.h"
// Access to the Clock Driver for setting frequencies and bit-rates
#include "HJHAL/Extensions/STM32F3xxuPClockDriver.h"
#include "HJDataUtilities/BitArithmetic.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/OSAL.h"
#include "HamRTime/Math/Math.h"

// Defines
// Un-define Rowley's Port mapping as it interferes with our nice Port enums
#undef TIM15
#undef TIM16
#undef TIM17

#undef GPIOA
#undef GPIOB
#undef GPIOC
#undef GPIOD
#undef GPIOE

using HamJet::Drivers::STM32F3xxPulseOutDriver;
using HamJet::RTE::OSAL;
using namespace HamJet::RTE::Math;

// Types

// External data

// Local data
STM32F3xxPulseOutDriver* STM32F3xxPulseOutDriver::_pinstances[];

// Use 360000 as the default as it is PCLK1 / 100, which gives us the count requirement for 100Hz
uint32_t STM32F3xxPulseOutDriver::_tickleTime = 360000;

// Constant data

// Global data

// Macros

// External Functions

extern "C"
{
// 'C' ISR Vectors
void TIM15_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    if (STM32F3xxPulseOutDriver::Instance(0) != nullptr)
    {
        STM32F3xxPulseOutDriver::Instance(0)->ISRMatch();
    }
    else
    {
        // Pulse out not set up for this timer
        _DEBUG_ASSERT_(false);
    }
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(TIM15_IRQHandler, TIM15_ISR)

void TIM16_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    if (STM32F3xxPulseOutDriver::Instance(1) != nullptr)
    {
        STM32F3xxPulseOutDriver::Instance(1)->ISRMatch();
    }
    else
    {
        // Pulse out not set up for this timer
        _DEBUG_ASSERT_(false);
    }
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(TIM16_IRQHandler, TIM16_ISR)

void TIM17_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    if (STM32F3xxPulseOutDriver::Instance(2) != nullptr)
    {
        STM32F3xxPulseOutDriver::Instance(2)->ISRMatch();
    }
    else
    {
        // Pulse out not set up for this timer
        _DEBUG_ASSERT_(false);
    }
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(TIM17_IRQHandler, TIM17_ISR)
}


// Local Functions

// Class Implementation

STM32F3xxPulseOutDriver::STM32F3xxPulseOutDriver( enum STM32F3xxGPIODriver::Port gpioPort, enum TIMPort timPort,
                                                  uint_fast8_t gpioPinNumber, bool isInverted ) :
    _ioBase( *(struct GPIORegisters*)gpioPort ),
    _timBase( *(struct TIMRegisters*)timPort ),
    _gpioPin( gpioPinNumber ),
    _isInverted( isInverted )
{
    switch (timPort)
    {
        case TIMPort::TIM15:
        // Enable and reset timer for PulseOut output
            RCC->APB2ENR |= RCC_APB2ENR_TIM15EN;
            RCC->APB2RSTR = RCC_APB2RSTR_TIM15RST;
            RCC->APB2RSTR = 0;
            break;
        case TIMPort::TIM16:
        // Enable and reset timer for PulseOut output
            RCC->APB2ENR |= RCC_APB2ENR_TIM16EN;
            RCC->APB2RSTR = RCC_APB2RSTR_TIM16RST;
            RCC->APB2RSTR = 0;
            break;
        case TIMPort::TIM17:
        // Enable and reset timer for PulseOut output
            RCC->APB2ENR |= RCC_APB2ENR_TIM17EN;
            RCC->APB2RSTR = RCC_APB2RSTR_TIM17RST;
            RCC->APB2RSTR = 0;
            break;
        default:
            _DEBUG_ASSERT_(false);
            break;
    }

    // Enable Interrupts,
    _timBase.DIER = TIM_DIER_CC1IE;

    switch (timPort)
    {
        case TIMPort::TIM15:
            // Enable IRQ Channel
            NVIC_SetPriority(TIM15_IRQn, NVIC_EncodePriority(NVIC_GetPriorityGrouping(), _PrePriority, _SubPriority));
            NVIC_EnableIRQ(TIM15_IRQn);
            // Generate pointer for ISR
            _pinstances[0] = this;
            break;
        case TIMPort::TIM16:
            // Enable IRQ Channel
            NVIC_SetPriority(TIM16_IRQn, NVIC_EncodePriority(NVIC_GetPriorityGrouping(), _PrePriority, _SubPriority));
            NVIC_EnableIRQ(TIM16_IRQn);
            // Generate pointer for ISR
            _pinstances[1] = this;
            break;
        case TIMPort::TIM17:
            // Enable IRQ Channel
            NVIC_SetPriority(TIM17_IRQn, NVIC_EncodePriority(NVIC_GetPriorityGrouping(), _PrePriority, _SubPriority));
            NVIC_EnableIRQ(TIM17_IRQn);
            // Generate pointer for ISR
            _pinstances[2] = this;
            break;
        default:
            _DEBUG_ASSERT_(false);
            break;
    }

    // Set the default sequence
    SetSequence();

    ISRMatch();

    _timBase.CR1 = TIM_CR1_CEN;
}


bool STM32F3xxPulseOutDriver::SetFrequency( int32_t milliHertz )
{
    // If no freq value is given, assume that we want to keep the frequency the same as it was
    if (milliHertz == INT32_MAX)
    {
        milliHertz = _frequency;
    }
    _DEBUG_ASSERT_(_sequenceLength > 0);

    uPClockDriver* pclockDriver = STM32F3xxuPClockDriver::GetInstance();
    uint32_t apbPrescaler = (RCC->CFGR & RCC_CFGR_PPRE2) >> BIT_POSN(RCC_CFGR_PPRE2);

    // If apbPrescaler is 0b0xx then the prescaler is 1
    // We need clock as a uint64_t as we're about to multiply it and then divide it by UINT32_MAX
    uint64_t clock = 0;
    if ((apbPrescaler >> 2) == 0)
    {
        clock = static_cast<uint64_t>( pclockDriver->GetClock(STM32F3xxuPClockDriver::ClockId::PCLK2) );
    }
    else
    {
        // Any prescaler other than 1 multiplies pclk by 2
        clock = static_cast<uint64_t>( pclockDriver->GetClock(STM32F3xxuPClockDriver::ClockId::PCLK2) ) * 2;
    }

    _tickleTime = clock / 100;
    uint32_t minimumFrequency = clock * 1000 * _sequenceMaximum / UINT32_MAX / _sequenceLength;

    if ( ( milliHertz == 0 ) ||
          ( HamJet::RTE::Math::Abs( milliHertz ) < minimumFrequency ) )
    {
        _stopped = true;
        _sequenceScale = 0;
    }
    else
    {
        _sequenceScale = ((clock * 10 * 1000 / HamJet::RTE::Math::Abs(milliHertz * _sequenceLength)) + 5)/10;
        _stopped = (_sequenceScale < (_TimeCompensation+_TimeCompensation/2) );
    }

    if ( _stopped )
    {
        _frequency = 0;
    }
    else
    {
        if (milliHertz != _frequency)
        {
            _frequency = milliHertz;

            // Interrupt the current time interval if the RPM is a lot faster.
            uint32_t reducedtime = _sequenceScale * _sequenceMaximum;

            _remainingTime -= _timBase.CNT * _timBase.PSC + (_timBase.PSC>>1);

            if (_remainingTime > reducedtime)
            {
                _remainingTime = reducedtime;
            }
            // Otherwise, the _remainingTime remains the same - no else statement required

            SetNextISR();
        }
        // No else statement required as this means Frequency has already been set correctly
    }

    return !_stopped;
}


bool STM32F3xxPulseOutDriver::SetSequence(const uint16_t* psequence, uint_fast8_t sequenceLength)
{
    // These if statements are to account for the default values
    // If default values are given, the sequence and number of pulses will remain the same as previous
    // Hence, no else statement required
    if (psequence != nullptr)
    {
        _pulseCount = HamJet::RTE::Math::Min(sequenceLength, _MaxSequenceLength);
        for (uint_fast8_t i = 0; i < _pulseCount; i++)
        {
            _sequence[i] = psequence[i];
        }

        _DEBUG_ASSERT_(sequenceLength >= 2);
    }

    // Add up sequence length to help with scaling later
    _sequenceLength = 0;
    _sequenceMaximum = 0;

    for (uint_fast8_t t = 0; t < _pulseCount; t++)
    {
        _sequenceLength += _sequence[t];

        if (psequence[t] > _sequenceMaximum)
        {
            _sequenceMaximum = _sequence[t];
        }
        // No else statement required as no change to SequenceMaximum otherwise
    }
    return true;
}

void STM32F3xxPulseOutDriver::Step()
{
    // Increment or Decrement and wrap counter
    if (_frequency > 0)
    {
        _count++;
        if ( _count >= _pulseCount )
        {
            _count = 0;
        }
        // No else statement required as Count continues to count up
    }
    else
    {
        _count--;
        if ( _count < 0)
        {
            _count = _pulseCount-1;
        }
        // No else statement required as Count continues to count down
    }

    // Set output pin (Absolute Method)
    // No else statement required as no need to turn on the pulse out if stopped
    if (!_stopped)
    {
        // If count is an odd number => inactive state
        if ( _count & 0x01 )
        {
            // SET the Pin IF Inverted, otherwise RESET the Pin
            _ioBase.BSRR = 1 << ( _isInverted ? _gpioPin : ( _gpioPin + 16 ) );
        }
        // If count is an even number => active state)
        else
        {
            // RESET the Pin IF Inverted, otherwise SET the Pin
            _ioBase.BSRR = 1 << ( _isInverted ? ( _gpioPin + 16 ) : _gpioPin );
        }
    }

    // Reload timer
    if (_sequence && !_stopped)
    {
        _remainingTime = _sequenceScale * _sequence[_count];
    }
    else
    {
        // 100 Hz Tickle time
        _remainingTime = _tickleTime;
    }
}

void STM32F3xxPulseOutDriver::SetNextISR()
{
    if (_remainingTime > UINT16_MAX)
    {
        uint16_t remainingTimeSquareRoot = SquareRoot(_remainingTime);
        _timBase.PSC = remainingTimeSquareRoot;
        _timBase.CCR1 = remainingTimeSquareRoot;
        _timBase.CNT = 0;
    }
    else
    {
        _timBase.PSC = 0;
        _timBase.CCR1 = (uint16_t) _remainingTime - _TimeCompensation;
        _timBase.CNT = 0;
    }
    // Update registers
    _timBase.EGR |= 1 << BIT_POSN(TIM_EGR_UG);
}


void STM32F3xxPulseOutDriver::ISRMatch()
{
    Step();
    SetNextISR();
    _timBase.SR = 0;
}
