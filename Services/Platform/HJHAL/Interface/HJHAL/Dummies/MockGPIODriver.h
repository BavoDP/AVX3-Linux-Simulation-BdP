/// A mock implementation of a GPIODriver for use in unit tests.
///
/// @file   MockGPIODriver.h
/// @date   8/12/2017
///

#ifndef __MOCKGPIODRIVER_H__
#define __MOCKGPIODRIVER_H__

#include <stdint.h>

#include "HJHAL/GPIODriver.h"

namespace HamJet {
namespace Drivers
{
class MockGPIODriver : public GPIODriver
{
public:
    MockGPIODriver();

    /// @see GPIODriver::Reinitialise
    ///
    // Do nothing
    bool Reinitialise() override { return true; }

    /// @see GPIODriver::Read
    ///
    bool Read( uint32_t pin, bool& reading ) override;

    /// @see GPIODriver::Write
    ///
    bool Write( uint32_t pin, bool active ) override;

    /// @see GPIODriver::Write
    ///
    bool WriteMultiple( const uint32_t* ppins, const bool* pstates, uint32_t count ) override;

    /// @see GPIODriver::Toggle
    ///
    bool Toggle( uint32_t pin );

    /// @see GPIODriver::PortCapacity
    ///
    uint32_t PortCapacity() const override;

    /// Return the maximum number (capacity) of Pins per Port for this Device.
    ///
    /// @return         Maximum number (capacity) of Pins per Port
    ///
    uint32_t PinCapacity() const override;

private:
    // Set to the same as an STM32F4 driver
    bool _pins[16];
};

} // namespace Drivers
} // namespace HamJet

#endif //__MOCKGPIODRIVER_H__
