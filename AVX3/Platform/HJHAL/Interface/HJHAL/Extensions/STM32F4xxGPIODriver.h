/// STM32F4xx implementation of GPIO Driver.
///
#pragma once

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
    class STM32F4xxGPIODriver : public GPIODriver
    {
    public:
        enum class Port : uint32_t
        {
            GPIOA = 0x40020000,
            GPIOB = 0x40020400,
            GPIOC = 0x40020800,
            GPIOD = 0x40020C00,
            GPIOE = 0x40021000,
            GPIOF = 0x40021400,
            GPIOG = 0x40021800,
            GPIOH = 0x40021C00,
            GPIOI = 0x40022000
        };

        /// STM32F4xxGPIODriver Constructor
        ///
        /// @param  port        GPIO peripheral to use
        /// @param  pconfigs    Array of specific pin configurations to use
        /// @param  nconfigs    Number of elements in pconfigs
        ///
        STM32F4xxGPIODriver(enum Port port, GPIODriver::Config* pconfigs, uint32_t nconfigs);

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
        /// STM32F4xx has GPIOA-I (NE: Not actually true, the 469II can have GPIOA-K, but the
        /// LQFP-176 configuration used only has A-I)
        static const uint32_t MaxPorts = 9;
        /// Max number of GPIO Pins per Port.
        /// STM32F4xx has 16 Pins per Port.
        static const uint32_t MaxPinsPerPort = 16;

    private:
        GPIORegisters& _ioBase;
    };
}
}