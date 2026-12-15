/// Analog Devices AD514x Potentiometer Driver.
///
/// SPI/I2C controlled single/dual-channel 256-position non-volatile digital potentiometer.
///

#pragma once

// Includes
#include <stdint.h>

#include "HJDataUtilities/BitArithmetic.h"

#include "HJHAL/PotentiometerDriver.h"
#include "HJHAL/SPIMasterDriver.h"
#include "HJHAL/I2CMasterDriver.h"
#include "HJHAL/GPIODriver.h"


// Defines

// Types

namespace HamJet {
namespace Drivers
{
    class AD514xPotentiometerDriver : public PotentiometerDriver
    {
    public:
        enum Device : uint16_t
        {
            // The _MaximumChannelCapacity value should be updated if the supported devices change
            // Encode the FSD and channel capacity in the device name
            //AD5121 = 0x7F01, Not currently supported
            //AD5122 = 0x7F02, Not currently supported
            //AD5123 = 0x7F04, Not currently supported
            //AD5124 = 0x7F04, Not currently supported

            AD5141 = 0xFF01,
            AD5142 = 0xFF02,
            //AD5143 = 0xFF04, Not currently supported
            //AD5144 = 0xFF04, Not currently supported

            DeviceFSD = 0xFF00,
            DeviceChannelCapacity = 0x00FF,

            DefaultDevice = AD5141
        };

        /// Initialises the SPI-based Driver
        AD514xPotentiometerDriver( enum Device device, SPIMasterDriver& spi, GPIODriver& csPort, uint_fast8_t csPin );

        /// Initialises the I2C-based Driver
        AD514xPotentiometerDriver( enum Device device, I2CMasterDriver& i2c, uint16_t i2cAddress );

        bool Enable( uint16_t channel, bool enable ) override;
        bool Set( uint16_t channel, uint16_t value ) override;
        bool Commit( uint16_t channel, uint16_t value ) override;
        void Flush() override;
        uint16_t FSD() const override
        {
            return ( (_Device & DeviceFSD) >> BIT_POSN<uint16_t>(DeviceFSD) );
        }
        uint32_t ChannelCapacity() const override
        {
           return (uint32_t)( (_Device & DeviceChannelCapacity) >> BIT_POSN<uint16_t>(DeviceChannelCapacity) );
        }

    private:
        // This value should be updated if the supported devices change
        static constexpr uint8_t _MaximumChannelCapacity = 2;

        SPIMasterDriver* _pspi;
        GPIODriver* _pcsPort;
        I2CMasterDriver* _pi2c;
        const uint16_t _I2CAddress;
        const uint8_t _CSPin;
        uint8_t _disabledChannels;
        const enum Device _Device = DefaultDevice;

        bool Write( uint16_t command );
        bool Read( uint16_t command, uint16_t& response );
    };
}
}
// namespace HamJet::Drivers


// Global data

// Macros

// Functions
