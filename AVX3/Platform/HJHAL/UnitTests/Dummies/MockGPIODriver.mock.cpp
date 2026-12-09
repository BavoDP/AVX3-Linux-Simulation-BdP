/// A mock implementation of a GPIODriver for use in unit tests.
///
/// @file   MockGPIODriver.cpp
/// @date   8/12/2017
///

#include "HJHAL/Dummies/MockGPIODriver.h"
#include "HamRTime/Macros.h"

HamJet::Drivers::MockGPIODriver::MockGPIODriver()
{}

bool HamJet::Drivers::MockGPIODriver::Read( uint32_t pin, bool & reading )
{
    if (pin < PinCapacity())
    {
        reading = _pins[pin];
        return true;
    }
    else
    {
        return false;
    }
}

bool HamJet::Drivers::MockGPIODriver::Write( uint32_t pin, bool active )
{
    if (pin < PinCapacity())
    {
        _pins[pin] = active;
        return true;
    }
    else
    {
        return false;
    }
}

bool HamJet::Drivers::MockGPIODriver::WriteMultiple( const uint32_t* ppins, const bool* pstates, uint32_t count )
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

bool HamJet::Drivers::MockGPIODriver::Toggle( uint32_t pin )
{
    if (pin < PinCapacity())
    {
        _pins[pin] = !_pins[pin];
        return true;
    }
    else
    {
        return false;
    }
}

uint32_t HamJet::Drivers::MockGPIODriver::PortCapacity() const
{
    // Set to the same as an STM32F4 driver
    return 9;
}

uint32_t HamJet::Drivers::MockGPIODriver::PinCapacity() const
{
    return NUM_ELEMS(_pins);
}
