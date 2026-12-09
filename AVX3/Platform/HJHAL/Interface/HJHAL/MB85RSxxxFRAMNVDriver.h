/// An FRAM over SPI Non-Volatile storage driver such as the Fujitsu MB85RS1MT.
/// Implements the NVDriver::DeviceID for MB85RSxxx devices for which such an operation is possible.
///

#pragma once

// Includes
#include "FRAMNVDriver.h"

// Defines

// Types
namespace HamJet::Drivers
{
    class MB85RSxxxFRAMNVDriver : public FRAMNVDriver
    {
    public:
        /// Create an FRAM NV driver that uses an SPI MB85RSxxx device.
        /// Note that the SPI driver must be configured for
        /// datalength = 8, and
        /// clockmode = 0 or 3
        ///
        /// @param  capacity            The capacity, in bytes, of the FRAM device
        /// @param  spi                 SPI peripheral device driver
        /// @param  csPort              GPIO Port driver for the IO pin
        ///                             connected to the devices /SS line
        /// @param  csPin               The Chip Select pin channel
        /// @param  wpPort              GPIO Port driver for the IO pin
        ///                             connected to the devices /WP line
        /// @param  wpPin               The Write Protect pin channel
        ///
        MB85RSxxxFRAMNVDriver( uint32_t capacity, SPIMasterDriver& spi,
                               GPIODriver& csPort, uint32_t csPin,
                               GPIODriver& wpPort, uint32_t wpPin );

        /// @see NVDriver::CheckDevice
        ///
        /// This function will return false if the device ID doesn't match an MB85RSxxx FRAM device.
        /// This function will return false if the capacity given is of a known device,
        /// and the device ID doesn't match.
        /// If the capacity given doesn't match a known device, it won't check the capacity and will return true.
        /// The currently known devices are:
        /// MB85RS1MT
        ///
        bool CheckDevice() override;

    };


    // Global data

    // Macros

    // Functions

}
// namespace HamJet::Drivers
