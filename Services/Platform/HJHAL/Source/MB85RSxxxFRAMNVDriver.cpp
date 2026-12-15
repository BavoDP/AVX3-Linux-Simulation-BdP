/// An FRAM over SPI Non-Volatile storage driver such as the Fujitsu MB85RS1MT.
/// Implements the NVDriver::DeviceID for MB85RSxxx devices for which such an operation is possible.
///
/// @file   MB85RSxxxFRAMNVDriver.h
/// @date   20/04/2017
///

// Includes
#include "HJHAL/MB85RSxxxFRAMNVDriver.h"

// Defines

// Types

// External data

// Local data

// Constant data
// op-codes used for larger chips like the MB85RS1MT:
static const uint8_t CommandRDID = 0x9F;
static const uint8_t CommandFAST = 0x0B;
static const uint8_t CommandSleep = 0xB9;

// Global data

// Macros

// External Functions

// Local Functions

// Class Implementation
using namespace HamJet::Drivers;
/// MB85RSxxxFRAMNVDriver Constructor
///
MB85RSxxxFRAMNVDriver::MB85RSxxxFRAMNVDriver( uint32_t capacity, SPIMasterDriver& spi,
                                              GPIODriver& csPort, uint32_t csPin,
                                              GPIODriver& wpPort, uint32_t wpPin ) :
    FRAMNVDriver( capacity, spi, csPort, csPin, wpPort, wpPin )
{
}

bool MB85RSxxxFRAMNVDriver::CheckDevice()
{
    // Larger MB85RSxxx chips support the RDID command
    // If we want to use smaller ones we may need a different driver...
    _status = ErrorNo::ErrorOK;
    // Select the chip
    if ( _csPortDriver.Write( _CSPin, false ) )
    {
        // Start the RDID command
        _spiDriver.Tx( CommandRDID );

        // We expect 1 byte of Manufacturer ID, followed by 1 byte continuation code, 0x7F, then 2 bytes of product ID
        const uint8_t ExpectedManufacturer = 0x04; // Fujitsu
        const uint8_t ContinueCode = 0x7F;
        const uint8_t UnknownProductID0 = 0x00;
        uint8_t ExpectedProductID0 = UnknownProductID0;
        switch ( _Capacity )
        {
            // PENDING: Add more capacities here when we need them
            case 131072:
                // 1MT
                ExpectedProductID0 = 0x27;
                break;
            default:
                // We don't know the code for this capacity
                // Accept any product ID code as valid
                ExpectedProductID0 = 0x00;
                break;
        }
        const uint8_t ExpectedProductID1Code = 0x03; // MB85RSxxx

        uint8_t manufacturerID = _spiDriver.Rx();
        if (manufacturerID != ExpectedManufacturer)
        {
            // Different manufacturer than expected
            _status = ErrorNo::ErrorDevice;
        }

        uint8_t continueByte = _spiDriver.Rx();
        if ( continueByte != ContinueCode )
        {
            // Couldn't read device ID
            _status = ErrorNo::ErrorDevice;
        }

        uint8_t productID0 = _spiDriver.Rx();
        if ( ( ExpectedProductID0 != UnknownProductID0 ) && ( productID0 != ExpectedProductID0 ) )
        {
            // Different capacity than expected
            _status = ErrorNo::ErrorDevice;
        }

        uint8_t productID1 = _spiDriver.Rx();
        if ( productID1 != ExpectedProductID1Code )
        {
            // Different device than expected
            _status = ErrorNo::ErrorDevice;
        }
    }
    else
    {
        // Couldn't select the chip
        _status = ErrorNo::ErrorDevice;
    }
    // Deselect the chip to end the operation
    (void)_csPortDriver.Write(_CSPin, true);

    return ( _status == ErrorNo::ErrorOK );
}