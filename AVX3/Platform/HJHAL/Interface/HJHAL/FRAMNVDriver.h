/// An FRAM over SPI Non-Volatile storage driver such as the Fujitsu MB85RS1MT.
/// Implements the NVDriver interface.
///
/// FRAM was originally developed by Ramtron, and was mostly fabricated by Fujitsu
/// until 2010, at which point Fujitsu started making their own.
/// Therefore all external FRAM chips currently (2016) have the same op-codes
/// and interface. This means we can have a single FRAMNVDriver for whatever chips
/// we decide to use, as long as the interface doesn't change.
///

#pragma once

// Includes
#include "NVDriver.h"
#include "SPIMasterDriver.h"
#include "GPIODriver.h"

// Defines

// Types
namespace HamJet::Drivers
{
    class FRAMNVDriver : public NVDriver
    {
    public:
        /// Create an FRAM NV driver that uses an SPI device.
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
        FRAMNVDriver( uint32_t capacity, SPIMasterDriver& spi, GPIODriver& csPort, uint32_t csPin,
                      GPIODriver& wpPort, uint32_t wpPin );

        /// @see NVDriver::Erase
        ///
        uint32_t Erase( uint32_t address, uint32_t count ) override;

        /// @see NVDriver::Write
        ///
        uint32_t Write( uint32_t address, const uint8_t* pbuffer, uint32_t count ) override;

        /// @see NVDriver::Read
        ///
        uint32_t Read( uint32_t address, uint8_t* pbuffer, uint32_t count )  override;

        /// @see NVDriver::Verify
        ///
        bool Verify( uint32_t address, const uint8_t* pbuffer, uint32_t count ) override;

        /// @see NVDriver::Capacity
        ///
        uint32_t Capacity() const override { return _Capacity; }

        /// @see NVDriver::CheckDevice
        ///
        /// This base implementation has no way to check the device, so it will always return true.
        /// It is up to device specific implementations to implement a better check if possible.
        ///
        bool CheckDevice() override;

    protected:
        // These are needed for chipset specific overrides of CheckDevice
        SPIMasterDriver& _spiDriver;
        GPIODriver& _csPortDriver;
        const uint32_t _CSPin;
        const uint32_t _Capacity;

    private:
        /// Start a write from a certain address
        /// @return false on failure
        ///
        bool StartWrite(uint32_t address);

        /// Start a read from a certain address
        /// @return false on failure
        ///
        bool StartRead(uint32_t address);

        /// Reset all access and end the current write if applicable
        /// Called after finishing a read or write operation
        ///
        void EndOperation();


        /// Wait for an SPI transaction to complete, with a timeout
        ///
        void WaitForSPI();

        /// SPI transaction complete callback, passed to the DMA to
        /// call on completion of the transer
        ///
        void SPITransactionComplete( bool success );

        HamJet::RTE::Patterns::Functor<FRAMNVDriver, void, bool> _spiTransactionCompleteCallback;

        // These need to be marked volatile as we expect them to be updated from an ISR
        // whilst another thread is blocked waiting on _spiTransactionComplete
        volatile bool _spiTransactionComplete;
        volatile bool _spiTransactionResult;

        GPIODriver& _wpPortDriver;
        const uint32_t _WPPin;

        uint32_t _numAddressBytes;

        static constexpr uint32_t _VerifyBufferSize = 32;
        // A small buffer used when verifying writes. We could create this on the stack,
        // however the stack may be placed in DATA_SRAM (CCM) which cannot be accessed by DMA.
        // Our HAL code gen currently places all drivers in .bss in the normal RAM, so allocating
        // it as a class member is safe.
        uint8_t _verifyBuffer[_VerifyBufferSize];

    };


    // Global data

    // Macros

    // Functions

}
// namespace HamJet::Drivers