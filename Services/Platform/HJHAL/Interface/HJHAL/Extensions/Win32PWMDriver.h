/// Win32 implementation of PWM Driver.
///

// Includes
#include <stdint.h>

#include "HJHAL/PWMDriver.h"
#include "HJHAL/Extensions/Win32PWMDataHandler.h"

#pragma once

// Types
namespace HamJet {
namespace Drivers
{
/// Interface to the PWM implementation.
///
class Win32PWMDriver : public PWMDriver
{
public:
    /// Win32PWMDriver Constructor
    ///
    /// @param  port        The port number for this PWM driver
    /// @param  dataHandler PWM data handler that serves this Driver
    ///
    Win32PWMDriver( uint16_t port, Win32PWMDataHandler& dataHandler );

    bool Enable( uint16_t channel, bool enable ) override;
    bool SetFrequency( uint32_t hertz ) override;
    bool SetDutyCycle( uint16_t channel, uint16_t dutyCycle ) override;

    bool Frequency( uint16_t channel, uint32_t& frequency ) override;
    bool DutyCycle( uint16_t channel, uint16_t& dutyCycle ) override;

    /// NOT USED in this Driver - Does nothing.
    bool Flush() override { return true; }

    /// This is a 16-bit PWM
    uint16_t FSD() const override { return 0xFFFF; }
    /// Each driver defines the maximum value
    uint32_t MaxFrequency() const override { return MaxFrequencyLimit; }
    /// Set whatever the frick you want. Win32 doesn't care.
    static const uint32_t MaxFrequencyLimit = UINT32_MAX;

private:

    // We need to keep track of the settings as we have to send the whole setting
    // when we update any one field.
    struct Setting
    {
        bool Enabled;
        uint16_t DutyCycle;
    };

    // We need 41 channels for a BIU
    static const uint_fast8_t _MaxChannels = 50;
    Setting _settings[_MaxChannels];
    uint16_t _frequency;

    uint16_t _port;
    Win32PWMDataHandler& _dataHandler;
};

}
}