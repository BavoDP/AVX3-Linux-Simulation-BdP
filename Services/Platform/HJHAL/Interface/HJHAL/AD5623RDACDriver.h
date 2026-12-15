/// Analog Devices AD5623R DAC Driver.
///
/// SPI controlled dual channel, 12-bit voltage digital-to-analog converter.
///
/// Note: This could quite easily be extended to a AD56x3RDACDriver which
///       could handle 12/14/16-bit resolutions.
///
/// @file   AD5623RDACDriver.h
/// @date   31/05/2016
///

#ifndef __AD5623RDACDRIVER_H__
#define __AD5623RDACDRIVER_H__

// Includes
#include <stdint.h>

#include "HJHAL/DACDriver.h"
#include "HJHAL/SPIMasterDriver.h"
#include "HJHAL/GPIODriver.h"

// Defines

// Types

namespace HamJet {
namespace Drivers
{
    class AD5623RDACDriver : public DACDriver
    {
    public:
        enum Config : uint16_t
        {
            ExternalReference = 0x0000,
            InternalReference = 0x0001,
            Reference         = 0x0001,
            
            SynchronousMode   = 0x0000,
            AsynchronousMode  = 0x0002,
            Mode              = 0x0002,

            DefaultConfig = ExternalReference + SynchronousMode
        };

        /// Initialises the driver
        AD5623RDACDriver(enum Config config, SPIMasterDriver* pspi, GPIODriver* csPort, uint32_t csPin);

        void Enable(uint16_t channel, bool enable) override;
        void Set(uint16_t channel, uint16_t value) override;
        void Flush() override;
        uint16_t FSD() override { return 0x0FFF; }

        static const uint32_t ChannelCapacity = 2;

    private:
        enum Config _config;
        SPIMasterDriver* _pspi;
        GPIODriver* _pcsPort;
        uint32_t _csPin;
        uint8_t _disabledChannels;
        
        void SendCommand(uint32_t command);

        /// Initialise the chip.
        /// Called every time a command is sent, so that the DAC
        /// is always using the correct config
        ///
        /// PENDING: Do we have a preferred name for this function?
        ///
        void Initialise();
    };
}
}

// Global data

// Macros

// Functions

#endif // __AD5623RDACDRIVER_H__
