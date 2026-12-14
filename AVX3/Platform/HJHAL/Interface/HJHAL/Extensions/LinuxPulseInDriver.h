/// Linux implementation of Pulse In Driver.
///


#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/PulseInDriver.h"
#include "HJHAL/Extensions/LinuxPulseInDataHandler.h"


// Types
namespace HamJet {
namespace Drivers
{
    /// Interface to the PWM implementation.
    ///
    class LinuxPulseInDriver : public PulseInDriver
    {
    public:
        /// LinuxDriver Constructor
        ///
        LinuxPulseInDriver( uint32_t port, LinuxPulseInDataHandler& dataHandler );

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

        LinuxPulseInDataHandler& _dataHandler;

    };

}
}