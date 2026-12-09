/// Base class definition for SPI Master Driver.
///
#pragma once

// Includes
#include <stdint.h>
#include "HamRTime/Patterns/Functor.h"


// Defines

// Types

/// Generic SPI driver interface.  The actual implementation is made
/// available elsewhere.
///
namespace HamJet::Drivers
{
    class SPIMasterDriver
    {
    public:
        /// Bit-flags of Configuration options for SPI. Presented as an Enum.
        enum Config : uint16_t
        {
            // Configures the SPI Word Length
            DataBits4               = 0x0003,
            DataBits5               = 0x0004,
            DataBits6               = 0x0005,
            DataBits7               = 0x0006,
            DataBits8               = 0x0007,
            DataBits9               = 0x0008,
            DataBits10              = 0x0009,
            DataBits11              = 0x000A,
            DataBits12              = 0x000B,
            DataBits13              = 0x000C,
            DataBits14              = 0x000D,
            DataBits15              = 0x000E,
            DataBits16              = 0x000F,
            DataBits                = 0x000F,

            // Configures the Endianness of the data
            MSBitFirst              = 0x0000,
            LSBitFirst              = 0x0010,
            Endianness              = 0x0010,

            // Configures the Clocking method (if any)
            ClockMode0              = 0x0000,
            ClockMode1              = 0x0020,
            ClockMode2              = 0x0040,
            ClockMode3              = 0x0060,
            ClockModeCPHA           = 0x0020,
            ClockModeCPOL           = 0x0040,
            ClockMode               = 0x0060,

            // Configures the Data Transfer method
            FullDuplex              = 0x0000,
            HalfDuplex              = 0x0080,
            RxOnlySimplex           = 0x0100,
            TxOnlySimplex           = 0x0200,
            TransferMode            = 0x0280,

            // Configures the CRC
            CRCDisabled             = 0x0000,
            CRC8Bit                 = 0x0400,
            CRC16Bit                = 0x0800,
            CRCType                 = 0x0C00,

            DefaultConfig = DataBits8 + MSBitFirst + ClockMode0 + FullDuplex + CRCDisabled
        };

        /// Currently configured length of single Data Frame transfer (in bits).
        ///
        virtual uint32_t DataLength() { return _dataLength; }

        /// Send a single piece of data through SPI and discard any received data.
        /// This function BLOCKS until the transfer is complete.
        /// All reads/writes are balanced to prevent FIFO filling.
        ///
        /// @param  data        Data to be transmitted
        ///
        virtual void Tx(uint32_t data) = 0;

        /// Start an asynchronous write of a block of data through SPI and discard any received
        /// data.
        /// NOTE that it is up to the caller to ensure the data lives long enough for the
        /// operation to complete.
        /// NOTE that the Callback function is likely to be called UNDER INTERRUPT and MUST NOT
        /// wait or block. It is intended to be used for de-asserting the CS line or starting
        /// another asynchronous operation on the same device, and should NOT do any "busy-loop"
        /// operations.
        ///
        /// @param  pdata       Pointer to data to be written
        /// @param  ndata       Number of BYTES to write
        /// @param  pcallback   Function to call on write completion. Takes a boolean as an argument
        ///                     and this indicates whether the write was successful or not.
        ///                     MUST NOT WAIT OR BLOCK! Intended to be used for de-asserting CS line.
        ///
        /// @return             True on successful start of asynchronous write, otherwise False
        ///
        virtual bool Tx(const uint8_t* pdata, uint32_t ndata,
                HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback) = 0;

        /// Receive a single piece of data through SPI.
        /// This function BLOCKS until the transfer is complete.
        /// All reads/writes are balanced to prevent FIFO filling.
        ///
        /// @param  data        Data to be transmitted
        /// @param  delay_usec  The delay to insert before reading
        ///
        /// @return             Received data (right aligned)
        ///
        virtual uint32_t Rx(uint32_t data = 0, uint16_t delay_usec = 0) = 0;

        /// Start an asynchronous read of a block of data through SPI.
        /// NOTE that no inter-data delays are possible with asynchronous reads.
        /// NOTE that the Callback function is likely to be called UNDER INTERRUPT and MUST NOT
        /// wait or block. It is intended to be used for de-asserting the CS line or starting
        /// another asynchronous operation on the same device, and should NOT do any "busy-loop"
        /// operations.
        ///
        /// @param  pdata       Pointer for data that is read
        /// @param  ndata       Number of BYTES to read
        /// @param  pcallback   Function to call on read completion. Takes a boolean as an argument
        ///                     and this indicates whether the read was successful or not.
        ///                     MUST NOT WAIT OR BLOCK! Intended to be used for de-asserting CS line.
        ///
        /// @return             True on successful start of asynchronous read, otherwise False
        ///
        virtual bool Rx(uint8_t* pdata, uint32_t ndata,
                HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback) = 0;

        /// Send and receive a single piece of data through SPI.
        /// This function BLOCKS until the transfer is complete.
        /// All reads/writes are balanced to prevent FIFO filling.
        ///
        /// @param  data        Data to be transmitted
        /// @param  delay_usec  The delay to insert between writing and reading
        ///
        /// @return             Received data (right aligned)
        ///
        virtual uint32_t TxRx(uint32_t data, uint16_t delay_usec = 0) = 0;

        /// Start an asynchronous write/read of a block of data through SPI.
        /// NOTE that the Callback function is likely to be called UNDER INTERRUPT and MUST NOT
        /// wait or block. It is intended to be used for de-asserting the CS line or starting
        /// another asynchronous operation on the same device, and should NOT do any "busy-loop"
        /// operations.
        ///
        /// @param  ptxData     Pointer to data to be written
        /// @param  prxData     Pointer for data that is read
        /// @param  ndata       Number of BYTES to write/read
        /// @param  pcallback   Function to call on operation completion. Takes a boolean as an argument
        ///                     and this indicates whether the operation was successful or not.
        ///                     MUST NOT WAIT OR BLOCK! Intended to be used for de-asserting CS line.
        ///
        /// @return             True on successful start of asynchronous operation, otherwise False
        ///
        virtual bool TxRx(const uint8_t* ptxData, uint8_t* prxData, uint32_t ndata,
                HamJet::RTE::Patterns::IFunctor1<void, bool>* pcallback) = 0;

    protected:
        /// Currently configured length of single Data Frame transfer (in bits).
        ///
        uint32_t _dataLength;
    };
}

