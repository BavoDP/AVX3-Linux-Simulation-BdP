/// Win32 implementation of the PCA9532 combined PWM/GPIO Driver.
/// It masquerades as BOTH a Win32 GPIO Driver AND a Win32 PWM Driver.
/// It is initialized like a Win32 GPIO Driver.
///
#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/PWMDriver.h"
#include "HJHAL/Extensions/Win32PWMDataHandler.h"
#include "HJHAL/Extensions/Win32GPIODriver.h"


// Types
namespace HamJet {
namespace Drivers
{
/// Interface to the PCA9532 combined PWM/GPIO implementation.
///
class Win32PCA9532PWMGPIODriver : public PWMDriver, public Win32GPIODriver
{
public:
    /// Win32PCA9532PWMGPIODriver Constructor
    ///
    /// @param  port        The port number for the GPIO driver
    /// @param  pconfigs    Array of specific pin configurations to use
    /// @param  nconfigs    Number of elements in pconfigs
    /// @param  dataHandler GPIO data handler that serves this Driver
    ///
    Win32PCA9532PWMGPIODriver( uint16_t port, Win32Config* pconfigs, uint32_t nconfigs, Win32GPIODataHandler& dataHandler );

    /// Set-up the PWMDriver component
    ///
    /// @param  pwmPort     The port number for this PWM driver
    /// @param  ppwmPipe    Pointer to the PWM data handler
    ///
    void SetupPWMDriver( uint16_t pwmPort, Win32PWMDataHandler* ppwmPipe );

    bool Enable( uint16_t channel, bool enable ) override;
    bool SetFrequency( uint32_t hertz ) override;
    bool SetDutyCycle( uint16_t channel, uint16_t dutyCycle ) override;
    /// NOT USED in this Driver - Does nothing.
    bool Flush() override { return true; }

    /// PCA9532 is an 8-bit PWM
    uint16_t FSD() const override { return 0x00FF; }
    /// Each driver defines the maximum value
    uint32_t MaxFrequency() const override { return MaxFrequencyLimit; }
    /// PCA9532 is limited to 152 Hz
    static const uint32_t MaxFrequencyLimit = 152;

private:

    bool _enable[MaxPinsPerPort];
    uint16_t _dutyCycle[2];
    uint32_t _frequency;

    uint16_t _pwmPort;
    Win32PWMDataHandler* _ppwmPipe = nullptr;
};

}
}
