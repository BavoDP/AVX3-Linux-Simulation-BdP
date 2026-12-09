/// STM32F4xx implementation of External Interrupt Driver.
///
/// @file   STM32F4xxExternalInterruptDriver.cpp
/// @date   19/07/2018
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/STM32F4xxExternalInterruptDriver.h"
#include "HJHAL/Extensions/STM32F4xxGPIODriver.h"
#include "HJHAL/Extensions/STM32F4xxuPDriver.h"
// Our own wrapper that provides access to Rowley-Associates-supplied uP Definition
#include "HJ_STM32F4xx.h"

#include "HJDataUtilities/BitArithmetic.h"

#include "HamRTime/OSAL.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace HamJet::RTE;

using HamJet::Drivers::STM32F4xxExternalInterruptDriver;


// Defines

// Constant Data

// Map EXTIx to an IRQ Vector (used for enabling and configuring IRQs in the NVIC)
const uint8_t STM32F4xxExternalInterruptDriver::_IRQVectorMap[] =
{
    EXTI0_IRQn, EXTI1_IRQn, EXTI2_IRQn, EXTI3_IRQn, EXTI4_IRQn,
    EXTI9_5_IRQn, EXTI9_5_IRQn, EXTI9_5_IRQn, EXTI9_5_IRQn, EXTI9_5_IRQn,
    EXTI15_10_IRQn, EXTI15_10_IRQn, EXTI15_10_IRQn, EXTI15_10_IRQn, EXTI15_10_IRQn, EXTI15_10_IRQn
};


// Global Data
STM32F4xxExternalInterruptDriver* STM32F4xxExternalInterruptDriver::pEXTI;


// External Functions

extern "C"
{
// 'C' ISR Vectors

void EXTI0_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    // CLEAR the Monitoring
    EXTI->PR = (1 << 0);
    if ( STM32F4xxExternalInterruptDriver::pEXTI->pCallbacks[0] != nullptr )
    {
        // Call the Function
        (*(STM32F4xxExternalInterruptDriver::pEXTI->pCallbacks[0]))(0);
    }
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(EXTI0_IRQHandler, EXTI0_ISR)

void EXTI1_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    // CLEAR the Monitoring
    EXTI->PR = (1 << 1);
    if ( STM32F4xxExternalInterruptDriver::pEXTI->pCallbacks[1] != nullptr )
    {
        // Call the Function
        (*(STM32F4xxExternalInterruptDriver::pEXTI->pCallbacks[1]))(1);
    }
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(EXTI1_IRQHandler, EXTI1_ISR)

void EXTI2_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    // CLEAR the Monitoring
    EXTI->PR = (1 << 2);
    if ( STM32F4xxExternalInterruptDriver::pEXTI->pCallbacks[2] != nullptr )
    {
        // Call the Function
        (*(STM32F4xxExternalInterruptDriver::pEXTI->pCallbacks[2]))(2);
    }
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(EXTI2_IRQHandler, EXTI2_ISR)

void EXTI3_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    // CLEAR the Monitoring
    EXTI->PR = (1 << 3);
    if ( STM32F4xxExternalInterruptDriver::pEXTI->pCallbacks[3] != nullptr )
    {
        // Call the Function
        (*(STM32F4xxExternalInterruptDriver::pEXTI->pCallbacks[3]))(3);
    }
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(EXTI3_IRQHandler, EXTI3_ISR)

void EXTI4_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    // CLEAR the Monitoring
    EXTI->PR = (1 << 4);
    if ( STM32F4xxExternalInterruptDriver::pEXTI->pCallbacks[4] != nullptr )
    {
        // Call the Function
        (*(STM32F4xxExternalInterruptDriver::pEXTI->pCallbacks[4]))(4);
    }
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(EXTI4_IRQHandler, EXTI4_ISR)

void EXTI9_5_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    for (uint_fast8_t i = 5; i <= 9; i++)
    {
        if ( ((EXTI->PR & (1 << i)) != 0) )
        {
            // CLEAR the Monitoring
            EXTI->PR = (1 << i);
            if ( STM32F4xxExternalInterruptDriver::pEXTI->pCallbacks[i] != nullptr )
            {
                // Call the Function
                (*(STM32F4xxExternalInterruptDriver::pEXTI->pCallbacks[i]))(i);
            }
        }
    }
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(EXTI9_5_IRQHandler, EXTI9_5_ISR)

void EXTI15_10_ISR(void)
{
    // This is needed 'cos of nested interrupts
    OSAL::EnterISR();
    for (uint_fast8_t i = 10; i <= 15; i++)
    {
        if ( (EXTI->PR & (1 << i)) != 0 )
        {
            // CLEAR the Monitoring
            EXTI->PR = (1 << i);
            if ( STM32F4xxExternalInterruptDriver::pEXTI->pCallbacks[i] != nullptr )
            {
                // Call the Function
                (*(STM32F4xxExternalInterruptDriver::pEXTI->pCallbacks[i]))(i);
            }
        }
    }
    OSAL::ExitISR();
}
// Match this function to the weak symbol in 'STM32_Startup.s'
CREATE_ALIAS(EXTI15_10_IRQHandler, EXTI15_10_ISR)

}


