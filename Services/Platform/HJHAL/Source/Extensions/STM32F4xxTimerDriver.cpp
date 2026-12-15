/// STM32F4xx Timer Driver.
///

// Includes
#include "HJHAL/Extensions/STM32F4xxTimerDriver.h"
#include "HJHAL/Extensions/STM32F4xxuPClockDriver.h"

#include "HJ_STM32F4xx.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HJDataUtilities/BitArithmetic.h"

//// Un-define Rowley's Port mapping as it interferes with our nice Port/Channel enum
#undef TIM1
#undef TIM2
#undef TIM3
#undef TIM4
#undef TIM5
#undef TIM8
#undef TIM9
#undef TIM10
#undef TIM11
#undef TIM12
#undef TIM13
#undef TIM14

using HamJet::Drivers::STM32F4xxTimerDriver;

const uint8_t STM32F4xxTimerDriver::DMAStreamMap[][NumChannelsPerTimer] =
{
    // TIM1:x on DMA2:y
     9, 10, 14, 12,
    // TIM2:x on DMA1:y
     5,  6,  1,  7,
    // TIM3:x on DMA1:y
     4,  5,  7,  2,
    // TIM4:x on DMA1:y (NO TIM4:4 support)
     0,  3,  7, 16,
    // TIM5:x on DMA1:y
     2,  4,  0,  3,
    // TIM6 - Not available!
     16, 16, 16, 16,
    // TIM7 - Not available!
     16, 16, 16, 16,
    // TIM8:x on DMA2:y
     10, 11, 12, 15

};

const uint8_t STM32F4xxTimerDriver::DMAChannelMap[][NumChannelsPerTimer] =
{
    // TIM1:x on DMA2:y
     6,  6,  6,  6,
    // TIM2:x on DMA1:y
     3,  3,  3,  3,
    // TIM3:x on DMA1:y
     5,  5,  5,  5,
    // TIM4:x on DMA1:y
     2,  2,  2,  8,
    // TIM5:x on DMA1:y
     6,  6,  6,  6,
    // TIM6 - Not available!
     16, 16, 16, 16,
    // TIM7 - Not available!
     16, 16, 16, 16,
    // TIM8:x on DMA2:y
     7,  7,  7,  7
};

STM32F4xxTimerDriver::STM32F4xxTimerDriver( enum Port port, ErrorNo& status ) :
    _timRegisters( *( struct TIMRegisters* )port ),
    _peripheralInputFrequency( 0 )
{
    status = ConfigureClock( port ) ? ErrorNo::ErrorOK : ErrorNo::ErrorIllegal;
}

uint32_t STM32F4xxTimerDriver::PortNumber( enum Port port )
{
    switch ( port )
    {
    case Port::TIM1:
        return 1;
    case Port::TIM2:
        return 2;
    case Port::TIM3:
        return 3;
    case Port::TIM4:
        return 4;
    case Port::TIM5:
        return 5;
    case Port::TIM8:
        return 8;
    case Port::TIM9:
        return 9;
    case Port::TIM10:
        return 10;
    case Port::TIM11:
        return 11;
    case Port::TIM12:
        return 12;
    case Port::TIM13:
        return 13;
    case Port::TIM14:
        return 14;
    default:
        return 0;
    }
}

bool STM32F4xxTimerDriver::ConfigureClock( enum Port port )
{
    bool configOK = true;

    uPClockDriver* rcc = STM32F4xxuPClockDriver::GetInstance();
    bool apb2;
    uint32_t apbMask = 0;
    uint32_t apbPrescaler;

    switch ( port )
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
    case Port::TIM5:
        apbMask = RCC_APB1ENR_TIM5EN;
        apb2 = false;
        break;
    case Port::TIM8:
        apbMask = RCC_APB2ENR_TIM8EN;
        apb2 = true;
        break;
    case Port::TIM9:
        apbMask = RCC_APB2ENR_TIM9EN;
        apb2 = true;
        break;
    case Port::TIM10:
        apbMask = RCC_APB2ENR_TIM10EN;
        apb2 = true;
        break;
    case Port::TIM11:
        apbMask = RCC_APB2ENR_TIM11EN;
        apb2 = true;
        break;
    case Port::TIM12:
        apbMask = RCC_APB1ENR_TIM12EN;
        apb2 = false;
        break;
    case Port::TIM13:
        apbMask = RCC_APB1ENR_TIM13EN;
        apb2 = false;
        break;
    case Port::TIM14:
        apbMask = RCC_APB1ENR_TIM14EN;
        apb2 = false;
        break;
    default:
        // Invalid TIM register base
        _DEBUG_ASSERT_( false );
        configOK = false;
        break;
    }

    if ( apb2 )
    {
        RCC->APB2ENR |= apbMask;
        RCC->APB2RSTR = apbMask;
        RCC->APB2RSTR = 0;
        apbPrescaler = ( RCC->CFGR & RCC_CFGR_PPRE2 ) >> BIT_POSN( RCC_CFGR_PPRE2 );
        // If apbPrescaler is 0b0xx then the prescaler is 1
        if ( ( apbPrescaler >> 2 ) == 0 )
        {
            _peripheralInputFrequency = rcc->GetClock( STM32F4xxuPClockDriver::ClockId::PCLK2 );
        }
        else
        {
            // Any prescaler other than 1 multiplies pclk by 2
            _peripheralInputFrequency = rcc->GetClock( STM32F4xxuPClockDriver::ClockId::PCLK2 ) * 2;
        }
    }
    else
    {
        RCC->APB1ENR |= apbMask;
        RCC->APB1RSTR = apbMask;
        RCC->APB1RSTR = 0;
        apbPrescaler = ( RCC->CFGR & RCC_CFGR_PPRE1 ) >> BIT_POSN( RCC_CFGR_PPRE1 );
        // If apbPrescaler is 0b0xx then the prescaler is 1
        if ( ( apbPrescaler >> 2 ) == 0 )
        {
            _peripheralInputFrequency = rcc->GetClock( STM32F4xxuPClockDriver::ClockId::PCLK1 );
        }
        else
        {
            // Any prescaler other than 1 multiplies pclk by 2
            _peripheralInputFrequency = rcc->GetClock( STM32F4xxuPClockDriver::ClockId::PCLK1 ) * 2;
        }
    }

    return configOK;
}