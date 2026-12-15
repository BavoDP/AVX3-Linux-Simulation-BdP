/// STM32F3xx implementation of GPIO Driver.
///
/// @file   STM32F3xxGPIODriver.h
/// @date   04/03/2015
///

#ifndef __STM32F3xxGPIODRIVER_H__
#define __STM32F3xxGPIODRIVER_H__

// Includes
#include <stdint.h>

#include "HJHAL/GPIODriver.h"


// Types
namespace HamJet {
namespace Drivers
{
    // Forward Declaration of GPIO Register structure.
    // We do this in this manner as the user of the Driver doesn't need to know
    // about the register structure - that's the whole point of having a Driver.
    struct GPIORegisters;

    /// Interface to the GPIO implementation.
    ///
    class STM32F3xxGPIODriver : public GPIODriver
    {
    public:
        enum class Port : uint32_t
        {
            GPIOA = 0x48000000,
            GPIOB = 0x48000400,
            GPIOC = 0x48000800,
            GPIOD = 0x48000C00,
            GPIOE = 0x48001000,
            GPIOF = 0x48001400
        };

        /// STM32F3xxGPIODriver Constructor
        ///
        /// @param  port        GPIO peripheral to use
        /// @param  pconfigs    Array of specific pin configurations to use
        /// @param  nconfigs    Number of elements in pconfigs
        ///
        STM32F3xxGPIODriver(enum Port port, GPIODriver::Config* pconfigs, uint32_t nconfigs);

        bool Reinitialise() override;
        bool Read(uint32_t pin, bool& reading) override;
        bool Write(uint32_t pin, bool active) override;
        // Not optimised in this implementation:
        bool WriteMultiple( const uint32_t* ppins, const bool* pstates, uint32_t count ) override;
        bool Toggle(uint32_t pin) override;

        uint32_t PortCapacity() const override { return MaxPorts; }
        uint32_t PinCapacity() const override { return MaxPinsPerPort; }

        /// Max number of GPIO Ports (effectively the maximum number of these Drivers that can
        /// exist simultaneously).
        /// Biggest STM32F3xx has GPIOA-H.
        static const uint32_t MaxPorts = 8;
        /// Max number of GPIO Pins per Port.
        /// STM32F3xx has 16 Pins per Port
        static const uint32_t MaxPinsPerPort = 16;

    private:
        GPIORegisters& _ioBase;
    };
}
}

#endif // __STM32F3xxGPIODRIVER_H__
