/// Interface to a Non-Volatile storage device (e.g. EEPROM, FLASH, etc).
///

#pragma once

// Includes
#include <stdint.h>
#include "HamRTime/ErrorNo.h"

// Defines
namespace HamJet::Drivers
{
// Types

/// Interface to a Non-Volatile storage device (e.g. EEPROM, FLASH, etc).
///
class NVDriver
{
public:

    /// Initialises the status of this driver
    NVDriver() : _status( ErrorNotInitialised ) {}

    /// Erase a number of bytes starting at the given address.
    /// In the case of memory with sectors this may erase more than
    /// requested.
    ///
    /// @param  address     The Address to start the erase
    /// @param  count       The number of bytes to erase
    ///
    /// @return             The number of bytes actually erased.
    ///
    virtual uint32_t Erase(uint32_t address, uint32_t count) = 0;

    /// Write a block of data to the device. The data to be written
    /// may cross sector boundaries if any.
    /// WARNING - Some implementations may use DMA to write the data,
    ///           so pdata must point to a memory location accessible by DMA
    ///           (i.e. on STM32 F4, not in DATA_SRAM and on the F3, not in CCM_RAM).
    ///
    /// @param  address     The Address to start the write
    /// @param  pbuffer     The data to write
    /// @param  count       The size of the data in bytes
    ///
    /// @return             The number of bytes actually written
    ///
    virtual uint32_t Write(uint32_t address, const uint8_t* pbuffer, uint32_t count) = 0;

    /// Read data from the device into an array
    /// WARNING - Some implementations may use DMA to read the data,
    ///           so pdata must point to a memory location accessible by DMA
    ///           (i.e. on STM32 F4, not in DATA_SRAM and on the F3, not in CCM_RAM).
    ///
    /// @param  address     The address to read from
    /// @param  pbuffer     A pointer to an array in which the data will be stored
    /// @param  count       Size of the data in bytes to access
    ///
    /// @return             The number of bytes read from storage and placed into pbuffer
    ///
    virtual uint32_t Read(uint32_t address, uint8_t* pbuffer, uint32_t count) = 0;

    /// Verify data read from the device against expected data
    ///
    /// @param  address     The address to read from
    /// @param  pbuffer     A pointer to an array containing the expected data
    /// @param  count       Size of the data in bytes to verify
    ///
    /// @return             True if the data on the device matches the data in pbuffer,
    ///                     false otherwise
    ///
    virtual bool Verify(uint32_t address, const uint8_t* pbuffer, uint32_t count) = 0;

    /// Get the total capacity of the device.
    ///
    /// @return             Total storage size in bytes
    ///
    virtual uint32_t Capacity() const = 0;

    /// Check the status of the Non-Volatile storage device.
    /// If possible it will set the Status of the device depending on the outcome.
    ///
    /// @return            True if the device is OK, false otherwise
    ///
    virtual bool CheckDevice() = 0;

    /// Get the status of the device.
    ///
    ErrorNo Status() const { return _status; }

protected:
    ErrorNo _status;

};


// Global data

// Macros

// Functions

}
// namespace HamJet::Drivers