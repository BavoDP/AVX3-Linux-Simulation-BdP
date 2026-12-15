/// Win32 implementation of Pulse In Driver.
///


#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/PulseInDriver.h"
#include "HJHAL/Extensions/Win32PulseInDataHandler.h"


// Types
namespace HamJet {
namespace Drivers
{
    /// Interface to the PWM implementation.
    ///
    class Win32PulseInDriver : public PulseInDriver
    {
    public:
        /// Win32Driver Constructor
        ///
        Win32PulseInDriver( uint32_t port, Win32PulseInDataHandler& dataHandler );

        /// See PulseInDriver::Frequency
        ///
        bool Frequency( uint32_t channel, uint32_t& frequency ) override;

        /// See PulseInDriver::DutyCycle
        ///
        bool DutyCycle( uint32_t channel, uint16_t& dutyCycle ) override;

        /// This is a 16-bit Pulse In
        uint16_t FSD() const override { return 0xFFFF; }

    private:
        uint32_t _port;

        Win32PulseInDataHandler& _dataHandler;

    };

}
}