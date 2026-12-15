/// Driver for the USART-based TLC5971 PWM chip.
/// It masquerades as a PWM Driver.
///
///

#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/PWMDriver.h"
#include "HJHAL/USARTDriver.h"
#include "HJHAL/GPIODriver.h"

#include "HamRTime/Collections/BitArray.h"

// Defines

// Types
namespace HamJet {
namespace Drivers
{
    /// TLC PWM Driver.
    class TLC5971PWMDriver : public PWMDriver
    {
    public:
        /// Constructor for the TLC5971 PWM driver. Implements a PWM driver over a USART.
        ///
        /// @param pusart           A pointer to the usart driver connected to the chip.
        /// @param penPortDriver    A pointer to the GPIO driver controlling the port on which the Enable pin is
        /// @param enPin            The pin number of the enable pin that enables the device
        /// @param chipCount        The number of chips that are daisy-chained together
        ///
        TLC5971PWMDriver( HamJet::Drivers::USARTDriver* pusart, GPIODriver* penPortDriver, uint32_t enPin, uint8_t chipCount );

        /// @see PWMDriver::Enable
        ///
        /// The TLC5971 driver has 12 channels, 0 to 11, for each chip
        ///
        bool Enable(uint16_t channel, bool enable) override;

        /// @see PWMDriver::SetFrequency
        ///
        bool SetFrequency(uint32_t hertz) override;

        /// @see PWMDriver::SetDutyCycle
        ///
        /// The TLC5971 driver has 12 channels, 0 to 11, for each chip
        ///
        bool SetDutyCycle(uint16_t channel, uint16_t dutyCycle) override;

        /// See PWMDriver::Flush
        ///
        bool Flush() override;

        /// Get the FSD value of this type of PWM.
        /// TLC5971 is a 16-bit PWM.
        /// @see    PWMDriver::FSD()
        ///
        uint16_t FSD() const override { return 0xFFFF; }

        /// Each driver defines the maximum value
        uint32_t MaxFrequency() const override { return MaxFrequencyLimit; }
        /// Frequency of TLC5971 cannot be changed
        static const uint32_t MaxFrequencyLimit = MinFrequencyLimit;

    private:
        /// Send the control bytes to the chip filtered by the _enMask
        ///
        bool SendControlBytes();

        USARTDriver* _pusartDriver;
        GPIODriver* _penPortDriver;
        uint32_t _enPin;

        static const uint8_t _nHeaderBytes = 4;
        // The TLC5971 driver has 12 channels, 0 to 11, for each chip
        static const uint8_t _nChannels = 12;
        // control header + 16 bits per channel
        static const uint8_t _nControlBytes = _nHeaderBytes + ( 2 * _nChannels );

        class ControlBytes
        {
        public:
            ControlBytes();

            uint8_t Bytes[_nControlBytes];
            // A mask of which channels are enabled. Size must be > nChannels!
            HamJet::RTE::Collections::BitArray16 EnMask;
        };

        // Memory reservation to avoid needing to use 'new'
        static const uint8_t _MaxChipCount = 5;
        ControlBytes _chips[_MaxChipCount];

        uint8_t _chipCount;

    };

}
}