/// STM32F3xx implementation of GPIO Driver.
///
/// @file   STM32F3xxGPIODriver.cpp
/// @date   09/03/2015
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/STM32F3xxGPIODriver.h"
// Our own wrapper that provides access to Rowley-Associates-supplied uP Definition
#include "HJ_STM32F3xx.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"

#include "HJDataUtilities/BitArithmetic.h"


// Defines
// Un-define Rowley's Port mapping as it interferes with our nice Port enum
#undef GPIOA
#undef GPIOB
#undef GPIOC
#undef GPIOD
#undef GPIOE
#undef GPIOF

using HamJet::Drivers::STM32F3xxGPIODriver;


/// STM32F3xxGPIODriver Constructor
///
STM32F3xxGPIODriver::STM32F3xxGPIODriver(enum Port port, GPIODriver::Config* pconfigs, uint32_t nconfigs)
    : _ioBase(*(struct GPIORegisters*)port)
{
    uint32_t bit = 0;
    switch (port)
    {
    case Port::GPIOA:
        bit = RCC_AHBENR_GPIOAEN;
        break;
    case Port::GPIOB:
        bit = RCC_AHBENR_GPIOBEN;
        break;
    case Port::GPIOC:
        bit = RCC_AHBENR_GPIOCEN;
        break;
    case Port::GPIOD:
        bit = RCC_AHBENR_GPIODEN;
        break;
    case Port::GPIOE:
        bit = RCC_AHBENR_GPIOEEN;
        break;
    case Port::GPIOF:
        bit = RCC_AHBENR_GPIOFEN;
        break;
    default:
        _DEBUG_ASSERT_(false);
        break;
    }
    // Enable & RESET the Port
    RCC->AHBENR |= bit;
    RCC->AHBRSTR |= bit;
    RCC->AHBRSTR &= ~bit;

    // Initialise pins
    _TRACE_ASSERT_(nconfigs <= MaxPinsPerPort);
    for (uint32_t pin = 0; pin < nconfigs; pin++)
    {
        Config config = pconfigs[pin];

        // First, set-up the Alternate Function (if any)
        if ((config & Config::Type) == Config::TypeAlternate)
        {
            uint32_t func = (config & Config::Alternate) >> BIT_POSN<uint16_t>(Config::Alternate);
            _ioBase.AFR[pin / 8] &= ~(GPIO_AFRL_AFRL0 << ((pin % 8) * 4));
            _ioBase.AFR[pin / 8] |= func  << ((pin % 8) * 4);
        }
        // Now set-up the Initial State
        if ((config & Config::Initial) == Config::InitialHigh)
        {
            _ioBase.ODR |= (1 << pin);
        }
        else
        {
            _ioBase.ODR &= ~(1 << pin);
        }
        // Now set-up the Mode Type
        if ((config & Config::Mode) == Config::ModeOpenDrain)
        {
            _ioBase.OTYPER |= (1 << pin);
        }
        else
        {
            _ioBase.OTYPER &= ~(1 << pin);
        }
        // Next configure the Pull-Up and Pull-Down
        _ioBase.PUPDR &= ~(GPIO_PUPDR_PUPDR0 << (pin * 2));
        if ((config & Config::Pull) == Config::PullUp)
        {
            _ioBase.PUPDR |= 0x1 << (pin * 2);
        }
        else if ((config & Config::Pull) == Config::PullDown)
        {
            _ioBase.PUPDR |= 0x2 << (pin * 2);
        }
        else // Pull None
        {
            // We've already cleared it to 'b00'
        }
        // Next configure the Output Speed
        _ioBase.OSPEEDR &= ~(GPIO_OSPEEDER_OSPEEDR0 << (pin * 2));
        if ((config & Config::Speed) == Config::SpeedHigh)
        {
            _ioBase.OSPEEDR |= 0x3 << (pin * 2);
        }
        else if ((config & Config::Speed) == Config::SpeedFast)
        {
            // STM32F3xx does not have a 'Fast Speed' option
            _DEBUG_ASSERT_(false);
        }
        else if ((config & Config::Speed) == Config::SpeedMedium)
        {
            _ioBase.OSPEEDR |= 0x1 << (pin * 2);
        }
        else // SpeedLow
        {
            // We've already cleared it to 'b00'
        }

        // Finally - Set the Type
        // Do this LAST (after any specific mode has been configured)
        uint32_t type = 0;
        if ((config & Config::Type) == Config::TypeOutput)
        {
            type = 1;
        }
        else if ((config & Config::Type) == Config::TypeAlternate)
        {
            type = 2;
        }
        else if ((config & Config::Type) == Config::TypeAnalog)
        {
            type = 3;
        }
        else if ((config & Config::Type) == Config::TypeInput)
        {
            // Leave as 'Input'
        }
        else
        {
            // Unknown or unset type
            _DEBUG_ASSERT_(false);
            _status = ErrorNo::ErrorIllegal;
        }
        _ioBase.MODER = (_ioBase.MODER & ~(GPIO_MODER_MODER0 << (pin * 2))) | (type << (pin * 2));
    }
}

/// @see GPIODriver::Reinitialise()
///
bool STM32F3xxGPIODriver::Reinitialise()
{
    _DEBUG_ASSERT_INFO_( false, "Not Implemented!");
    return false;
}

/// @see GPIODriver::Read()
///
bool STM32F3xxGPIODriver::Read(uint32_t pin, bool& reading)
{
    _DEBUG_ASSERT_(pin < MaxPinsPerPort);
    if (pin < MaxPinsPerPort)
    {
        reading = ((_ioBase.IDR & (1 << pin)) != 0);
        _status = ErrorNo::ErrorOK;
        return true;
    }
    _status = ErrorNo::ErrorIllegal;
    return false;
}

/// @see GPIODriver::Write()
///
bool STM32F3xxGPIODriver::Write(uint32_t pin, bool active)
{
    _DEBUG_ASSERT_(pin < MaxPinsPerPort);
    if (pin < MaxPinsPerPort)
    {
        if (active)
        {
            // "BSRRL" = BSy = Bit Set y
            _ioBase.BSRR = (1 << pin);
        }
        else
        {
            // "BSRRH" = BRy = Bit Reset y
            _ioBase.BSRR = (1 << (pin + 16));
        }
        _status = ErrorNo::ErrorOK;
        return true;
    }
    _status = ErrorNo::ErrorIllegal;
    return false;
}

bool STM32F3xxGPIODriver::WriteMultiple( const uint32_t* ppins, const bool* pstates, uint32_t count )
{
    bool success = true;
    for ( uint32_t i = 0; i < count; i++ )
    {
        if ( !Write( ppins[i], pstates[i] ) )
        {
            success = false;
        }
    }
    return success;
}

/// @see GPIODriver::Toggle()
///
bool STM32F3xxGPIODriver::Toggle(uint32_t pin)
{
    _DEBUG_ASSERT_(pin < MaxPinsPerPort);
    if (pin < MaxPinsPerPort)
    {
        _ioBase.ODR ^= (1 << pin);
        _status = ErrorNo::ErrorOK;
        return true;
    }
    _status = ErrorNo::ErrorIllegal;
    return false;
}