// Class Implementation

/// STM32F4xxExternalInterruptDriver Constructor
///
STM32F4xxExternalInterruptDriver::STM32F4xxExternalInterruptDriver( Config* pconfigs, uint32_t nconfigs )
    : pCallbacks{ nullptr }
{
    // pCallbacks is null-initialised by C++ above, but we need to explicitly initialise these...
    for ( uint_fast8_t i = 0; i < MaxExternalInterrupts; i++ )
    {
        _ports[i] = UINT8_MAX;
    }
    _TRACE_ASSERT_( pEXTI == nullptr );
    pEXTI = this;

    for ( uint_fast8_t i = 0; i < nconfigs; i++ )
    {
        uint_fast16_t port = (pconfigs[i] & Config::PortMask) >> BIT_POSN<uint16_t>(Config::PortMask);
        uint_fast16_t channel = (pconfigs[i] & Config::PinMask) >> BIT_POSN<uint16_t>(Config::PinMask);
        _TRACE_ASSERT_( channel < MaxExternalInterrupts );
        _TRACE_ASSERT_( port < STM32F4xxGPIODriver::MaxPorts );

        // Configure appropriate EXTICR
        SYSCFG->EXTICR[channel / 4] = ( SYSCFG->EXTICR[channel / 4] & ~(0x000F << ((channel % 4) * 4)) ) | (port << ((channel % 4) * 4));

        // Record the Port for use with Read()
        _ports[channel] = port;

        // Configure Edge triggering
        if ( (pconfigs[i] & Config::FallingEdge) != 0 )
        {
            EXTI->FTSR |= (1 << channel);
        }
        else
        {
            EXTI->FTSR &= ~( 1 << channel );
        }
        if ( (pconfigs[i] & Config::RisingEdge) != 0 )
        {
            EXTI->RTSR |= (1 << channel);
        }
        else
        {
            EXTI->RTSR &= ~( 1 << channel );
        }
        // MASK the Interrupt for starters...
        EXTI->IMR &= ~(1 << channel);
        // CLEAR the Monitoring
        EXTI->PR = (1 << channel);
    }
}


bool STM32F4xxExternalInterruptDriver::Read( uint32_t channel, bool& reading ) const
{
    if ( (channel < MaxExternalInterrupts) && (_ports[channel] < STM32F4xxGPIODriver::MaxPorts) )
    {
        reading = ( (GPIO_Indexed[_ports[channel]].GPIO.IDR & (1 << channel)) != 0 );
        return true;
    }
    return false;
}

bool STM32F4xxExternalInterruptDriver::Arm( uint32_t channel, const ExternalInterruptFunctor& function )
{
    if ( channel < MaxExternalInterrupts )
    {
        pCallbacks[channel] = &(function);

         // MASK the Interrupt for starters...
        EXTI->IMR &= ~(1 << channel);
        // CLEAR the Monitoring
        EXTI->PR = (1 << channel);

        // Enable the NVIC (Interrupt is MASKED)
        NVIC_EnableIRQ( (IRQn_Type)_IRQVectorMap[channel] );

        // UNMASK the Interrupt
        EXTI->IMR |= (1 << channel);

        return true;
    }
    return false;
}

bool STM32F4xxExternalInterruptDriver::Disarm( uint32_t channel )
{
    if ( channel < MaxExternalInterrupts )
    {
        // MASK the Interrupt
        EXTI->IMR &= ~(1 << channel);
        // CLEAR the Monitoring
        EXTI->PR = (1 << channel);

        // Disable the NVIC (Interrupt is MASKED)
        NVIC_DisableIRQ( (IRQn_Type)_IRQVectorMap[channel] );

        pCallbacks[channel] = nullptr;

        return true;
    }
    return false;
}


void STM32F4xxExternalInterruptDriver::SetIRQPriority( uint32_t channel, uint8_t preemptionPriority, uint8_t subPriority )
{
    if ( channel < MaxExternalInterrupts )
    {
        NVIC_SetPriority( (IRQn_Type)_IRQVectorMap[channel], NVIC_EncodePriority(STM32F4xxuPDriver::NVICPriorityGrouping, preemptionPriority, subPriority));
    }
}
