/// An FRAM over SPI Non-Volatile storage driver such as the Fujitsu MB85RS1MT.
/// Implements the NVDriver interface.
///
/// FRAM was originally developed by Ramtron, and was mostly fabricated by Fujitsu
/// until 2010, at which point Fujitsu started making their own.
/// Therefore all external FRAM chips currently (2016) have the same op-codes
/// and interface. This means we can have a single FRAMNVDriver for whatever chips
/// we decide to use, as long as the interface doesn't change.
///

// Includes
#include "HJHAL/FRAMNVDriver.h"
#include "HJHAL/uPDriver.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"

#include "HamRTime/Math/Math.h"

#include <cstring>

// Defines

// Types


// External data

// Local data

// Constant data
// op-codes used for:
// Fujitsu MB85RSxxx
// RamTron/Cypress FM25xxxx
//
namespace
{
    const uint8_t CommandWREN = 0x06;
    const uint8_t CommandWRDI = 0x04;
    const uint8_t CommandRDSR = 0x05;
    const uint8_t CommandWRSR = 0x01;
    const uint8_t CommandREAD = 0x03;
    const uint8_t CommandWRITE = 0x02;

// Extra codes for larger chips like the MB85RS1MT: For reference, not used
    const uint8_t CommandDEVID = 0x9F;
    const uint8_t CommandFAST = 0x0B;
    const uint8_t CommandSleep = 0xB9;

// The value that calls to Erase set the bytes to
    const uint8_t EraseValue = 0x00;
}

// Global data

// Macros

// External Functions

// Local Functions

// Class Implementation
using namespace HamJet::Drivers;
using namespace HamJet::RTE::Math;

/// FRAMNVDriver Constructor
///
FRAMNVDriver::FRAMNVDriver( uint32_t capacity, SPIMasterDriver& spi,
                            GPIODriver& csPort, uint32_t csPin,
                            GPIODriver& wpPort, uint32_t wpPin ) :
    _spiDriver(spi),
    _csPortDriver(csPort), _CSPin(csPin),
    _Capacity(capacity),
    _spiTransactionCompleteCallback( this, &FRAMNVDriver::SPITransactionComplete ),
    _spiTransactionComplete( false ),
    _spiTransactionResult( false ),
    _wpPortDriver(wpPort), _WPPin(wpPin)
{

    // This driver assumes 8 bit data length
    _TRACE_ASSERT_( _spiDriver.DataLength() == 8 );

    // We could configure the status register here, but the startup values are fine
    // Just make sure the starting state is deselected
    (void)_csPortDriver.Write( _CSPin, true );

    // Calculate the number of address bytes we will be required to send
    // such that it is the minimum number of whole bytes that can hold the number of bits required
    // to hold the largest address, as defined by the capacity.
    uint32_t numAddressBits = LogBase2<uint32_t>( _Capacity );
    _numAddressBytes = Ceil<uint32_t>( numAddressBits, 8 );

    /// Note: This may call a more complete implementation in an inheriting class!
    (void)CheckDevice();
}

uint32_t FRAMNVDriver::Erase(uint32_t address, uint32_t count)
{
    uint32_t bytesErased = 0;
    // StartWrite will return false if we're attempting to access an invalid address.
    if ( StartWrite( address ) )
    {
        // If we hit the end of the storage the chip will happily keep writing from the start again
        // We don't want this.
        if ( (address + count) > _Capacity )
        {
            count = _Capacity - address;
        }

        // PENDING - This is quite slow for large counts - it would be much faster
        // to use the DMAed TX interface, but that requires a buffer to be allocated -
        // either by us (in which case we need to decide on a maximum count) or by the
        // caller.
        while (bytesErased < count)
        {
            _spiDriver.Tx( EraseValue );
            bytesErased++;
        }
    }
    EndOperation();
    return bytesErased;
}

uint32_t FRAMNVDriver::Write( uint32_t address, const uint8_t* pbuffer, uint32_t count )
{
    uint32_t bytesWritten = 0;
    // StartWrite will return false if we're attempting to access an invalid address.
    if ( StartWrite( address ) )
    {
        // If we hit the end of the storage the chip will happily keep writing from the start again
        // We don't want this.
        if ( (address + count) > _Capacity )
        {
            count = _Capacity - address;
        }

        _spiTransactionComplete = false;
        _spiTransactionResult = false;
        if ( _spiDriver.Tx( pbuffer, count, &_spiTransactionCompleteCallback ) )
        {
            WaitForSPI();
        }
        bytesWritten = _spiTransactionResult ? count : 0;
    }
    EndOperation();
    return bytesWritten;
}

uint32_t FRAMNVDriver::Read( uint32_t address, uint8_t* pbuffer, uint32_t count )
{
    uint32_t bytesRead = 0;
    // StartRead will return false if we're attempting to access an invalid address.
    if ( StartRead(address) )
    {
        // If we hit the end of the storage the chip will happily keep reading from the start again
        // We don't want this.
        if ( (address + count) > _Capacity )
        {
            count = _Capacity - address;
        }

        _spiTransactionComplete = false;
        _spiTransactionResult = false;
        if ( _spiDriver.Rx( pbuffer, count, &_spiTransactionCompleteCallback ) )
        {
            WaitForSPI();
        }
        bytesRead = _spiTransactionResult ? count : 0;
    }

    EndOperation();
    return bytesRead;
}

