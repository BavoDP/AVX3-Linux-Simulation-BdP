/// Base class definition for UART Driver.
///
/// @file   USARTDriver.h
/// @date   09/02/2015
///

#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/Blocking/Event.h"
#include "USARTDriverDiagnostics.h"


// Types

namespace HamJet {
namespace Drivers
{
    /// Generic UART driver interface. The actual implementation is made
    /// available elsewhere.
    ///
    class USARTDriver : public USARTDriverDiagnostics
    {
    public:

        /// Bit-flags of Configuration options. Presented as an Enum.
        enum Config : uint16_t
        {
            // Configures the USART Word Length, Stop Bits, and Parity
            DataBits8               = 0x0000,
            DataBits7               = 0x0001,
            DataBits9               = 0x0002,
            DataBits                = 0x0003,

            StopBits1               = 0x0000,
            StopBits1Half           = 0x0004,
            StopBits2               = 0x0008,
            StopBitsHalf            = 0x000C,
            StopBits                = 0x000C,

            ParityOff               = 0x0000,
            ParityEven              = 0x0010,
            ParityOdd               = 0x0020,
            Parity                  = 0x0030,

            // Configures the Endianness of the data
            LSBitFirst              = 0x0000,
            MSBitFirst              = 0x0040,
            Endianness              = 0x0040,

            // Configures the Clocking method
            AsynchronousMode        = 0x0000,
            SynchronousMode         = 0x0800,
            Mode                    = 0x0800,

            // Configures the Clocking Mode
            ClockMode0              = 0x0000,
            ClockMode1              = 0x0100,
            ClockMode2              = 0x0200,
            ClockMode3              = 0x0300,
            ClockModeCPHA           = 0x0100,
            ClockModeCPOL           = 0x0200,
            ClockMode               = 0x0300,

            ClockLastBit            = 0x0400,

            // Configures the Data Transfer method
            FullDuplex              = 0x0000,
            HalfDuplex              = 0x3000,
            RxOnlySimplex           = 0x1000,
            TxOnlySimplex           = 0x2000,
            TransferMode            = 0x3000,

            DefaultConfig = DataBits8 + StopBits1 + ParityOff + LSBitFirst
                        + AsynchronousMode + FullDuplex
        };


        /// Sets up the basic Event interface and initialises all of the
        /// counters on this driver.
        /// @param prxEvent     Pointer to ISettable object used to notify of
        ///                     received Data - may be 'nullptr'
        ///
        USARTDriver(HamJet::RTE::Blocking::ISettable* prxEvent) :
            _prxEvent(prxEvent)
        { }

        /// Read up to the specified number of bytes from the UART input buffer.
        /// The Driver behaviour if there are less than the requested number of
        /// bytes available is implementation-specific - Refer to the header file
        /// for the Driver implementation for details.
        /// The default case is that the driver reads what is there and returns
        /// immediately.
        ///
        /// Returns number of bytes read.
        ///
        /// NOTE that I have left the return type as 'int' even though the 'number
        /// of bytes read' can never be negative. This is just in case we decide
        /// we want a Driver to return an error code in the future...
        virtual int32_t Read(uint8_t* pbuffer, uint32_t count) = 0;

        /// Write the specified number of bytes to the UART output buffer and send.
        /// The Driver behaviour if less than the specified number of bytes can be
        /// written is implementation-specific - Refer to the header file for the
        /// Driver implementation for details.
        /// The default case is that the driver writes what it can and returns
        /// immediately.
        ///
        /// Returns number of bytes written.
        ///
        /// NOTE that I have left the return type as 'int' even though the 'number
        /// of bytes read' can never be negative. This is just in case we decide
        /// we want a Driver to return an error code in the future...
        virtual int32_t Write(const uint8_t* pbuffer, uint32_t count) = 0;

        /// Flush the UART output buffer. This will block until ALL queued data
        /// has been sent and the output buffer is empty.
        ///
        virtual void Flush() = 0;

        /// Get the total size of the UART output buffer. Useful for Unit Tests.
        virtual uint32_t GetTxSize() const = 0;
        /// Get the total size of the UART output buffer. Useful for Unit Tests.
        virtual uint32_t GetRxSize() const = 0;

        /// Check the receive data buffer for available bytes to read.
        virtual bool HasReceiveData() = 0;

        /// Set the bit rate on the UART
        ///
        virtual bool SetBaudRate(uint32_t baudRate) = 0;

        /// Get the available space in Tx buffer
        ///
        virtual uint32_t AvailableTxSpace() = 0;

    protected:
        HamJet::RTE::Blocking::ISettable* _prxEvent;
    };
}
}