bool FRAMNVDriver::Verify( uint32_t address, const uint8_t* pbuffer, uint32_t count )
{
    for ( uint32_t i = 0; i < count; i += _VerifyBufferSize )
    {
        uint32_t toRead = Min<uint32_t>( count - i, _VerifyBufferSize );
        // PENDING - A speed optimisation may be possible here by using two buffers
        // and verifying one buffer while the other is being read.
        uint32_t bytesRead = Read( address + i, _verifyBuffer, toRead );
        if ( bytesRead != toRead )
        {
            return false;
        }
        if ( memcmp( pbuffer + i, _verifyBuffer, bytesRead ) != 0 )
        {
            return false;
        }
    }
    return true;
}

bool FRAMNVDriver::CheckDevice()
{
    // No device independent way to check the device.
    _status = ErrorNo::ErrorOK;
    return true;
}

bool FRAMNVDriver::StartWrite(uint32_t address)
{
    bool success = false;
    if ( address >= _Capacity )
    {
        // Don't do anything if the address is bad
        _DEBUG_ASSERT_(false);
        success = false;
    }
    else
    {
        // Turn off hardware write protection and Select the chip
        if ( _wpPortDriver.Write( _WPPin, true ) && _csPortDriver.Write( _CSPin, false ) )
        {
            // Send the WREN command
            _spiDriver.Tx( CommandWREN );
             // Reselect the chip
            (void)_csPortDriver.Write( _CSPin, true );
            if ( _csPortDriver.Write( _CSPin, false ) )
            {
                // Start the write command running, the chip will keep writing until we deselect it
                _spiDriver.Tx( CommandWRITE );

                for (uint8_t i=0; i<_numAddressBytes; i++)
                {
                    // Note we've already protected against too large addresses
                    // So it's safe to mask with FF instead of the actual number of bits
                    // Send the address bytes MSB first
                    uint8_t byteToSend = _numAddressBytes - i - 1;
                    uint8_t addressByte = (address >> (byteToSend * 8)) & 0xFF;
                    _spiDriver.Tx( addressByte );
                }
                success = true;
            }
        }
    }
    return success;
}

bool FRAMNVDriver::StartRead(uint32_t address)
{
    bool success = false;
    if ( address >= _Capacity )
    {
        // Don't do anything if the address is bad
        _DEBUG_ASSERT_(false);
        success = false;
    }
    else
    {
        // Make sure write protection is on and Select the chip
        (void)_wpPortDriver.Write( _WPPin, false );
        if ( _csPortDriver.Write( _CSPin, false ) )
        {
            // Start the read command running, the chip will keep writing until we deselect it
            _spiDriver.Tx( CommandREAD );
            for (uint8_t i=0; i<_numAddressBytes; i++)
            {
                // Note we've already protected against too large addresses
                // So it's safe to mask with FF instead of the actual number of bits
                // Send the address bytes MSB first
                uint8_t byteToSend = _numAddressBytes - i - 1;
                uint8_t addressByte = (address >> (byteToSend * 8)) & 0xFF;
                _spiDriver.Tx( addressByte );
            }
            success = true;
        }
    }
    return success;
}

void FRAMNVDriver::EndOperation()
{
    // Deselect the chip to end the operation
    (void)_csPortDriver.Write(_CSPin, true);
    // Reselect to reconfigure
    (void)_csPortDriver.Write(_CSPin, false);
    // Send the WRDI command to disable writing
    _spiDriver.Tx(CommandWRDI);
    // Deselect the chip to end reconfigure
    (void)_csPortDriver.Write(_CSPin, true);
    // Turn on hardware write protection
    (void)_wpPortDriver.Write(_WPPin, false);
}

void FRAMNVDriver::SPITransactionComplete( bool success )
{
    _spiTransactionResult = success;
    _spiTransactionComplete = true;
}

void FRAMNVDriver::WaitForSPI()
{
    // How long to wait for a transaction to timeout, in microseconds.
    // AVX3 uses 512 byte blocks, which take around 0.25 ms to transfer on SPI, so a timeout of 0.5 ms seems reasonable.
    // We implement this as an actual timeout not a simple "count out" as in some other drivers because this is relatively
    // long so we want to be quite precise about how long we wait, which is hard to do in code that may be called from
    // a low priority task (e.g. CommandTask) and on different micros with different clock speeds.
    const uint16_t TransactionTimeout = 500;
    static_assert( TransactionTimeout < INT16_MAX,
                   "Wrapping behaviour assumes TransactionTimeout < INT16_MAX" );

    auto& uPDriver = uPDriver::Instance();

    // Note that this may wrap at UINT16_MAX for certain values of GetTickCount.
    // But that's OK, because the timer will also wrap at the same point.
    uint16_t timeout = uPDriver.GetTickCount() + TransactionTimeout;

    while ( ( static_cast<int16_t>( timeout - uPDriver.GetTickCount() ) >= 0 ) &&
            !_spiTransactionComplete )
    {
    }
}